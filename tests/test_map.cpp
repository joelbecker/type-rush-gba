// Host-side check of map generation: node mix and reward spacing.
#include <stdio.h>
#include "run_state.h"
#include "settings.h"

settings_data g_settings;

int main()
{
    int defaults[setting_count] = {};
    defaults[set_map_battle] = 3; defaults[set_map_elite] = 1; defaults[set_map_catch] = 2;
    defaults[set_map_evolve] = 1; defaults[set_map_rest] = 1; defaults[set_map_rewards_in_row] = 1;
    defaults[set_map_elite_from] = 5; defaults[set_elite_bonus_evolve] = 1;
    for(int i = 0; i < setting_count; ++i) g_settings.values[i] = defaults[i];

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
    const char* names[7] = { "none", "battle", "elite", "catch", "evolve", "rest", "boss" };
    int total = 0;
    for(int k = 1; k < 7; ++k) total += counts[k];
    for(int k = 1; k < 7; ++k) printf("%-7s %5.1f%%\n", names[k], 100.0 * counts[k] / total);
    printf("reward->reward links: %d\n", bad_streaks);
    return 0;
}
