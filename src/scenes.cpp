#include "scenes.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_items_menu_bg.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_items_icons.h"
#include "bn_string.h"
#include "bn_vector.h"

#include "gen_sprites.h"
#include "ui.h"

namespace
{

bn::regular_bg_ptr menu_bg()
{
    bn::regular_bg_ptr bg = bn::regular_bg_items::menu_bg.create_bg(8, 48);
    bg.set_priority(3);
    return bg;
}

void append_stats(bn::string<64>& s, int species, int level)
{
    const species_info& si = species_of(species);
    s.append("HP ");
    s.append(bn::to_string<4>(stat_max_hp(species, level)));
    s.append("  ATK ");
    s.append(bn::to_string<4>(stat_value(si.atk, level)));
    s.append("  DEF ");
    s.append(bn::to_string<4>(stat_value(si.def, level)));
    s.append("  SPD ");
    s.append(bn::to_string<4>(stat_value(si.spd, level)));
}

// list of types the given type is weak to (attackers that are super effective)
void weakness_icons(bn::vector<bn::sprite_ptr, 8>& out, int type, int x, int y, bool strengths)
{
    out.clear();
    int n = 0;
    for(int t = 0; t < ptype::count && n < 4; ++t)
    {
        int eff = strengths ? type_effectiveness[type][t] : type_effectiveness[t][type];
        if(eff > 100)
        {
            out.push_back(ui::block_icon(t, x + n * 17, y));
            ++n;
        }
    }
}

struct pick_option
{
    int species;
    int level;
    int from_species = -1;   // evolve: previous species
    int member_index = -1;
};

// Carousel picker. Returns chosen index, or -1 if cancelled (only when can_cancel).
int pick_carousel(const char* title, const pick_option* options, int count, bool can_cancel, const char* cancel_text)
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line title_line;
    ui::text_line name_line;
    ui::text_line info_line;
    ui::text_line stats_line;
    ui::text_line weak_label;
    ui::text_line strong_label;
    ui::text_line footer;
    ui::text_line page;
    ui::creature_sprite creature;
    ui::creature_sprite from_creature;
    bn::optional<bn::sprite_ptr> type_icon;
    bn::optional<bn::sprite_ptr> arrow_l;
    bn::optional<bn::sprite_ptr> arrow_r;
    bn::optional<bn::sprite_ptr> evo_arrow;
    bn::vector<bn::sprite_ptr, 8> weak_icons;
    bn::vector<bn::sprite_ptr, 8> strong_icons;

    title_line.set(120, 4, title, ui::align::center);
    bn::string<48> foot = "A: choose";
    if(can_cancel)
    {
        foot.append("   B: ");
        foot.append(cancel_text);
    }
    footer.set(120, 150, foot, ui::align::center);

    if(count > 1)
    {
        arrow_l = ui::icon(ui::icon_arrow_l, 20, 44);
        arrow_r = ui::icon(ui::icon_arrow_r, 204, 44);
    }

    int index = 0;
    bool dirty = true;
    ui::wait_frames(1);

    while(true)
    {
        if(dirty)
        {
            dirty = false;
            const pick_option& o = options[index];
            const species_info& si = species_of(o.species);

            if(o.from_species >= 0)
            {
                from_creature.create(o.from_species, 76, 52);
                creature.create(o.species, 164, 52);
                evo_arrow = ui::icon(ui::icon_arrow_r, 112, 44);
            }
            else
            {
                from_creature.reset();
                evo_arrow.reset();
                creature.create(o.species, 120, 52);
            }

            bn::string<48> name = si.name;
            name.append("  Lv");
            name.append(bn::to_string<4>(o.level));
            name_line.set(120, 88, name, ui::align::center, true);

            bn::string<48> info = type_names[si.type];
            info.append(" type");
            if(si.evo[0] >= 0)
            {
                info.append("  - can evolve");
            }
            if(o.from_species >= 0)
            {
                info = species_of(o.from_species).name;
                info.append(" evolves!");
            }
            info_line.set(128, 106, info, ui::align::center);
            type_icon = ui::block_icon(si.type, 36, 102);

            bn::string<64> stats;
            append_stats(stats, o.species, o.level);
            stats_line.set(120, 118, stats, ui::align::center);

            weak_label.set(8, 134, "Weak to");
            weakness_icons(weak_icons, si.type, 50, 130, false);
            strong_label.set(124, 134, "Strong vs");
            weakness_icons(strong_icons, si.type, 172, 130, true);

            if(count > 1)
            {
                bn::string<16> p = bn::to_string<4>(index + 1);
                p.append("/");
                p.append(bn::to_string<4>(count));
                page.set(232, 4, p, ui::align::right);
            }
        }

        if(bn::keypad::left_pressed() && count > 1)
        {
            index = (index + count - 1) % count;
            dirty = true;
        }
        else if(bn::keypad::right_pressed() && count > 1)
        {
            index = (index + 1) % count;
            dirty = true;
        }
        else if(bn::keypad::a_pressed())
        {
            return index;
        }
        else if(bn::keypad::b_pressed() && can_cancel)
        {
            return -1;
        }

        creature.update();
        from_creature.update();
        bn::core::update();
    }
}

bool contains(const int* values, int count, int value)
{
    for(int i = 0; i < count; ++i)
    {
        if(values[i] == value)
        {
            return true;
        }
    }
    return false;
}

}

void message_scene(const char* line1, const char* line2, int species)
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line a;
    ui::text_line b;
    ui::text_line c;
    ui::creature_sprite creature;

    if(species >= 0)
    {
        creature.create(species, 120, 52);
    }

    a.set(120, 96, line1, ui::align::center, true);
    if(line2)
    {
        b.set(120, 116, line2, ui::align::center);
    }
    c.set(120, 146, "A: continue", ui::align::center);

    ui::wait_frames(10);

    while(! bn::keypad::a_pressed())
    {
        creature.update();
        bn::core::update();
    }
}

uint32_t title_scene()
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line title;
    ui::text_line sub;
    ui::text_line press;
    ui::text_line credits;
    ui::creature_sprite c1;
    ui::creature_sprite c2;
    ui::creature_sprite c3;
    bn::vector<bn::sprite_ptr, ptype::count> blocks;

    title.set(120, 14, "TYPE  RUSH", ui::align::center, true);
    sub.set(120, 34, "a panel-swap roguelike", ui::align::center);
    for(int t = 0; t < ptype::count; ++t)
    {
        blocks.push_back(ui::block_icon(t, 26 + t * 17, 48));
    }

    c1.create(gen::species_count > 6 ? 6 : 0, 56, 100);
    c2.create(gen::species_count > 36 ? 36 : 0, 120, 96);
    c3.create(gen::species_count > 11 ? 11 : 0, 184, 100, true);

    uint32_t counter = 0;
    ui::wait_frames(1);

    while(true)
    {
        ++counter;
        if((counter / 30) % 2 == 0)
        {
            press.set(120, 138, "PRESS START", ui::align::center);
        }
        else
        {
            press.clear();
        }

        c1.update();
        c2.update();
        c3.update();
        bn::core::update();

        if(bn::keypad::start_pressed() || bn::keypad::a_pressed())
        {
            return counter * 2654435761u + 12345u;
        }
    }
}

void starter_scene()
{
    pick_option options[8];
    int n = 0;

    for(int s = 0; s < gen::species_count && n < 8; ++s)
    {
        if(gen::species[s].starter)
        {
            options[n++] = { s, 5 };
        }
    }

    int chosen = pick_carousel("Choose your first partner", options, n, false, "");
    g_run.add_member(options[chosen].species, 5);
    g_run.lead = 0;
}

void catch_scene()
{
    // three random stage-1 (or later, stage-2) species not already in the party
    int level = g_run.average_level();
    pick_option options[3];
    int chosen_species[3];
    int n = 0;
    int tries = 0;

    while(n < 3 && tries < 200)
    {
        ++tries;
        int s = g_run.rand_range(gen::species_count);
        const species_info& si = gen::species[s];
        int max_stage = g_run.floor >= 6 ? 2 : 1;

        if(si.stage > max_stage || contains(chosen_species, n, s))
        {
            continue;
        }

        bool in_party = false;
        for(int i = 0; i < g_run.party_count; ++i)
        {
            if(g_run.party[i].species == s)
            {
                in_party = true;
            }
        }

        if(in_party && tries < 150)
        {
            continue;
        }

        // avoid offering three of the same type
        bool same_type = false;
        for(int i = 0; i < n; ++i)
        {
            if(gen::species[chosen_species[i]].type == si.type)
            {
                same_type = true;
            }
        }

        if(same_type && tries < 150)
        {
            continue;
        }

        chosen_species[n] = s;
        options[n] = { s, level };
        ++n;
    }

    int chosen = pick_carousel("A wild group appears! Pick one", options, n, true, "skip");
    if(chosen < 0)
    {
        return;
    }

    if(g_run.party_count >= max_party)
    {
        // choose who to release
        pick_option release[max_party];
        for(int i = 0; i < g_run.party_count; ++i)
        {
            release[i] = { g_run.party[i].species, g_run.party[i].level };
        }

        int r = pick_carousel("Party full! Release who?", release, g_run.party_count, true, "keep party");
        if(r < 0)
        {
            return;
        }

        g_run.remove_member(r);
    }

    g_run.add_member(options[chosen].species, options[chosen].level);
    message_scene("Joined the party!", species_of(options[chosen].species).name, options[chosen].species);
}

void evolve_scene()
{
    pick_option options[max_party * 2];
    int n = 0;

    for(int i = 0; i < g_run.party_count; ++i)
    {
        const member& m = g_run.party[i];
        const species_info& si = species_of(m.species);

        for(int e = 0; e < 2; ++e)
        {
            if(si.evo[e] >= 0)
            {
                pick_option& o = options[n++];
                o.species = si.evo[e];
                o.level = m.level;
                o.from_species = m.species;
                o.member_index = i;
            }
        }
    }

    if(n == 0)
    {
        message_scene("Nobody can evolve...", "The energy fades. Party healed a little.");
        for(int i = 0; i < g_run.party_count; ++i)
        {
            member& m = g_run.party[i];
            if(m.hp > 0)
            {
                m.hp += member_max_hp(m) / 3;
                if(m.hp > member_max_hp(m)) m.hp = member_max_hp(m);
            }
        }
        return;
    }

    int chosen = pick_carousel("Evolution! Choose who evolves", options, n, true, "skip");
    if(chosen < 0)
    {
        return;
    }

    member& m = g_run.party[options[chosen].member_index];
    int old_max = member_max_hp(m);
    m.species = options[chosen].species;
    m.hp += member_max_hp(m) - old_max;
    if(m.hp <= 0)
    {
        m.hp = member_max_hp(m) / 2;
    }

    message_scene("Evolved!", species_of(m.species).name, m.species);
}

void heal_scene()
{
    g_run.heal_all();
    message_scene("Rest stop", "Your whole party is fully restored.");
}

void party_scene()
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line title;
    ui::text_line footer;
    ui::text_line lines[max_party * 2];
    ui::creature_sprite creatures[max_party];
    bn::optional<bn::sprite_ptr> icons[max_party];
    bn::optional<bn::sprite_ptr> marker;
    ui::bar bars[max_party];

    title.set(120, 2, "PARTY  -  A: send out   B: back", ui::align::center);
    footer.set(120, 150, "Your active partner starts the next battle", ui::align::center);

    int index = g_run.lead;
    bool dirty = true;
    ui::wait_frames(1);

    while(true)
    {
        if(dirty)
        {
            dirty = false;

            for(int i = 0; i < g_run.party_count; ++i)
            {
                const member& m = g_run.party[i];
                const species_info& si = species_of(m.species);
                int y = 14 + i * 34;
                creatures[i].create(m.species, 24, y + 14);
                if(creatures[i].sprite())
                {
                    creatures[i].sprite()->set_scale(bn::fixed(0.5));
                }
                icons[i] = ui::block_icon(si.type, 46, y + 2);

                bn::string<48> l1 = si.name;
                l1.append("  Lv");
                l1.append(bn::to_string<4>(m.level));
                if(i == g_run.lead)
                {
                    l1.append("  (active)");
                }
                if(m.hp <= 0)
                {
                    l1.append("  FAINTED");
                }
                lines[i * 2].set(66, y + 2, l1);

                bn::string<64> l2;
                append_stats(l2, m.species, m.level);
                lines[i * 2 + 1].set(66, y + 14, l2);

                bars[i].create(66, y + 24, 8);
                bars[i].set(m.hp, member_max_hp(m));
            }
        }

        marker = ui::icon(ui::icon_arrow_r, 0, 20 + index * 34);

        if(bn::keypad::up_pressed() && g_run.party_count > 0)
        {
            index = (index + g_run.party_count - 1) % g_run.party_count;
        }
        else if(bn::keypad::down_pressed() && g_run.party_count > 0)
        {
            index = (index + 1) % g_run.party_count;
        }
        else if(bn::keypad::a_pressed())
        {
            g_run.lead = index;
            dirty = true;
        }
        else if(bn::keypad::b_pressed() || bn::keypad::start_pressed())
        {
            return;
        }

        for(int i = 0; i < g_run.party_count; ++i)
        {
            creatures[i].update();
        }
        bn::core::update();
    }
}

void type_chart_scene()
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line title;
    ui::text_line footer;
    bn::vector<bn::sprite_ptr, 64> icons;
    bn::vector<ui::text_line, 12> arrows;

    title.set(120, 2, "TYPE CHART:  strong against", ui::align::center);
    footer.set(120, 150, "Your type's blocks deal x1.5   B: back", ui::align::center);

    for(int t = 0; t < ptype::count; ++t)
    {
        int col = t < 6 ? 0 : 1;
        int row = t < 6 ? t : t - 6;
        int x = 6 + col * 118;
        int y = 14 + row * 22;
        icons.push_back(ui::block_icon(t, x, y));
        arrows.emplace_back();
        arrows.back().set(x + 19, y + 4, ">");

        int n = 0;
        for(int d = 0; d < ptype::count && n < 5; ++d)
        {
            if(type_effectiveness[t][d] > 100)
            {
                icons.push_back(ui::block_icon(d, x + 28 + n * 17, y));
                ++n;
            }
        }
    }

    ui::wait_frames(1);

    while(! bn::keypad::b_pressed() && ! bn::keypad::select_pressed())
    {
        bn::core::update();
    }
}

void end_scene(bool victory)
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line a;
    ui::text_line b;
    ui::text_line c;
    ui::creature_sprite creatures[max_party];

    a.set(120, 20, victory ? "CHAMPION!" : "RUN OVER", ui::align::center, true);
    bn::string<48> s = "Battles won: ";
    s.append(bn::to_string<4>(g_run.battles_won));
    s.append("   Floor: ");
    s.append(bn::to_string<4>(g_run.floor + 1));
    b.set(120, 44, s, ui::align::center);
    c.set(120, 146, "A: back to title", ui::align::center);

    for(int i = 0; i < g_run.party_count; ++i)
    {
        creatures[i].create(g_run.party[i].species, 30 + i * 60, 96);
    }

    ui::wait_frames(30);

    while(! bn::keypad::a_pressed() && ! bn::keypad::start_pressed())
    {
        for(int i = 0; i < g_run.party_count; ++i)
        {
            creatures[i].update();
        }
        bn::core::update();
    }
}
