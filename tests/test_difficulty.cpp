// Host-side check of the difficulty categories: each level step changes the ratings smoothly and
// in the right direction, and level 4 with the default tuning is exactly the default settings.
// Build: g++ -std=c++20 -I include tests/test_difficulty.cpp src/difficulty.cpp src/setting_defs.cpp
#include <stdio.h>
#include "difficulty.h"

settings_data g_settings;
int g_effective[setting_count];

static int failures = 0;
#define CHECK(cond) do { if(!(cond)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++failures; } } while(0)

static void defaults(int* v)
{
    for(int i = 0; i < setting_count; ++i) v[i] = setting_defs[i].def;
}

int main()
{
    int stored[setting_count];
    defaults(stored);
    difficulty_apply(stored, g_effective);
    for(int i = 0; i < setting_count; ++i) CHECK(g_effective[i] == setting_defs[i].def);
    CHECK(difficulty_power() == 100 && difficulty_pace() == 100);

    for(int late = 0; late <= 100; late += 50)
    {
        printf("late share %d%%\n", late);
        int prev_power = -1, prev_pace = -1;
        for(int level = 1; level <= difficulty_levels; ++level)
        {
            defaults(stored);
            stored[set_power_late] = late;
            stored[set_pace_late] = late;
            stored[set_power_level] = level;
            stored[set_pace_level] = level;
            difficulty_apply(stored, g_effective);
            int p = difficulty_power(), q = difficulty_pace();
            printf("  %d %-7s power %3d.%d  hp %3d lv/10 %2d act %2d | %-7s pace %3d.%d  rise %2d +1/%dfl atk %3d -%d/fl grace %d max %d\n",
                   level, power_level_name(level), p / 10, p % 10, S(set_enemy_hp), S(set_enemy_level), S(set_act_floor_step),
                   pace_level_name(level), q / 10, q % 10, S(set_rise_base), S(set_rise_per_floor), S(set_attack_delay),
                   S(set_attack_per_floor), S(set_grace), S(set_rise_max));
            CHECK(p > prev_power);
            CHECK(q > prev_pace);
            prev_power = p;
            prev_pace = q;
        }
    }

    // custom mode passes every stored value through
    defaults(stored);
    stored[set_difficulty_mode] = 1;
    stored[set_enemy_hp] = 250;
    stored[set_power_level] = 7;
    difficulty_apply(stored, g_effective);
    CHECK(S(set_enemy_hp) == 250);

    // categories ignore custom parameters but keep preferences
    stored[set_difficulty_mode] = 0;
    stored[set_power_level] = 4;
    stored[set_type_preview] = 0;
    difficulty_apply(stored, g_effective);
    CHECK(S(set_enemy_hp) == 100);
    CHECK(S(set_type_preview) == 0);

    printf(failures ? "%d FAILED\n" : "all tests passed\n", failures);
    return failures != 0;
}
