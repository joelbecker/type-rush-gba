#ifndef SETTINGS_H
#define SETTINGS_H

// Difficulty settings: editable before each run and saved to SRAM.
// To add a setting: add an id here and a row in setting_defs (settings.cpp), then read it with S(...).
// g_settings holds what the player stored (the custom values and the categories); S() reads the
// effective values, which settings_apply() derives from them (see difficulty.h).

enum setting_id : int
{
    // stack rising
    set_rise_base,
    set_rise_per_floor,
    set_rise_ramp,
    set_rise_ramp_secs,
    set_manual_raise,
    // enemy attacks
    set_attack_delay,
    set_attack_per_floor,
    set_attack_min,
    set_garbage_width_floors,
    set_garbage_tall_floor,
    set_garbage_tall_chance,
    set_garbage_type_weight,
    // board
    set_types_start,
    set_types_floors,
    set_types_max,
    set_start_blocks,
    set_grace,
    set_stop_time,
    set_active_weight,
    set_weak_weight,
    // battle numbers
    set_player_damage,
    set_overflow_damage,
    set_enemy_hp,
    set_enemy_level,
    set_switch_time,
    // progression
    set_levels_per_win,
    set_heal_after_win,
    set_elite_bonus_evolve,
    // map mix (relative weights, like CSS "fr" units)
    set_map_battle,
    set_map_elite,
    set_map_catch,
    set_map_evolve,
    set_map_rest,
    set_map_rewards_in_row,
    set_map_elite_from,
    // added later: kept at the end so saved settings still load
    set_garbage_colorless_weight,
    set_evo_level_2,
    set_evo_level_3,
    set_start_party_slots,
    set_party_slots_per_boss,
    set_act_floor_step,
    set_rise_max,
    set_boss_levels,
    set_elite_level_mult,
    set_boss_level_mult,
    set_convert_time,
    set_type_preview,
    // difficulty categories (see difficulty.h)
    set_difficulty_mode,   // 0: Power / Pace categories, 1: custom (every parameter)
    set_power_level,
    set_pace_level,
    set_power_step,
    set_power_late,
    set_pace_step,
    set_pace_late,
    set_convert_limit,     // B power uses per battle (convert_unlimited = no limit)
    set_b_power_mode,      // 0 off, 1 on (convert the cursor pair + the type's bonus); old 2 loads as 1
    set_traits,            // line traits on / off
    set_trait_impact,      // % strength of every trait
    set_stat_colors,       // stat numbers: 0 plain, 1 good ones in green, 2 good green and bad red
    set_b_uses_per,        // B power uses: 0 one pool for the party, 1 each creature its own
    setting_count
};

constexpr int convert_unlimited = 10;

struct setting_def
{
    const char* name;
    int def;
    int min;
    int max;
    int step;
    const char* help;
};

extern const setting_def setting_defs[setting_count];

struct settings_data
{
    int magic;
    int count;
    int values[setting_count];
};

extern settings_data g_settings;
extern int g_effective[setting_count];

inline int S(setting_id id)
{
    return g_effective[id];
}

void settings_apply();   // recomputes g_effective from g_settings

void settings_load();
void settings_save();
void settings_reset();

// Edit screen. Returns when the player starts the run (settings are saved).
void settings_scene();

#endif
