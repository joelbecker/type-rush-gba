#include "scenes.h"

#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_items_menu_bg.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_items_icons.h"
#include "bn_string.h"
#include "bn_vector.h"

#include "dex.h"
#include "records.h"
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

// A creature's stats at a level, each coloured by how its species compares with the creatures
// enemies field at this point of the run (see run_state::stat_tier).
void show_stats(ui::stat_line& line, int species, int level, int y)
{
    const species_info& si = species_of(species);
    int values[4] = { stat_max_hp(species, level), stat_value(si.atk, level), stat_value(si.def, level),
                      stat_value(si.spd, level) };
    int bases[4] = { si.hp, si.atk, si.def, si.spd };
    int grades[4];
    int tier = g_run.stat_tier();
    for(int i = 0; i < 4; ++i)
    {
        grades[i] = stat_grade(bases[i], i, tier);
    }
    line.show(values, grades, 120, y);
}

struct pick_option
{
    int species;
    int level;
    int from_species = -1;   // evolve: previous species
    int member_index = -1;
    evo_status blocked = evo_status::ready;   // evolve browser: why this one cannot be picked
    int need_level = 0;
};

struct carousel_config
{
    const char* title;
    const char* choose = "choose";      // A label
    const char* cancel = nullptr;       // B label (nullptr: B does nothing)
    bool party_and_map = false;         // START opens the party, SELECT the map
};

enum carousel_result
{
    carousel_cancel = -1,
    carousel_party = -2,
    carousel_map = -3,
};

// "stage 2 of 3" (or "single stage") for a species' place in its evolution line
void append_stage(bn::string<48>& out, int species)
{
    const species_info& si = species_of(species);
    int last = species;
    for(int guard = 0; guard < 4 && species_of(last).evo[0] >= 0; ++guard)
    {
        last = species_of(last).evo[0];
    }

    int total = species_of(last).stage;
    if(total <= 1)
    {
        out.append("single stage");
        return;
    }

    out.append("stage ");
    out.append(bn::to_string<4>(si.stage));
    out.append(" of ");
    out.append(bn::to_string<4>(total));
}

void blocked_text(bn::string<48>& out, const pick_option& o)
{
    switch(o.blocked)
    {
    case evo_status::no_evolution:
        out = "Does not evolve";
        break;
    case evo_status::fully_evolved:
        out = "Fully evolved";
        break;
    case evo_status::level_too_low:
        out = "Evolves at Lv";
        out.append(bn::to_string<4>(o.need_level));
        out.append(" (now Lv");
        out.append(bn::to_string<4>(o.level));
        out.append(")");
        break;
    default:
        break;
    }
}

// One open carousel screen. Returns an index, or a carousel_result.
int carousel_once(const carousel_config& cfg, const pick_option* options, int count, int& index)
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line title_line;
    ui::text_line name_line;
    ui::text_line info_line;
    ui::stat_line stats_line;
    ui::matchup_rows matchups;
    ui::ability_info abilities;
    bool show_abilities = false;   // R: the trait / B power page instead of stats and matchups
    ui::text_line r_hint;
    ui::text_line footer;
    ui::text_line page;
    ui::creature_sprite creature;
    ui::creature_sprite from_creature;
    bn::optional<bn::sprite_ptr> type_icon;
    bn::optional<bn::sprite_ptr> arrow_l;
    bn::optional<bn::sprite_ptr> arrow_r;
    bn::optional<bn::sprite_ptr> evo_arrow;

    title_line.set(120, 4, cfg.title, ui::align::center);
    if(count > 1)
    {
        arrow_l = ui::icon(ui::icon_arrow_l, 20, 44);
        arrow_r = ui::icon(ui::icon_arrow_r, 204, 44);
    }

    bool dirty = true;
    ui::wait_frames(1);

    while(true)
    {
        if(dirty)
        {
            dirty = false;
            const pick_option& o = options[index];
            const species_info& si = species_of(o.species);
            bool blocked = o.blocked != evo_status::ready;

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
            name_line.set(120, 86, name, ui::align::center, true);

            bn::string<48> info = type_names[si.type];
            info.append(" type - ");
            append_stage(info, o.species);
            if(o.from_species >= 0)
            {
                info = species_of(o.from_species).name;
                info.append(" evolves! ");
                append_stage(info, o.species);
            }
            if(blocked)
            {
                blocked_text(info, o);
            }
            info_line.set(128, 104, info, ui::align::center);
            // the type block sits just left of the (centred) line
            type_icon = ui::block_icon(si.type, 128 - ui::small_text().width(info) / 2 - 20, 100);

            if(show_abilities)
            {
                stats_line.clear();
                matchups.clear();
                abilities.show(o.species, 12, 115);
            }
            else
            {
                abilities.clear();
                show_stats(stats_line, o.species, o.level, 115);
                matchups.show(si.type, 8, 127);
            }

            bn::string<64> foot;
            if(! blocked)
            {
                foot = "A ";
                foot.append(cfg.choose);
            }
            if(cfg.cancel)
            {
                foot.append(foot.empty() ? "B " : "  B ");
                foot.append(cfg.cancel);
            }
            if(cfg.party_and_map)
            {
                foot.append("  START party  SEL map");
            }
            if(ui::abilities_shown())
            {
                r_hint.set(4, 72, show_abilities ? "R: stats" : "R: traits");
            }
            footer.set(120, 150, foot, ui::align::center);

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
        else if(bn::keypad::r_pressed() && ui::abilities_shown())
        {
            show_abilities = ! show_abilities;
            dirty = true;
        }
        else if(bn::keypad::a_pressed() && options[index].blocked == evo_status::ready)
        {
            return index;
        }
        else if(bn::keypad::b_pressed() && cfg.cancel)
        {
            return carousel_cancel;
        }
        else if(bn::keypad::start_pressed() && cfg.party_and_map)
        {
            return carousel_party;
        }
        else if(bn::keypad::select_pressed() && cfg.party_and_map)
        {
            return carousel_map;
        }

        creature.update();
        from_creature.update();
        bn::core::update();
    }
}

// Carousel picker. Returns the chosen index, or -1 if cancelled (only with cfg.cancel).
int pick_carousel(const carousel_config& cfg, const pick_option* options, int count, int start_index = 0)
{
    int index = start_index;

    while(true)
    {
        int result = carousel_once(cfg, options, count, index);

        if(result == carousel_party)
        {
            party_scene();
        }
        else if(result == carousel_map)
        {
            map_scene_view();
        }
        else
        {
            ui::wait_frames(1);
            return result;
        }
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

title_choice title_scene(uint32_t& seed, bool show_menu, int menu_index)
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line title;
    ui::text_line sub;
    ui::text_line press;
    ui::text_line items[3];
    ui::text_line dex_count;
    ui::creature_sprite c1;
    ui::creature_sprite c2;
    ui::creature_sprite c3;
    bn::vector<bn::sprite_ptr, ptype::count> blocks;
    bn::optional<bn::sprite_ptr> cursor;

    title.set(120, 14, "PUZMON RUSH ADVANCE", ui::align::center, true);
    sub.set(120, 34, "a panel-swap roguelike", ui::align::center);
    for(int t = 0; t < ptype::count; ++t)
    {
        blocks.push_back(ui::block_icon(t, 26 + t * 17, 48));
    }

    c1.create(gen::species_count > 6 ? 6 : 0, 56, 88);
    c2.create(gen::species_count > 36 ? 36 : 0, 120, 84);
    c3.create(gen::species_count > 11 ? 11 : 0, 184, 88, true);

    uint32_t counter = 0;
    int selected = menu_index;
    bool menu = false;
    ui::wait_frames(1);

    while(true)
    {
        ++counter;

        if(! menu)
        {
            if((counter / 30) % 2 == 0)
            {
                press.set(120, 136, "PRESS START", ui::align::center);
            }
            else
            {
                press.clear();
            }

            if(show_menu || bn::keypad::start_pressed() || bn::keypad::a_pressed())
            {
                menu = true;
                press.clear();
                items[0].set(120, 120, "NEW RUN", ui::align::center);
                items[1].set(120, 132, "PUZDEX", ui::align::center);
                items[2].set(120, 144, "HIGH SCORES", ui::align::center);
                bn::string<24> count = bn::to_string<4>(dex_caught_count());
                count.append("/");
                count.append(bn::to_string<4>(gen::species_count));
                dex_count.set(156, 132, count);
                ui::wait_frames(1);
                continue;
            }
        }
        else
        {
            if(bn::keypad::up_pressed() || bn::keypad::down_pressed())
            {
                selected = (selected + (bn::keypad::up_pressed() ? 2 : 1)) % 3;
            }

            cursor = ui::icon(ui::icon_arrow_r, 64, 116 + selected * 12);

            if(bn::keypad::start_pressed() || bn::keypad::a_pressed())
            {
                seed = counter * 2654435761u + 12345u;
                return selected == 0 ? title_choice::new_run : selected == 1 ? title_choice::dex : title_choice::records;
            }
        }

        c1.update();
        c2.update();
        c3.update();
        bn::core::update();
    }
}

void starter_scene()
{
    // three random starters of different types: the first stage of a three-stage line
    int pool[gen::species_count];
    int n = 0;

    for(int s = 0; s < gen::species_count; ++s)
    {
        const species_info& si = gen::species[s];
        if(si.stage == 1 && si.evo[0] >= 0 && gen::species[si.evo[0]].evo[0] >= 0)
        {
            pool[n++] = s;
        }
    }

    for(int i = n - 1; i > 0; --i)
    {
        int j = g_run.rand_range(i + 1);
        int t = pool[i];
        pool[i] = pool[j];
        pool[j] = t;
    }

    pick_option options[3];
    int types[3];
    int count = 0;

    for(int i = 0; i < n && count < 3; ++i)
    {
        int type = gen::species[pool[i]].type;
        if(! contains(types, count, type))
        {
            types[count] = type;
            options[count] = { pool[i], 5 };
            dex_record_seen(pool[i]);
            ++count;
        }
    }

    carousel_config cfg;
    cfg.title = "Choose your first partner";
    int chosen = pick_carousel(cfg, options, count);
    g_run.add_member(options[chosen].species, 5);
    g_run.lead = 0;
    dex_record_caught(options[chosen].species);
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
        int max_stage = g_run.depth(g_run.floor) >= 6 ? 2 : 1;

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
        dex_record_seen(s);
    }

    carousel_config cfg;
    cfg.title = "A wild group appears! Pick one";
    cfg.cancel = "skip";
    cfg.party_and_map = true;
    int chosen = pick_carousel(cfg, options, n);
    if(chosen < 0)
    {
        return;
    }

    if(g_run.party_count >= g_run.party_slots)
    {
        // choose who to release
        pick_option release[max_party];
        for(int i = 0; i < g_run.party_count; ++i)
        {
            release[i] = { g_run.party[i].species, g_run.party[i].level };
        }

        carousel_config rcfg;
        rcfg.title = "Party full! Release who?";
        rcfg.choose = "release";
        rcfg.cancel = "keep party";
        int r = pick_carousel(rcfg, release, g_run.party_count);
        if(r < 0)
        {
            return;
        }

        g_run.remove_member(r);
    }

    g_run.add_member(options[chosen].species, options[chosen].level);
    dex_record_caught(options[chosen].species);
    message_scene("Joined the party!", species_of(options[chosen].species).name, options[chosen].species);
}

void evolve_scene()
{
    // every party member gets a page: its evolution, or why it cannot evolve
    pick_option options[max_party * 2];
    int n = 0;
    int ready = 0;

    for(int i = 0; i < g_run.party_count; ++i)
    {
        const member& m = g_run.party[i];
        const species_info& si = species_of(m.species);
        int pages = 0;

        for(int e = 0; e < 2; ++e)
        {
            if(si.evo[e] < 0)
            {
                continue;
            }

            pick_option& o = options[n++];
            o = { si.evo[e], m.level };
            o.from_species = m.species;
            o.member_index = i;
            o.blocked = evolve_status(m, e);

            if(o.blocked != evo_status::ready)
            {
                // show the creature as it is now, with the reason
                o.species = m.species;
                o.from_species = -1;
                o.need_level = evolve_min_level(si.evo[e]);
            }
            else
            {
                ++ready;
            }

            ++pages;
        }

        if(pages == 0)
        {
            pick_option& o = options[n++];
            o = { m.species, m.level };
            o.member_index = i;
            o.blocked = evolve_status(m, 0);
        }
    }

    // start on the first creature that can evolve
    int start = 0;
    for(int i = 0; i < n; ++i)
    {
        if(options[i].blocked == evo_status::ready)
        {
            start = i;
            break;
        }
    }

    carousel_config cfg;
    cfg.title = ready ? "Evolution! Choose who evolves" : "Nobody can evolve right now";
    cfg.choose = "evolve";
    cfg.cancel = ready ? "skip" : "continue";
    cfg.party_and_map = true;
    int chosen = pick_carousel(cfg, options, n, start);

    if(ready == 0)
    {
        message_scene("The energy fades...", "Your party is healed a little instead.");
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

    if(chosen < 0)
    {
        return;
    }

    member& m = g_run.party[options[chosen].member_index];
    int old_max = member_max_hp(m);
    m.species = options[chosen].species;
    dex_record_caught(m.species);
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
    // two columns of cards (up to 6), details of the selected creature below
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line title;
    ui::text_line names[max_party];
    ui::text_line levels[max_party];
    ui::text_line tags[max_party];
    ui::creature_sprite creatures[max_party];
    bn::optional<bn::sprite_ptr> chips[max_party];
    bn::optional<bn::sprite_ptr> evo_icons[max_party];
    bn::optional<bn::sprite_ptr> marker;
    ui::bar bars[max_party];
    ui::stat_line stats;
    ui::matchup_rows matchups;
    ui::ability_info abilities;
    bool show_abilities = false;

    bn::string<48> t = "PARTY ";
    t.append(bn::to_string<4>(g_run.party_count));
    t.append("/");
    t.append(bn::to_string<4>(g_run.party_slots));
    t.append(ui::abilities_shown() ? "  A: lead  R: traits  B: back" : "   A: set lead   B: back");
    title.set(120, 1, t, ui::align::center);

    auto card_x = [](int i) { return 10 + (i % 2) * 116; };
    auto card_y = [](int i) { return 12 + (i / 2) * 36; };

    for(int i = 0; i < g_run.party_count; ++i)
    {
        const member& m = g_run.party[i];
        const species_info& si = species_of(m.species);
        int x = card_x(i);
        int y = card_y(i);

        creatures[i].create(m.species, x + 16, y + 16);
        if(creatures[i].sprite())
        {
            creatures[i].sprite()->set_scale(bn::fixed(0.5));
        }

        names[i].set(x + 34, y + 1, si.name);
        chips[i] = ui::mini_type_icon(si.type, x + 102, y + 1);
        bars[i].create(x + 34, y + 10, 4);
        bars[i].set(m.hp, member_max_hp(m));

        bn::string<8> lv = "Lv";
        lv.append(bn::to_string<4>(m.level));
        levels[i].set(x + 70, y + 10, lv);

        if(can_evolve(m))
        {
            evo_icons[i] = ui::icon(ui::icon_evolve, x + 96, y + 15);
        }
    }

    int index = g_run.lead;
    int shown = -1;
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
                bn::string<32> tag;
                if(m.hp <= 0)
                {
                    tag = "FAINTED";
                }
                else if(i == g_run.lead)
                {
                    tag = "LEAD";
                }
                if(can_evolve(m))
                {
                    tag.append(tag.empty() ? "can evolve" : "  EVO");
                }
                tags[i].set(card_x(i) + 34, card_y(i) + 20, tag);
            }
        }

        if(shown != index && g_run.party_count > 0)
        {
            shown = index;
            const member& m = g_run.party[index];
            if(show_abilities)
            {
                stats.clear();
                matchups.clear();
                abilities.show(m.species, 12, 121);
            }
            else
            {
                abilities.clear();
                show_stats(stats, m.species, m.level, 121);
                matchups.show(species_of(m.species).type, 8, 132);
            }
            marker = ui::icon(ui::icon_arrow_r, card_x(index) - 12, card_y(index) + 8);
        }

        if(g_run.party_count > 0)
        {
            int col = index % 2;
            int row = index / 2;
            int rows = (g_run.party_count + 1) / 2;

            if(bn::keypad::left_pressed() || bn::keypad::right_pressed())
            {
                int other = row * 2 + (1 - col);
                if(other < g_run.party_count)
                {
                    index = other;
                }
            }
            else if(bn::keypad::up_pressed())
            {
                row = (row + rows - 1) % rows;
                index = row * 2 + col < g_run.party_count ? row * 2 + col : row * 2;
            }
            else if(bn::keypad::down_pressed())
            {
                row = (row + 1) % rows;
                index = row * 2 + col < g_run.party_count ? row * 2 + col : row * 2;
            }
        }

        if(bn::keypad::r_pressed() && ui::abilities_shown())
        {
            show_abilities = ! show_abilities;
            shown = -1;
        }

        if(bn::keypad::a_pressed() && g_run.party_count > 0)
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

bool map_menu_scene()
{
    enum { item_resume, item_party, item_dex, item_types, item_give_up, item_count };
    const char* const names[item_count] = { "Resume", "Party", "Puzdex", "Types", "Give up" };
    int selected = 0;

    while(true)
    {
        int chosen = -1;

        {
            bn::regular_bg_ptr bg = menu_bg();
            ui::text_line title;
            ui::text_line info;
            ui::text_line footer;
            ui::text_line items[item_count];
            bn::optional<bn::sprite_ptr> cursor;
            bool confirm = false;
            constexpr int top = 46;
            constexpr int row_h = 14;

            title.set(120, 12, "MENU", ui::align::center, true);
            bn::string<48> s = "Act ";
            s.append(bn::to_string<4>(g_run.act + 1));
            s.append("   Score ");
            s.append(bn::to_string<12>(g_run.score));
            info.set(120, 30, s, ui::align::center);
            footer.set(120, 150, "A: choose   B/START: back", ui::align::center);

            auto draw = [&]() {
                for(int i = 0; i < item_count; ++i)
                {
                    const char* text = i == item_give_up && confirm && selected == i ? "Give up? A: sure" : names[i];
                    items[i].set(92, top + i * row_h, text);
                }
                cursor = ui::icon(ui::icon_arrow_r, 76, top + selected * row_h - 4);
            };

            draw();
            ui::wait_frames(1);

            while(chosen < 0)
            {
                if(bn::keypad::b_pressed() || bn::keypad::start_pressed())
                {
                    chosen = item_resume;
                }
                else if(bn::keypad::up_pressed() || bn::keypad::down_pressed())
                {
                    selected = (selected + (bn::keypad::up_pressed() ? item_count - 1 : 1)) % item_count;
                    confirm = false;
                    draw();
                }
                else if(bn::keypad::a_pressed())
                {
                    if(selected != item_give_up || confirm)
                    {
                        chosen = selected;
                    }
                    else
                    {
                        confirm = true;   // giving up asks twice
                        draw();
                    }
                }

                bn::core::update();
            }
        }

        // the menu is gone before the next screen opens
        bn::core::update();

        switch(chosen)
        {
        case item_party:
            party_scene();
            break;
        case item_dex:
            dex_scene();
            break;
        case item_types:
            type_chart_scene();
            break;
        case item_give_up:
            return true;
        default:
            return false;
        }

        ui::wait_frames(1);
    }
}

void end_scene(bool victory, bool gave_up)
{
    bn::regular_bg_ptr bg = menu_bg();
    ui::text_line a;
    ui::text_line b;
    ui::text_line c;
    ui::text_line d;
    ui::text_line e;
    ui::creature_sprite creatures[max_party];

    int rank = records_add_run(victory);

    a.set(120, 12, victory ? "CHAMPION!" : gave_up ? "GAVE UP" : "RUN OVER", ui::align::center, true);
    bn::string<48> s = "Battles won: ";
    s.append(bn::to_string<4>(g_run.battles_won));
    s.append("   Act ");
    s.append(bn::to_string<4>(g_run.act + 1));
    s.append("  Floor ");
    s.append(bn::to_string<4>(g_run.floor + 1));
    b.set(120, 32, s, ui::align::center);

    bn::string<48> score = "Score ";
    score.append(bn::to_string<12>(g_run.score));
    if(rank >= 0)
    {
        score.append(rank == 0 ? "   NEW BEST!" : "   High score #");
        if(rank > 0)
        {
            score.append(bn::to_string<4>(rank + 1));
        }
    }
    d.set(120, 122, score, ui::align::center);

    bn::string<48> rating = "Difficulty: power ";
    int power = difficulty_power();
    int speed = difficulty_pace();
    rating.append(bn::to_string<4>(power / 10));
    rating.append(".");
    rating.append(bn::to_string<4>(power % 10));
    rating.append("  pace ");
    rating.append(bn::to_string<4>(speed / 10));
    rating.append(".");
    rating.append(bn::to_string<4>(speed % 10));
    e.set(120, 134, rating, ui::align::center);
    c.set(120, 148, "A: back to title", ui::align::center);

    int spacing = g_run.party_count > 4 ? 40 : 60;
    for(int i = 0; i < g_run.party_count; ++i)
    {
        int x = 120 + ((2 * i - (g_run.party_count - 1)) * spacing) / 2;
        creatures[i].create(g_run.party[i].species, x, 76);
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
