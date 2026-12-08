#include "difficulty.h"

#include <stdint.h>

namespace
{

    // One difficulty factor: r is the setting's challenge relative to the default, in thousandths
    // (1000 = default, 2000 = twice as hard); weight (percent) is how much it counts.
    int factor(int r, int weight)
    {
        int f = 1000 + (weight * (r - 1000)) / 100;
        return f < 100 ? 100 : f;
    }

    int combine(const int* factors, int n)
    {
        int64_t p = 1000;
        for(int i = 0; i < n; ++i)
        {
            p = (p * factors[i]) / 1000;
        }

        // 1000 (all defaults) rates 10.0
        int rating = int(p / 10);
        return rating < 0 ? 0 : rating > 999 ? 999 : rating;
    }

    int share(int part)
    {
        int total = S(set_map_battle) + S(set_map_elite) + S(set_map_catch) + S(set_map_evolve) + S(set_map_rest);
        return total > 0 ? (part * 1000) / total : 0;
    }

    // base^x in thousandths, x in hundredths (may be negative). Whole powers are exact; between
    // them it interpolates linearly, which keeps every level step smooth.
    int pow_scale(int base, int x100)
    {
        int whole = x100 >= 0 ? x100 / 100 : -((-x100 + 99) / 100);
        int frac = x100 - whole * 100;   // 0..99
        int64_t r = 1000;

        for(int i = 0; i < whole; ++i)
        {
            r = (r * base) / 1000;
        }

        for(int i = 0; i < -whole; ++i)
        {
            r = (r * 1000) / base;
        }

        r = (r * (100000 + frac * (base - 1000))) / 100000;
        return int(r);
    }

    int clamp_setting(int id, int v)
    {
        const setting_def& d = setting_defs[id];
        return v < d.min ? d.min : v > d.max ? d.max : v;
    }

    // default * f / 1000, rounded
    int scaled(int id, int f)
    {
        return clamp_setting(id, (setting_defs[id].def * f + 500) / 1000);
    }

    // default * 1000 / f, rounded (for settings where smaller is harder)
    int inverse(int id, int f)
    {
        return clamp_setting(id, (setting_defs[id].def * 1000 + f / 2) / f);
    }

    bool is_preference(int id)
    {
        return id == set_type_preview || id == set_manual_raise || id == set_difficulty_mode || id == set_convert_limit ||
               id == set_b_power_mode || id == set_traits || id == set_trait_impact || id == set_stat_colors || id == set_b_uses_per ||
               (id >= set_power_level && id <= set_pace_late);
    }

    const char* const power_names[difficulty_levels] = {
        "Gentle", "Easy", "Mild", "Normal", "Tough", "Hard", "Brutal" };
    const char* const pace_names[difficulty_levels] = {
        "Crawl", "Slow", "Relaxed", "Normal", "Brisk", "Fast", "Frantic" };

}

const char* power_level_name(int level)
{
    return power_names[level < 1 ? 0 : level > difficulty_levels ? difficulty_levels - 1 : level - 1];
}

const char* pace_level_name(int level)
{
    return pace_names[level < 1 ? 0 : level > difficulty_levels ? difficulty_levels - 1 : level - 1];
}

void difficulty_apply(const int* stored, int* out)
{
    if(stored[set_difficulty_mode])
    {
        for(int i = 0; i < setting_count; ++i)
        {
            out[i] = stored[i];
        }

        return;
    }

    for(int i = 0; i < setting_count; ++i)
    {
        out[i] = is_preference(i) ? stored[i] : setting_defs[i].def;
    }

    // Power
    {
        int d = stored[set_power_level] - 4;
        int base = 1000 + stored[set_power_step] * 10;
        int late = stored[set_power_late];
        int flat = pow_scale(base, d * (100 - late));
        int grow = pow_scale(base, d * late);
        out[set_enemy_hp] = scaled(set_enemy_hp, flat);
        out[set_overflow_damage] = scaled(set_overflow_damage, flat);
        out[set_enemy_level] = scaled(set_enemy_level, grow);
        out[set_act_floor_step] = scaled(set_act_floor_step, grow);
        out[set_elite_level_mult] = clamp_setting(set_elite_level_mult,
                100 + ((setting_defs[set_elite_level_mult].def - 100) * grow + 500) / 1000);
        out[set_boss_level_mult] = clamp_setting(set_boss_level_mult,
                100 + ((setting_defs[set_boss_level_mult].def - 100) * grow + 500) / 1000);
    }

    // Pace
    {
        int d = stored[set_pace_level] - 4;
        int base = 1000 + stored[set_pace_step] * 10;
        int late = stored[set_pace_late];
        int flat = pow_scale(base, d * (100 - late));
        int grow = pow_scale(base, d * late);
        int whole = pow_scale(base, d * 100);
        out[set_rise_base] = scaled(set_rise_base, flat);
        out[set_attack_delay] = inverse(set_attack_delay, flat);
        out[set_grace] = inverse(set_grace, pow_scale(base, d * (100 - late) / 2));   // half: grace is forgiving
        out[set_rise_max] = scaled(set_rise_max, whole);
        out[set_rise_per_floor] = inverse(set_rise_per_floor, grow);   // floors per +1 rise
        out[set_attack_per_floor] = scaled(set_attack_per_floor, grow);
        out[set_rise_ramp] = scaled(set_rise_ramp, grow);
    }
}

int difficulty_power()
{
    int elite_share = share(S(set_map_elite));
    int rest_share = share(S(set_map_rest));
    int f[] = {
        factor(S(set_enemy_hp) * 10, 100),
        factor(100000 / S(set_player_damage), 100),
        factor(((S(set_enemy_level) + 15) * 1000) / 30, 100),
        factor(((S(set_overflow_damage) + 100) * 1000) / 200, 50),
        factor(4000 / (S(set_levels_per_win) + 2), 50),
        factor(60000 / (S(set_heal_after_win) + 40), 30),
        factor(((S(set_elite_level_mult) + S(set_boss_level_mult)) * 1000) / 215, 50),
        factor(((S(set_act_floor_step) + 10) * 1000) / 20, 30),
        factor(6000 / (S(set_start_party_slots) + 3), 30),
        factor(2000 / (S(set_party_slots_per_boss) + 1), 20),
        factor(((elite_share + 125) * 1000) / 250, 30),
        factor(250000 / (rest_share + 125), 30),
    };
    return combine(f, int(sizeof(f) / sizeof(f[0])));
}

int difficulty_pace()
{
    int per_floor = S(set_rise_per_floor) ? 20 / S(set_rise_per_floor) : 0;   // default 10
    int f[] = {
        factor(((S(set_rise_base) + 6) * 1000) / 12, 100),
        factor(((per_floor + 10) * 1000) / 20, 50),
        factor(((S(set_rise_ramp) * 30) / S(set_rise_ramp_secs) + 1) * 500, 30),
        factor(((S(set_rise_max) + 16) * 1000) / 32, 50),
        factor(130000 / S(set_attack_delay), 100),
        factor(((S(set_attack_per_floor) + 6) * 1000) / 12, 30),
        factor(10000 / (S(set_attack_min) + 5), 30),
        factor(6000 / (S(set_garbage_width_floors) + 3), 30),
        factor(((S(set_garbage_tall_chance) + 25) * 1000) / 50, 30),
        factor(((S(set_types_start) + S(set_types_max)) * 1000) / 12, 70),
        factor(50000 / (S(set_grace) + 25), 50),
        factor(200000 / (S(set_stop_time) + 100), 30),
        factor(((S(set_switch_time) + 100) * 1000) / 200, 20),
        factor(((S(set_convert_time) + 200) * 1000) / 400, 20),
        factor(60000 / (S(set_active_weight) + 30), 30),
    };
    return combine(f, int(sizeof(f) / sizeof(f[0])));
}

