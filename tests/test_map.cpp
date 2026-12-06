// Host-side check of map generation: node mix and reward spacing.
#include <stdio.h>
#include "run_state.h"
#include "settings.h"
#include "gen_trainers.h"

settings_data g_settings;
int g_effective[setting_count];

int main()
{
    int defaults[setting_count] = {};
    defaults[set_map_battle] = 3; defaults[set_map_elite] = 1; defaults[set_map_catch] = 2;
    defaults[set_map_evolve] = 1; defaults[set_map_rest] = 1; defaults[set_map_rewards_in_row] = 1;
    defaults[set_map_elite_from] = 5; defaults[set_elite_bonus_evolve] = 1;
    defaults[set_enemy_level] = 15; defaults[set_act_floor_step] = 10; defaults[set_start_party_slots] = 3;
    defaults[set_elite_level_mult] = 105; defaults[set_boss_level_mult] = 110;
    for(int i = 0; i < setting_count; ++i) g_effective[i] = defaults[i];

    // every fight has a trainer of the right kind and a full team of distinct types
    int bad_teams = 0;
    for(unsigned seed = 1; seed <= 300; ++seed)
    {
        g_run.reset(seed * 104729u);
        for(int act = 0; act < act_count; ++act)
        {
            g_run.start_act(act);
            for(int f = 0; f < map_floors; ++f)
                for(int l = 0; l < map_lanes; ++l)
                {
                    const map_node& n = g_run.map[f][l];
                    int size = team_size_for(n.kind);
                    if(size == 0) continue;
                    int want_kind = n.kind == node_kind::boss ? 2 : n.kind == node_kind::elite ? 1 : 0;
                    bool ok = n.trainer >= 0 && n.trainer < gen::trainer_count && n.team_size == size &&
                              gen::trainers[n.trainer].kind == want_kind &&
                              n.trainer_name >= 0 && n.trainer_name < gen::trainers[n.trainer].name_count;
                    for(int i = 0; i < size && ok; ++i)
                    {
                        ok = n.team[i] >= 0 && n.team[i] < gen::species_count;
                        for(int k = 0; k < i && ok; ++k)
                            ok = gen::species[n.team[k]].type != gen::species[n.team[i]].type;
                    }
                    if(ok && n.kind == node_kind::boss) ok = n.trainer == 6 + act;
                    for(int i = 0; i < size && ok && n.kind == node_kind::boss; ++i)
                        ok = gen::species[n.team[i]].type != ptype::colorless;   // bosses: no colorless
                    if(! ok) ++bad_teams;
                }
        }
    }
    printf("bad trainer teams: %d\n", bad_teams);
    for(int act = 0; act < act_count; ++act)
    {
        g_run.act = act;
        printf("act %d enemy Lv: floor1 %d  floor10 %d  elite@8 %d  boss %d\n", act + 1,
               g_run.enemy_level(g_run.depth(0), node_kind::battle), g_run.enemy_level(g_run.depth(9), node_kind::battle),
               g_run.enemy_level(g_run.depth(7), node_kind::elite), g_run.enemy_level(g_run.depth(boss_floor), node_kind::boss));
    }

    int counts[7] = {};
    int bad_streaks = 0;
    for(unsigned seed = 1; seed <= 2000; ++seed)
    {
        g_run.reset(seed * 7919u);
        for(int f = 0; f < map_floors; ++f)
            for(int l = 0; l < map_lanes; ++l)
            {
                const map_node& n = g_run.map[f][l];
                if(n.kind == node_kind::none) continue;
                ++counts[int(n.kind)];
                if(f + 1 < map_floors)
                    for(int nl = 0; nl < map_lanes; ++nl)
                        if(n.links & (1 << nl))
                        {
                            node_kind a = n.kind, b = g_run.map[f + 1][nl].kind;
                            bool ra = a == node_kind::catch_ || a == node_kind::evolve || a == node_kind::heal;
                            bool rb = b == node_kind::catch_ || b == node_kind::evolve || b == node_kind::heal;
                            if(ra && rb) ++bad_streaks;
                        }
            }
    }
    // with an evolution level set, evolve nodes appear only where the lead is sure to meet it
    g_effective[set_levels_per_win] = 2;
    g_effective[set_evo_level_2] = 14;
    g_effective[set_evo_level_3] = 24;
    int early_evolves = 0, evolves = 0;
    for(unsigned seed = 1; seed <= 2000; ++seed)
    {
        g_run.reset(seed * 7919u);
        // the lowest lead level on arrival, over every path (start: level 5)
        int low[map_floors][map_lanes];
        for(int f = 0; f < map_floors; ++f)
            for(int l = 0; l < map_lanes; ++l)
            {
                low[f][l] = f == 0 ? 5 : 1000;
                if(f > 0)
                    for(int pl = 0; pl < map_lanes; ++pl)
                    {
                        const map_node& p = g_run.map[f - 1][pl];
                        if(p.kind != node_kind::none && (p.links & (1 << l)))
                        {
                            int gain = p.kind == node_kind::battle ? 2 : p.kind == node_kind::elite ? 3 : 0;
                            if(low[f - 1][pl] + gain < low[f][l]) low[f][l] = low[f - 1][pl] + gain;
                        }
                    }
                if(g_run.map[f][l].kind == node_kind::evolve)
                {
                    ++evolves;
                    if(low[f][l] < 14) ++early_evolves;
                }
            }
    }
    printf("evolve nodes with min Lv 14: %d, reachable below Lv 14: %d\n", evolves, early_evolves);
    g_effective[set_levels_per_win] = 0;
    g_effective[set_evo_level_2] = 0;
    g_effective[set_evo_level_3] = 0;

    const char* names[7] = { "none", "battle", "elite", "catch", "evolve", "rest", "boss" };
    int total = 0;
    for(int k = 1; k < 7; ++k) total += counts[k];
    for(int k = 1; k < 7; ++k) printf("%-7s %5.1f%%\n", names[k], 100.0 * counts[k] / total);
    printf("reward->reward links: %d\n", bad_streaks);
    return 0;
}
