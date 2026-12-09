#ifndef ABILITIES_H
#define ABILITIES_H

// Line traits and B powers (no Butano dependency: the balance simulator links this too).
//
// The battle owns the board, the HP numbers and the enemy's attack gauge; it calls the engine at
// fixed points (each match, chain end, broken garbage, overflow, switch, enemy attack, knockout)
// and asks it for the damage numbers. With traits off and the B power in convert mode, every
// number is exactly what the battle computed before abilities existed.
//
// Traits belong to evolution lines and grow with the stage: a first stage has half strength, a
// middle stage three quarters, a final form (including single-stage creatures) the full trait.
// The "Trait impact %" setting scales every trait on top of that.
//
// The B power is Convert: when the charge fills, the two blocks under the cursor become the
// active creature's type. Each type adds one small bonus to the same press (Overgrowth, Updraft, ...).

#include "board.h"
#include "game_types.h"

namespace ab
{

enum b_mode : int { b_off, b_convert };

// the type bonus of a convert, one per type (in type order)
enum power : int
{
    power_overgrowth,     // grass: one more block next to the pair
    power_updraft,        // fire: the party's SPD up
    power_wash_away,      // water: the lowest garbage breaks
    power_surge,          // lightning: double damage for a moment
    power_mind_shield,    // psychic: the next enemy attack is smaller
    power_warm_up,        // fighting: ATK up
    power_drain,          // darkness: damage the foe, heal as much
    power_plating,        // metal: DEF up
    power_blessing,       // fairy: the whole party heals
    power_dragons_might,  // dragon: the converted blocks are super effective on any foe
    power_adapt,          // colorless: converts to the type that hits the foe hardest
    power_count
};

// one creature in the fight, as the engine sees it (the battle fills these in)
struct fighter
{
    int species = -1;
    int type = 0;
    int level = 1;
    int atk = 1;        // stat values at this level
    int def = 1;
    int max_hp = 1;
    int* hp = nullptr;
    int hoard = 0;      // Hoard: ATK percent built up over the run
};

struct options
{
    int b_mode = b_convert;
    int b_limit = 1;            // B power uses per battle, -1: no limit
    bool b_per_member = true;   // each creature has its own uses (false: one pool for the party)
    bool traits = false;
    int impact = 100;           // trait impact %
    int player_damage = 100;    // "Your damage %"
    int overflow_damage = 100;  // "Overflow damage %"
    bool elite_or_boss = false;
    uint32_t seed = 1;
    const int (*chart)[ptype::count] = nullptr;   // type chart override (the balance simulator)
};

int tier_of(int species);                 // 1, 2 or 3 (final forms are 3)
int power_of_type(int type);
const char* trait_name(int trait_id);
const char* trait_desc(int trait_id, int tier);
const char* trait_detail(int trait_id);   // a few sentences for the Puzdex (full-strength numbers)
const char* power_name(int power_id);
const char* power_desc(int power_id);          // one line
const char* power_detail(int power_id);        // a sentence or two for the TypeDex

// extra heal after a won battle (percent of max HP), from Victory Bloom
int win_heal_bonus(int species, const options& o);

class engine
{
public:
    static constexpr int max_members = 6;
    static constexpr int gift_small = 900 * 100;    // Wind-Up Gift: 15 s out (at full strength) for +1 B use
    static constexpr int gift_big = 2400 * 100;     // 40 s for +2

    // A new battle. party points at the player's creatures (their hp pointers stay valid for the
    // whole battle); active is the one sent out first.
    void begin(const options& o, pz::board* board, const fighter* party, int party_count, int active);

    // A new enemy creature is out (the first one too). Returns its attack interval, adjusted.
    int set_enemy(const fighter& enemy, int* gauge, int period);

    // A member's numbers changed mid-battle (a level gained).
    void set_member(int index, const fighter& f);

    // The player switched (not the first send-out).
    void switch_in(int index);

    // Switch charge frames, given the usual ones.
    int switch_need(int base) const;

    // Damage of a match (the battle's formula plus traits). Call on_match after it.
    int attack_damage(const pz::board_event& e);
    void on_match(const pz::board_event& e);
    void on_chain_end(int chain);
    void on_garbage_break(int cells);   // cells: the size of the piece that broke

    // Damage an overflow does to the active creature (shields, guards and the like applied; a
    // guard's share is taken from its HP here).
    int overflow_damage(const pz::board_event& e);

    // The overflow damage before shields and traits, for the danger warning (no side effects).
    int overflow_preview(const pz::board_event& e) const;

    // The enemy's attack is launching: returns false if it is cancelled; may narrow it.
    bool on_enemy_attack(int& w, int& h);

    // The enemy creature was knocked out by the active creature. Returns true if the active
    // creature gains a level (the battle applies it).
    bool on_enemy_ko();

    // A creature is fainting: true if it is revived (hp already set). revive_used is the run's
    // once-per-run flag.
    bool try_revive(int index, bool& revive_used);

    // Once per frame while the board runs.
    void update();
    bool gauge_frozen() const { return _freeze > 0; }

    // B power
    int b_uses_left() const { return _pool(); }   // the active creature's (or the party's) uses, -1: no limit
    bool b_enabled() const { return _o.b_mode != b_off && _pool() != 0; }
    int b_power() const;                        // the active creature's convert bonus (power_of_type)
    int convert_type() const;                   // the type a convert turns blocks into now
    bool fire_b();                              // true if it did something (a use is spent)

    // ability damage dealt straight to the enemy since the last call (thundercloud, counter)
    int take_bonus_damage() { int d = _bonus_damage; _bonus_damage = 0; return d; }

    // the active creature's battle stat boosts, in percent (for the battle HUD)
    int atk_boost() const { return _state[_active].atk_pct + _state[_active].hoard + _state[_active].b_atk; }
    int def_boost() const { return _state[_active].def_pct; }

    // Type matchups as the traits bend them (percent, 200 super effective, 50 resisted). Everything that
    // shows or uses a matchup in battle asks here, so traits that change matchups (Mirror Mind,
    // Masquerade, Chromeoflage, ...) are seen on the board, in messages and in the matchup panel.
    int attack_eff(int block_type) const;          // the player's blocks against the enemy out
    int defend_eff(int attacking_type) const;      // blocks or garbage of a type against the player's creature
    int matchup_version() const { return _matchup_version; }   // changes whenever a matchup changes
    int dynamic_type() const { return _dyn_type; }             // Chromeoflage's chosen type, -1: none

    // Hoard: ATK percent a member adds to its run bonus after a won battle
    int hoard_gain(int index) const;

    // short messages for the battle to show (static strings)
    const char* pop_toast();

private:
    struct member_state
    {
        int atk_pct = 0;
        int def_pct = 0;
        bool been_out = false;
        bool shell_used = false;
        bool dead_weight_used = false;
        int quick_timer = 0;
        int hoard = 0;
        int b_atk = 0;      // Warm-Up: ATK percent from converts
        int b_def = 0;      // Plating: DEF percent from converts
    };

    options _o;
    pz::board* _board = nullptr;
    fighter _party[max_members];
    member_state _state[max_members];
    int _count = 0;
    int _active = 0;
    fighter _enemy;
    int* _gauge = nullptr;
    int _period = 1;
    int _uses[max_members] = {};   // per creature, or [0] for the party pool
    int _stolen = 0;
    bool _delay_next = false;
    int _foresight = 0;   // Precognition: dodges an attack when it reaches 100
    int _rod = 0;         // Lightning Rod: a B use when it reaches 100
    int _scavenge = 0;    // Scavenge: likewise
    int _earned = 0;      // B uses earned by Lightning Rod and Scavenge this battle
    int _ember_bonus = 0; // Ember Dust: damage bonus of the next match
    int _gift_timer = 0;  // Wind-Up Gift: time out this stint (x100 at full strength)
    bool _stance = false; // Counter Stance: the next match hits harder
    int _ascend_timer = 0;
    int _regen_timer = 0;
    int _company_timer = 0;
    int _slow = 0;        // Tortoise Time
    bool _meteor_used = false;
    int _dyn_type = -1;   // Chromeoflage
    int _matchup_version = 0;
    int _fired[max_members] = {};
    int _overcharge = 0;
    int _freeze = 0;
    int _spd_pct = 0;     // Updraft: the party's SPD bonus, percent
    bool _shrink_next = false;   // Mind Shield: the next enemy attack is smaller
    int _cloud = 0;
    int _bonus_damage = 0;
    int _sequence = 0;
    int _first_sequence = -1;
    bool _one_go = true;
    uint32_t _rng = 1;
    const char* _toasts[4] = {};
    int _toast_count = 0;

    const fighter& _p() const { return _party[_active]; }
    int _trait(int i) const;
    int _tier(int i) const;
    bool _has(int trait_id) const { return _trait(_active) == trait_id; }
    int _eff(int value, int i) const;   // value scaled by tier and impact
    int _rand(int n);
    int& _pool() { return _uses[_o.b_per_member ? _active : 0]; }
    int _pool() const { return _uses[_o.b_per_member ? _active : 0]; }
    int _chart(int a, int d) const { return _o.chart ? _o.chart[a][d] : type_effectiveness[a][d]; }
    void _toast(const char* text);
    void _heal(int i, int tenths_of_percent);
    void _apply_active();
    int _raw_damage(const pz::board_event& e, int atk_pct) const;
    bool _near_top() const;
    void _reset_dynamic();
    void _earn_use(int& meter, int step, const char* text);
    int _blocks_damage(int blocks) const;
    void _convert_bonus(int power_id, int own);
};

}

#endif
