#ifndef GAME_TYPES_H
#define GAME_TYPES_H

// Core data shared by the board logic and the game (no Butano dependency).

namespace ptype
{
    enum : int
    {
        grass,
        fire,
        water,
        lightning,
        psychic,
        fighting,
        darkness,
        metal,
        fairy,
        dragon,
        colorless,
        count
    };
}

constexpr const char* type_names[ptype::count] = {
    "GRASS", "FIRE", "WATER", "LIGHTNING", "PSYCHIC", "FIGHTING", "DARKNESS", "METAL", "FAIRY", "DRAGON", "COLORLESS"
};

constexpr const char* type_short_names[ptype::count] = {
    "GRS", "FIR", "WTR", "LGT", "PSY", "FGT", "DRK", "MTL", "FRY", "DRG", "CLR"
};

// Effectiveness in percent: attacker type (row) vs defender type (column).
// 200 = super effective, 50 = not very effective, 100 = neutral.
namespace eff_detail
{
    constexpr int S = 200;
    constexpr int N = 100;
    constexpr int R = 50;
}

constexpr int type_effectiveness[ptype::count][ptype::count] = {
    //            GRS          FIR          WTR          LGT          PSY          FGT          DRK          MTL          FRY          DRG          CLR
    /* GRS */ { eff_detail::R, eff_detail::R, eff_detail::S, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::R, eff_detail::N, eff_detail::R, eff_detail::N },
    /* FIR */ { eff_detail::S, eff_detail::R, eff_detail::R, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::S, eff_detail::N, eff_detail::R, eff_detail::N },
    /* WTR */ { eff_detail::R, eff_detail::S, eff_detail::R, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::R, eff_detail::N },
    /* LGT */ { eff_detail::R, eff_detail::N, eff_detail::S, eff_detail::R, eff_detail::N, eff_detail::R, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::R, eff_detail::S },
    /* PSY */ { eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::R, eff_detail::S, eff_detail::R, eff_detail::R, eff_detail::N, eff_detail::N, eff_detail::N },
    /* FGT */ { eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::S, eff_detail::R, eff_detail::R, eff_detail::S, eff_detail::S, eff_detail::R, eff_detail::N, eff_detail::S },
    /* DRK */ { eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::S, eff_detail::R, eff_detail::R, eff_detail::N, eff_detail::R, eff_detail::N, eff_detail::N },
    /* MTL */ { eff_detail::N, eff_detail::R, eff_detail::R, eff_detail::R, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::R, eff_detail::S, eff_detail::N, eff_detail::N },
    /* FRY */ { eff_detail::N, eff_detail::R, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::S, eff_detail::S, eff_detail::R, eff_detail::R, eff_detail::S, eff_detail::N },
    /* DRG */ { eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::R, eff_detail::R, eff_detail::S, eff_detail::N },
    /* CLR */ { eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::N, eff_detail::R, eff_detail::N, eff_detail::R, eff_detail::N, eff_detail::N, eff_detail::N },
};

// Line traits: one per evolution line (see abilities.h for what each does).
namespace trait
{
    enum : int
    {
        none,
        soothing_bloom,
        overgrowth,
        bloom_after_battle,
        worthy_foe,
        quick_draw,
        will_o_wisp,
        downpour,
        shell_up,
        ahead_of_storm,
        capacitor,
        thundercloud,
        precognition,
        phase,
        tough_training,
        flurry,
        predator,
        light_fingers,
        self_assembly,
        loyal_guard,
        wind_chime,
        healing_light,
        mischief,
        storm_wings,
        tailwind,
        dead_weight,
        bloom_blades,
        digest,
        tempered,
        ember_dust,
        riptide,
        regenerate,
        lightning_rod,
        live_wire,
        tortoise_time,
        mirror_mind,
        counter_stance,
        stand_firm,
        scavenge,
        masquerade,
        petrify,
        heavy_lift,
        iron_quills,
        ascend,
        moonlit_grace,
        hoard,
        bastion,
        meteor,
        good_company,
        chromeoflage,
        wind_up_gift,
        count
    };
}

struct species_info
{
    const char* name;
    int type;
    int hp;
    int atk;
    int def;
    int spd;
    int stage;
    int evo[2];
    bool starter;
    const char* lore;   // Puzdex blurb
    int trait;          // line trait (trait::)
};

#endif
