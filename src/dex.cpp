#include "dex.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_items_menu_bg.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_palette_ptr.h"
#include "bn_sram.h"
#include "bn_string.h"

#include "gen_roster.h"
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
    void show(int species)
    {
        const species_info& si = gen::species[species];
        bool seen = dex_seen(species);
        bool caught = dex_caught(species);

        _creature.create(species, 48, 52);
        _silhouette = ! caught;

        bn::string<16> number = "#";
        if(species + 1 < 10) number.append("0");
        number.append(bn::to_string<4>(species + 1));
        _number.set(232, 18, number, ui::align::right);

        _name.set(96, 14, seen ? si.name : "???", ui::align::left, true);

        if(seen)
        {
            _type_icon = ui::block_icon(si.type, 96, 34);
            bn::string<32> type = type_names[si.type];
            type.append(" type");
            if(si.stage > 1)
            {
                type.append("  stage ");
                type.append(bn::to_string<4>(si.stage));
            }
            _type.set(116, 38, type);
        }
        else
        {
            _type_icon.reset();
            _type.set(96, 38, "Not seen yet");
        }

        if(caught)
        {
            bn::string<32> a = "HP ";
            a.append(bn::to_string<4>(si.hp));
            a.append("   ATK ");
            a.append(bn::to_string<4>(si.atk));
            _stats[0].set(96, 54, a);
            bn::string<32> b = "DEF ";
            b.append(bn::to_string<4>(si.def));
            b.append("   SPD ");
            b.append(bn::to_string<4>(si.spd));
            _stats[1].set(96, 64, b);

            bn::string<64> chain;
            evo_chain(chain, species);
            bn::string<72> evo = "Evolution: ";
            evo.append(chain);
            _evo.set(120, 84, evo, ui::align::center);

            bn::string<64> lines[3];
            int n = ui::wrap_text(si.lore, 224, lines, 3);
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

            _matchups.show(si.type, 8, 128);
        }
        else
        {
            _stats[0].set(96, 54, seen ? "Seen in battle." : "");
            _stats[1].set(96, 64, "");
            _evo.clear();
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
            palette.set_fade(bn::color(2, 2, 6), 1);
        }
    }

private:
    ui::creature_sprite _creature;
    bool _silhouette = false;
    ui::text_line _number;
    ui::text_line _name;
    bn::optional<bn::sprite_ptr> _type_icon;
    ui::text_line _type;
    ui::text_line _stats[2];
    ui::text_line _evo;
    ui::text_line _lore[3];
    ui::matchup_rows _matchups;
};

}

void dex_scene()
{
    bn::regular_bg_ptr bg = bn::regular_bg_items::menu_bg.create_bg(8, 48);
    bg.set_priority(3);

    ui::text_line title;
    ui::text_line footer;
    bn::optional<bn::sprite_ptr> arrow_l = ui::icon(ui::icon_arrow_l, 0, 44);
    bn::optional<bn::sprite_ptr> arrow_r = ui::icon(ui::icon_arrow_r, 76, 44);
    dex_page page;

    bn::string<48> t = "T-MON DEX   caught ";
    t.append(bn::to_string<4>(dex_caught_count()));
    t.append("/");
    t.append(bn::to_string<4>(gen::species_count));
    t.append("   seen ");
    t.append(bn::to_string<4>(dex_seen_count()));
    title.set(120, 1, t, ui::align::center);
    footer.set(120, 150, "</> browse   ^v jump 5   B back", ui::align::center);

    int index = 0;
    int shown = -1;
    ui::dpad_repeat dpad;
    ui::wait_frames(1);

    while(true)
    {
        dpad.update();

        int step = dpad.dx() + dpad.dy() * 5;
        if(step)
        {
            index = (index + step + gen::species_count * 5) % gen::species_count;
        }

        if(index != shown)
        {
            shown = index;
            page.show(index);
        }

        if(bn::keypad::b_pressed())
        {
            ui::wait_frames(1);
            return;
        }

        page.update();
        bn::core::update();
    }
}
