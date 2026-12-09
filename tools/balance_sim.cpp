// Head-to-head balance simulator (host only).
//
// Plays real battles: the actual puzzle board (src/board.cpp), the battle rules of src/battle.cpp
// (damage, enemy garbage attacks, overflow damage, the in-battle rise ramp, the B convert power)
// and the default difficulty (Power 4 / Pace 4), with a bot standing in for the player. Every
// stat acts through the same code paths as in the game:
//   HP   your survival (overflow damage), the enemy's time to knock out
//   ATK  damage of your matches, the enemy's overflow damage
//   DEF  the reverse
//   SPD  the enemy's attack (garbage) interval; your B convert (and switch) charge time
// and types act through the board itself: which blocks spawn (your type and the types you are
// weak to are weighted), what broken garbage turns into (the enemy's type and colorless), what
// each matched block is worth against the enemy, and what an overflow costs you.
//
// The bot: every decision it tries each swap on a copy of the board, lets the copy run until it
// settles, and scores the result by the real damage formula (so it prefers super effective and
// own-type blocks, and finds chains the board already holds), plus garbage broken and, when the
// stack is high, blocks cleared. Its hands are human speed: a reaction delay per decision plus a
// delay per cell the cursor travels. It raises the stack when it runs out of moves, and holds B
// to convert blocks when it has nothing better to do (see bot_cfg::convert).
//
// Build:  g++ -std=c++20 -O2 -pthread -I include tools/balance_sim.cpp src/board.cpp
//         src/run_state.cpp src/difficulty.cpp src/setting_defs.cpp src/abilities.cpp -o balance_sim
// Run:    ./balance_sim [options] > results.csv
//   --depth N        difficulty depth (floor + 10 per act; default 16, ~26 = late game)
//   --seeds N        battles per pairing (outcomes are lumpy: use 10+, 40 for --type-only)
//   --elite/--boss   fight as an elite / boss node
//   --stage N        every species of stage >= N instead of the final forms
//   --type-only      one creature per type, all with the same stats (the type chart alone)
//   --convert 0|1|2  B power: never / when idle (default) / also during clears
//   --convert-limit N  B power uses per battle (default: the setting's default; 10 = no limit)
//   --react/--travel the bot's hand speed (frames per decision / per cursor cell)
//   --level N        override the level (default: the enemy level at the depth)
//   --trace N        print the first battle's board every N frames
// What-ifs (not in the game):
//   --chart A,D,PCT  override a type chart cell, e.g. --chart lig,dra,100
//   --stats NAME,HP,ATK,DEF,SPD   override a species' base stats
//   --def-garbage    garbage width scales with enemy ATK vs your DEF (centred on the roster)
//   --def-period     enemy attack interval scales with your DEF vs enemy ATK (centred)
//   --def-grace      overflow grace scales with your DEF vs enemy ATK
//   --chip PCT       every enemy attack also deals PCT% of its garbage's overflow damage
// Abilities (src/abilities.cpp, the same engine as the game):
//   --traits 0|1     line traits (default 0)       --impact PCT   trait impact % (default 100)
//   --bmode 0|1|2    B power off / convert (default) / typed
//   --party 1|2      a second copy of the creature on the bench (it switches in when the first
//                    is hurt or faints)               --rotate SECS  also switch every SECS when safe
//   --foes N         the trainer brings N copies of the enemy, one after another (default 1)
// Report: python3 tools/balance_report.py results.csv [--matrix] [--compare other.csv]

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <atomic>
#include <thread>
#include <vector>
#include <string>

#include "abilities.h"
#include "board.h"
#include "difficulty.h"
#include "run_state.h"
#include "settings.h"
#include "gen_roster.h"

settings_data g_settings;
int g_effective[setting_count];

namespace
{

struct rng
{
    uint32_t s;
    uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    int range(int n) { return int(next() % uint32_t(n)); }
};

int level_factor(int level) { return (2 * level) / 5 + 2; }

// a copy of the species table, so stats can be overridden (--type-only, --set)
species_info g_sp[gen::species_count];

// a copy of the type chart, so cells can be overridden (--chart). The board's own use of the chart
// (broken garbage never gives a type super effective on the enemy) still reads the real one.
int g_eff[ptype::count][ptype::count];

// what-if mechanics (not in the game): see main()
int g_def_grace = 0;   // overflow grace scales with your DEF against the enemy's ATK
int g_def_garbage = 0;   // garbage width scales with the enemy's ATK against your DEF
int g_avg_atk = 1, g_avg_def = 1;   // final forms' average ATK / DEF stat at the battle level
int g_def_period = 0;    // the enemy's attack interval scales with your DEF against its ATK
int g_chip = 0;        // every enemy attack also hits you for this % of what its garbage would on overflow

struct fighter
{
    int species;
    int level;
    const species_info& si() const { return g_sp[species]; }
    int atk() const { return stat_value(si().atk, level); }
    int def() const { return stat_value(si().def, level); }
    int max_hp() const { return ((2 * si().hp * level) / 100 + level + 10) * 3; }   // member_max_hp
    int foe_hp() const { return (2 * si().hp * level) / 100 + level + 10; }           // stat_max_hp(.., 1)
};

// battle::_topout_damage
int topout_damage(const pz::board_event& e, const fighter& p, const fighter& en)
{
    int atk = en.atk();
    int def = p.def();
    int lf = level_factor(en.level);
    int total = 0;

    for(int t = 0; t < ptype::count; ++t)
    {
        int n = e.counts[t];
        if(n == 0) continue;
        int d = (lf * 25 * n * atk * 100) / (def * 50);
        total += (d * g_eff[t][p.si().type]) / 100;
    }

    if(e.garbage)
    {
        int d = (lf * 25 * e.garbage * atk * 100) / (def * 50);
        d = (d * g_eff[en.si().type][p.si().type]) / 100;
        total += (d * 3) / 2;
    }

    total = (total / 100) * S(set_overflow_damage) / 100;
    if(S(set_overflow_damage) == 0) return 0;
    return total < 1 ? 1 : total;
}

struct bot_cfg
{
    int react = 10;        // frames to read the board and decide
    int travel = 4;        // frames per cell of cursor travel
    int convert = 1;       // 0: never use B; 1: when there is no useful swap; 2: also during clears
    int party = 1;         // 2: a second copy of the creature on the bench (switching traits)
    int rotate = 0;        // with a party of 2: switch out every N seconds when safe (0: only when hurt)
    int foes = 1;          // the trainer's creatures (copies of the enemy), one after another
    int sim_frames = 160;  // look-ahead cap per candidate
};

bool settled(const pz::board& b)
{
    for(int y = 0; y < pz::board::rows; ++y)
        for(int x = 0; x < pz::board::cols; ++x)
        {
            const pz::cell& c = b.at(x, y);
            if(c.kind == pz::cell_kind::block && c.state != pz::cell_state::idle) return false;
        }
    for(int i = 0; i < pz::board::max_pieces; ++i)
    {
        const pz::garbage_piece& p = b.piece(i);
        if(p.active && p.state != pz::gb_state::idle) return false;
    }
    return true;
}

bool clearing(const pz::board& b)
{
    for(int y = 0; y < pz::board::rows; ++y)
        for(int x = 0; x < pz::board::cols; ++x)
        {
            const pz::cell& c = b.at(x, y);
            if(c.kind == pz::cell_kind::block && c.state == pz::cell_state::clear) return true;
        }
    return false;
}

// stack shape: a human keeps the stack low and flat, so it can see moves and garbage lands low
int shape_penalty(const pz::board& b)
{
    int h[pz::board::cols];
    int highest = 0;
    for(int x = 0; x < pz::board::cols; ++x)
    {
        h[x] = 0;
        for(int y = 0; y < pz::board::rows; ++y)
        {
            if(b.at(x, y).kind != pz::cell_kind::empty)
            {
                h[x] = pz::board::rows - y;
                break;
            }
        }
        if(h[x] > highest) highest = h[x];
    }
    int bump = 0;
    for(int x = 0; x + 1 < pz::board::cols; ++x) bump += abs(h[x] - h[x + 1]);
    int top = highest - (pz::board::vis - 4);   // the danger zone
    return highest * 30 + bump * 12 + (top > 0 ? top * top * 80 : 0);
}

int garbage_cells(const pz::board& b)
{
    int n = 0;
    for(int y = 0; y < pz::board::rows; ++y)
        for(int x = 0; x < pz::board::cols; ++x)
            if(b.at(x, y).kind == pz::cell_kind::garbage) ++n;
    return n;
}

struct battle_sim
{
    fighter p;             // the creature out (a copy of party[active])
    fighter en;
    fighter party[2];
    int php[2] = { 0, 0 };
    int active = 0;
    int party_count = 1;
    ab::options ab_opt;
    ab::engine eng;
    bool revive_used = false;
    int gauge = 0;
    int period = 600;
    int switches = 0;
    int b_used = 0;
    int depth;
    node_kind kind;
    bot_cfg cfg;
    pz::board board;
    rng r;
    int unit = 1;          // hundredths: one neutral non-own-type block

    // results
    int frames = 0;
    int hp = 0;
    int enemy_hp = 0;
    int topouts = 0;
    int topout_blocks = 0;   // cells an overflow cleared: blocks / garbage
    int topout_garbage = 0;
    int topout_hp = 0;       // overflow damage taken (can exceed the HP left)
    int converted = 0;
    int dealt = 0;
    int garbage_drops = 0;
    int trace = 0;

    int block_value(int t) const   // relative worth of a block of type t, in neutral blocks x100
    {
        int v = g_eff[t][en.si().type];
        if(t == p.si().type) v = (v * 3) / 2;
        return v;
    }

    // value (x100, in neutral-block units) of letting this copy run until it settles
    int play_out(pz::board& b, int height_before)
    {
        int value = 0;
        int g0 = garbage_cells(b);
        int shape0 = shape_penalty(b);
        bool danger = height_before >= pz::board::vis - 3;
        pz::board_input idle;

        for(int f = 0; f < cfg.sim_frames; ++f)
        {
            b.update(idle);
            for(int i = 0; i < b.event_count(); ++i)
            {
                const pz::board_event& e = b.event(i);
                if(e.kind == pz::event_kind::match)
                {
                    int dmg = 0;
                    for(int t = 0; t < ptype::count; ++t) dmg += e.counts[t] * block_value(t);
                    if(e.total >= 4) dmg = (dmg * (100 + (e.total - 3) * 15)) / 100;
                    if(e.chain > 1) dmg = (dmg * (100 + (e.chain - 1) * 50)) / 100;
                    value += dmg;
                    if(danger) value += e.total * 300;
                }
                else if(e.kind == pz::event_kind::topout)
                {
                    value -= 5000;
                }
            }
            if(f > 6 && settled(b)) break;
        }

        int broken = g0 - garbage_cells(b);
        if(broken > 0) value += broken * 60;
        value += shape0 - shape_penalty(b);
        return value;
    }

    struct move { int value = 0; int x = 0; int y = 0; };

    move best_swap()
    {
        move m = search(board, false);
        if(m.value < 150)
        {
            // nothing much in one move: look for two-move setups (what a human does to break
            // garbage or line up a match)
            move m2 = search(board, true);
            if(m2.value > m.value) m = m2;
        }
        return m;
    }

    // quick value of the best immediate match one swap can make on a settled board (no look-ahead:
    // the matched blocks, plus garbage they touch)
    int best_static(const pz::board& b) const
    {
        constexpr int W = pz::board::cols;
        constexpr int H = pz::board::rows;
        int g[H][W];   // -1 empty / unusable, -2 garbage, else type
        for(int y = 0; y < H; ++y)
            for(int x = 0; x < W; ++x)
            {
                const pz::cell& c = b.at(x, y);
                g[y][x] = c.kind == pz::cell_kind::garbage ? -2 :
                          (c.kind == pz::cell_kind::block && c.state == pz::cell_state::idle) ? c.type : -1;
            }

        int best = 0;
        for(int y = pz::board::hid; y < H; ++y)
        {
            for(int x = 0; x < W - 1; ++x)
            {
                int a = g[y][x], c = g[y][x + 1];
                if(a == -2 || c == -2 || a == c || (a < 0 && c < 0)) continue;
                // a block moved over a hole would fall: skip those
                if((a >= 0 && y + 1 < H && g[y + 1][x + 1] == -1 && b.at(x + 1, y + 1).kind == pz::cell_kind::empty) ||
                   (c >= 0 && y + 1 < H && g[y + 1][x] == -1 && b.at(x, y + 1).kind == pz::cell_kind::empty)) continue;
                g[y][x] = c; g[y][x + 1] = a;

                bool hit[H][W] = {};
                int value = 0;
                for(int k = 0; k < 2; ++k)
                {
                    int px = x + k, t = g[y][px];
                    if(t < 0) continue;
                    int l = px, r = px, u = y, d = y;
                    while(l > 0 && g[y][l - 1] == t) --l;
                    while(r < W - 1 && g[y][r + 1] == t) ++r;
                    while(u > pz::board::hid && g[u - 1][px] == t) --u;
                    while(d < H - 1 && g[d + 1][px] == t) ++d;
                    if(r - l >= 2) for(int i = l; i <= r; ++i) hit[y][i] = true;
                    if(d - u >= 2) for(int i = u; i <= d; ++i) hit[i][px] = true;
                }
                for(int yy = 0; yy < H; ++yy)
                    for(int xx = 0; xx < W; ++xx)
                        if(hit[yy][xx])
                        {
                            value += block_value(g[yy][xx]);
                            if((yy > 0 && g[yy - 1][xx] == -2) || (xx > 0 && g[yy][xx - 1] == -2) ||
                               (xx < W - 1 && g[yy][xx + 1] == -2)) value += 120;
                        }
                if(value > best) best = value;

                g[y][x] = a; g[y][x + 1] = c;
            }
        }
        return best;
    }

    move search(const pz::board& b, bool two_moves)
    {
        move best;
        int height = b.stack_height();
        pz::board idle = b;
        int base = play_out(idle, height);   // moves are worth what they add over doing nothing

        for(int y = pz::board::hid; y < pz::board::rows; ++y)
        {
            for(int x = 0; x < pz::board::cols - 1; ++x)
            {
                const pz::cell& a = b.at(x, y);
                const pz::cell& c = b.at(x + 1, y);
                if(a.kind == pz::cell_kind::garbage || c.kind == pz::cell_kind::garbage) continue;
                if(a.kind == c.kind && (a.kind == pz::cell_kind::empty || a.type == c.type)) continue;
                if((a.kind == pz::cell_kind::block && a.state != pz::cell_state::idle) ||
                   (c.kind == pz::cell_kind::block && c.state != pz::cell_state::idle)) continue;

                pz::board copy = b;
                copy.debug_set_cursor(x, y);
                pz::board_input in;
                in.swap = true;
                copy.update(in);
                int v = play_out(copy, height) - base;

                if(two_moves)
                {
                    int next = best_static(copy);
                    if(next > 0) v += (next * 7) / 10;
                }

                // a small pull toward nearby moves (less cursor travel)
                int travel = abs(x - b.cursor_x()) + abs(y - b.cursor_y());
                v -= travel * 2;

                if(v > best.value)
                {
                    best.value = v;
                    best.x = x;
                    best.y = y;
                }
            }
        }

        return best;
    }

    // B power: the best spot for the conversion (immediate matches plus the better blocks left behind)
    move best_convert()
    {
        move best;
        best.value = -1;
        int own = p.si().type;
        int height = board.stack_height();
        pz::board idle = board;
        int base = play_out(idle, height);

        for(int y = pz::board::hid; y < pz::board::rows; ++y)
        {
            for(int x = 0; x < pz::board::cols - 1; ++x)
            {
                int gain = 0;
                int n = 0;
                for(int k = 0; k < 2; ++k)
                {
                    const pz::cell& c = board.at(x + k, y);
                    if(c.kind == pz::cell_kind::block && c.state == pz::cell_state::idle && c.type != own)
                    {
                        gain += block_value(own) - block_value(c.type);
                        ++n;
                    }
                }
                if(n == 0) continue;

                pz::board copy = board;
                copy.debug_set_cursor(x, y);
                copy.convert_cursor(own);
                int v = play_out(copy, height) - base + gain / 2;
                if(v < 0) v = 0;
                if(v > best.value)
                {
                    best.value = v;
                    best.x = x;
                    best.y = y;
                }
            }
        }

        return best;
    }

    void set_weights()
    {
        // battle::_update_weights
        int at = p.si().type;
        for(int t = 0; t < ptype::count; ++t)
            board.weights[t] = g_eff[t][at] > 100 ? S(set_weak_weight) : 10;
        board.weights[at] = S(set_active_weight);
        board.active_type = at;
    }

    ab::fighter ab_fighter(const fighter& f, int* hp_ptr, bool foe) const
    {
        ab::fighter a;
        a.species = f.species;
        a.type = f.si().type;
        a.level = f.level;
        a.atk = f.atk();
        a.def = f.def();
        a.max_hp = foe ? f.foe_hp() : f.max_hp();
        a.hp = hp_ptr;
        return a;
    }

    int switch_need() const
    {
        int need = 150 - p.si().spd;
        if(need < 30) need = 30;
        need = (need * S(set_switch_time)) / 100;
        return eng.switch_need(need < 1 ? 1 : need);
    }

    void do_switch(int to)
    {
        active = to;
        p = party[to];
        set_weights();
        eng.switch_in(to);
        ++switches;
    }

    // B power: should the bot start charging now? (typed powers have their own moments)
    bool want_b(int power, bool danger, int height, bool idle_board) const
    {
        switch(power)
        {
        // never while in danger: holding B locks the board (a human lets go there too)
        case ab::power_bulwark:  return height >= pz::board::vis - 5 && ! danger;
        case ab::power_counter:  return gauge * 2 > period && ! danger;
        case ab::power_foresight: return (gauge * 10 > period * 6 || height >= pz::board::vis - 5) && ! danger;
        case ab::power_charm:    return (gauge * 10 > period * 7 || php[active] * 2 < p.max_hp()) && ! danger;
        case ab::power_tide:     return garbage_cells(board) >= 6 && ! danger;
        case ab::power_shadow_steal: return garbage_cells(board) >= 6 && ! danger;
        case ab::power_overcharge: return clearing(board) && board.chain_count() > 1;
        case ab::power_roar:
        {
            int n = 0;
            for(int y = pz::board::hid; y < pz::board::rows; ++y)
                for(int x = 0; x < pz::board::cols; ++x)
                {
                    const pz::cell& c = board.at(x, y);
                    if(c.kind == pz::cell_kind::block && c.state == pz::cell_state::idle && c.type == p.si().type) ++n;
                }
            return n >= 5 && ! danger;
        }
        case ab::power_mimic:
        {
            int copied = ab::power_of_type(en.si().type);
            return want_b(copied == ab::power_mimic ? ab::power_graft : copied, danger, height, idle_board);
        }
        default:   // graft, scorch, convert: when there is nothing better to do
            return idle_board && ! danger;
        }
    }

    void run(uint32_t seed)
    {
        r.s = seed * 2654435761u + 12345u;
        if(! r.s) r.s = 1;

        p = party[0];
        party_count = cfg.party;
        for(int i = 0; i < party_count; ++i) php[i] = party[i].max_hp();
        active = 0;

        // battle::_setup
        set_weights();
        board.max_distinct = g_run.max_distinct(depth);
        board.rise_rate = S(set_rise_base) + (S(set_rise_per_floor) > 0 ? depth / S(set_rise_per_floor) : 0);
        if(board.rise_rate > S(set_rise_max)) board.rise_rate = S(set_rise_max);
        board.grace_frames = S(set_grace) * 6;
        if(g_def_grace)
        {
            // what-if: a sturdier creature holds a full stack longer
            int ratio = (100 * p.def()) / en.atk();
            if(ratio < 60) ratio = 60;
            if(ratio > 180) ratio = 180;
            board.grace_frames = (board.grace_frames * ratio) / 100;
        }
        board.stop_percent = S(set_stop_time);
        board.raise_speed = S(set_manual_raise);
        board.garbage_type_weight = S(set_garbage_type_weight);
        board.garbage_colorless_weight = S(set_garbage_colorless_weight);
        board.garbage_type = en.si().type;
        board.init(r.next(), S(set_start_blocks));

        ab_opt.seed = r.next();
        ab_opt.elite_or_boss = kind != node_kind::battle;
        ab::fighter members[2];
        for(int i = 0; i < party_count; ++i) members[i] = ab_fighter(party[i], &php[i], false);
        eng.begin(ab_opt, &board, members, party_count, 0);

        // battle::_load_enemy (each foe is a fresh copy of the enemy creature)
        int hp_tenths = kind == node_kind::boss ? 28 : kind == node_kind::elite ? 30 : 40;
        int foe_max = (en.foe_hp() * hp_tenths * S(set_enemy_hp)) / 1000;
        if(foe_max < 1) foe_max = 1;
        int foe_index = 0;
        enemy_hp = foe_max;
        int base_period = (60 * (11 - en.si().spd / 20) * S(set_attack_delay)) / 100 - depth * S(set_attack_per_floor);
        if(kind == node_kind::elite) base_period = (base_period * 4) / 5;
        else if(kind == node_kind::boss) base_period = (base_period * 7) / 10;
        if(base_period < S(set_attack_min) * 60) base_period = S(set_attack_min) * 60;
        if(g_def_period)
        {
            int ratio = (100 * p.def() * g_avg_atk) / (en.atk() * g_avg_def);
            if(ratio < 75) ratio = 75;
            if(ratio > 150) ratio = 150;
            base_period = (base_period * ratio) / 100;
        }
        auto load_foe = [&]() {
            gauge = 0;
            ab::fighter foe = ab_fighter(en, &enemy_hp, true);
            foe.max_hp = foe_max;
            period = eng.set_enemy(foe, &gauge, base_period);
        };
        load_foe();

        int convert_pct = S(set_convert_time);
        int drop_timer[8];
        int drop_w[8], drop_h[8];
        int drops = 0;
        int speedup = 0;

        int wait = cfg.react;     // frames until the bot's next decision
        bool pending = false;     // a swap is on its way
        move target;
        int target_offset = 0;
        bool charging = false;
        int charge = 0;
        bool raising = false;
        int switch_charge = -1;   // >= 0: holding L/R
        int since_switch = 0;

        const int max_frames = 60 * 60 * 6;

        for(frames = 0; frames < max_frames; ++frames)
        {
            pz::board_input in;
            ++since_switch;

            // ---- bot
            int height = board.stack_height();
            bool danger = height >= pz::board::vis - 2 || board.blocked();
            int power = eng.b_power();

            // switching (party of 2): when hurt, or on a rotation when safe
            int other = 1 - active;
            if(switch_charge < 0 && party_count == 2 && php[other] > 0 && ! charging && ! pending)
            {
                bool hurt = php[active] * 10 < p.max_hp() * 3 && php[other] > php[active];
                bool rotate = cfg.rotate && since_switch >= cfg.rotate * 60 && ! danger && ! clearing(board) &&
                              php[other] * 10 >= party[other].max_hp() * 4;
                if(hurt || rotate) switch_charge = 0;
            }
            if(switch_charge >= 0)
            {
                in.locked = true;
                if(++switch_charge >= 10 + switch_need())
                {
                    switch_charge = -1;
                    since_switch = 0;
                    do_switch(other);
                    wait = cfg.react;
                }
            }

            if(charging)
            {
                if(charge < (switch_need() * convert_pct) / 100) ++charge;
                if(charge >= (switch_need() * convert_pct) / 100)
                {
                    bool fire = true;
                    if(power == ab::power_convert)
                    {
                        move m = best_convert();
                        fire = m.value >= 0;
                        if(fire) board.debug_set_cursor(m.x, m.y);
                    }
                    if(fire && eng.fire_b())
                    {
                        ++b_used;
                        if(power == ab::power_convert) converted += 2;
                    }
                    // fired, or nothing to do with it right now: let go of B
                    charging = false;
                    charge = 0;
                    wait = cfg.react;
                }
            }

            if(switch_charge < 0 && --wait <= 0)
            {
                if(pending)
                {
                    // the cursor has arrived: swap (unless the blocks got busy meanwhile)
                    pending = false;
                    if(board.rise_offset() < target_offset && target.y > pz::board::hid) --target.y;   // a row came in
                    board.debug_set_cursor(target.x, target.y);
                    const pz::cell& a = board.at(target.x, target.y);
                    const pz::cell& c = board.at(target.x + 1, target.y);
                    bool ok = a.kind != pz::cell_kind::garbage && c.kind != pz::cell_kind::garbage &&
                              (a.kind != pz::cell_kind::block || a.state == pz::cell_state::idle) &&
                              (c.kind != pz::cell_kind::block || c.state == pz::cell_state::idle);
                    if(ok)
                    {
                        in.swap = true;
                        wait = cfg.react;
                    }
                    else
                    {
                        wait = 1;
                    }
                }
                else
                {
                    move m = best_swap();
                    if(trace) fprintf(stderr, "  [f%d best %d at %d,%d]\n", frames, m.value, m.x, m.y);
                    // a charging bot only lets go for something worth it, or to defend
                    int bar = charging ? 250 : 1;
                    if(m.value >= bar || (charging && danger && m.value > 0))
                    {
                        charging = false;
                        charge = 0;
                        target = m;
                        target_offset = board.rise_offset();
                        pending = true;
                        int travel = abs(m.x - board.cursor_x()) + abs(m.y - board.cursor_y());
                        wait = travel * cfg.travel + 1;
                        board.debug_set_cursor(m.x, m.y);   // (where the cursor ends up)
                    }
                    else
                    {
                        if(! charging && cfg.convert && eng.b_enabled() && want_b(power, danger, height, true))
                        {
                            charging = true;
                            charge = 0;
                        }
                        wait = cfg.react;
                    }

                    raising = m.value <= 0 && height < pz::board::vis - 3;
                }
            }

            // powers that want a moment rather than an idle board start charging as soon as it comes
            if(cfg.convert && eng.b_enabled() && ! charging && ! pending && switch_charge < 0 && power != ab::power_convert &&
               power != ab::power_graft && power != ab::power_scorch && power != ab::power_roar &&
               want_b(power, danger, height, false))
            {
                charging = true;
                charge = 0;
            }

            if(cfg.convert >= 2 && eng.b_enabled() && ! charging && ! pending && switch_charge < 0 && clearing(board) && ! danger)
            {
                charging = true;
                charge = 0;
            }

            in.raise = raising && height < pz::board::vis - 3 && switch_charge < 0;
            in.locked = in.locked || charging;
            if(pending) in.swap = false;

            // ---- battle::run: ramp, enemy, board
            if(++speedup >= 60 * S(set_rise_ramp_secs))
            {
                speedup = 0;
                board.rise_rate += S(set_rise_ramp);
                if(board.rise_rate > S(set_rise_max)) board.rise_rate = S(set_rise_max);
            }

            if(! eng.gauge_frozen() && ++gauge >= period)
            {
                gauge = 0;
                int extra = depth / S(set_garbage_width_floors);
                if(extra > 3) extra = 3;
                int w = 3 + r.range(1 + extra);
                int h = 1;
                if(depth + 1 >= S(set_garbage_tall_floor) && r.range(100) < S(set_garbage_tall_chance)) h = 2;
                if(kind == node_kind::elite || kind == node_kind::boss)
                {
                    if(r.range(3) == 0)
                    {
                        w = 6;
                        h = 2 + (kind == node_kind::boss ? r.range(2) : 0);
                    }
                }
                if(g_def_garbage)
                {
                    // centred on the roster: an average DEF facing an average ATK keeps the usual width
                    w = (w * en.atk() * g_avg_def + (p.def() * g_avg_atk) / 2) / (p.def() * g_avg_atk);
                    if(w < 2) w = 2;
                }
                if(w > 6) w = 6;
                if(eng.on_enemy_attack(w, h))
                {
                    if(g_chip)
                    {
                        pz::board_event e = {};
                        e.garbage = w * h;
                        php[active] -= (topout_damage(e, p, en) * g_chip) / 100;
                    }
                    if(drops < 8)
                    {
                        drop_timer[drops] = 30;   // the attack's flight
                        drop_w[drops] = w;
                        drop_h[drops] = h;
                        ++drops;
                    }
                    ++garbage_drops;
                }
            }

            for(int i = 0; i < drops; )
            {
                if(--drop_timer[i] <= 0)
                {
                    board.queue_garbage(drop_w[i], drop_h[i]);
                    drop_timer[i] = drop_timer[drops - 1];
                    drop_w[i] = drop_w[drops - 1];
                    drop_h[i] = drop_h[drops - 1];
                    --drops;
                }
                else
                {
                    ++i;
                }
            }

            board.update(in);

            for(int i = 0; i < board.event_count(); ++i)
            {
                const pz::board_event& e = board.event(i);
                if(e.kind == pz::event_kind::match)
                {
                    if(enemy_hp <= 0) continue;
                    int d = eng.attack_damage(e);
                    enemy_hp -= d;
                    dealt += d;
                    int push = 0;
                    if(e.total >= 4) push += e.total * 12;
                    if(e.chain > 1) push += e.chain * 50;
                    gauge -= push;
                    if(gauge < 0) gauge = 0;
                    eng.on_match(e);
                }
                else if(e.kind == pz::event_kind::chain_end)
                {
                    eng.on_chain_end(e.chain);
                }
                else if(e.kind == pz::event_kind::garbage_break)
                {
                    eng.on_garbage_break(e.total);
                }
                else if(e.kind == pz::event_kind::topout)
                {
                    int d = eng.overflow_damage(e);
                    php[active] -= d;
                    ++topouts;
                    topout_blocks += e.total - e.garbage;
                    topout_garbage += e.garbage;
                    topout_hp += d;
                }
            }

            eng.update();
            int bonus = eng.take_bonus_damage();
            if(bonus > 0 && enemy_hp > 0)
            {
                enemy_hp -= bonus;
                dealt += bonus;
            }
            while(eng.pop_toast()) {}

            if(trace && frames % trace == 0)
            {
                fprintf(stderr, "f%d hp %d ehp %d h %d raise %d charge %d pend %d gauge %d/%d rise %d off %d blk %d dng %d\n",
                        frames, php[active], enemy_hp, height, int(in.raise), charging ? charge : -1, int(pending),
                        gauge, period, board.rise_rate, board.rise_offset(), int(board.blocked()), board.danger_timer());
                for(int y = pz::board::hid - 2; y < pz::board::rows; ++y)
                {
                    char line[16];
                    for(int x = 0; x < pz::board::cols; ++x)
                    {
                        const pz::cell& c = board.at(x, y);
                        line[x] = c.kind == pz::cell_kind::empty ? '.' : c.kind == pz::cell_kind::garbage ? '#' :
                                  char((c.state == pz::cell_state::idle ? 'a' : 'A') + c.type);
                    }
                    line[pz::board::cols] = 0;
                    fprintf(stderr, "   %s%s\n", line, y == pz::board::hid - 1 ? "  --" : "");
                }
            }

            if(enemy_hp <= 0)
            {
                if(eng.on_enemy_ko() && p.level < 60)
                {
                    // Flurry's one-hit knockout
                    int old_max = p.max_hp();
                    ++party[active].level;
                    p = party[active];
                    php[active] += p.max_hp() - old_max;
                    eng.set_member(active, ab_fighter(p, &php[active], false));
                }
                if(++foe_index >= cfg.foes) break;
                enemy_hp = foe_max;
                drops = 0;
                charging = false;
                charge = 0;
                load_foe();
            }

            if(php[active] <= 0 && ! eng.try_revive(active, revive_used))
            {
                php[active] = 0;
                if(party_count == 2 && php[1 - active] > 0)
                {
                    switch_charge = -1;
                    charging = false;
                    charge = 0;
                    pending = false;
                    do_switch(1 - active);
                    since_switch = 0;
                }
                else
                {
                    break;
                }
            }
        }

        // results over the whole party and every foe
        hp = 0;
        for(int i = 0; i < party_count; ++i) hp += php[i] > 0 ? php[i] : 0;
        if(enemy_hp < 0) enemy_hp = 0;
        enemy_hp += (cfg.foes - 1 - (foe_index < cfg.foes ? foe_index : cfg.foes - 1)) * foe_max;
    }
};

}

int main(int argc, char** argv)
{
    // options
    int depth = 16;
    int seeds = 6;
    int threads = 4;
    int level_override = 0;
    int stage_min = 0;        // 0: final forms only (no further evolution); N: every species of stage >= N
    node_kind kind = node_kind::battle;
    bot_cfg cfg;
    bool type_only = false;
    int traits = 0;           // line traits (the game's default is on; the simulator's is off)
    int impact = 100;
    int bmode = ab::b_convert;
    int trace = 0;            // print every N frames of the first battle (stderr)   // every species gets the same stats: isolates the type chart

    for(int i = 1; i < argc; ++i)
    {
        std::string a = argv[i];
        auto val = [&]() { return i + 1 < argc ? atoi(argv[++i]) : 0; };
        if(a == "--depth") depth = val();
        else if(a == "--seeds") seeds = val();
        else if(a == "--threads") threads = val();
        else if(a == "--level") level_override = val();
        else if(a == "--react") cfg.react = val();
        else if(a == "--travel") cfg.travel = val();
        else if(a == "--convert") cfg.convert = val();
        else if(a == "--elite") kind = node_kind::elite;
        else if(a == "--boss") kind = node_kind::boss;
        else if(a == "--type-only") type_only = true;
        else if(a == "--trace") { trace = val(); threads = 1; }
        else if(a == "--stage") stage_min = val();
        else if(a == "--chart" || a == "--stats") ++i;      // handled below
        else if(a == "--convert-limit") ++i;                 // handled below
        else if(a == "--def-grace") g_def_grace = 1;
        else if(a == "--def-garbage") g_def_garbage = 1;
        else if(a == "--def-period") g_def_period = 1;
        else if(a == "--chip") g_chip = val();
        else if(a == "--traits") traits = val();
        else if(a == "--impact") impact = val();
        else if(a == "--bmode") bmode = val();
        else if(a == "--party") cfg.party = val() >= 2 ? 2 : 1;
        else if(a == "--rotate") cfg.rotate = val();
        else if(a == "--foes") { cfg.foes = val(); if(cfg.foes < 1) cfg.foes = 1; }
        else { fprintf(stderr, "unknown option %s\n", a.c_str()); return 1; }
    }

    int stored[setting_count];
    for(int i = 0; i < setting_count; ++i) stored[i] = setting_defs[i].def;
    for(int i = 1; i + 1 < argc; ++i)
        if(! strcmp(argv[i], "--convert-limit")) stored[set_convert_limit] = atoi(argv[i + 1]);
    difficulty_apply(stored, g_effective);

    for(int s = 0; s < gen::species_count; ++s) g_sp[s] = gen::species[s];
    for(int a = 0; a < ptype::count; ++a)
        for(int b = 0; b < ptype::count; ++b)
            g_eff[a][b] = type_effectiveness[a][b];

    // second pass for the overrides (they need the tables above)
    for(int i = 1; i < argc; ++i)
    {
        std::string a = argv[i];
        auto type_of = [](const char* name) {
            for(int t = 0; t < ptype::count; ++t)
                if(! strncasecmp(name, type_names[t], 3)) return t;
            fprintf(stderr, "unknown type %s\n", name);
            exit(1);
        };
        if(a == "--chart" && i + 1 < argc)
        {
            // --chart ATTACKER,DEFENDER,PERCENT   e.g. --chart lig,dra,100
            char at[16], df[16];
            int v;
            if(sscanf(argv[i + 1], "%15[^,],%15[^,],%d", at, df, &v) != 3) { fprintf(stderr, "bad --chart\n"); return 1; }
            g_eff[type_of(at)][type_of(df)] = v;
        }
        else if(a == "--stats" && i + 1 < argc)
        {
            // --stats NAME,HP,ATK,DEF,SPD
            char name[32];
            int hp, atk, def, spd;
            if(sscanf(argv[i + 1], "%31[^,],%d,%d,%d,%d", name, &hp, &atk, &def, &spd) != 5) { fprintf(stderr, "bad --stats\n"); return 1; }
            bool found = false;
            for(int s = 0; s < gen::species_count; ++s)
                if(! strcasecmp(g_sp[s].name, name)) { g_sp[s].hp = hp; g_sp[s].atk = atk; g_sp[s].def = def; g_sp[s].spd = spd; found = true; }
            if(! found) { fprintf(stderr, "unknown species %s\n", name); return 1; }
        }
    }

    std::vector<int> roster;
    for(int s = 0; s < gen::species_count; ++s)
    {
        const species_info& si = gen::species[s];
        bool final_form = si.evo[0] < 0;
        if(stage_min ? si.stage >= stage_min : final_form) roster.push_back(s);
    }

    if(type_only)
    {
        // one representative per type, all with the same middling stats
        std::vector<int> reps;
        for(int t = 0; t < ptype::count; ++t)
        {
            for(int s : roster)
                if(gen::species[s].type == t) { reps.push_back(s); break; }
        }
        for(int s : reps)
        {
            g_sp[s].hp = 85; g_sp[s].atk = 100; g_sp[s].def = 85; g_sp[s].spd = 85;
        }
        roster = reps;
    }

    int level = level_override ? level_override : g_run.enemy_level(depth, kind);
    {
        int sa = 0, sd = 0;
        for(int s : roster) { sa += stat_value(g_sp[s].atk, level); sd += stat_value(g_sp[s].def, level); }
        g_avg_atk = sa / int(roster.size());
        g_avg_def = sd / int(roster.size());
    }

    struct job { int a, b, seed; };
    std::vector<job> jobs;
    for(int a : roster)
        for(int b : roster)
            for(int s = 0; s < seeds; ++s)
                jobs.push_back({ a, b, s });

    struct row { int frames, hp, max_hp, topouts, converted, dealt, enemy_hp, drops, tb, tg, thp, b_used, switches; };
    std::vector<row> rows(jobs.size());
    std::atomic<int> next(0);

    auto worker = [&]() {
        while(true)
        {
            int j = next++;
            if(j >= int(jobs.size())) break;
            battle_sim* sim = new battle_sim();
            sim->party[0] = { jobs[j].a, level };
            sim->party[1] = { jobs[j].a, level };
            sim->ab_opt.b_mode = bmode;
            sim->ab_opt.b_limit = S(set_convert_limit) >= convert_unlimited ? -1 : S(set_convert_limit);
            sim->ab_opt.b_per_member = S(set_b_uses_per) != 0;
            sim->ab_opt.traits = traits != 0;
            sim->ab_opt.impact = impact;
            sim->ab_opt.player_damage = S(set_player_damage);
            sim->ab_opt.overflow_damage = S(set_overflow_damage);
            sim->ab_opt.chart = g_eff;
            sim->en = { jobs[j].b, level };
            sim->depth = depth;
            sim->kind = kind;
            sim->cfg = cfg;
            sim->trace = j == 0 ? trace : 0;
            sim->run(uint32_t(jobs[j].seed * 7919 + jobs[j].a * 104729 + jobs[j].b * 131));
            int max_hp = 0;
            for(int k = 0; k < sim->party_count; ++k) max_hp += sim->party[k].max_hp();
            rows[j] = { sim->frames, sim->hp, max_hp, sim->topouts, sim->converted, sim->dealt,
                        sim->enemy_hp, sim->garbage_drops, sim->topout_blocks, sim->topout_garbage, sim->topout_hp,
                        sim->b_used, sim->switches };
            delete sim;
            if(j % 200 == 0) fprintf(stderr, "%d / %d\r", j, int(jobs.size()));
        }
    };

    std::vector<std::thread> pool;
    for(int t = 0; t < threads; ++t) pool.emplace_back(worker);
    for(std::thread& t : pool) t.join();
    fprintf(stderr, "\n");

    printf("player,enemy,ptype,etype,seed,level,frames,hp_left,max_hp,topouts,converted,dealt,enemy_hp_left,garbage_drops,overflow_blocks,overflow_garbage,overflow_damage,b_used,switches\n");
    for(size_t j = 0; j < jobs.size(); ++j)
    {
        const row& r = rows[j];
        printf("%s,%s,%s,%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", gen::species[jobs[j].a].name, gen::species[jobs[j].b].name,
               type_names[gen::species[jobs[j].a].type], type_names[gen::species[jobs[j].b].type], jobs[j].seed, level,
               r.frames, r.hp, r.max_hp, r.topouts, r.converted, r.dealt, r.enemy_hp, r.drops, r.tb, r.tg, r.thp,
               r.b_used, r.switches);
    }

    return 0;
}
