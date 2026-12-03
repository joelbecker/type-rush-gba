#ifndef RUN_STATE_H
#define RUN_STATE_H

#include <stdint.h>
#include "game_types.h"
#include "gen_roster.h"

constexpr int max_party = 4;
constexpr int map_floors = 12;     // floors 0..10 + boss floor 11
constexpr int map_lanes = 4;
constexpr int boss_floor = map_floors - 1;

enum class node_kind : uint8_t { none, battle, elite, catch_, evolve, heal, boss };

struct map_node
{
    node_kind kind = node_kind::none;
    int8_t enemy_type = 0;
    uint8_t links = 0;      // bit i: connects to lane i on the next floor
    bool visited = false;
};

struct member
{
    int species = -1;
    int level = 5;
    int hp = 0;
};

// stat helpers
inline const species_info& species_of(int s) { return gen::species[s]; }
int stat_max_hp(int species, int level, int multiplier = 3);
int stat_value(int base, int level);
int member_max_hp(const member& m);
int member_atk(const member& m);
int member_def(const member& m);
int member_spd(const member& m);

struct run_state
{
    member party[max_party];
    int party_count = 0;
    int lead = 0;
    map_node map[map_floors][map_lanes];
    int floor = -1;     // floor of the node we are standing on (-1 = start)
    int lane = 0;
    int battles_won = 0;
    uint32_t seed = 1;

    uint32_t rand();
    int rand_range(int n) { return int(rand() % uint32_t(n)); }

    void reset(uint32_t seed);
    void generate_map();
    bool add_member(int species, int level);
    void remove_member(int index);
    int alive_count() const;
    int average_level() const;
    void heal_all();
    void level_up_all(int levels);

    // enemy selection for a battle on this floor
    int pick_enemy_species(int type, int floor_index, node_kind kind);
    int enemy_level(int floor_index, node_kind kind) const;
    int max_distinct(int floor_index) const;
};

extern run_state g_run;

#endif
