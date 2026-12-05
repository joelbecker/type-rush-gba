#include "bn_assert.h"
#include "bn_core.h"
#include "bn_log.h"
#include "bn_log_level.h"

#include "dex.h"
#include "records.h"
#include "scenes.h"
#include "settings.h"
#include "bn_string.h"

namespace
{

void after_battle(node_kind kind)
{
    ++g_run.battles_won;
    int levels = S(set_levels_per_win) + (kind == node_kind::elite ? 1 : 0);
    g_run.level_up_all(levels);

    // survivors recover a little
    for(int i = 0; i < g_run.party_count; ++i)
    {
        member& m = g_run.party[i];
        if(m.hp > 0)
        {
            m.hp += (member_max_hp(m) * S(set_heal_after_win)) / 100;
            if(m.hp > member_max_hp(m)) m.hp = member_max_hp(m);
        }
    }

    bn::string<48> text = "Party gained ";
    text.append(bn::to_string<4>(levels));
    text.append(levels == 1 ? " level." : " levels.");
    if(kind == node_kind::elite && S(set_elite_bonus_evolve))
    {
        text.append(" Bonus evolution!");
    }
    message_scene("You won!", text.c_str());
}

// A boss that is not the last one: levels, a full heal and a new party slot, then the next act.
void after_boss()
{
    ++g_run.battles_won;
    int levels = S(set_boss_levels);
    g_run.level_up_all(levels);
    g_run.heal_all();

    int old_slots = g_run.party_slots;
    g_run.party_slots += S(set_party_slots_per_boss);
    if(g_run.party_slots > max_party) g_run.party_slots = max_party;

    bn::string<16> title = "ACT ";
    title.append(bn::to_string<4>(g_run.act + 1));
    title.append(" CLEAR!");
    bn::string<64> text = "Party healed, +";
    text.append(bn::to_string<4>(levels));
    text.append(levels == 1 ? " level" : " levels");
    if(g_run.party_slots > old_slots)
    {
        text.append(", +1 party slot!");
    }
    message_scene(title.c_str(), text.c_str());

    g_run.start_act(g_run.act + 1);

    bn::string<16> next = "ACT ";
    next.append(bn::to_string<4>(g_run.act + 1));
    next.append(" OF ");
    next.append(bn::to_string<4>(act_count));
    message_scene(next.c_str(), g_run.act + 1 == act_count ? "The final stretch. The High Warden awaits."
                                                           : "A new road, tougher trainers.");
}

// Plays one run. Returns true when the player chose "Restart run" from the pause menu.
bool play_run(uint32_t seed, bool restarted)
{
    if(! restarted)
    {
        settings_scene();
    }

    g_run.reset(seed);
    starter_scene();

    while(true)
    {
        int f = 0;
        int l = 0;
        map_scene_select(f, l);
        g_run.floor = f;
        g_run.lane = l;
        map_node& node = g_run.map[f][l];
        node.visited = true;
        BN_LOG("node: act ", g_run.act + 1, " floor ", f + 1, " lane ", l, " kind ", int(node.kind));

        switch(node.kind)
        {

        case node_kind::battle:
        case node_kind::elite:
        case node_kind::boss:
            {
                battle_result result = battle_scene(node, f);

                if(result == battle_result::restart)
                {
                    records_add_run(false);   // an abandoned run still counts what it beat
                    return true;
                }

                if(result == battle_result::lost)
                {
                    end_scene(false);
                    return false;
                }
            }

            if(node.kind == node_kind::boss)
            {
                if(g_run.act + 1 >= act_count)
                {
                    ++g_run.battles_won;
                    end_scene(true);
                    return false;
                }

                after_boss();
                break;
            }

            after_battle(node.kind);

            if(node.kind == node_kind::elite && S(set_elite_bonus_evolve))
            {
                evolve_scene();
            }
            break;

        case node_kind::catch_:
            catch_scene();
            break;

        case node_kind::evolve:
            evolve_scene();
            break;

        case node_kind::heal:
            heal_scene();
            break;

        default:
            break;
        }
    }
}

}

// Butano shows an assert's message on screen only. Mark it in the mGBA log too, so a log read
// after the session shows that one fired; a build with STACKTRACE (`just debug`) follows this
// line with the call chain.
static void log_assert()
{
    BN_LOG_LEVEL(bn::log_level::ERROR, "ASSERT failed (message on screen)");
}

int main()
{
    bn::core::init();
    bn::assert::set_callback(log_assert);
    settings_load();
    dex_load();
    records_load();
    bool show_menu = false;
    int menu_index = 0;

    while(true)
    {
        uint32_t seed = 0;
        title_choice choice = title_scene(seed, show_menu, menu_index);

        if(choice == title_choice::dex)
        {
            dex_scene();
            show_menu = true;
            menu_index = 1;
            continue;
        }

        if(choice == title_choice::records)
        {
            records_scene();
            show_menu = true;
            menu_index = 2;
            continue;
        }

        show_menu = false;
        menu_index = 0;
        bool restarted = false;

        // "Restart run" goes straight to a new set of starters, with the same settings
        while(true)
        {
            BN_LOG("run start: seed ", seed);
            restarted = play_run(seed, restarted);

            if(! restarted)
            {
                break;
            }

            seed = seed * 1664525u + 1013904223u;
        }
    }
}
