#include "run_state.h"
#include "settings.h"
#include "gen_trainers.h"

run_state g_run;

int stat_max_hp(int species, int level, int multiplier)
{
    const species_info& s = species_of(species);
    return ((2 * s.hp * level) / 100 + level + 10) * multiplier;
}

int stat_value(int base, int level)
{
    return (2 * base * level) / 100 + 5;
}

int member_max_hp(const member& m) { return stat_max_hp(m.species, m.level); }
int member_atk(const member& m) { return stat_value(species_of(m.species).atk, m.level); }
int member_def(const member& m) { return stat_value(species_of(m.species).def, m.level); }
int member_spd(const member& m) { return stat_value(species_of(m.species).spd, m.level); }

int team_size_for(node_kind kind)
{
    return kind == node_kind::boss ? 3 : kind == node_kind::elite ? 2 : kind == node_kind::battle ? 1 : 0;
}

int evolve_min_level(int target_species)
{
    int stage = species_of(target_species).stage;
    return stage >= 3 ? S(set_evo_level_3) : S(set_evo_level_2);
}

evo_status evolve_status(const member& m, int option)
{
    const species_info& si = species_of(m.species);
    int target = si.evo[option];

    if(target < 0)
    {
        return si.stage > 1 ? evo_status::fully_evolved : evo_status::no_evolution;
    }

    int need = evolve_min_level(target);
    if(need > 0 && m.level < need)
    {
        return evo_status::level_too_low;
    }

    return evo_status::ready;
}

bool can_evolve(const member& m)
{
    return evolve_status(m, 0) == evo_status::ready || evolve_status(m, 1) == evo_status::ready;
}

uint32_t run_state::rand()
{
    uint32_t x = seed;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    seed = x;
    return x;
}

void run_state::reset(uint32_t new_seed)
{
    *this = run_state();
    seed = new_seed ? new_seed : 0xBEEF1234u;
    party_slots = S(set_start_party_slots);
    for(int i = 0; i < 8; ++i)
    {
        rand();
    }
    start_act(0);
}

void run_state::start_act(int act_index)
{
    act = act_index;
    floor = -1;
    lane = 0;
    generate_map();
}

int run_state::depth(int floor_index) const
{
    return act * S(set_act_floor_step) + (floor_index < 0 ? 0 : floor_index);
}

void run_state::generate_map()
{
    for(int f = 0; f < map_floors; ++f)
    {
        for(int l = 0; l < map_lanes; ++l)
        {
            map[f][l] = map_node();
        }
    }

    // three or four random walks from floor 0 to the floor before the boss
    int walks = 3 + rand_range(2);
    int starts[map_lanes] = { 0, 1, 2, 3 };
    for(int i = map_lanes - 1; i > 0; --i)
    {
        int j = rand_range(i + 1);
        int t = starts[i];
        starts[i] = starts[j];
        starts[j] = t;
    }

    for(int w = 0; w < walks; ++w)
    {
        int lane = starts[w % map_lanes];

        for(int f = 0; f < boss_floor; ++f)
        {
            map[f][lane].kind = node_kind::battle;   // placeholder, typed below

            if(f < boss_floor - 1)
            {
                int next = lane + rand_range(3) - 1;
                if(next < 0) next = 0;
                if(next >= map_lanes) next = map_lanes - 1;
                map[f][lane].links |= uint8_t(1 << next);
                lane = next;
            }
        }
    }

    // boss node sits in lane 1 (drawn centred); every last-floor node leads to it
    map[boss_floor][1].kind = node_kind::boss;
    map[boss_floor][1].enemy_type = int8_t(rand_range(ptype::count));
    for(int l = 0; l < map_lanes; ++l)
    {
        if(map[boss_floor - 1][l].kind != node_kind::none)
        {
            map[boss_floor - 1][l].links = 1 << 1;
        }
    }

    // assign node kinds, floor by floor, using the weights from the settings and
    // a few spacing rules so rewards do not come in long streaks
    int streak[map_floors][map_lanes] = {};

    auto is_fight = [](node_kind k) {
        return k == node_kind::battle || k == node_kind::elite || k == node_kind::boss;
    };

    // Evolution nodes only appear once a party member is sure to meet the evolution level
    // setting there. arrive[f][l] is the lead's level when reaching a node by the path with the
    // fewest level-ups (the starter / strongest member gains every level), so an evolve node
    // is usable whichever way the player came.
    int evo_need = S(set_evo_level_2) < S(set_evo_level_3) ? S(set_evo_level_2) : S(set_evo_level_3);
    int start_level = 5;   // a new starter
    for(int i = 0; i < party_count; ++i)
    {
        if(party[i].level > start_level) start_level = party[i].level;
    }
    int arrive[map_floors][map_lanes] = {};
    auto level_gain = [](node_kind k) {
        return k == node_kind::battle ? S(set_levels_per_win) :
               k == node_kind::elite ? S(set_levels_per_win) + 1 : 0;
    };

    for(int f = 0; f < boss_floor; ++f)
    {
        for(int l = 0; l < map_lanes; ++l)
        {
            map_node& n = map[f][l];
            if(n.kind == node_kind::none)
            {
                continue;
            }

            n.enemy_type = int8_t(rand_range(ptype::count));

            arrive[f][l] = start_level;
            if(f > 0)
            {
                int lowest = -1;
                for(int pl = 0; pl < map_lanes; ++pl)
                {
                    const map_node& p = map[f - 1][pl];
                    if(p.kind != node_kind::none && (p.links & (1 << l)))
                    {
                        int out = arrive[f - 1][pl] + level_gain(p.kind);
                        if(lowest < 0 || out < lowest) lowest = out;
                    }
                }
                if(lowest >= 0) arrive[f][l] = lowest;
            }

            if(f == 0)
            {
                n.kind = node_kind::battle;
            }
            else if(f == 1)
            {
                n.kind = node_kind::catch_;      // a second partner early makes switching matter
            }
            else if(f == boss_floor - 1)
            {
                n.kind = node_kind::heal;        // rest before the boss
            }
            else if(f == boss_floor - 2)
            {
                n.kind = node_kind::battle;      // keeps the pre-boss rest from stacking on a reward
            }
            else
            {
                // gather constraints from the nodes that lead here
                int parent_streak = 0;
                bool parent_kind[7] = {};
                bool parent_elite = false;

                for(int pl = 0; pl < map_lanes; ++pl)
                {
                    const map_node& p = map[f - 1][pl];
                    if(p.kind != node_kind::none && (p.links & (1 << l)))
                    {
                        if(streak[f - 1][pl] > parent_streak)
                        {
                            parent_streak = streak[f - 1][pl];
                        }
                        parent_kind[int(p.kind)] = true;
                        if(p.kind == node_kind::elite)
                        {
                            parent_elite = true;
                        }
                    }
                }

                bool rewards_ok = parent_streak < S(set_map_rewards_in_row);
                int w[7] = {};
                w[int(node_kind::battle)] = S(set_map_battle);
                w[int(node_kind::elite)] = f + 1 >= S(set_map_elite_from) && ! parent_elite ? S(set_map_elite) : 0;
                w[int(node_kind::catch_)] = rewards_ok && ! parent_kind[int(node_kind::catch_)] ? S(set_map_catch) : 0;
                w[int(node_kind::evolve)] = rewards_ok && f >= 2 && ! parent_kind[int(node_kind::evolve)] &&
                        arrive[f][l] >= evo_need &&
                        ! (parent_elite && S(set_elite_bonus_evolve)) ? S(set_map_evolve) : 0;
                w[int(node_kind::heal)] = rewards_ok && f >= 3 && ! parent_kind[int(node_kind::heal)] ?
                        S(set_map_rest) : 0;

                int total = 0;
                for(int k = 0; k < 7; ++k)
                {
                    total += w[k];
                }

                n.kind = node_kind::battle;
                if(total > 0)
                {
                    int r = rand_range(total);
                    for(int k = 0; k < 7; ++k)
                    {
                        if(r < w[k])
                        {
                            n.kind = node_kind(k);
                            break;
                        }
                        r -= w[k];
                    }
                }

                streak[f][l] = is_fight(n.kind) ? 0 : parent_streak + 1;
                continue;
            }

            streak[f][l] = is_fight(n.kind) ? 0 : 1;
        }
    }

    // trainers and their teams for every fight
    for(int f = 0; f < map_floors; ++f)
    {
        for(int l = 0; l < map_lanes; ++l)
        {
            if(team_size_for(map[f][l].kind) > 0)
            {
                generate_trainer(map[f][l], f);
            }
        }
    }
}

void run_state::generate_trainer(map_node& node, int floor_index)
{
    int size = team_size_for(node.kind);
    int kind = node.kind == node_kind::boss ? 2 : node.kind == node_kind::elite ? 1 : 0;

    // bosses: one warden per act, in order; others: a random trainer of the right kind
    int candidates[gen::trainer_count];
    int n = 0;
    for(int t = 0; t < gen::trainer_count; ++t)
    {
        if(gen::trainers[t].kind == kind)
        {
            candidates[n++] = t;
        }
    }

    int pick = kind == 2 ? (act < n ? act : n - 1) : rand_range(n);
    node.trainer = int8_t(candidates[pick]);
    node.trainer_name = int8_t(rand_range(gen::trainers[node.trainer].name_count));

    // Bosses never field colorless creatures: big late-game cascades hit them for full damage
    // with every type, which made colorless bosses much easier than the rest.
    bool no_colorless = kind == 2;
    if(no_colorless && node.enemy_type == ptype::colorless)
    {
        node.enemy_type = int8_t(rand_range(ptype::count - 1));
        if(node.enemy_type >= ptype::colorless) ++node.enemy_type;   // any other type, evenly
    }

    // the team: the node's type first, then other distinct types
    int types[max_team] = { node.enemy_type, -1, -1 };
    for(int i = 1; i < size; ++i)
    {
        int t = rand_range(ptype::count);
        for(int guard = 0; guard < 32; ++guard)
        {
            bool used = no_colorless && t == ptype::colorless;
            for(int k = 0; k < i; ++k)
            {
                used = used || types[k] == t;
            }
            if(! used)
            {
                break;
            }
            t = rand_range(ptype::count);
        }

        // unlucky rolls: take the first type that fits
        for(int scan = 0; scan < ptype::count; ++scan)
        {
            bool used = no_colorless && t == ptype::colorless;
            for(int k = 0; k < i; ++k)
            {
                used = used || types[k] == t;
            }
            if(! used)
            {
                break;
            }
            t = (t + 1) % ptype::count;
        }
        types[i] = t;
    }

    node.team_size = int8_t(size);
    for(int i = 0; i < max_team; ++i)
    {
        node.team[i] = int8_t(i < size ? pick_enemy_species(types[i], depth(floor_index), node.kind) : -1);
    }
}

bool run_state::add_member(int species, int level)
{
    if(party_count >= party_slots || party_count >= max_party)
    {
        return false;
    }

    member& m = party[party_count++];
    m.species = species;
    m.level = level;
    m.hp = member_max_hp(m);
    return true;
}

void run_state::remove_member(int index)
{
    for(int i = index; i < party_count - 1; ++i)
    {
        party[i] = party[i + 1];
    }

    --party_count;

    if(index < lead)
    {
        --lead;
    }
    else if(lead >= party_count)
    {
        lead = 0;
    }
}

int run_state::alive_count() const
{
    int n = 0;
    for(int i = 0; i < party_count; ++i)
    {
        if(party[i].hp > 0)
        {
            ++n;
        }
    }
    return n;
}

int run_state::average_level() const
{
    if(party_count == 0)
    {
        return 5;
    }

    int sum = 0;
    for(int i = 0; i < party_count; ++i)
    {
        sum += party[i].level;
    }
    return sum / party_count;
}

void run_state::heal_all()
{
    for(int i = 0; i < party_count; ++i)
    {
        party[i].hp = member_max_hp(party[i]);
    }
}

void run_state::level_up_all(int levels)
{
    for(int i = 0; i < party_count; ++i)
    {
        member& m = party[i];
        if(m.hp <= 0)
        {
            continue;   // fainted members do not gain experience
        }

        int old_max = member_max_hp(m);
        m.level += levels;
        if(m.level > 60) m.level = 60;
        m.hp += member_max_hp(m) - old_max;
    }
}

int run_state::enemy_level(int depth_index, node_kind kind) const
{
    int level = 4 + (depth_index * S(set_enemy_level)) / 10;

    if(kind == node_kind::elite)
    {
        level = (level * S(set_elite_level_mult) + 50) / 100;
    }
    else if(kind == node_kind::boss)
    {
        level = (level * S(set_boss_level_mult) + 50) / 100;
    }

    return level < 1 ? 1 : level;
}

int run_state::max_distinct(int depth_index) const
{
    int types = S(set_types_start) + depth_index / S(set_types_floors);
    if(types > S(set_types_max)) types = S(set_types_max);
    if(types > ptype::count) types = ptype::count;
    return types;
}

int enemy_stage_for(int depth_index, node_kind kind)
{
    if(kind == node_kind::boss)
    {
        return 3;
    }

    if(depth_index >= 7 || kind == node_kind::elite)
    {
        return depth_index >= 8 ? 3 : 2;
    }

    return depth_index >= 4 ? 2 : 1;
}

int run_state::stat_tier() const
{
    int next = floor + 1;
    if(next >= boss_floor) next = boss_floor - 1;
    return enemy_stage_for(depth(next), node_kind::battle);
}

int stat_grade(int base, int stat, int tier)
{
    // the stat's mean and spread over every species of that stage
    int n = 0;
    int sum = 0;
    int values[gen::species_count];

    for(int s = 0; s < gen::species_count; ++s)
    {
        const species_info& si = gen::species[s];
        if(si.stage == tier)
        {
            int v = stat == 0 ? si.hp : stat == 1 ? si.atk : stat == 2 ? si.def : si.spd;
            values[n++] = v;
            sum += v;
        }
    }

    if(n < 2)
    {
        return grade_normal;
    }

    // compare in tenths of a standard deviation: (base - mean) * 10 / sd
    int64_t var100 = 0;   // n^2 x the sum of squared deviations, kept in integers
    for(int i = 0; i < n; ++i)
    {
        int64_t d = int64_t(values[i]) * n - sum;
        var100 += d * d;
    }

    // sd * n = sqrt(var100 / n)
    int64_t target = var100 / n;
    int64_t sd_n = 0;
    while((sd_n + 1) * (sd_n + 1) <= target)
    {
        ++sd_n;
    }

    if(sd_n == 0)
    {
        return grade_normal;
    }

    int64_t z10 = ((int64_t(base) * n - sum) * 10) / sd_n;

    if(z10 >= 10) return grade_great;
    if(z10 >= 4) return grade_good;
    if(z10 <= -10) return grade_poor;
    if(z10 <= -4) return grade_weak;
    return grade_normal;
}

int run_state::pick_enemy_species(int type, int depth_index, node_kind kind)
{
    int wanted_stage = enemy_stage_for(depth_index, kind);

    // best stage <= wanted of this type, prefer exact
    int candidates[gen::species_count];
    for(int stage = wanted_stage; stage >= 1; --stage)
    {
        int n = 0;
        for(int s = 0; s < gen::species_count; ++s)
        {
            const species_info& si = gen::species[s];
            if(si.type == type && si.stage == stage)
            {
                candidates[n++] = s;
            }
        }

        // a single-stage species counts as fully evolved
        if(n == 0 && stage >= 2)
        {
            for(int s = 0; s < gen::species_count; ++s)
            {
                const species_info& si = gen::species[s];
                if(si.type == type && si.evo[0] < 0)
                {
                    candidates[n++] = s;
                }
            }
        }

        if(n)
        {
            return candidates[rand_range(n)];
        }
    }

    return 0;
}
