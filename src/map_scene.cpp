#include "scenes.h"

#include "bn_bg_palette_ptr.h"
#include "bn_bg_palette_items_map_palette.h"
#include "bn_blending.h"
#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_log.h"
#include "bn_memory.h"
#include "bn_regular_bg_items_menu_bg.h"
#include "bn_regular_bg_map_cell_info.h"
#include "bn_regular_bg_map_item.h"
#include "bn_regular_bg_map_ptr.h"
#include "bn_regular_bg_ptr.h"
#include "bn_regular_bg_tiles_ptr.h"
#include "bn_string.h"
#include "bn_tile.h"
#include "bn_timer.h"
#include "bn_timers.h"
#include "bn_unique_ptr.h"
#include "bn_vector.h"

#include "gen_trainers.h"
#include "ui.h"

namespace
{

constexpr int floor_spacing = 36;
constexpr int first_x = 20;

// path layer: drawn in software into BG tiles covering map pixels x 0..447, y 16..135
constexpr int layer_tiles_w = 56;
constexpr int layer_tiles_h = 15;
constexpr int layer_y0 = 16;
constexpr int layer_tile_count = 1 + layer_tiles_w * layer_tiles_h;

// map palette indices (see MAP_COLORS in tools/gen_assets.py)
enum map_color
{
    c_outline = 1,
    c_path_unreachable = 2,
    c_path_reachable = 3,
    c_path_travelled = 4,
    c_path_available = 5,
    c_path_selected = 6,
    c_disc = 7,
    c_ring_visited = 8,
    c_ring_reachable = 9,
    c_ring_current = 10,
    c_ring_candidate = 11,
    c_ring_selected = 12,
    c_ring_unreachable = 13,
};

int node_x(int floor)
{
    return first_x + floor * floor_spacing;
}

int node_y(int floor, int lane)
{
    if(floor == boss_floor)
    {
        return 76;
    }

    return 34 + lane * 28;
}

const char* kind_name(node_kind k)
{
    switch(k)
    {
    case node_kind::battle: return "BATTLE";
    case node_kind::elite: return "ELITE";
    case node_kind::catch_: return "CATCH - recruit a partner";
    case node_kind::evolve: return "EVOLVE - power up a partner";
    case node_kind::heal: return "REST - heal the whole party";
    case node_kind::boss: return "BOSS";
    default: return "";
    }
}

struct path_layer
{
    alignas(int) bn::regular_bg_map_cell cells[64 * 32];
    bn::tile tiles[layer_tile_count];
    bn::regular_bg_map_item map_item;

    path_layer() :
        map_item(cells[0], bn::size(64, 32))
    {
        bn::memory::clear(cells);

        for(int ty = 0; ty < layer_tiles_h; ++ty)
        {
            for(int tx = 0; tx < layer_tiles_w; ++tx)
            {
                bn::regular_bg_map_cell_info info;
                info.set_tile_index(1 + ty * layer_tiles_w + tx);
                cells[map_item.cell_index(tx, ty + layer_y0 / 8)] = info.cell();
            }
        }
    }

    void clear()
    {
        bn::memory::clear(tiles);
    }

    void plot(int x, int y, int c)
    {
        y -= layer_y0;
        if(x < 0 || y < 0 || x >= layer_tiles_w * 8 || y >= layer_tiles_h * 8)
        {
            return;
        }

        bn::tile& t = tiles[1 + (y >> 3) * layer_tiles_w + (x >> 3)];
        uint32_t& row = t.data[y & 7];
        int shift = (x & 7) * 4;
        row = (row & ~(uint32_t(15) << shift)) | (uint32_t(c) << shift);
    }

    void brush(int x, int y, int r, int c)
    {
        for(int dy = -r; dy <= r; ++dy)
        {
            for(int dx = -r; dx <= r; ++dx)
            {
                plot(x + dx, y + dy, c);
            }
        }
    }

    void line(int x0, int y0, int x1, int y1, int r, int c)
    {
        int dx = x1 > x0 ? x1 - x0 : x0 - x1;
        int dy = y1 > y0 ? y1 - y0 : y0 - y1;
        int steps = dx > dy ? dx : dy;
        if(steps == 0)
        {
            brush(x0, y0, r, c);
            return;
        }

        for(int i = 0; i <= steps; ++i)
        {
            brush(x0 + ((x1 - x0) * i) / steps, y0 + ((y1 - y0) * i) / steps, r, c);
        }
    }

    // A node: outline, status ring and inner disc, drawn in one pass (the same pixels as three
    // nested discs drawn largest first).
    void node(int cx, int cy, int r_outline, int r_ring, int r_disc, int ring_color)
    {
        int outline_sq = r_outline * r_outline + r_outline;
        int ring_sq = r_ring * r_ring + r_ring;
        int disc_sq = r_disc * r_disc + r_disc;

        for(int dy = -r_outline; dy <= r_outline; ++dy)
        {
            for(int dx = -r_outline; dx <= r_outline; ++dx)
            {
                int d = dx * dx + dy * dy;
                if(d <= outline_sq)
                {
                    plot(cx + dx, cy + dy, d <= disc_sq ? c_disc : d <= ring_sq ? ring_color : c_outline);
                }
            }
        }
    }
};

struct link
{
    int f;
    int l;
    int nl;
};

class map_screen
{
public:
    map_screen(int selected_lane_hint, bool view_only) :
        _view_only(view_only)
    {
        _next_floor = g_run.floor + 1;
        _compute_candidates();

        _selected = 0;
        for(int i = 0; i < _candidate_count; ++i)
        {
            if(_candidates[i] == selected_lane_hint)
            {
                _selected = i;
            }
        }

        _compute_reachable();

        _bg = bn::regular_bg_items::menu_bg.create_bg(8, 48);
        _bg->set_priority(3);

        _layer.reset(new path_layer());
        bn::regular_bg_tiles_ptr tiles = bn::regular_bg_tiles_ptr::allocate(layer_tile_count, bn::bpp_mode::BPP_4);
        bn::bg_palette_ptr palette = bn::bg_palette_items::map_palette.create_palette();
        _tiles = tiles;
        bn::regular_bg_map_ptr map = bn::regular_bg_map_ptr::create(_layer->map_item, tiles, palette);
        _paths = bn::regular_bg_ptr::create(0, 0, bn::move(map));
        _paths->set_priority(2);

        _camera_target = node_x(_next_floor) - 96;
        _max_camera = node_x(boss_floor) + 24 - 240;
        if(_camera_target < 0) _camera_target = 0;
        if(_camera_target > _max_camera) _camera_target = _max_camera;
        _camera = _camera_target;

        _create_node_sprites();
        _create_hud();
        _redraw();
        _update_info();
        _position();
    }

    ~map_screen()
    {
        bn::blending::set_transparency_alpha(1);
    }

    // returns 0 while running, 1 = chosen, 2 = party screen, 3 = type chart, 4 = closed (view only)
    int update()
    {
        ++_frame;

        if(bn::keypad::up_pressed() && _candidate_count > 1)
        {
            int old_selected = _selected;
            _selected = (_selected + _candidate_count - 1) % _candidate_count;
            _redraw_selection(old_selected);
            _update_info();
        }
        else if(bn::keypad::down_pressed() && _candidate_count > 1)
        {
            int old_selected = _selected;
            _selected = (_selected + 1) % _candidate_count;
            _redraw_selection(old_selected);
            _update_info();
        }

        if(bn::keypad::l_held())
        {
            _camera -= 3;
            if(_camera < 0) _camera = 0;
        }
        else if(bn::keypad::r_held())
        {
            _camera += 3;
            if(_camera > _max_camera) _camera = _max_camera;
        }

        _pulse_palette();
        _position();

        if(_view_only)
        {
            if(bn::keypad::b_pressed() || bn::keypad::select_pressed() || bn::keypad::start_pressed())
            {
                return 4;
            }

            return 0;
        }

        if(bn::keypad::a_pressed())
        {
            return 1;
        }

        if(bn::keypad::start_pressed())
        {
            return 2;
        }

        if(bn::keypad::select_pressed())
        {
            return 3;
        }

        return 0;
    }

    int next_floor() const { return _next_floor; }
    int selected_lane() const { return _candidates[_selected]; }

private:
    bool _view_only = false;
    int _next_floor = 0;
    int _candidates[map_lanes] = {};
    int _candidate_count = 0;
    int _selected = 0;
    bool _reachable[map_floors][map_lanes] = {};
    int _camera = 0;
    int _camera_target = 0;
    int _max_camera = 0;
    int _frame = 0;

    bn::optional<bn::regular_bg_ptr> _bg;
    bn::optional<bn::regular_bg_ptr> _paths;
    bn::unique_ptr<path_layer> _layer;
    bn::optional<bn::regular_bg_tiles_ptr> _tiles;

    struct node_sprite
    {
        bn::sprite_ptr sprite;
        int x;
        int y;
        int ox;
        int oy;
    };

    bn::vector<node_sprite, 72> _sprites;
    bn::optional<bn::sprite_ptr> _you;
    bn::optional<bn::sprite_ptr> _marker;

    ui::text_line _header;
    ui::text_line _score;
    ui::text_line _info;
    bn::vector<bn::sprite_ptr, max_team> _info_chips;
    ui::text_line _controls;
    bn::vector<bn::sprite_ptr, max_party> _party_icons;
    ui::bar _party_bars[max_party];

    void _compute_candidates()
    {
        _candidate_count = 0;

        for(int l = 0; l < map_lanes; ++l)
        {
            if(g_run.map[_next_floor][l].kind == node_kind::none)
            {
                continue;
            }

            if(g_run.floor < 0 || (g_run.map[g_run.floor][g_run.lane].links & (1 << l)))
            {
                _candidates[_candidate_count++] = l;
            }
        }

        if(_candidate_count == 0)
        {
            for(int l = 0; l < map_lanes; ++l)
            {
                if(g_run.map[_next_floor][l].kind != node_kind::none)
                {
                    _candidates[_candidate_count++] = l;
                }
            }
        }
    }

    void _compute_reachable()
    {
        for(int i = 0; i < _candidate_count; ++i)
        {
            _reachable[_next_floor][_candidates[i]] = true;
        }

        for(int f = _next_floor; f < boss_floor; ++f)
        {
            for(int l = 0; l < map_lanes; ++l)
            {
                if(! _reachable[f][l])
                {
                    continue;
                }

                for(int nl = 0; nl < map_lanes; ++nl)
                {
                    if(g_run.map[f][l].links & (1 << nl))
                    {
                        _reachable[f + 1][nl] = true;
                    }
                }
            }
        }
    }

    bool _is_current(int f, int l) const
    {
        return f == g_run.floor && l == g_run.lane;
    }

    int _link_color(int f, int l, int nl) const
    {
        const map_node& a = g_run.map[f][l];
        const map_node& b = g_run.map[f + 1][nl];

        if(a.visited && b.visited)
        {
            return c_path_travelled;
        }

        if(_is_current(f, l) && f + 1 == _next_floor)
        {
            return nl == _candidates[_selected] ? c_path_selected : c_path_available;
        }

        if(_reachable[f][l] && _reachable[f + 1][nl])
        {
            return c_path_reachable;
        }

        return c_path_unreachable;
    }

    int _ring_color(int f, int l) const
    {
        if(_is_current(f, l))
        {
            return c_ring_current;
        }

        if(f == _next_floor)
        {
            for(int i = 0; i < _candidate_count; ++i)
            {
                if(_candidates[i] == l)
                {
                    return i == _selected ? c_ring_selected : c_ring_candidate;
                }
            }
        }

        if(g_run.map[f][l].visited)
        {
            return c_ring_visited;
        }

        if(_reachable[f][l])
        {
            return c_ring_reachable;
        }

        return c_ring_unreachable;
    }

    // Logs how long a redraw took, as a percentage of one frame (over 100 drops frames).
    static void _log_redraw_time(const char* what, const bn::timer& timer)
    {
        BN_LOG("map: ", what, " ", (timer.elapsed_ticks() * 100) / bn::timers::ticks_per_frame(), "% of a frame");
    }

    void _redraw()
    {
        bn::timer timer;
        path_layer& p = *_layer;
        p.clear();

        // gather links, then draw outlines first and the most important colours last
        link links[map_floors * map_lanes * 3];
        int link_count = 0;

        for(int f = 0; f < boss_floor; ++f)
        {
            for(int l = 0; l < map_lanes; ++l)
            {
                const map_node& n = g_run.map[f][l];
                if(n.kind == node_kind::none)
                {
                    continue;
                }

                for(int nl = 0; nl < map_lanes; ++nl)
                {
                    if(n.links & (1 << nl))
                    {
                        links[link_count++] = { f, l, nl };
                        p.line(node_x(f), node_y(f, l), node_x(f + 1), node_y(f + 1, nl), 2, c_outline);
                    }
                }
            }
        }

        const int order[] = { c_path_unreachable, c_path_reachable, c_path_travelled, c_path_available,
                              c_path_selected };

        for(int color : order)
        {
            for(int i = 0; i < link_count; ++i)
            {
                const link& k = links[i];
                if(_link_color(k.f, k.l, k.nl) == color)
                {
                    p.line(node_x(k.f), node_y(k.f, k.l), node_x(k.f + 1), node_y(k.f + 1, k.nl), 1, color);
                }
            }
        }

        // node discs with a status ring
        for(int f = 0; f < map_floors; ++f)
        {
            for(int l = 0; l < map_lanes; ++l)
            {
                if(g_run.map[f][l].kind != node_kind::none)
                {
                    _draw_node(f, l);
                }
            }
        }

        _upload();
        _log_redraw_time("full redraw", timer);
    }

    // Picking another candidate changes only the two links from the current node (the old and
    // the new choice) and the candidates' rings, so redraw just those instead of the whole layer.
    // The changed links are drawn over everything but the new selection (as in _redraw), and
    // every disc they can touch is drawn again on top.
    void _redraw_selection(int old_selected)
    {
        bn::timer timer;
        path_layer& p = *_layer;

        if(g_run.floor >= 0)
        {
            int f = g_run.floor;
            int l = g_run.lane;
            int old_lane = _candidates[old_selected];
            int new_lane = _candidates[_selected];
            p.line(node_x(f), node_y(f, l), node_x(f + 1), node_y(f + 1, old_lane), 1,
                   _link_color(f, l, old_lane));
            p.line(node_x(f), node_y(f, l), node_x(f + 1), node_y(f + 1, new_lane), 1,
                   _link_color(f, l, new_lane));
            _draw_node(f, l);
        }

        for(int i = 0; i < _candidate_count; ++i)
        {
            _draw_node(_next_floor, _candidates[i]);
        }

        _upload();
        _log_redraw_time("selection redraw", timer);
    }

    void _draw_node(int f, int l)
    {
        path_layer& p = *_layer;
        int x = node_x(f);
        int y = node_y(f, l);
        int ring = _ring_color(f, l);
        bool big = ring == c_ring_current || ring == c_ring_selected || ring == c_ring_candidate;
        p.node(x, y, big ? 13 : 11, big ? 12 : 10, big ? 9 : 8, ring);
    }

    void _upload()
    {
        bn::optional<bn::span<bn::tile>> vram = _tiles->vram();
        if(vram)
        {
            bn::memory::copy(_layer->tiles[0], layer_tile_count, (*vram)[0]);
        }
    }

    void _pulse_palette()
    {
        if(_frame % 4)
        {
            return;
        }

        bn::color colors[16];
        bn::span<const bn::color> base = bn::bg_palette_items::map_palette.colors_ref();
        for(int i = 0; i < 16; ++i)
        {
            colors[i] = base[i];
        }

        int phase = _frame % 48;
        int pulse = phase < 24 ? phase : 48 - phase;   // 0..24
        bn::color sel = base[c_path_selected];
        bn::color hi(31, 31, 20);
        bn::color pulsed(sel.red() + ((hi.red() - sel.red()) * pulse) / 24,
                         sel.green() + ((hi.green() - sel.green()) * pulse) / 24,
                         sel.blue() + ((hi.blue() - sel.blue()) * pulse) / 24);
        colors[c_path_selected] = pulsed;
        colors[c_ring_selected] = pulsed;

        bn::bg_palette_ptr palette = _paths->palette();
        palette.set_colors(colors);
    }

    void _add_sprite(bn::sprite_ptr&& s, int x, int y, int ox, int oy, bool dim)
    {
        if(dim)
        {
            s.set_blending_enabled(true);
        }

        _sprites.push_back({ bn::move(s), x, y, ox, oy });
    }

    void _create_node_sprites()
    {
        bn::blending::set_transparency_alpha(bn::fixed(0.45));

        for(int f = 0; f < map_floors; ++f)
        {
            for(int l = 0; l < map_lanes; ++l)
            {
                const map_node& n = g_run.map[f][l];
                if(n.kind == node_kind::none)
                {
                    continue;
                }

                int x = node_x(f);
                int y = node_y(f, l);
                bool dim = ! _reachable[f][l] && ! _is_current(f, l) && f > g_run.floor;
                if(f <= g_run.floor && ! n.visited)
                {
                    dim = true;
                }

                switch(n.kind)
                {
                case node_kind::battle:
                case node_kind::elite:
                case node_kind::boss:
                    _add_sprite(ui::block_icon(n.enemy_type, 0, 0), x, y, -8, -8, dim);
                    if(n.kind == node_kind::elite)
                    {
                        _add_sprite(ui::icon(ui::icon_elite, 0, 0), x, y, -2, -4, dim);
                    }
                    else if(n.kind == node_kind::boss)
                    {
                        _add_sprite(ui::icon(ui::icon_boss, 0, 0), x, y, -8, -20, dim);
                    }
                    break;
                case node_kind::catch_:
                    _add_sprite(ui::icon(ui::icon_catch, 0, 0), x, y, -8, -8, dim);
                    break;
                case node_kind::evolve:
                    _add_sprite(ui::icon(ui::icon_evolve, 0, 0), x, y, -8, -8, dim);
                    break;
                case node_kind::heal:
                    _add_sprite(ui::icon(ui::icon_heal, 0, 0), x, y, -8, -8, dim);
                    break;
                default:
                    break;
                }

                if(n.visited && ! _is_current(f, l))
                {
                    _add_sprite(ui::icon(ui::icon_done, 0, 0), x, y, -4, -2, false);
                }
            }
        }

        if(g_run.floor >= 0)
        {
            _you = ui::icon(ui::icon_you, 0, 0);
        }

        _marker = ui::icon(ui::icon_marker, 0, 0);
    }

    void _create_hud()
    {
        bn::string<48> h = "Act ";
        h.append(bn::to_string<4>(g_run.act + 1));
        h.append("  Floor ");
        h.append(bn::to_string<4>(_next_floor + 1));
        h.append("/");
        h.append(bn::to_string<4>(map_floors));
        _header.set(4, 2, h);
        bn::string<24> score = "Score ";
        score.append(bn::to_string<12>(g_run.score));
        _score.set(4, 12, score);
        _controls.set(120, 150, _view_only ? "^v look   L/R scroll   B back" :
                                             "A go  START menu  SEL party  L/R look",
                      ui::align::center);

        for(int i = 0; i < g_run.party_count; ++i)
        {
            int x = 222 - (g_run.party_count - 1 - i) * 17;
            _party_icons.push_back(ui::block_icon(species_of(g_run.party[i].species).type, x, 0));
            _party_icons.back().set_bg_priority(0);
            _party_bars[i].create(x + 4, 15, 1);
            _party_bars[i].set(g_run.party[i].hp, member_max_hp(g_run.party[i]));
        }
    }

    void _update_info()
    {
        const map_node& n = g_run.map[_next_floor][_candidates[_selected]];
        bn::string<64> line = kind_name(n.kind);
        _info_chips.clear();

        if(n.kind == node_kind::battle || n.kind == node_kind::elite || n.kind == node_kind::boss)
        {
            // "ELITE  Ace Vex  Lv14" and a chip per creature of the trainer's team
            if(n.trainer >= 0)
            {
                const gen::trainer_info& tr = gen::trainers[n.trainer];
                line.append("  ");
                line.append(tr.cls);
                line.append(" ");
                line.append(tr.names[n.trainer_name]);
            }
            line.append("  Lv");
            line.append(bn::to_string<4>(g_run.enemy_level(g_run.depth(_next_floor), n.kind)));

            int chips = n.team_size > 0 ? n.team_size : 1;
            int width = ui::small_text().width(line) + 4 + chips * 10;
            int x = 120 - width / 2;
            _info.set(x, 138, line);

            for(int i = 0; i < chips; ++i)
            {
                int type = n.team_size > 0 ? species_of(n.team[i]).type : n.enemy_type;
                _info_chips.push_back(ui::mini_type_icon(type, x + width - chips * 10 + i * 10, 138));
            }
            return;
        }

        _info.set(120, 138, line, ui::align::center);
    }

    void _position()
    {
        _paths->set_position(136 - _camera, 48);

        for(node_sprite& s : _sprites)
        {
            int sx = s.x - _camera + s.ox;
            bool visible = sx > -24 && sx < 248;
            s.sprite.set_visible(visible);
            if(visible)
            {
                s.sprite.set_position(ui::tl(sx, s.y + s.oy, 16, 16));
            }
        }

        if(_you)
        {
            int x = node_x(g_run.floor) - _camera;
            int y = node_y(g_run.floor, g_run.lane);
            _you->set_visible(x > -24 && x < 248);
            _you->set_position(ui::tl(x - 10, y - 24, 16, 16));
        }

        int bob = (_frame / 12) % 2;
        int mx = node_x(_next_floor) - _camera;
        int my = node_y(_next_floor, _candidates[_selected]);
        _marker->set_visible(mx > -24 && mx < 248);
        _marker->set_position(ui::tl(mx - 8, my - 26 + bob, 16, 16));
    }
};

}

bool map_scene_select(int& out_floor, int& out_lane)
{
    int lane_hint = -1;

    while(true)
    {
        // the button that closed the previous screen must not select a node
        ui::wait_frames(1);

        int action = 0;
        int chosen_lane = 0;
        int chosen_floor = 0;

        {
            // everything the map creates lives in this scope, so it is gone before other screens open
            bn::unique_ptr<map_screen> screen(new map_screen(lane_hint, false));

            while(action == 0)
            {
                bn::core::update();
                action = screen->update();
            }

            chosen_lane = screen->selected_lane();
            chosen_floor = screen->next_floor();
        }

        bn::core::update();

        if(action == 1)
        {
            out_floor = chosen_floor;
            out_lane = chosen_lane;
            return true;
        }

        lane_hint = chosen_lane;

        if(action == 2)
        {
            if(map_menu_scene())
            {
                return false;   // gave up
            }
        }
        else
        {
            party_scene();   // SELECT: a shortcut to the party
        }
    }
}

void map_scene_view()
{
    ui::wait_frames(1);

    {
        bn::unique_ptr<map_screen> screen(new map_screen(-1, true));

        while(screen->update() == 0)
        {
            bn::core::update();
        }
    }

    bn::core::update();
}
