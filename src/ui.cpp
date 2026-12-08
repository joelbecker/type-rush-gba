#include "ui.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_sprite_palette_item.h"
#include "bn_sprite_palette_ptr.h"

#include "common_variable_8x8_sprite_font.h"
#include "common_variable_8x16_sprite_font.h"
#include "bn_sprite_items_bar.h"
#include "bn_sprite_items_icons.h"
#include "bn_sprite_items_mini_types.h"
#include "abilities.h"
#include "game_types.h"
#include "gen_roster.h"
#include "run_state.h"
#include "settings.h"
#include "gen_sprites.h"

namespace ui
{

bn::sprite_text_generator& small_text()
{
    static bn::sprite_text_generator generator(common::variable_8x8_sprite_font);
    return generator;
}

bn::sprite_text_generator& big_text()
{
    static bn::sprite_text_generator generator(common::variable_8x16_sprite_font);
    return generator;
}

void text_line::set(int x, int y, const bn::string_view& text, align a, bool big)
{
    _sprites.clear();

    bn::sprite_text_generator& gen = big ? big_text() : small_text();

    switch(a)
    {
    case align::left:
        gen.set_left_alignment();
        break;
    case align::center:
        gen.set_center_alignment();
        break;
    case align::right:
        gen.set_right_alignment();
        break;
    }

    gen.set_bg_priority(0);
    gen.generate(x - 120, y - 80 + (big ? 8 : 4), text, _sprites);
}

namespace
{
    // the small font's palette with the white fill (index 14) tinted per grade
    const bn::sprite_palette_item& grade_palette(int grade)
    {
        static bn::color colors[5][16];
        static bn::optional<bn::sprite_palette_item> items[5];

        if(! items[grade])
        {
            bn::span<const bn::color> base = common::variable_8x8_sprite_font.item().palette_item().colors_ref();
            const bn::color tints[5] = {
                bn::color(31, 12, 12), bn::color(31, 22, 12), bn::color(31, 31, 31),
                bn::color(22, 31, 20), bn::color(10, 31, 14) };

            for(int i = 0; i < 16 && i < base.size(); ++i)
            {
                colors[grade][i] = base[i];
            }

            colors[grade][14] = tints[grade];
            items[grade] = bn::sprite_palette_item(bn::span<const bn::color>(colors[grade], 16), bn::bpp_mode::BPP_4);
        }

        return *items[grade];
    }
}

void text_line::set_graded(int x, int y, const bn::string_view& text, int grade)
{
    _sprites.clear();
    bn::sprite_text_generator& gen = small_text();
    gen.set_left_alignment();
    gen.set_bg_priority(0);
    gen.set_palette_item(grade_palette(grade));
    gen.generate(x - 120, y - 80 + 4, text, _sprites);
    gen.set_palette_item(common::variable_8x8_sprite_font.item().palette_item());
}

void stat_line::show(const int* values, const int* grades, int x, int y, int columns)
{
    static const char* const labels[4] = { "HP ", "ATK ", "DEF ", "SPD " };
    bn::sprite_text_generator& gen = small_text();
    const char* gap = columns == 4 ? "  " : "   ";
    int gap_w = gen.width(gap);

    // widths first, to centre a single line
    bn::string<8> numbers[4];
    int widths[4];
    int total = 0;
    for(int i = 0; i < 4; ++i)
    {
        numbers[i] = bn::to_string<6>(values[i]);
        widths[i] = gen.width(labels[i]) + gen.width(numbers[i]);
        total += widths[i] + (i < 3 ? gap_w : 0);
    }

    int left = columns == 4 ? x - total / 2 : x;
    int cx = left;
    int cy = y;

    for(int i = 0; i < 4; ++i)
    {
        if(columns == 2 && i == 2)
        {
            cx = left;
            cy = y + 10;
        }

        _parts[i * 2].set(cx, cy, labels[i]);
        cx += gen.width(labels[i]);
        // the "Stat colours" setting: none, good ones only, or good and bad
        int grade = grades[i];
        int mode = S(set_stat_colors);
        if(mode == 0 || (mode == 1 && grade < grade_normal))
        {
            grade = grade_normal;
        }
        _parts[i * 2 + 1].set_graded(cx, cy, numbers[i], grade);
        cx += gen.width(numbers[i]) + gap_w;
    }
}

void stat_line::clear()
{
    for(text_line& part : _parts)
    {
        part.clear();
    }
}

void stat_line::set_visible(bool visible)
{
    for(text_line& part : _parts)
    {
        part.set_visible(visible);
    }
}

void text_line::set_visible(bool visible)
{
    for(bn::sprite_ptr& s : _sprites)
    {
        s.set_visible(visible);
    }
}

void text_line::move_y(int dy)
{
    for(bn::sprite_ptr& s : _sprites)
    {
        s.set_y(s.y() + dy);
    }
}

void bar::create(int x, int y, int segments)
{
    _segments.clear();

    for(int i = 0; i < segments; ++i)
    {
        bn::sprite_ptr s = bn::sprite_items::bar.create_sprite(tl(x + i * 8, y, 8, 8));
        s.set_bg_priority(0);
        _segments.push_back(bn::move(s));
    }
}

void bar::set(int value, int max, int color)
{
    int segments = _segments.size();

    if(max <= 0)
    {
        max = 1;
    }

    if(value < 0)
    {
        value = 0;
    }

    if(value > max)
    {
        value = max;
    }

    int pixels = (value * segments * 8 + max - 1) / max;

    if(color < 0)
    {
        int pct = (value * 100) / max;
        color = pct > 50 ? bar_green : pct > 20 ? bar_yellow : bar_red;
    }

    for(int i = 0; i < segments; ++i)
    {
        int lvl = pixels - i * 8;
        if(lvl < 0) lvl = 0;
        if(lvl > 8) lvl = 8;
        _segments[i].set_tiles(bn::sprite_items::bar.tiles_item(), color * 9 + lvl);
    }
}

void bar::set_visible(bool visible)
{
    for(bn::sprite_ptr& s : _segments)
    {
        s.set_visible(visible);
    }
}

void creature_sprite::create(int species, int center_x, int center_y, bool flip)
{
    _sprite.reset();
    _species = species;
    _x = center_x;
    _y = center_y;
    _counter = 0;
    _flash = 0;
    _shake = 0;
    _faint = 0;
    _low_hp = false;

    bn::sprite_ptr s = gen::creature_sprites[species]->create_sprite(center_x - 120, center_y - 80);
    s.set_horizontal_flip(flip);
    s.set_bg_priority(1);
    _sprite = bn::move(s);
}

void creature_sprite::set_position(int center_x, int center_y)
{
    _x = center_x;
    _y = center_y;
}

void creature_sprite::set_visible(bool visible)
{
    if(_sprite)
    {
        _sprite->set_visible(visible);
    }
}

void creature_sprite::update()
{
    if(! _sprite)
    {
        return;
    }

    ++_counter;
    int frame = (_counter / 24) % 2;
    _sprite->set_tiles(gen::creature_sprites[_species]->tiles_item(), frame);

    int ox = 0;
    if(_shake > 0)
    {
        --_shake;
        ox = (_shake % 4 < 2) ? _shake_amp : -_shake_amp;
    }

    _sprite->set_position(_x - 120 + ox, _y - 80 + _faint / 2);

    bn::sprite_palette_ptr palette = _sprite->palette();
    if(_flash > 0)
    {
        --_flash;
        palette.set_fade(bn::color(31, 31, 31), (_flash % 6 < 3) ? bn::fixed(0.8) : bn::fixed(0));
    }
    else if(_faint > 0)
    {
        int f = _faint > 48 ? 48 : _faint;
        palette.set_fade(bn::color(0, 0, 0), bn::fixed(f) / 48);
    }
    else if(_low_hp)
    {
        // a slow, soft pulse: noticeable without being harsh
        int phase = _counter % 64;
        int p = phase < 32 ? phase : 64 - phase;   // 0..32
        palette.set_fade(bn::color(31, 4, 4), bn::fixed(p) / 112);
    }
    else
    {
        palette.set_fade_intensity(0);
    }
}

void dpad_repeat::update()
{
    const bool keys[4] = { bn::keypad::left_held(), bn::keypad::right_held(),
                           bn::keypad::up_held(), bn::keypad::down_held() };
    int fire[4];

    for(int i = 0; i < 4; ++i)
    {
        if(keys[i])
        {
            ++_held[i];
            fire[i] = _held[i] == 1 || (_held[i] > 12 && (_held[i] - 12) % 3 == 0);
        }
        else
        {
            _held[i] = 0;
            fire[i] = 0;
        }
    }

    _dx = fire[1] - fire[0];
    _dy = fire[3] - fire[2];
}

bn::sprite_ptr block_icon(int type, int x, int y)
{
    bn::sprite_ptr s = gen::block_sprites[type]->create_sprite(tl(x, y, 16, 16));
    s.set_bg_priority(1);
    return s;
}

int wrap_text(const char* text, int max_width, bn::string<64>* lines, int max_lines)
{
    int count = 0;
    bn::string<64> line;
    const char* p = text;

    while(*p && count < max_lines)
    {
        // next word
        const char* end = p;
        while(*end && *end != ' ')
        {
            ++end;
        }

        bn::string<64> candidate = line;
        if(! candidate.empty())
        {
            candidate.push_back(' ');
        }
        for(const char* c = p; c < end && ! candidate.full(); ++c)
        {
            candidate.push_back(*c);
        }

        if(! line.empty() && small_text().width(candidate) > max_width)
        {
            lines[count++] = line;
            line.clear();
            continue;   // retry the same word on a new line
        }

        line = candidate;
        p = *end ? end + 1 : end;
    }

    if(! line.empty() && count < max_lines)
    {
        lines[count++] = line;
    }

    return count;
}

bn::sprite_ptr mini_type_icon(int type, int x, int y)
{
    bn::sprite_ptr s = bn::sprite_items::mini_types.create_sprite(tl(x, y, 8, 8), type);
    s.set_bg_priority(0);
    return s;
}

void matchup_rows::show(int type, int x, int y)
{
    clear();

    // category: 0 strong vs, 1 weak vs (attacking with this type), 2 weak to, 3 resists (defending)
    const char* names[4] = { "Strong vs", "Weak vs", "Weak to", "Resists" };
    constexpr int icon_x[4] = { 78, 162, 78, 162 };
    constexpr int label_x[4] = { 26, 120, 26, 120 };

    _labels[0].set(x, y, "ATK");
    _labels[1].set(x, y + 11, "DEF");

    for(int k = 0; k < 4; ++k)
    {
        int row_y = y + (k / 2) * 11;
        _labels[2 + k].set(x + label_x[k], row_y, names[k]);

        int n = 0;
        for(int t = 0; t < ptype::count; ++t)
        {
            int eff = k < 2 ? type_effectiveness[type][t] : type_effectiveness[t][type];
            bool match = k == 0 || k == 2 ? eff > 100 : eff < 100;
            if(match && ! _icons.full())
            {
                _icons.push_back(mini_type_icon(t, x + icon_x[k] + n * 9, row_y));
                ++n;
            }
        }

        if(n == 0)
        {
            // a dash marks an empty category
            _icons.push_back(icon(icon_dot, x + icon_x[k] - 4, row_y - 4));
        }
    }
}

void matchup_rows::clear()
{
    for(text_line& l : _labels)
    {
        l.clear();
    }
    _icons.clear();
}

void matchup_rows::set_visible(bool visible)
{
    for(text_line& l : _labels)
    {
        l.set_visible(visible);
    }
    for(bn::sprite_ptr& s : _icons)
    {
        s.set_visible(visible);
    }
}

bn::sprite_ptr icon(int index, int x, int y)
{
    bn::sprite_ptr s = bn::sprite_items::icons.create_sprite(tl(x, y, 16, 16), index);
    s.set_bg_priority(0);
    return s;
}

void wait_frames(int frames)
{
    for(int i = 0; i < frames; ++i)
    {
        bn::core::update();
    }
}

}

namespace ui
{

bool abilities_shown()
{
    return S(set_traits) || S(set_b_power_mode) == ab::b_typed;
}

void ability_info::show(int species, int x, int y, int pitch)
{
    clear();
    const species_info& si = gen::species[species];
    int n = 0;

    if(S(set_traits) && si.trait != trait::none)
    {
        bn::string<48> name = "Trait: ";
        name.append(ab::trait_name(si.trait));
        if(ab::tier_of(species) < 3)
        {
            name.append(ab::tier_of(species) == 1 ? " (1/2)" : " (3/4)");   // grows with evolution
        }
        _lines[n].set(x, y + n * pitch, name);
        ++n;
        _lines[n].set(x + 8, y + n * pitch, ab::trait_desc(si.trait, ab::tier_of(species)));
        ++n;
    }

    if(S(set_b_power_mode) == ab::b_typed)
    {
        int power = ab::power_of_type(si.type);
        bn::string<48> name = "B power: ";
        name.append(ab::power_name(power));
        _lines[n].set(x, y + n * pitch, name);
        ++n;
        _lines[n].set(x + 8, y + n * pitch, ab::power_desc(power));
        ++n;
    }
}

void ability_info::clear()
{
    for(text_line& l : _lines)
    {
        l.clear();
    }
}

}
