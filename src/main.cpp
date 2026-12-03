#include "bn_core.h"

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

void play_run(uint32_t seed)
{
    settings_scene();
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

        switch(node.kind)
        {

        case node_kind::battle:
        case node_kind::elite:
        case node_kind::boss:
            if(! battle_scene(node, f))
            {
                end_scene(false);
                return;
            }

            if(node.kind == node_kind::boss)
            {
                ++g_run.battles_won;
                end_scene(true);
                return;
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

int main()
{
    bn::core::init();
    settings_load();

    while(true)
    {
        uint32_t seed = title_scene();
        play_run(seed);
    }
}
