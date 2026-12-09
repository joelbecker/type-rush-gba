#include "dex.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_items_dex_bg.h"
#include "bn_sprite_items_dex_unknown.h"
#include "bn_sprite_items_select_frame.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_palette_ptr.h"
#include "bn_sram.h"
#include "bn_string.h"

#include "abilities.h"
#include "gen_roster.h"
#include "gen_sprites.h"
#include "run_state.h"
#include "settings.h"
#include "ui.h"

namespace
{
    // SRAM layout: settings_data at offset 0, the Dex block at dex_offset.
    constexpr int dex_offset = 1024;
    constexpr int dex_magic = 0x54524458;   // "TRDX"
    constexpr int dex_bytes = 64;           // room for 512 species

    static_assert(sizeof(settings_data) <= dex_offset, "settings would overlap the Dex save");
    static_assert(gen::species_count <= dex_bytes * 8, "too many species for the Dex save");

    struct dex_data
    {
        int magic;
        int count;   // species count when saved
        uint8_t seen[dex_bytes];
        uint8_t caught[dex_bytes];
    };

    dex_data g_dex;

    bool get_bit(const uint8_t* bits, int i)
    {
        return (bits[i >> 3] >> (i & 7)) & 1;
    }

    bool set_bit(uint8_t* bits, int i)
    {
        if(get_bit(bits, i))
        {
            return false;
        }

        bits[i >> 3] = uint8_t(bits[i >> 3] | (1 << (i & 7)));
        return true;
    }

    void save()
    {
        g_dex.magic = dex_magic;
        g_dex.count = gen::species_count;
        bn::sram::write_offset(g_dex, dex_offset);
    }

    bool valid(int species)
    {
        return species >= 0 && species < gen::species_count;
    }
}

void dex_load()
{
    dex_data loaded;
    bn::sram::read_offset(loaded, dex_offset);

    g_dex = dex_data();
    g_dex.magic = dex_magic;
    g_dex.count = gen::species_count;

    if(loaded.magic == dex_magic && loaded.count > 0 && loaded.count <= dex_bytes * 8)
    {
        for(int i = 0; i < dex_bytes; ++i)
        {
            g_dex.seen[i] = loaded.seen[i];
            g_dex.caught[i] = loaded.caught[i];
        }
    }
}

bool dex_seen(int species)
{
    return valid(species) && (get_bit(g_dex.seen, species) || get_bit(g_dex.caught, species));
}

bool dex_caught(int species)
{
    return valid(species) && get_bit(g_dex.caught, species);
}

int dex_caught_count()
{
    int n = 0;
    for(int s = 0; s < gen::species_count; ++s)
    {
        n += dex_caught(s);
    }
    return n;
}

int dex_seen_count()
{
    int n = 0;
    for(int s = 0; s < gen::species_count; ++s)
    {
        n += dex_seen(s);
    }
    return n;
}

void dex_record_seen(int species)
{
    if(valid(species) && set_bit(g_dex.seen, species))
    {
        save();
    }
}

void dex_record_caught(int species)
{
    if(! valid(species))
    {
        return;
    }

    bool changed = set_bit(g_dex.caught, species);
    changed = set_bit(g_dex.seen, species) || changed;

    if(changed)
    {
        save();
    }
}

namespace
{

// silhouettes of species seen but not caught: a muted LCD green, visible on the dark screen
const bn::color silhouette_color(9, 14, 12);

// Puzdex number (1-based position in gen::dex_order)
int dex_number(int species)
{
    for(int i = 0; i < gen::species_count; ++i)
    {
        if(gen::dex_order[i] == species)
        {
            return i + 1;
        }
    }

    return species + 1;
}

void number_text(bn::string<16>& out, int species)
{
    int n = dex_number(species);
    out = "#";
    if(n < 100) out.append("0");
    if(n < 10) out.append("0");
    out.append(bn::to_string<4>(n));
}

int prevolution(int species)
{
    for(int s = 0; s < gen::species_count; ++s)
    {
        if(gen::species[s].evo[0] == species || gen::species[s].evo[1] == species)
        {
            return s;
        }
    }
    return -1;
}

const char* dex_name(int species)
{
    return dex_seen(species) ? gen::species[species].name : "???";
}

// "Embit > Flarix > Infernox" (unseen species as ???)
void evo_chain(bn::string<64>& out, int species)
{
    int root = species;
    for(int guard = 0; guard < 4; ++guard)
    {
        int p = prevolution(root);
        if(p < 0)
        {
            break;
        }
        root = p;
    }

    const species_info& r = gen::species[root];
    if(r.evo[0] < 0)
    {
        out = "Does not evolve";
        return;
    }

    out = dex_name(root);
    int s = root;
    for(int guard = 0; guard < 4 && gen::species[s].evo[0] >= 0; ++guard)
    {
        const species_info& si = gen::species[s];
        out.append(" > ");
        out.append(dex_name(si.evo[0]));
        if(si.evo[1] >= 0)
        {
            out.append(" / ");
            out.append(dex_name(si.evo[1]));
        }
        s = si.evo[0];
    }
}

class dex_page
{
public:
    void show(int species, bool abilities = false)
    {
        const species_info& si = gen::species[species];
        bool seen = dex_seen(species);
        bool caught = dex_caught(species);

        _creature.create(species, 50, 54);
        _silhouette = ! caught;

        bn::string<16> number;
        number_text(number, species);
        _number.set(226, 18, number, ui::align::right);

        _name.set(96, 16, seen ? si.name : "???", ui::align::left, true);

        if(seen)
        {
            _type_icon = ui::block_icon(si.type, 96, 35);
            bn::string<32> type = type_names[si.type];
            type.append(" type");
            if(si.stage > 1)
            {
                type.append("  stage ");
                type.append(bn::to_string<4>(si.stage));
            }
            _type.set(116, 39, type);
        }
        else
        {
            _type_icon.reset();
            _type.set(96, 38, "Not seen yet");
        }

        if(caught)
        {
            // base stats, coloured against every species of the same stage
            int values[4] = { si.hp, si.atk, si.def, si.spd };
            int grades[4];
            for(int i = 0; i < 4; ++i)
            {
                grades[i] = stat_grade(values[i], i, si.stage);
            }
            _stats[0].clear();
            _stats[1].clear();
            _stat_line.show(values, grades, 96, 54, 2);

            if(abilities)
            {
                _evo.clear();
                _matchups.clear();
                _show_traits(species);
            }
            else
            {
                bn::string<64> chain;
                evo_chain(chain, species);
                bn::string<72> evo = "Evo: ";
                evo.append(chain);
                _evo.set(120, 84, evo, ui::align::center);
                _clear_traits();
                _matchups.show(si.type, 11, 128);
            }

            bn::string<64> lines[3];
            int n = abilities ? 0 : ui::wrap_text(si.lore, 224, lines, 3);
            for(int i = 0; i < 3; ++i)
            {
                if(i < n)
                {
                    _lore[i].set(120, 96 + i * 10, lines[i], ui::align::center);
                }
                else
                {
                    _lore[i].clear();
                }
            }
        }
        else
        {
            _stat_line.clear();
            _stats[0].set(96, 54, seen ? "Seen in battle." : "");
            _stats[1].set(96, 64, "");
            _evo.clear();
            _clear_traits();
            _lore[0].set(120, 100, "Catch it during a run to", ui::align::center);
            _lore[1].set(120, 110, "learn more about it.", ui::align::center);
            _lore[2].clear();
            _matchups.clear();
        }
    }

    void update()
    {
        _creature.update();

        // the silhouette is set after update(), which resets the palette fade
        if(_silhouette && _creature.sprite())
        {
            bn::sprite_palette_ptr palette = _creature.sprite()->palette();
            palette.set_fade(silhouette_color, 1);
        }
    }

private:
    // R page: the line's trait in full, and the B power it converts with
    void _show_traits(int species)
    {
        const species_info& si = gen::species[species];
        _clear_traits();
        int y = 84;

        if(S(set_traits) && si.trait != trait::none)
        {
            int tier = ab::tier_of(species);
            bn::string<48> head = "Trait: ";
            head.append(ab::trait_name(si.trait));
            if(tier < 3)
            {
                head.append(tier == 1 ? "  (50% power)" : "  (75% power)");
            }
            _trait_head.set(12, y, head);

            bn::string<64> lines[4];
            int n = ui::wrap_text(ab::trait_detail(si.trait), 208, lines, 4);
            for(int i = 0; i < n; ++i)
            {
                _detail[i].set(18, y + 10 + i * 9, lines[i]);
            }
        }

        if(S(set_b_power_mode) != ab::b_off)
        {
            int power = ab::power_of_type(si.type);
            bn::string<48> b = "B: Convert + ";
            b.append(ab::power_name(power));
            _b_line.set(12, 132, b);
        }
    }

    void _clear_traits()
    {
        _trait_head.clear();
        _b_line.clear();
        for(ui::text_line& l : _detail)
        {
            l.clear();
        }
    }

    ui::creature_sprite _creature;
    bool _silhouette = false;
    ui::text_line _number;
    ui::text_line _name;
    bn::optional<bn::sprite_ptr> _type_icon;
    ui::text_line _type;
    ui::text_line _stats[2];
    ui::stat_line _stat_line;
    ui::text_line _evo;
    ui::text_line _lore[3];
    ui::text_line _trait_head;
    ui::text_line _detail[4];
    ui::text_line _b_line;
    ui::matchup_rows _matchups;
};

}

namespace
{

constexpr int grid_cols = 4;
constexpr int grid_rows = 3;
constexpr int cell = 38;
constexpr int grid_x = 14;
constexpr int grid_y = 20;
constexpr int panel_x = 170;
constexpr int total_rows = (gen::species_count + grid_cols - 1) / grid_cols;

// Scrolling grid of icons (rows of four, three rows on screen) with an info panel on the right.
class dex_grid
{
public:
    void show(int top_row)
    {
        _top = top_row;

        for(int i = 0; i < grid_cols * grid_rows; ++i)
        {
            _icons[i].reset();
            int index = (_top + i / grid_cols) * grid_cols + i % grid_cols;

            if(index >= gen::species_count)
            {
                continue;
            }

            int species = gen::dex_order[index];
            int x = grid_x + (i % grid_cols) * cell;
            int y = grid_y + (i / grid_cols) * cell;
            bn::sprite_ptr icon = dex_seen(species) ? gen::dex_icons[species]->create_sprite(ui::tl(x, y, 32, 32)) :
                                                      bn::sprite_items::dex_unknown.create_sprite(ui::tl(x, y, 32, 32));
            icon.set_bg_priority(1);

            if(dex_seen(species) && ! dex_caught(species))
            {
                bn::sprite_palette_ptr palette = icon.palette();
                palette.set_fade(silhouette_color, 1);
            }

            _icons[i] = bn::move(icon);
        }

        if(_top > 0) _more_up.set(163, 20, "^"); else _more_up.clear();
        if(_top + grid_rows < total_rows) _more_down.set(163, 122, "v"); else _more_down.clear();
    }

    void hide()
    {
        for(bn::optional<bn::sprite_ptr>& icon : _icons)
        {
            icon.reset();
        }

        _frame.reset();
        _more_up.clear();
        _more_down.clear();
        for(ui::text_line& line : _panel)
        {
            line.clear();
        }
    }

    void select(int index)
    {
        _selected = index;
        int i = index - _top * grid_cols;
        int x = grid_x + (i % grid_cols) * cell;
        int y = grid_y + (i / grid_cols) * cell;

        if(! _frame)
        {
            _frame = bn::sprite_items::select_frame.create_sprite(0, 0);
            _frame->set_bg_priority(0);
        }

        _frame->set_position(ui::tl(x, y, 32, 32));

        int species = gen::dex_order[index];
        const species_info& si = gen::species[species];
        bool seen = dex_seen(species);
        bool caught = dex_caught(species);

        bn::string<16> number;
        number_text(number, species);
        _panel[0].set(panel_x, 20, number, ui::align::left, true);
        _panel[1].set(panel_x, 40, seen ? si.name : "???");
        _panel[2].set(panel_x, 52, seen ? type_names[si.type] : "type ???");
        _panel[3].set(panel_x, 70, caught ? "CAUGHT" : seen ? "SEEN" : "UNKNOWN");

        if(caught)
        {
            bn::string<16> stage = "Stage ";
            stage.append(bn::to_string<4>(si.stage));
            _panel[4].set(panel_x, 82, stage);
        }
        else
        {
            _panel[4].clear();
        }
    }

    void update(int counter)
    {
        // the selected creature breathes
        int i = _selected - _top * grid_cols;
        if(i >= 0 && i < grid_cols * grid_rows && _icons[i] && dex_seen(gen::dex_order[_selected]))
        {
            _icons[i]->set_tiles(gen::dex_icons[gen::dex_order[_selected]]->tiles_item(), (counter / 24) % 2);
        }

        if(_frame)
        {
            _frame->set_tiles(bn::sprite_items::select_frame.tiles_item(), (counter / 16) % 2);
        }
    }

    void reset_frame(int index)
    {
        // the icon that was breathing goes back to its first frame
        int i = index - _top * grid_cols;
        if(i >= 0 && i < grid_cols * grid_rows && _icons[i] && dex_seen(gen::dex_order[index]))
        {
            _icons[i]->set_tiles(gen::dex_icons[gen::dex_order[index]]->tiles_item(), 0);
        }
    }

    int top() const { return _top; }

private:
    bn::optional<bn::sprite_ptr> _icons[grid_cols * grid_rows];
    bn::optional<bn::sprite_ptr> _frame;
    ui::text_line _panel[5];
    ui::text_line _more_up;
    ui::text_line _more_down;
    int _top = -1;
    int _selected = 0;
};

// Detail page for one species. Left / right step through the seen species. Returns the
// Puzdex index shown last, when the player presses B.
int detail_scene(int index, ui::text_line& footer)
{
    dex_page page;
    bool abilities = false;   // R: the trait / B power instead of the lore
    footer.set(120, 150, ui::abilities_shown() ? "</>: prev / next   R: traits   B: list" :
                                                 "</>: prev / next     B: back to list", ui::align::center);
    ui::dpad_repeat dpad;
    int shown = -1;
    ui::wait_frames(1);

    while(true)
    {
        dpad.update();

        if(dpad.dx())
        {
            for(int step = 1; step < gen::species_count; ++step)
            {
                int next = (index + dpad.dx() * step + gen::species_count) % gen::species_count;
                if(dex_seen(gen::dex_order[next]))
                {
                    index = next;
                    break;
                }
            }
        }

        if(bn::keypad::r_pressed() && ui::abilities_shown())
        {
            abilities = ! abilities;
            shown = -1;
        }

        if(index != shown)
        {
            shown = index;
            page.show(gen::dex_order[index], abilities);
        }

        if(bn::keypad::b_pressed())
        {
            return index;
        }

        page.update();
        bn::core::update();
    }
}

}

void dex_scene()
{
    bn::regular_bg_ptr bg = bn::regular_bg_items::dex_bg.create_bg(8, 48);
    bg.set_priority(3);

    ui::text_line title;
    ui::text_line counts;
    ui::text_line footer;

    title.set(6, 1, "PUZDEX");
    bn::string<48> t = "caught ";
    t.append(bn::to_string<4>(dex_caught_count()));
    t.append("/");
    t.append(bn::to_string<4>(gen::species_count));
    t.append("  seen ");
    t.append(bn::to_string<4>(dex_seen_count()));
    counts.set(216, 1, t, ui::align::right);

    const char* grid_footer = "Arrows: browse    A: info    B: back";
    footer.set(120, 150, grid_footer, ui::align::center);

    dex_grid grid;
    int index = 0;
    int top = 0;
    grid.show(top);
    grid.select(index);
    ui::dpad_repeat dpad;
    int counter = 0;
    ui::wait_frames(1);

    while(true)
    {
        ++counter;
        dpad.update();

        int next = index + dpad.dx() + dpad.dy() * grid_cols;
        if(next != index && next >= 0 && next < gen::species_count)
        {
            grid.reset_frame(index);
            index = next;
            int row = index / grid_cols;
            if(row < top) top = row;
            if(row >= top + grid_rows) top = row - grid_rows + 1;
            if(top != grid.top())
            {
                grid.show(top);
            }
            grid.select(index);
        }

        if(bn::keypad::a_pressed() && dex_seen(gen::dex_order[index]))
        {
            // the detail page needs the sprite palettes the grid holds
            grid.hide();
            bn::core::update();
            index = detail_scene(index, footer);
            footer.set(120, 150, grid_footer, ui::align::center);
            int row = index / grid_cols;
            if(row < top) top = row;
            if(row >= top + grid_rows) top = row - grid_rows + 1;
            grid.show(top);
            grid.select(index);
            ui::wait_frames(1);
            continue;
        }

        if(bn::keypad::b_pressed())
        {
            ui::wait_frames(1);
            return;
        }

        grid.update(counter);
        bn::core::update();
    }
}
