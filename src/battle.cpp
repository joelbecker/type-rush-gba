#include "scenes.h"

#include "bn_bg_palette_items_block_palette.h"
#include "bn_bg_tiles.h"
#include "bn_blending.h"
#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_memory.h"
#include "bn_regular_bg_item.h"
#include "bn_regular_bg_map_cell_info.h"
#include "bn_regular_bg_map_ptr.h"
#include "bn_regular_bg_ptr.h"
#include "bn_regular_bg_tiles_items_block_tiles.h"
#include "bn_regular_bg_items_backdrop.h"
#include "bn_regular_bg_items_vs_bg.h"
#include "bn_sprite_affine_mat_ptr.h"
#include "bn_sprite_items_select_frame.h"
#include "bn_sprite_items_cursor.h"
#include "bn_sprite_items_icons.h"
#include "bn_bg_palette_ptr.h"
#include "bn_sprite_tiles.h"
#include "bn_sprites.h"
#include "bn_string.h"
#include "bn_unique_ptr.h"

#include "abilities.h"
#include "board.h"
#include "dex.h"
#include "settings.h"
#include "records.h"
#include "gen_sprites.h"
#include "gen_trainers.h"
#include "ui.h"

namespace
{

constexpr int board_left = 8;
constexpr int enemy_x = 200;
constexpr int enemy_y = 62;
constexpr int player_x = 142;
constexpr int player_y = 94;
constexpr int max_groups = 8;
constexpr int max_projectiles = 22;

// keeps decorative sprites from exhausting the GBA's 128 sprites (which would crash)
bool sprite_room(int reserve)
{
    return bn::sprites::available_items_count() > reserve && bn::sprite_tiles::available_items_count() > reserve;
}

enum proj_kind { proj_attack, proj_overflow, proj_garbage };

struct projectile
{
    bn::optional<bn::sprite_ptr> sprite;
    bool active = false;
    int kind = proj_attack;
    int orb = 0;
    int sx = 0, sy = 0, ex = 0, ey = 0, cx = 0, cy = 0;
    int t = 0;
    int dur = 24;
    int delay = 0;
    int dmg = 0;
    int group = 0;
    int member = 0;
    int gw = 0;
    int gh = 0;
    int eff = 100;
};

enum spark_kind { spark_hit, spark_trail, spark_puff };

struct spark
{
    bn::optional<bn::sprite_ptr> sprite;
    int timer = 0;
    int kind = spark_hit;
};

struct dmg_group
{
    bool active = false;
    bool shown = false;
    int total_dmg = 0;
    int remaining_dmg = 0;
    int remaining_blocks = 0;
    int chain = 1;
    int combo = 0;
    int eff = 100;
    int age = 0;
};
// block tiles: per type 3 variants (normal, flash, resisted) of 4 tiles each, then garbage
constexpr int block_variants = 3;
constexpr int variant_flash = 1;
constexpr int variant_resisted = 2;
constexpr int garbage_tile_base = 1 + ptype::count * block_variants * 4;

struct board_map
{
    static constexpr int columns = 32;
    static constexpr int rows = 32;

    alignas(int) bn::regular_bg_map_cell cells[columns * rows];
    bn::regular_bg_map_item map_item;

    board_map() :
        map_item(cells[0], bn::size(columns, rows))
    {
        bn::memory::clear(cells);
    }

    void set(int tx, int ty, int tile, int palette)
    {
        bn::regular_bg_map_cell_info info;
        info.set_tile_index(tile);
        info.set_palette_id(palette);
        cells[map_item.cell_index(tx, ty)] = info.cell();
    }

    void set_block(int bx, int by, int type, int variant, bool dim)
    {
        int base = 1 + type * block_variants * 4 + variant * 4;
        int pal = type / 2 + (dim ? 6 : 0);
        int tx = 1 + bx * 2;
        int ty = by * 2;
        set(tx, ty, base, pal);
        set(tx + 1, ty, base + 1, pal);
        set(tx, ty + 1, base + 2, pal);
        set(tx + 1, ty + 1, base + 3, pal);
    }

    void set_empty(int bx, int by)
    {
        int tx = 1 + bx * 2;
        int ty = by * 2;
        set(tx, ty, 0, 0);
        set(tx + 1, ty, 0, 0);
        set(tx, ty + 1, 0, 0);
        set(tx + 1, ty + 1, 0, 0);
    }
};

struct toast
{
    ui::text_line line;
    int timer = 0;
};

class battle
{
public:
    battle(const map_node& node, int floor) :
        _node(node),
        _floor(floor),
        _depth(g_run.depth(floor))
    {
    }

    ~battle()
    {
        bn::blending::set_transparency_alpha(1);
    }

    battle_result run();

private:
    const map_node& _node;
    int _floor;
    int _depth;   // difficulty depth (the floor, deeper in later acts)

    pz::board _board;
    bn::unique_ptr<board_map> _map;
    bn::optional<bn::regular_bg_ptr> _board_bg;
    bn::optional<bn::regular_bg_map_ptr> _board_bg_map;
    bn::optional<bn::regular_bg_ptr> _backdrop;
    bn::optional<bn::sprite_ptr> _cursor;
    bn::optional<bn::sprite_ptr> _swap_sprites[4];
    int _swap_types[4] = { -1, -1, -1, -1 };

    // enemy trainer and the creature it has out
    int _team_index = 0;
    bn::optional<bn::sprite_ptr> _team_chips[max_team];
    int _enemy_species = 0;
    int _enemy_level = 5;
    int _enemy_hp = 1;
    int _enemy_max_hp = 1;
    int _enemy_gauge = 0;
    int _enemy_period = 600;
    ui::creature_sprite _enemy_sprite;
    ui::bar _enemy_hp_bar;
    ui::bar _enemy_gauge_bar;
    ui::text_line _enemy_name;
    bn::optional<bn::sprite_ptr> _enemy_type_icon;

    // player
    int _active = 0;
    int _target = -1;
    int _charge = 0;
    int _lr_dir = 0;          // the shoulder button being held (-1 L, +1 R, 0 none)
    int _lr_frames = 0;       // how long it has been held
    int _convert_charge = 0;  // B power
    ab::engine _ab;           // line traits and B powers
    int _toast_wait = 0;      // frames before the next ability message
    int _shown_converts = -2;
    ui::text_line _converts_text;
    int _shown_boosts = -1;
    ui::text_line _boost_text;   // the active creature's ATK/DEF boosts
    bn::optional<bn::sprite_ptr> _dynamic_chip;
    ui::creature_sprite _player_sprite;
    ui::bar _player_hp_bar;
    ui::bar _charge_bar;
    ui::text_line _player_name;
    ui::text_line _player_hp_text;
    bn::optional<bn::sprite_ptr> _player_type_icon;
    bn::optional<bn::sprite_ptr> _party_icons[max_party];
    bn::optional<bn::sprite_ptr> _party_faint[max_party];
    ui::bar _party_bars[max_party];
    bn::optional<bn::sprite_ptr> _target_marker;
    ui::text_line _hint;
    ui::text_line _hint2;
    ui::text_line _hint3;
    bn::optional<bn::sprite_ptr> _emblems[pz::board::max_pieces];
    ui::bar _grace_bar;
    int _grace_color = -1;
    bool _legend_visible = false;   // the matchup panel covers the board (intro / pause)
    bool _battle_over = false;      // victory or defeat: no more danger warnings
    ui::text_line _danger_text;
    int _danger_shown = -1;
    bool _danger_bar_visible = false;
    bool _low_hp_warned = false;
    int _ko_shake = 0;
    int _shown_player_hp = -1;

    toast _toasts[3];
    projectile _projectiles[max_projectiles];
    spark _sparks[10];
    bn::color _base_colors[192];
    bn::vector<bn::sprite_ptr, 24> _legend_icons;
    ui::text_line _legend_lines[4];
    dmg_group _groups[max_groups];
    ui::dpad_repeat _dpad;
    int _frame = 0;
    int _speedup_timer = 0;
    int _danger_flash = 0;

    member& active() { return g_run.party[_active]; }

    // resisted block types (not very effective on the enemy out now) are drawn inverted:
    // their colour on black instead of black on their colour
    int _block_variant(int type) const
    {
        return _ab.attack_eff(type) < 100 ? variant_resisted : 0;
    }
    static int _party_x(int i) { return 236 - g_run.party_count * 11 + i * 11; }
    const species_info& active_species() { return species_of(active().species); }

    void _setup();
    void _load_enemy(int index);
    void _next_enemy_sequence();
    void _refresh_team_chips();
    void _update_weights();
    void _refresh_player();
    void _refresh_party();
    void _refresh_converts();
    void _refresh_boosts();
    void _update_abilities();
    void _level_up_active();
    void _render_board();
    void _render_swaps();
    void _show_toast(const bn::string_view& text);
    void _update_toasts();
    void _cell_center(int bx, int by, int& x, int& y);
    void _launch(const projectile& proto);
    void _impact(projectile& p);
    void _spark(int x, int y, int kind);
    void _hit_feedback(ui::creature_sprite& target, int x, int y, int eff);
    void _update_palette();
    void _show_legend(bool show);
    void _render_garbage_emblems();
    void _render_danger();
    void _clear_danger();
    void _set_legend_visible(bool visible);
    void _faint_sequence(int next);
    void _update_projectiles();
    void _refresh_party_bars();
    void _handle_events();
    void _update_enemy();
    bool _update_switch();
    bool _update_convert(bool switching);
    int _switch_need();
    int _next_alive(int from, int dir = 1) const;
    void _do_switch(int to);
    int _attack_damage(const pz::board_event& e, int& best_eff);
    void _frame_update(bool board_active, const pz::board_input& input);
};

int battle::_next_alive(int from, int dir) const
{
    for(int i = 1; i <= g_run.party_count; ++i)
    {
        int idx = (from + dir * i + g_run.party_count * 2) % g_run.party_count;
        if(idx != _active && g_run.party[idx].hp > 0)
        {
            return idx;
        }
    }

    return -1;
}

void battle::_update_weights()
{
    int at = active_species().type;

    for(int t = 0; t < ptype::count; ++t)
    {
        int w = 10;

        if(type_effectiveness[t][at] > 100)
        {
            w = S(set_weak_weight);      // types this creature is weak to show up less
        }

        _board.weights[t] = w;
    }

    _board.weights[at] = S(set_active_weight);
    _board.active_type = at;
}

void battle::_load_enemy(int index)
{
    node_kind kind = _node.kind;
    _team_index = index;
    _enemy_species = _node.team_size > 0 && _node.team[index] >= 0 ? _node.team[index] :
            g_run.pick_enemy_species(_node.enemy_type, _depth, kind);
    _enemy_level = g_run.enemy_level(_depth, kind);

    // elites and bosses bring more creatures, so each one has less HP than a lone creature
    int hp_tenths = kind == node_kind::boss ? 28 : kind == node_kind::elite ? 30 : 40;
    _enemy_max_hp = (stat_max_hp(_enemy_species, _enemy_level, 1) * hp_tenths * S(set_enemy_hp)) / 1000;
    if(_enemy_max_hp < 1) _enemy_max_hp = 1;
    _enemy_hp = _enemy_max_hp;

    const species_info& es = species_of(_enemy_species);
    dex_record_seen(_enemy_species);
    _enemy_period = (60 * (11 - es.spd / 20) * S(set_attack_delay)) / 100 - _depth * S(set_attack_per_floor);
    if(kind == node_kind::elite)
    {
        _enemy_period = (_enemy_period * 4) / 5;
    }
    else if(kind == node_kind::boss)
    {
        _enemy_period = (_enemy_period * 7) / 10;
    }
    if(_enemy_period < S(set_attack_min) * 60)
    {
        _enemy_period = S(set_attack_min) * 60;
    }
    _enemy_gauge = 0;

    ab::fighter foe;
    foe.species = _enemy_species;
    foe.type = es.type;
    foe.level = _enemy_level;
    foe.atk = stat_value(es.atk, _enemy_level);
    foe.def = stat_value(es.def, _enemy_level);
    foe.max_hp = _enemy_max_hp;
    foe.hp = &_enemy_hp;
    _enemy_period = _ab.set_enemy(foe, &_enemy_gauge, _enemy_period);
    _board.garbage_type = es.type;

    // garbage emblems show the new creature's type
    for(bn::optional<bn::sprite_ptr>& e : _emblems)
    {
        e.reset();
    }

    if(_backdrop)
    {
        _enemy_sprite.create(_enemy_species, enemy_x, enemy_y);
        _enemy_type_icon = ui::block_icon(es.type, 113, 5);
        bn::string<32> name = es.name;
        name.append(" Lv");
        name.append(bn::to_string<4>(_enemy_level));
        _enemy_name.set(132, 8, name);
        _refresh_team_chips();
    }
}

void battle::_refresh_team_chips()
{
    for(int i = 0; i < max_team; ++i)
    {
        _team_chips[i].reset();

        if(_node.team_size > 1 && i < _node.team_size)
        {
            int type = species_of(_node.team[i]).type;
            _team_chips[i] = ui::mini_type_icon(type, 202 + i * 11, 17);
            _team_chips[i]->set_blending_enabled(i < _team_index);   // defeated: faded
        }
    }
}

void battle::_setup()
{
    bn::blending::set_transparency_alpha(bn::fixed(0.3));

    // player: lead if alive, else first alive
    _active = g_run.lead;
    if(_active >= g_run.party_count || g_run.party[_active].hp <= 0)
    {
        _active = 0;
        while(_active < g_run.party_count && g_run.party[_active].hp <= 0)
        {
            ++_active;
        }
    }
    _target = _next_alive(_active);

    // board
    for(int t = 0; t < ptype::count; ++t)
    {
        _board.weights[t] = 10;
    }
    _update_weights();
    _board.max_distinct = g_run.max_distinct(_depth);
    _board.rise_rate = S(set_rise_base) + (S(set_rise_per_floor) > 0 ? _depth / S(set_rise_per_floor) : 0);
    if(_board.rise_rate > S(set_rise_max)) _board.rise_rate = S(set_rise_max);
    _board.grace_frames = S(set_grace) * 6;
    _board.stop_percent = S(set_stop_time);
    _board.raise_speed = S(set_manual_raise);
    _board.garbage_type_weight = S(set_garbage_type_weight);
    _board.garbage_colorless_weight = S(set_garbage_colorless_weight);
    _board.init(g_run.rand(), S(set_start_blocks));

    // abilities (with traits off and the convert power, every number is as before)
    {
        ab::options o;
        o.b_mode = S(set_b_power_mode);
        o.b_limit = S(set_convert_limit) >= convert_unlimited ? -1 : S(set_convert_limit);
        o.b_per_member = S(set_b_uses_per) != 0;
        o.traits = S(set_traits) != 0;
        o.impact = S(set_trait_impact);
        o.player_damage = S(set_player_damage);
        o.overflow_damage = S(set_overflow_damage);
        o.elite_or_boss = _node.kind == node_kind::elite || _node.kind == node_kind::boss;
        o.seed = g_run.rand();

        ab::fighter party[max_party];
        for(int i = 0; i < g_run.party_count; ++i)
        {
            member& m = g_run.party[i];
            party[i].species = m.species;
            party[i].type = species_of(m.species).type;
            party[i].level = m.level;
            party[i].atk = member_atk(m);
            party[i].def = member_def(m);
            party[i].max_hp = member_max_hp(m);
            party[i].hp = &m.hp;
            party[i].hoard = m.hoard;
        }
        _ab.begin(o, &_board, party, g_run.party_count, _active);
    }

    // graphics
    _backdrop = bn::regular_bg_items::backdrop.create_bg(8, 48);
    _backdrop->set_priority(3);

    _map.reset(new board_map());
    bn::bg_tiles::set_allow_offset(false);
    bn::regular_bg_item item(bn::regular_bg_tiles_items::block_tiles, bn::bg_palette_items::block_palette,
                             _map->map_item);
    _board_bg = item.create_bg(8, 48);
    _board_bg->set_priority(2);
    _board_bg_map = _board_bg->map();

    bn::span<const bn::color> base_colors = bn::bg_palette_items::block_palette.colors_ref();
    for(int i = 0; i < 192; ++i)
    {
        _base_colors[i] = base_colors[i];
    }
    bn::bg_tiles::set_allow_offset(true);

    _cursor = bn::sprite_items::cursor.create_sprite(0, 0);
    _cursor->set_bg_priority(1);

    // enemy hud
    _load_enemy(0);
    _enemy_hp_bar.create(132, 18, 8);
    _enemy_gauge_bar.create(113, 34, 6);

    _player_sprite.create(active().species, 142, 94, true);
    _player_hp_bar.create(132, 146, 8);
    _charge_bar.create(113, 118, 6);
    _charge_bar.set_visible(false);
    _refresh_converts();
    _refresh_boosts();

    _refresh_player();
    _refresh_party();
}

void battle::_refresh_player()
{
    const species_info& s = active_species();
    _player_type_icon = ui::block_icon(s.type, 113, 131);
    bn::string<32> name = s.name;
    name.append(" Lv");
    name.append(bn::to_string<4>(active().level));
    _player_name.set(132, 134, name);
    _shown_player_hp = -1;
}

// B power uses left, in the player panel right of the HP bar (nothing shown without a limit)
void battle::_refresh_converts()
{
    int left = S(set_b_power_mode) == ab::b_off ? -1 : _ab.b_uses_left();
    if(left == _shown_converts)
    {
        return;
    }

    _shown_converts = left;

    if(left < 0)
    {
        _converts_text.clear();
        return;
    }

    bn::string<8> t = "B x";
    t.append(bn::to_string<4>(left));
    _converts_text.set(236, 144, t, ui::align::right);
}

// battle stat boosts from traits (Flurry, Tailwind, ...), left of the HP numbers
void battle::_refresh_boosts()
{
    int atk = _ab.atk_boost();
    int def = _ab.def_boost();
    int dyn = _ab.dynamic_type();
    int key = (atk * 1000 + def) * 16 + dyn + 1;
    if(key == _shown_boosts)
    {
        return;
    }

    _shown_boosts = key;

    // a matchup a trait has turned (Chromeoflage) shows as a type chip in front
    _dynamic_chip.reset();
    int x = 113;
    if(dyn >= 0)
    {
        _dynamic_chip = ui::mini_type_icon(dyn, x, 120);
        x += 11;
    }

    if(! atk && ! def)
    {
        _boost_text.clear();
        return;
    }

    bn::string<24> t;
    if(atk)
    {
        t.append("ATK+");
        t.append(bn::to_string<4>(atk));
        t.append("%");
    }
    if(def)
    {
        if(atk) t.append(" ");
        t.append("DEF+");
        t.append(bn::to_string<4>(def));
        t.append("%");
    }
    _boost_text.set_graded(x, 120, t, grade_good);
}

void battle::_refresh_party()
{
    for(int i = 0; i < max_party; ++i)
    {
        _party_icons[i].reset();
        _party_faint[i].reset();
        _party_bars[i].clear();
    }

    // a compact row of type chips (up to six), right-aligned in the panel
    for(int i = 0; i < g_run.party_count; ++i)
    {
        const member& m = g_run.party[i];
        int px = _party_x(i);
        _party_icons[i] = ui::mini_type_icon(species_of(m.species).type, px, 100);
        if(m.hp <= 0)
        {
            _party_faint[i] = ui::icon(ui::icon_faint, px - 4, 96);
        }
        _party_bars[i].create(px, 108, 1);
        _party_bars[i].set(m.hp, member_max_hp(m), i == _active ? ui::bar_blue : -1);
    }

    _target_marker.reset();
    if(_target >= 0)
    {
        _target_marker = ui::icon(ui::icon_marker, _party_x(_target) - 4, 88);
    }
}

void battle::_render_board()
{
    board_map& m = *_map;
    int off = _board.rise_offset();
    bool flash_on = (_frame / 4) % 2 == 0;

    for(int y = pz::board::hid - 1; y < pz::board::rows; ++y)
    {
        int by = y - pz::board::hid + 1;

        for(int x = 0; x < pz::board::cols; ++x)
        {
            const pz::cell& c = _board.at(x, y);

            if(c.kind == pz::cell_kind::empty || (c.kind == pz::cell_kind::block && c.state == pz::cell_state::swap))
            {
                m.set_empty(x, by);
            }
            else if(c.kind == pz::cell_kind::block)
            {
                if(c.state == pz::cell_state::clear)
                {
                    if(c.timer >= c.pop_at)
                    {
                        m.set_empty(x, by);
                    }
                    else if(c.timer < pz::board::flash_frames)
                    {
                        m.set_block(x, by, c.type, flash_on ? variant_flash : _block_variant(c.type), false);
                    }
                    else
                    {
                        m.set_block(x, by, c.type, variant_flash, false);
                    }
                }
                else
                {
                    m.set_block(x, by, c.type, _block_variant(c.type), false);
                }
            }
            else
            {
                // garbage 9-slice
                const pz::garbage_piece& p = _board.piece(c.gid);
                bool flash = p.state == pz::gb_state::clear && flash_on;
                int base = garbage_tile_base + (flash ? 9 : 0);
                int lx = (x - p.x) * 2;
                int ly = (y - p.y) * 2;
                int tw = p.w * 2;
                int th = p.h * 2;

                for(int dy = 0; dy < 2; ++dy)
                {
                    for(int dx = 0; dx < 2; ++dx)
                    {
                        int gx = lx + dx;
                        int gy = ly + dy;
                        int hx = gx == 0 ? 0 : gx == tw - 1 ? 2 : 1;
                        int vy = gy == 0 ? 0 : gy == th - 1 ? 2 : 1;
                        m.set(1 + x * 2 + dx, by * 2 + dy, base + vy * 3 + hx, 5);
                    }
                }
            }
        }
    }

    // incoming row (dimmed)
    int ny = pz::board::vis + 1;
    for(int x = 0; x < pz::board::cols; ++x)
    {
        m.set_block(x, ny, _board.next_type(x), _block_variant(_board.next_type(x)), true);
    }

    _board_bg_map->reload_cells_ref();

    // shake the board when in danger
    int shake = 0;
    if(_ko_shake > 0)
    {
        --_ko_shake;
        shake = (_ko_shake / 2) % 2 ? 3 : -3;
    }
    else if(_board.blocked() && ! _battle_over)
    {
        shake = (_frame / 6) % 2 ? 1 : 0;
    }

    _board_bg->set_position(8 + shake, 48 - off);

    // cursor
    int cx = board_left + _board.cursor_x() * 16;
    int cy = 16 * (_board.cursor_y() - pz::board::hid + 1) - off;
    _cursor->set_position(ui::tl(cx + shake, cy, 32, 16));
    _cursor->set_tiles(bn::sprite_items::cursor.tiles_item(), (_frame / 16) % 2);

    _render_garbage_emblems();
    _render_danger();
}

void battle::_render_garbage_emblems()
{
    int off = _board.rise_offset();
    bool flash_on = (_frame / 4) % 2 == 0;
    int type = species_of(_enemy_species).type;

    for(int i = 0; i < pz::board::max_pieces; ++i)
    {
        const pz::garbage_piece& p = _board.piece(i);

        if(! p.active)
        {
            _emblems[i].reset();
            continue;
        }

        int cx = board_left + p.x * 16 + p.w * 8;
        int cy = 16 * (p.y - pz::board::hid + 1) - off + p.h * 8;

        if(! _emblems[i])
        {
            if(! sprite_room(8))
            {
                continue;
            }

            _emblems[i] = gen::emblem_sprites[type]->create_sprite(0, 0);
            _emblems[i]->set_bg_priority(2);
        }

        _emblems[i]->set_position(ui::tl(cx - 8, cy - 8, 16, 16));
        _emblems[i]->set_visible(! _legend_visible && cy > -8 && ! (p.state == pz::gb_state::clear && ! flash_on));
    }
}

void battle::_clear_danger()
{
    if(_danger_bar_visible)
    {
        _danger_bar_visible = false;
        _grace_bar.clear();
        _grace_color = -1;
        _danger_text.clear();
        _danger_shown = -1;
        bn::bg_palette_ptr palette = _backdrop->palette();
        palette.set_fade_intensity(0);
    }
}

void battle::_render_danger()
{
    // while the stack is stuck at the top: an overflow countdown, the projected damage, and a
    // gentle backdrop pulse whose colour says how hard the overflow would hit your active
    // creature (yellow: resisted, orange: neutral, red: super effective)
    if(! _board.blocked() || _battle_over || _legend_visible)
    {
        _clear_danger();
        return;
    }

    int enemy_type = species_of(_enemy_species).type;
    int worst = 0;
    pz::board_event ev = {};

    for(int y = 0; y <= pz::board::hid; ++y)
    {
        for(int x = 0; x < pz::board::cols; ++x)
        {
            const pz::cell& c = _board.at(x, y);
            if(c.kind == pz::cell_kind::block)
            {
                ++ev.counts[c.type];
                int eff = _ab.defend_eff(c.type);
                if(eff > worst) worst = eff;
            }
            else if(c.kind == pz::cell_kind::garbage)
            {
                ++ev.garbage;
                int eff = _ab.defend_eff(enemy_type);
                if(eff > worst) worst = eff;
            }
        }
    }

    int color = worst > 100 ? ui::bar_red : worst == 100 ? ui::bar_orange : ui::bar_yellow;

    if(! _danger_bar_visible || _grace_color != color)
    {
        _grace_bar.create(board_left + 16, 1, 8);
        _danger_bar_visible = true;
        _grace_color = color;
    }

    _grace_bar.set(_board.grace_frames - _board.danger_timer(), _board.grace_frames, color);

    if(_frame % 10 == 0 || _danger_shown < 0)
    {
        int dmg = _ab.overflow_preview(ev);
        if(dmg != _danger_shown)
        {
            _danger_shown = dmg;
            bn::string<32> text = "OVERFLOW -";
            text.append(bn::to_string<6>(dmg));
            if(worst > 100)
            {
                text.append(" !!");
            }
            _danger_text.set(56, 22, text, ui::align::center);
        }
    }

    bn::color tint = worst > 100 ? bn::color(31, 2, 2) : worst == 100 ? bn::color(31, 14, 0) : bn::color(31, 27, 0);
    int phase = _frame % 64;
    int p = phase < 32 ? phase : 64 - phase;   // 0..32
    bn::bg_palette_ptr palette = _backdrop->palette();
    palette.set_fade(tint, bn::fixed(p) / 128);
}

void battle::_faint_sequence(int next)
{
    pz::board_input idle_input;
    const species_info& s = active_species();
    _charge = 0;
    _lr_dir = 0;
    _convert_charge = 0;
    _charge_bar.set_visible(false);
    _refresh_party();
    _ko_shake = 40;
    _player_sprite.set_low_hp(false);

    _hint.set(56, 60, s.name, ui::align::center, true);
    _hint2.set(56, 80, "FAINTED!", ui::align::center, true);

    bn::bg_palette_ptr palette = _backdrop->palette();

    for(int i = 0; i < 80; ++i)
    {
        _player_sprite.set_faint(i);
        palette.set_fade(bn::color(31, 0, 0), bn::fixed(i < 40 ? 40 - i : 0) / 80);
        _frame_update(false, idle_input);
    }

    _player_sprite.set_visible(false);
    palette.set_fade_intensity(0);

    int left = g_run.alive_count();
    if(next < 0)
    {
        return;
    }

    bn::string<32> remaining = bn::to_string<4>(left);
    remaining.append(left == 1 ? " partner left" : " partners left");
    _hint.set(56, 60, remaining, ui::align::center);
    _hint2.clear();

    for(int i = 0; i < 50; ++i)
    {
        _frame_update(false, idle_input);
    }

    _do_switch(next);
    _player_sprite.set_visible(true);

    bn::string<32> go = "Go, ";
    go.append(active_species().name);
    go.append("!");
    _hint.set(56, 70, go, ui::align::center, true);
    _player_sprite.flash(20);

    for(int i = 0; i < 40; ++i)
    {
        _frame_update(false, idle_input);
    }

    _hint.clear();
}

void battle::_render_swaps()
{
    int off = _board.rise_offset();
    int used = 0;

    for(int y = pz::board::hid - 1; y < pz::board::rows && used < 4 && ! _legend_visible; ++y)
    {
        for(int x = 0; x < pz::board::cols && used < 4; ++x)
        {
            const pz::cell& c = _board.at(x, y);

            if(c.kind == pz::cell_kind::block && c.state == pz::cell_state::swap)
            {
                int progress = c.timer;     // counts down from swap_frames
                int px = board_left + x * 16 + (c.swap_from * 16 * progress) / pz::board::swap_frames;
                int py = 16 * (y - pz::board::hid + 1) - off;

                // frame 1 of the block sprite is the inverted (resisted) look, as on the board
                int frame = _block_variant(c.type) == variant_resisted ? 1 : 0;
                int key = c.type * 2 + frame;

                if(! _swap_sprites[used] || _swap_types[used] != key)
                {
                    _swap_sprites[used] = gen::block_sprites[c.type]->create_sprite(0, 0, frame);
                    _swap_sprites[used]->set_bg_priority(2);
                    _swap_types[used] = key;
                }

                _swap_sprites[used]->set_position(ui::tl(px, py, 16, 16));
                _swap_sprites[used]->set_visible(true);
                ++used;
            }
        }
    }

    for(int i = used; i < 4; ++i)
    {
        if(_swap_sprites[i])
        {
            _swap_sprites[i]->set_visible(false);
        }
    }
}

void battle::_show_toast(const bn::string_view& text)
{
    // shift older toasts down
    int slot = 0;
    for(int i = 0; i < 3; ++i)
    {
        if(_toasts[i].timer <= 0)
        {
            slot = i;
            break;
        }
        slot = 2;
    }

    _toasts[slot].timer = 75;
    _toasts[slot].line.set(176, 40 + slot * 10, text, ui::align::center);
}

void battle::_update_toasts()
{
    for(toast& t : _toasts)
    {
        if(t.timer > 0 && --t.timer == 0)
        {
            t.line.clear();
        }
    }
}

int battle::_attack_damage(const pz::board_event& e, int& best_eff)
{
    best_eff = 0;

    for(int t = 0; t < ptype::count; ++t)
    {
        int eff = _ab.attack_eff(t);
        if(e.counts[t] && (eff > best_eff || best_eff == 0))
        {
            best_eff = eff;
        }
    }

    return _ab.attack_damage(e);   // the match formula, with the traits on top
}

void battle::_handle_events()
{
    for(int i = 0; i < _board.event_count(); ++i)
    {
        const pz::board_event& e = _board.event(i);

        switch(e.kind)
        {

        case pz::event_kind::match:
        {
            if(_enemy_hp <= 0)
            {
                break;
            }

            // damage is delivered by the orbs that fly out as each block pops
            int eff = 100;
            dmg_group& g = _groups[e.group % max_groups];
            g = dmg_group();
            g.active = true;
            g.total_dmg = _attack_damage(e, eff);
            g.remaining_dmg = g.total_dmg;
            g.remaining_blocks = e.total;
            g.chain = e.chain;
            g.combo = e.total;
            g.eff = eff;

            // big plays push the enemy's attack back
            int push = 0;
            if(e.total >= 4) push += e.total * 12;
            if(e.chain > 1) push += e.chain * 50;
            _enemy_gauge -= push;
            if(_enemy_gauge < 0) _enemy_gauge = 0;
            _ab.on_match(e);
            break;
        }

        case pz::event_kind::chain_end:
            _ab.on_chain_end(e.chain);
            break;

        case pz::event_kind::garbage_break:
            _ab.on_garbage_break(e.total);
            break;

        case pz::event_kind::pop:
        {
            dmg_group& g = _groups[e.group % max_groups];
            if(! g.active)
            {
                break;
            }

            int share = g.remaining_blocks > 1 ? g.remaining_dmg / g.remaining_blocks : g.remaining_dmg;
            g.remaining_dmg -= share;
            --g.remaining_blocks;
            if(g.remaining_blocks <= 0)
            {
                g.active = false;
            }

            projectile p;
            p.kind = proj_attack;
            p.orb = e.type;
            _cell_center(e.x, e.y, p.sx, p.sy);
            p.ex = enemy_x - 8 + g_run.rand_range(17);
            p.ey = enemy_y - 8 + g_run.rand_range(17);
            p.eff = _ab.attack_eff(e.type);
            p.dur = p.eff > 100 ? 22 : p.eff < 100 ? 32 : 26;
            p.dmg = share;
            p.group = e.group % max_groups;
            _launch(p);
            break;
        }

        case pz::event_kind::topout:
        {
            int dmg = _ab.overflow_damage(e);
            _refresh_party_bars();   // a guard on the bench may have taken a share
            bn::string<24> text = "OVERFLOW! -";
            text.append(bn::to_string<8>(dmg));
            _show_toast(text);

            int n = e.cell_count;
            if(n <= 0)
            {
                member& m = active();
                m.hp -= dmg;
                if(m.hp < 0) m.hp = 0;
                break;
            }

            int remaining = dmg;
            int worst = 0;
            for(int c = 0; c < n; ++c)
            {
                int share = (n - c) > 1 ? remaining / (n - c) : remaining;
                remaining -= share;

                projectile p;
                p.kind = proj_overflow;
                p.orb = e.cell_type[c] == 255 ? ptype::count : e.cell_type[c];
                _cell_center(e.cell_x[c], e.cell_y[c], p.sx, p.sy);
                p.ex = player_x - 10 + g_run.rand_range(21);
                p.ey = player_y - 10 + g_run.rand_range(21);
                int attacker = p.orb == ptype::count ? species_of(_enemy_species).type : p.orb;
                p.eff = _ab.defend_eff(attacker);
                if(p.eff > worst) worst = p.eff;
                p.delay = c * 3;
                p.dur = p.eff > 100 ? 24 : p.eff < 100 ? 34 : 28;
                p.dmg = share;
                p.member = _active;
                _launch(p);
            }

            if(worst > 100)
            {
                _show_toast("Super effective on you!");
            }
            break;
        }

        default:
            break;
        }
    }
}

void battle::_cell_center(int bx, int by, int& x, int& y)
{
    x = board_left + bx * 16 + 8;
    y = 16 * (by - pz::board::hid + 1) - _board.rise_offset() + 8;
}

void battle::_launch(const projectile& proto)
{
    for(projectile& p : _projectiles)
    {
        if(! p.active && sprite_room(12))
        {
            p = proto;
            p.active = true;
            p.t = 0;
            p.cx = (p.sx + p.ex) / 2;
            p.cy = (p.sy < p.ey ? p.sy : p.ey) - 36;
            int frame = p.eff > 100 ? 4 : p.eff < 100 ? 2 : 0;
            bn::sprite_ptr s = gen::orb_sprites[p.orb]->create_sprite(ui::tl(p.sx - 8, p.sy - 8, 16, 16), frame);
            s.set_bg_priority(0);
            s.set_visible(p.delay <= 0);
            p.sprite = bn::move(s);
            return;
        }
    }

    // no free slot: apply the effect right away
    projectile p = proto;
    _impact(p);
}

void battle::_spark(int x, int y, int kind)
{
    if(! sprite_room(kind == spark_trail ? 16 : 10))
    {
        return;
    }

    for(spark& s : _sparks)
    {
        if(s.timer <= 0)
        {
            if(kind == spark_trail)
            {
                s.timer = 6;
                s.sprite = ui::icon(ui::icon_spark2, x - 8, y - 8);
            }
            else if(kind == spark_puff)
            {
                s.timer = 14;
                s.sprite = ui::icon(ui::icon_puff, x - 8, y - 8);
            }
            else
            {
                s.timer = 10;
                s.sprite = ui::icon(ui::icon_spark, x - 8, y - 8);
            }
            s.kind = kind;
            return;
        }
    }
}

void battle::_hit_feedback(ui::creature_sprite& target, int x, int y, int eff)
{
    if(eff > 100)
    {
        target.flash(14);
        target.shake(14, 5);
        _spark(x, y, spark_hit);
        _spark(x - 10 + g_run.rand_range(21), y - 10 + g_run.rand_range(21), spark_hit);
        _spark(x - 10 + g_run.rand_range(21), y - 10 + g_run.rand_range(21), spark_hit);
    }
    else if(eff < 100)
    {
        target.flash(3);
        target.shake(4, 1);
        _spark(x, y, spark_puff);
    }
    else
    {
        target.flash(8);
        target.shake(8, 3);
        _spark(x, y, spark_hit);
    }
}

void battle::_impact(projectile& p)
{
    switch(p.kind)
    {

    case proj_attack:
    {
        _enemy_hp -= p.dmg;
        _hit_feedback(_enemy_sprite, p.ex, p.ey, p.eff);

        dmg_group& g = _groups[p.group];
        if(! g.shown)
        {
            g.shown = true;
            bn::string<24> text = "-";
            text.append(bn::to_string<8>(g.total_dmg));
            if(g.chain > 1)
            {
                text.append("  x");
                text.append(bn::to_string<4>(g.chain));
                text.append(" CHAIN");
            }
            else if(g.combo >= 4)
            {
                text.append("  COMBO ");
                text.append(bn::to_string<4>(g.combo));
            }
            _show_toast(text);

            if(g.eff > 100)
            {
                _show_toast("SUPER EFFECTIVE!");
            }
            else if(g.eff < 100)
            {
                _show_toast("not very effective");
            }
        }
        break;
    }

    case proj_overflow:
    {
        member& m = g_run.party[p.member];
        m.hp -= p.dmg;
        if(m.hp < 0) m.hp = 0;
        if(p.member == _active)
        {
            _hit_feedback(_player_sprite, p.ex, p.ey, p.eff);
        }
        _refresh_party_bars();
        break;
    }

    case proj_garbage:
        if(p.gw > 0)
        {
            _board.queue_garbage(p.gw, p.gh);
        }
        _spark(p.ex, p.ey, spark_hit);
        break;
    }
}

void battle::_update_projectiles()
{
    for(projectile& p : _projectiles)
    {
        if(! p.active)
        {
            continue;
        }

        if(p.delay > 0)
        {
            --p.delay;
            if(p.delay == 0)
            {
                p.sprite->set_visible(true);
            }
            continue;
        }

        ++p.t;
        // accelerate along a quadratic arc
        int u = (p.t * 256) / p.dur;
        u = (u * u) / 256;
        int v = 256 - u;
        int x = (v * v * p.sx + 2 * v * u * p.cx + u * u * p.ex) / 65536;
        int y = (v * v * p.sy + 2 * v * u * p.cy + u * u * p.ey) / 65536;
        p.sprite->set_position(ui::tl(x - 8, y - 8, 16, 16));
        int frame = p.eff > 100 ? 4 : p.eff < 100 ? 2 : 0;
        p.sprite->set_tiles(gen::orb_sprites[p.orb]->tiles_item(), frame + (p.t / 3) % 2);

        if(p.eff > 100 && p.t % 3 == 0)
        {
            _spark(x, y, spark_trail);
        }

        if(p.t >= p.dur)
        {
            _impact(p);
            p.active = false;
            p.sprite.reset();
        }
    }

    for(spark& s : _sparks)
    {
        if(s.timer > 0)
        {
            --s.timer;
            if(s.timer == 0)
            {
                s.sprite.reset();
            }
            else if(s.timer == 5 && s.kind == spark_hit)
            {
                s.sprite->set_tiles(bn::sprite_items::icons.tiles_item(), ui::icon_spark2);
            }
        }
    }

    // safety net: if pops were missed, deliver leftover damage directly
    for(dmg_group& g : _groups)
    {
        if(g.active && ++g.age > 300)
        {
            _enemy_hp -= g.remaining_dmg;
            g.active = false;
        }
    }
}

void battle::_refresh_party_bars()
{
    for(int i = 0; i < g_run.party_count; ++i)
    {
        const member& m = g_run.party[i];
        _party_bars[i].set(m.hp, member_max_hp(m), i == _active ? ui::bar_blue : -1);
    }
}

namespace
{
    bn::color mix(bn::color a, bn::color b, int t256)
    {
        return bn::color(a.red() + ((b.red() - a.red()) * t256) / 256,
                         a.green() + ((b.green() - a.green()) * t256) / 256,
                         a.blue() + ((b.blue() - a.blue()) * t256) / 256);
    }
}

void battle::_update_palette()
{
    // super effective block types shimmer (resisted ones are told apart by their inverted tiles)
    if(_frame % 2)
    {
        return;
    }

    int phase = _frame % 64;
    int pulse = phase < 32 ? phase * 8 : (64 - phase) * 8;   // 0..256
    bn::color colors[192];
    const bn::color white(31, 31, 31);

    for(int i = 0; i < 192; ++i)
    {
        colors[i] = _base_colors[i];
    }

    for(int t = 0; t < ptype::count; ++t)
    {
        int eff = _ab.attack_eff(t);
        if(eff <= 100)
        {
            continue;
        }

        for(int bank_offset = 0; bank_offset <= 96; bank_offset += 96)
        {
            int base = bank_offset + (t / 2) * 16 + (t % 2 ? 6 : 2);

            for(int k = 0; k < 4; ++k)
            {
                bn::color& c = colors[base + k];

                // k: 0 rim, 1 fill, 2 light, 3 shade
                int amount = k == 2 ? 80 + (pulse * 3) / 5 : k == 1 ? (pulse * 2) / 5 : pulse / 5;
                c = mix(c, white, amount);
            }
        }
    }

    bn::bg_palette_ptr palette = _board_bg->palette();
    palette.set_colors(colors);
}

void battle::_set_legend_visible(bool visible)
{
    _legend_visible = visible;
    _board_bg->set_visible(! visible);
    _cursor->set_visible(! visible);

    if(visible)
    {
        _clear_danger();

        for(bn::optional<bn::sprite_ptr>& e : _emblems)
        {
            if(e)
            {
                e->set_visible(false);
            }
        }

        for(bn::optional<bn::sprite_ptr>& s : _swap_sprites)
        {
            if(s)
            {
                s->set_visible(false);
            }
        }
    }
}

void battle::_show_legend(bool show)
{
    _legend_icons.clear();
    for(ui::text_line& l : _legend_lines)
    {
        l.clear();
    }

    // the panel covers the board (which also hides it while paused)
    _set_legend_visible(show);

    if(! show)
    {
        return;
    }

    int enemy_type = species_of(_enemy_species).type;
    bn::string<32> vs = "vs ";
    vs.append(type_names[enemy_type]);
    _legend_lines[0].set(56, 8, vs, ui::align::center);
    _legend_lines[1].set(10, 22, "Super effective:");
    _legend_lines[2].set(10, 66, "Not very effective:");

    int strong = 0;
    int weak = 0;

    for(int t = 0; t < ptype::count; ++t)
    {
        int eff = _ab.attack_eff(t);
        if(eff > 100)
        {
            _legend_icons.push_back(ui::block_icon(t, 10 + (strong % 5) * 18, 34 + (strong / 5) * 18));
            _legend_icons.back().set_bg_priority(0);
            ++strong;
        }
        else if(eff < 100)
        {
            _legend_icons.push_back(ui::block_icon(t, 10 + (weak % 5) * 18, 78 + (weak / 5) * 18));
            _legend_icons.back().set_bg_priority(0);
            ++weak;
        }
    }

    if(strong == 0)
    {
        _legend_lines[3].set(10, 38, "(nothing)");
    }
}

void battle::_update_enemy()
{
    if(_ab.gauge_frozen())
    {
        return;   // Foresight
    }

    if(++_enemy_gauge >= _enemy_period)
    {
        _enemy_gauge = 0;
        int extra = _depth / S(set_garbage_width_floors);
        if(extra > 3) extra = 3;
        int w = 3 + g_run.rand_range(1 + extra);
        int h = 1;

        if(_depth + 1 >= S(set_garbage_tall_floor) && g_run.rand_range(100) < S(set_garbage_tall_chance))
        {
            h = 2;
        }

        if(_node.kind == node_kind::elite || _node.kind == node_kind::boss)
        {
            if(g_run.rand_range(3) == 0)
            {
                w = 6;
                h = 2 + (_node.kind == node_kind::boss ? g_run.rand_range(2) : 0);
            }
        }

        if(w > 6) w = 6;

        if(! _ab.on_enemy_attack(w, h))
        {
            _enemy_sprite.shake(6);
            return;   // dodged or thrown back (the engine says which)
        }

        // the attack flies from the enemy onto the board; garbage drops on impact
        for(int i = 0; i < 3; ++i)
        {
            projectile p;
            p.kind = proj_garbage;
            p.orb = ptype::count;
            p.sx = enemy_x;
            p.sy = enemy_y;
            p.ex = board_left + 8 + g_run.rand_range(80);
            p.ey = 6;
            p.delay = i * 5;
            p.dur = 30;
            if(i == 0)
            {
                p.gw = w;
                p.gh = h;
            }
            _launch(p);
        }
        _enemy_sprite.shake(6);
        _show_toast("Enemy attack!");
    }
}

void battle::_do_switch(int to)
{
    _active = to;
    _ab.switch_in(to);
    g_run.lead = to;   // whoever is out stays out for the next battle
    _player_sprite.create(active().species, 142, 94, true);
    _player_sprite.flash(10);
    _update_weights();
    _target = _next_alive(_active);
    _refresh_player();
    _refresh_party();
}

int battle::_switch_need()
{
    int need = 150 - species_of(active().species).spd;
    if(need < 30) need = 30;
    need = (need * S(set_switch_time)) / 100;
    return _ab.switch_need(need < 1 ? 1 : need);
}

// L / R: a tap moves the switch target (L back, R forward), holding either one charges a switch
// to the marked partner. Returns true while charging (swapping is locked).
bool battle::_update_switch()
{
    constexpr int tap_frames = 10;

    if(bn::keypad::l_pressed() || bn::keypad::r_pressed())
    {
        _lr_dir = bn::keypad::l_pressed() ? -1 : 1;
        _lr_frames = 0;
    }

    if(_lr_dir == 0)
    {
        return false;
    }

    bool held = _lr_dir < 0 ? bn::keypad::l_held() : bn::keypad::r_held();

    if(! held)
    {
        if(_lr_frames <= tap_frames && _target >= 0)
        {
            int next = _next_alive(_target, _lr_dir);
            if(next >= 0)
            {
                _target = next;
                _refresh_party();
            }
        }

        _lr_dir = 0;
        _charge = 0;
        _charge_bar.set_visible(false);
        return false;
    }

    ++_lr_frames;

    if(_lr_frames <= tap_frames || _target < 0)
    {
        return false;
    }

    int need = _switch_need();
    _charge = _lr_frames - tap_frames;
    _charge_bar.set_visible(true);
    _charge_bar.set(_charge, need, ui::bar_blue);

    if(_charge >= need)
    {
        _lr_dir = 0;
        _charge = 0;
        _charge_bar.set_visible(false);
        _do_switch(_target);
        _show_toast("Switched!");
        return false;
    }

    return true;
}

// B (held): charges the B power. Convert mode turns the two blocks under the cursor into your
// type; typed mode fires the active creature's type power. Takes set_convert_time % of the switch
// time. A full charge waits (held) until the power can do something. Returns true while charging.
bool battle::_update_convert(bool switching)
{
    if(S(set_b_power_mode) == ab::b_off)
    {
        return false;
    }

    bool none_left = _ab.b_uses_left() == 0;

    if(bn::keypad::b_pressed() && ! switching && none_left)
    {
        _show_toast("No B power left!");
    }

    if(switching || ! bn::keypad::b_held() || none_left)
    {
        if(_convert_charge)
        {
            _convert_charge = 0;
            if(! switching)
            {
                _charge_bar.set_visible(false);
            }
        }

        return false;
    }

    int need = (_switch_need() * S(set_convert_time)) / 100;
    if(need < 1) need = 1;

    if(_convert_charge < need)
    {
        ++_convert_charge;
    }

    _charge_bar.set_visible(true);
    _charge_bar.set(_convert_charge, need, ui::bar_orange);

    if(_convert_charge >= need)
    {
        int power = _ab.b_power();

        if(_ab.fire_b())
        {
            if(power == ab::power_convert)
            {
                for(int i = 0; i < 2; ++i)
                {
                    int x, y;
                    _cell_center(_board.cursor_x() + i, _board.cursor_y(), x, y);
                    _spark(x, y, spark_puff);
                }
                _show_toast("Converted!");
            }
            else
            {
                bn::string<24> text = ab::power_name(power);
                text.append("!");
                _show_toast(text);
                _player_sprite.flash(12);
            }

            _convert_charge = 0;
            _charge_bar.set_visible(false);
            _refresh_converts();
            return false;
        }
    }

    return true;
}

// once per board frame: ability timers, strikes straight at the enemy and the messages
void battle::_update_abilities()
{
    _ab.update();

    int bonus = _ab.take_bonus_damage();
    if(bonus > 0 && _enemy_hp > 0)
    {
        _enemy_hp -= bonus;
        _enemy_sprite.shake(8);
        _enemy_sprite.flash(8);
        _spark(enemy_x, enemy_y, spark_hit);
    }

    if(_toast_wait > 0)
    {
        --_toast_wait;
    }
    else if(const char* text = _ab.pop_toast())
    {
        _show_toast(text);
        _toast_wait = 30;
    }

    _refresh_converts();
    _refresh_boosts();
}

// Flurry's one-hit knockout: the creature out gains a level on the spot
void battle::_level_up_active()
{
    member& m = active();
    if(m.level >= 60)
    {
        return;
    }

    int old_max = member_max_hp(m);
    ++m.level;
    m.hp += member_max_hp(m) - old_max;

    ab::fighter f;
    f.species = m.species;
    f.type = species_of(m.species).type;
    f.level = m.level;
    f.atk = member_atk(m);
    f.def = member_def(m);
    f.max_hp = member_max_hp(m);
    f.hp = &m.hp;
    _ab.set_member(_active, f);
    _refresh_player();
    _player_sprite.flash(20);
}

void battle::_frame_update(bool board_active, const pz::board_input& input)
{
    ++_frame;

    if(board_active)
    {
        _board.update(input);
        _handle_events();
    }

    _render_board();
    _render_swaps();
    _enemy_sprite.update();
    _player_sprite.update();
    _update_toasts();
    _update_projectiles();
    _update_palette();

    _enemy_hp_bar.set(_enemy_hp, _enemy_max_hp);
    _enemy_gauge_bar.set(_enemy_gauge, _enemy_period, ui::bar_orange);

    const member& m = active();
    bool low = ! _battle_over && m.hp > 0 && m.hp * 4 <= member_max_hp(m);
    _player_sprite.set_low_hp(low);
    if(low && ! _low_hp_warned)
    {
        _low_hp_warned = true;
        _show_toast("HP low! Switch out?");
    }
    else if(! low)
    {
        _low_hp_warned = false;
    }

    if(m.hp != _shown_player_hp)
    {
        _shown_player_hp = m.hp;
        _player_hp_bar.set(m.hp, member_max_hp(m));
        bn::string<16> hp = bn::to_string<6>(m.hp);
        hp.append("/");
        hp.append(bn::to_string<6>(member_max_hp(m)));
        _player_hp_text.set(236, 120, hp, ui::align::right);
        _party_bars[_active].set(m.hp, member_max_hp(m), ui::bar_blue);
    }

    bn::core::update();
}

void battle::_next_enemy_sequence()
{
    pz::board_input idle_input;

    // nothing from the fainted creature carries over to the next one
    for(dmg_group& g : _groups)
    {
        g.active = false;
    }

    _charge = 0;
    _lr_dir = 0;
    _convert_charge = 0;
    _charge_bar.set_visible(false);
    _enemy_sprite.flash(20);

    for(int i = 0; i < 20; ++i)
    {
        _frame_update(false, idle_input);
    }

    bn::string<32> fainted = species_of(_enemy_species).name;
    _hint.set(56, 60, fainted, ui::align::center, true);
    _hint2.set(56, 80, "FAINTED!", ui::align::center, true);

    for(int i = 0; i < 48; ++i)
    {
        _enemy_sprite.set_faint(i);
        _frame_update(false, idle_input);
    }

    // the trainer sends out the next one; the matchup panel shows its type
    _load_enemy(_team_index + 1);
    _enemy_sprite.flash(16);
    _hint2.clear();
    bool preview = S(set_type_preview);
    _show_legend(preview);

    bn::string<32> sends = gen::trainers[_node.trainer].names[_node.trainer_name];
    sends.append(" sends out");
    _hint.set(56, preview ? 124 : 60, sends, ui::align::center);
    _hint2.set(56, preview ? 138 : 74, species_of(_enemy_species).name, ui::align::center, true);

    for(int i = 0; i < (preview ? 90 : 60); ++i)
    {
        _frame_update(false, idle_input);
    }

    _show_legend(false);
    _hint.clear();
    _hint2.clear();
}

battle_result battle::run()
{
    _setup();

    pz::board_input idle_input;

    // intro: show the type matchup for this enemy (unless the preview is turned off)
    bool preview = S(set_type_preview);
    _show_legend(preview);
    _hint.set(56, preview ? 136 : 72, "READY", ui::align::center, true);
    for(int i = 0; i < (preview ? 100 : 50); ++i)
    {
        _frame_update(false, idle_input);
    }
    _show_legend(false);
    _hint.set(56, 72, "GO!", ui::align::center, true);
    for(int i = 0; i < 20; ++i)
    {
        _frame_update(false, idle_input);
    }
    _hint.clear();

    bool paused = false;
    int pause_choice = 0;      // 0 resume, 1 give up
    bool confirm = false;

    auto draw_pause = [&]() {
        _hint.set(56, 118, "PAUSE", ui::align::center, true);
        _hint2.set(56, 134, pause_choice == 0 ? "> Resume <" : "Resume", ui::align::center);
        _hint3.set(56, 146, pause_choice == 1 ? (confirm ? "> A: sure? <" : "> Give up <") : "Give up",
                   ui::align::center);
    };

    while(true)
    {
        bool resume = false;

        if(paused)
        {
            if(bn::keypad::up_pressed() || bn::keypad::down_pressed())
            {
                pause_choice = 1 - pause_choice;
                confirm = false;
                draw_pause();
            }
            else if(bn::keypad::a_pressed())
            {
                if(pause_choice == 0)
                {
                    resume = true;
                }
                else if(! confirm)
                {
                    confirm = true;
                    draw_pause();
                }
                else
                {
                    return battle_result::give_up;
                }
            }
            else if(bn::keypad::start_pressed())
            {
                resume = true;
            }

            if(resume)
            {
                paused = false;
                _show_legend(false);
                _hint.clear();
                _hint2.clear();
                _hint3.clear();
            }
            else
            {
                _frame_update(false, idle_input);
                continue;
            }
        }
        else if(bn::keypad::start_pressed())
        {
            paused = true;
            pause_choice = 0;
            confirm = false;
            _show_legend(true);
            draw_pause();
            _frame_update(false, idle_input);
            continue;
        }

        _dpad.update();
        bool charging = _update_switch();
        charging = _update_convert(charging) || charging;

        pz::board_input input;
        input.move_x = _dpad.dx();
        input.move_y = _dpad.dy();
        input.swap = bn::keypad::a_pressed();
        input.raise = bn::keypad::select_held();
        input.locked = charging;

        // the stack slowly speeds up during long battles
        if(++_speedup_timer >= 60 * S(set_rise_ramp_secs))
        {
            _speedup_timer = 0;
            _board.rise_rate += S(set_rise_ramp);
            if(_board.rise_rate > S(set_rise_max)) _board.rise_rate = S(set_rise_max);
        }

        _update_enemy();
        _frame_update(true, input);
        _update_abilities();

        if(_enemy_hp <= 0)
        {
            _enemy_hp = 0;

            if(_ab.on_enemy_ko())
            {
                _level_up_active();
            }

            int points = score_for_ko(_enemy_level, _enemy_max_hp);
            g_run.score += points;
            bn::string<24> gained = "+";
            gained.append(bn::to_string<8>(points));
            gained.append(" pts");
            _show_toast(gained);

            if(_team_index + 1 >= _node.team_size)
            {
                break;   // the whole team is down
            }

            _next_enemy_sequence();
        }

        if(active().hp <= 0 && _ab.try_revive(_active, g_run.revive_used))
        {
            _player_sprite.flash(30);
            _refresh_party_bars();
            _update_abilities();
        }

        if(active().hp <= 0)
        {
            active().hoard /= 2;   // Hoard: a fainting dragon drops half its hoard
            int next = _target >= 0 && g_run.party[_target].hp > 0 ? _target : _next_alive(_active);
            _faint_sequence(next);

            if(next < 0)
            {
                _battle_over = true;
                _clear_danger();
                _hint.set(56, 60, "ALL PARTNERS", ui::align::center, true);
                _hint2.set(56, 80, "FAINTED", ui::align::center, true);
                for(int i = 0; i < 150; ++i)
                {
                    _frame_update(false, idle_input);
                }
                return battle_result::lost;
            }
        }
    }

    // Hoard: unspent B uses add to the run's bonus
    for(int i = 0; i < g_run.party_count; ++i)
    {
        g_run.party[i].hoard += _ab.hoard_gain(i);
    }

    // victory: the danger warnings stop at once so they do not undercut the win
    _battle_over = true;
    _clear_danger();
    _enemy_sprite.flash(40);
    for(int i = 0; i < 40; ++i)
    {
        _frame_update(false, idle_input);
    }
    _enemy_sprite.set_visible(false);
    _hint.set(56, 64, "VICTORY!", ui::align::center, true);
    for(int i = 0; i < 90; ++i)
    {
        _frame_update(false, idle_input);
    }
    return battle_result::won;
}

}

namespace
{

// Versus screen before a fight: your party on the left, the trainer and its team on the right,
// split by a slash with "VS" in the middle. The player picks the creature that goes out first.
void trainer_preview(const map_node& node, int floor)
{
    if(node.trainer < 0 || node.team_size <= 0 || g_run.party_count <= 0)
    {
        return;
    }

    ui::wait_frames(1);

    {
        bn::regular_bg_ptr bg = bn::regular_bg_items::vs_bg.create_bg(8, 48);
        bg.set_priority(3);
        bn::blending::set_transparency_alpha(bn::fixed(0.35));

        // every portrait is drawn at half size (the art is 32x32 doubled, so this is pixel exact)
        bn::sprite_affine_mat_ptr half = bn::sprite_affine_mat_ptr::create();
        half.set_scale(bn::fixed(0.5));

        const gen::trainer_info& tr = gen::trainers[node.trainer];

        // ---- right: the trainer and its team
        bn::sprite_ptr trainer_sprite = gen::trainer_sprites[node.trainer]->create_sprite(ui::tl(204, 2, 32, 32));
        trainer_sprite.set_bg_priority(1);
        trainer_sprite.set_affine_mat(half);

        ui::text_line trainer_lines[3];
        trainer_lines[0].set(200, 3, node.kind == node_kind::boss ? "ACT BOSS" :
                                     node.kind == node_kind::elite ? "ELITE" : "TRAINER", ui::align::right);
        bn::string<32> full = tr.cls;
        full.append(" ");
        full.append(tr.names[node.trainer_name]);
        if(ui::small_text().width(full) <= 72)
        {
            trainer_lines[1].set(200, 13, full, ui::align::right);
        }
        else
        {
            trainer_lines[1].set(200, 13, tr.cls, ui::align::right);
            trainer_lines[2].set(200, 23, tr.names[node.trainer_name], ui::align::right);
        }

        ui::creature_sprite enemies[max_team];
        ui::text_line enemy_names[max_team];
        ui::text_line enemy_levels[max_team];
        ui::text_line enemy_weak[max_team];
        bn::vector<bn::sprite_ptr, 24> chips;
        int level = g_run.enemy_level(g_run.depth(floor), node.kind);
        int top = 38 + (max_team - node.team_size) * 18;   // centred on the VS badge

        for(int i = 0; i < node.team_size; ++i)
        {
            int species = node.team[i];
            const species_info& si = species_of(species);
            int y = top + i * 36;
            dex_record_seen(species);

            enemies[i].create(species, 134 + 16, y + 16);
            enemies[i].sprite()->set_affine_mat(half);
            enemy_names[i].set(170, y + 1, si.name);

            bn::string<8> lv = "Lv";
            lv.append(bn::to_string<4>(level));
            enemy_levels[i].set(170, y + 11, lv);
            chips.push_back(ui::mini_type_icon(si.type, 172 + ui::small_text().width(lv), y + 11));

            enemy_weak[i].set(170, y + 21, "weak");
            int n = 0;
            for(int t = 0; t < ptype::count && ! chips.full(); ++t)
            {
                if(type_effectiveness[t][si.type] > 100)
                {
                    chips.push_back(ui::mini_type_icon(t, 194 + n * 9, y + 21));
                    ++n;
                }
            }
        }

        // ---- left: your party
        ui::text_line you;
        you.set(6, 4, "YOU", ui::align::left, true);

        ui::creature_sprite party[max_party];
        bn::optional<bn::sprite_ptr> faint_marks[max_party];
        auto cell_x = [](int i) { return 6 + (i % 3) * 34; };
        // rows on the same 36 px pitch as the trainer's team, both centred on y = 90
        int party_rows = (g_run.party_count + 2) / 3;
        int party_top = 38 + (3 - party_rows) * 18;
        auto cell_y = [party_top](int i) { return party_top + (i / 3) * 36; };

        for(int i = 0; i < g_run.party_count; ++i)
        {
            const member& m = g_run.party[i];
            party[i].create(m.species, cell_x(i) + 16, cell_y(i) + 16);
            party[i].sprite()->set_affine_mat(half);

            if(m.hp <= 0)
            {
                party[i].sprite()->set_blending_enabled(true);
                faint_marks[i] = ui::icon(ui::icon_faint, cell_x(i) + 8, cell_y(i) + 8);
            }
        }

        int selected = g_run.lead;
        if(selected >= g_run.party_count || g_run.party[selected].hp <= 0)
        {
            for(selected = 0; selected < g_run.party_count - 1 && g_run.party[selected].hp <= 0; ++selected)
            {
            }
        }

        bn::sprite_ptr frame = bn::sprite_items::select_frame.create_sprite(ui::tl(0, 0, 32, 32));
        frame.set_bg_priority(0);

        ui::text_line detail_name;
        ui::text_line detail_weak;
        ui::bar detail_bar;
        bn::vector<bn::sprite_ptr, 8> detail_chips;

        ui::text_line vs;
        ui::text_line footer;
        vs.set(120, 72, "VS", ui::align::center, true);
        footer.set(120, 150, "Arrows: pick your lead    A: battle!", ui::align::center);

        int shown = -1;
        int counter = 0;
        ui::wait_frames(1);

        while(true)
        {
            // pick: a 3-column grid
            int count = g_run.party_count;
            int col = selected % 3;
            int row = selected / 3;
            int rows = (count + 2) / 3;

            if(bn::keypad::left_pressed())
            {
                selected = (selected + count - 1) % count;
            }
            else if(bn::keypad::right_pressed())
            {
                selected = (selected + 1) % count;
            }
            else if((bn::keypad::up_pressed() || bn::keypad::down_pressed()) && rows > 1)
            {
                row = 1 - row;
                selected = row * 3 + col < count ? row * 3 + col : count - 1;
            }

            if(selected != shown)
            {
                shown = selected;
                const member& m = g_run.party[selected];
                const species_info& si = species_of(m.species);

                frame.set_position(ui::tl(cell_x(selected), cell_y(selected), 32, 32));

                bn::string<32> name = si.name;
                name.append(" Lv");
                name.append(bn::to_string<4>(m.level));
                if(m.hp <= 0)
                {
                    name.append("  FAINTED");
                }
                detail_name.set(6, 22, name);

                detail_chips.clear();
                detail_chips.push_back(ui::mini_type_icon(si.type, 6, 33));
                detail_bar.create(18, 33, 6);
                detail_bar.set(m.hp, member_max_hp(m));

                detail_weak.set(6, 43, "weak");
                int n = 0;
                for(int t = 0; t < ptype::count && ! detail_chips.full(); ++t)
                {
                    if(type_effectiveness[t][si.type] > 100)
                    {
                        detail_chips.push_back(ui::mini_type_icon(t, 30 + n * 9, 43));
                        ++n;
                    }
                }
            }

            ++counter;
            frame.set_tiles(bn::sprite_items::select_frame.tiles_item(), (counter / 16) % 2);

            for(int i = 0; i < count; ++i)
            {
                party[i].update();
            }
            for(int i = 0; i < node.team_size; ++i)
            {
                enemies[i].update();
            }
            trainer_sprite.set_tiles(gen::trainer_sprites[node.trainer]->tiles_item(), (counter / 24) % 2);

            bn::core::update();

            if(bn::keypad::a_pressed() && g_run.party[selected].hp > 0)
            {
                g_run.lead = selected;
                break;
            }
        }

        bn::blending::set_transparency_alpha(1);
    }

    ui::wait_frames(1);
}

}

battle_result battle_scene(const map_node& node, int floor)
{
    trainer_preview(node, floor);
    bn::unique_ptr<battle> b(new battle(node, floor));
    return b->run();
}
