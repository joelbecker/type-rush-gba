#ifndef RUN_STATE_H
#define RUN_STATE_H

#include <stdint.h>
#include "game_types.h"
#include "gen_roster.h"

constexpr int act_count = 3;      // each act is one map that ends in a boss
constexpr int max_party = 6;      // party array capacity (the run's party_slots is the limit)
constexpr int map_floors = 12;     // floors 0..10 + boss floor 11
constexpr int map_lanes = 4;
constexpr int boss_floor = map_floors - 1;

enum class node_kind : uint8_t { none, battle, elite, catch_, evolve, heal, boss };

constexpr int max_team = 3;        // creatures per trainer: battle 1, elite 2, boss 3

struct map_node
{
    node_kind kind = node_kind::none;
    int8_t enemy_type = 0;  // type of the trainer's first creature
    uint8_t links = 0;      // bit i: connects to lane i on the next floor
    bool visited = false;

    // fights: the trainer (gen::trainers index), its name and its team
    int8_t trainer = -1;
    int8_t trainer_name = 0;
    int8_t team_size = 0;
    int8_t team[max_team] = { -1, -1, -1 };
};

int team_size_for(node_kind kind);

struct member
{
    int species = -1;
    int level = 5;
    int hp = 0;
    int hoard = 0;   // Hoard trait: ATK percent built up over the run
};

// stat helpers
inline const species_info& species_of(int s) { return gen::species[s]; }
int stat_max_hp(int species, int level, int multiplier = 3);
int stat_value(int base, int level);
int member_max_hp(const member& m);
int member_atk(const member& m);
int member_def(const member& m);
int member_spd(const member& m);

// Why a party member can or cannot evolve (into its evo[option] target).
enum class evo_status : uint8_t
{
    ready,           // can evolve now
    no_evolution,    // a single-stage species
    fully_evolved,   // last stage of its line
    level_too_low,   // needs a higher level (see evolve_min_level)
};

evo_status evolve_status(const member& m, int option = 0);

// The stage of the creatures enemies field at a depth (1 early, 2 mid, 3 late).
int enemy_stage_for(int depth, node_kind kind);

// How a base stat (stat: 0 HP, 1 ATK, 2 DEF, 3 SPD) compares with every species of a stage:
// within 0.4 standard deviations of the mean is normal, past 1.0 great / poor.
enum stat_grade_value { grade_poor, grade_weak, grade_normal, grade_good, grade_great };
int stat_grade(int base, int stat, int tier);
int evolve_min_level(int target_species);   // 0 = no requirement
bool can_evolve(const member& m);           // any option ready

struct run_state
{
    member party[max_party];
    int party_count = 0;
    int party_slots = 4;   // how many creatures the party can hold right now
    int lead = 0;
    map_node map[map_floors][map_lanes];
    int act = 0;        // 0 .. act_count - 1
    int floor = -1;     // floor of the node we are standing on (-1 = start of the act)
    int lane = 0;
    int battles_won = 0;
    int score = 0;      // points from knocked out enemy creatures (see score_for_ko)
    uint32_t seed = 1;
    bool revive_used = false;   // Healing Light's once-per-run revive

    uint32_t rand();
    int rand_range(int n) { return int(rand() % uint32_t(n)); }

    void reset(uint32_t seed);
    void start_act(int act_index);   // new map, back to its start
    void generate_map();
    void generate_trainer(map_node& node, int floor_index);
    bool add_member(int species, int level);
    void remove_member(int index);
    int alive_count() const;
    int average_level() const;
    void heal_all();
    void level_up_all(int levels);

    // Difficulty depth of a floor of the current act's map: later acts count as deeper (see the
    // "Act difficulty step" setting). Everything that scales with progress takes a depth.
    int depth(int floor_index) const;

    // The stage tier enemies are at right now (next floor): stats are graded against it, so a
    // strong single-stage creature looks good early and falls behind as the run goes on.
    int stat_tier() const;

    // enemy selection for a battle at this depth
    int pick_enemy_species(int type, int depth, node_kind kind);
    int enemy_level(int depth, node_kind kind) const;
    int max_distinct(int depth) const;
};

extern run_state g_run;

#endif
