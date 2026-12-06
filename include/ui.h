#ifndef UI_H
#define UI_H

#include "bn_fixed_point.h"
#include "bn_optional.h"
#include "bn_sprite_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_string.h"
#include "bn_string_view.h"
#include "bn_vector.h"

namespace ui
{

// screen top-left (0..240, 0..160) to Butano centred coordinates for a sprite of size w x h
inline bn::fixed_point tl(int x, int y, int w, int h)
{
    return bn::fixed_point(x - 120 + w / 2, y - 80 + h / 2);
}

bn::sprite_text_generator& small_text();
bn::sprite_text_generator& big_text();

enum class align { left, center, right };

class text_line
{
public:
    void set(int x, int y, const bn::string_view& text, align a = align::left, bool big = false);
    // small text in a stat grade's colour (see stat_grade_value)
    void set_graded(int x, int y, const bn::string_view& text, int grade);
    void clear() { _sprites.clear(); }
    void set_visible(bool visible);
    void move_y(int dy);   // shifts the existing sprites, without regenerating the text
    bool empty() const { return _sprites.empty(); }

private:
    bn::vector<bn::sprite_ptr, 12> _sprites;
};

enum bar_color { bar_green, bar_yellow, bar_red, bar_blue, bar_orange };

class bar
{
public:
    void create(int x, int y, int segments);
    void set(int value, int max, int color = -1);   // color -1: hp colours
    void set_visible(bool visible);
    void clear() { _segments.clear(); }

private:
    bn::vector<bn::sprite_ptr, 8> _segments;
};

class creature_sprite
{
public:
    void create(int species, int center_x, int center_y, bool flip = false);
    void reset() { _sprite.reset(); }
    void update();
    void set_position(int center_x, int center_y);
    void set_visible(bool visible);
    void flash(int frames) { _flash = frames; }
    void set_low_hp(bool low) { _low_hp = low; }
    void set_faint(int progress) { _faint = progress; }   // 0 = normal, 48 = gone
    void shake(int frames, int amplitude = 3) { _shake = frames; _shake_amp = amplitude; }
    bool valid() const { return _sprite.has_value(); }
    bn::optional<bn::sprite_ptr>& sprite() { return _sprite; }

private:
    bn::optional<bn::sprite_ptr> _sprite;
    int _species = -1;
    int _x = 0;
    int _y = 0;
    int _counter = 0;
    int _flash = 0;
    int _faint = 0;
    bool _low_hp = false;
    int _shake = 0;
    int _shake_amp = 3;
};

// directional input with key repeat
class dpad_repeat
{
public:
    void update();
    int dx() const { return _dx; }
    int dy() const { return _dy; }

private:
    int _held[4] = {};
    int _dx = 0;
    int _dy = 0;
};

// Two rows describing a type's matchups, starting at top-left (x, y):
//   ATK  Strong vs [..]   Weak vs [..]
//   DEF  Weak to   [..]   Resists [..]
// The rows span x .. x + 220.
// HP / ATK / DEF / SPD with each number coloured by its grade (run_state.h stat_grade):
// red poor, orange weak, white normal, light green good, green great.
class stat_line
{
public:
    // values and grades in HP, ATK, DEF, SPD order. columns 4: one line centred on x;
    // columns 2: "HP .. ATK .." and "DEF .. SPD .." on two lines from x, 10 px apart.
    void show(const int* values, const int* grades, int x, int y, int columns = 4);
    void clear();
    void set_visible(bool visible);

private:
    text_line _parts[8];
};

// A creature's line trait and typed B power (whichever the settings turn on), as up to four
// lines from y: "Trait: name", its effect, "B power: name", its effect.
bool abilities_shown();   // anything to show with the current settings
class ability_info
{
public:
    void show(int species, int x, int y, int pitch = 9);
    void clear();

private:
    text_line _lines[4];
};

class matchup_rows
{
public:
    void show(int type, int x, int y);
    void clear();
    void set_visible(bool visible);

private:
    text_line _labels[6];
    bn::vector<bn::sprite_ptr, 24> _icons;
};

// Splits text into lines no wider than max_width pixels (small font). Returns the line count.
int wrap_text(const char* text, int max_width, bn::string<64>* lines, int max_lines);

bn::sprite_ptr block_icon(int type, int x, int y);   // top-left coordinates
bn::sprite_ptr mini_type_icon(int type, int x, int y);   // 8x8 chip, top-left coordinates
bn::sprite_ptr icon(int index, int x, int y);        // icons.bmp frame
void wait_frames(int frames);

enum icon_index
{
    icon_catch, icon_evolve, icon_heal, icon_boss, icon_elite, icon_done, icon_marker, icon_dot,
    icon_arrow_l, icon_arrow_r, icon_faint, icon_empty, icon_spark, icon_spark2, icon_puff, icon_warn, icon_shield, icon_you
};

}

#endif
