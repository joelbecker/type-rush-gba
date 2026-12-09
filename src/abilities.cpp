#include "abilities.h"

#include "gen_roster.h"

namespace ab
{

namespace
{
    const char* const trait_names[trait::count] = {
        "-", "Soothing Bloom", "Overgrowth", "Victory Bloom", "Worthy Foe", "Quick Draw", "Will-o'-Wisp",
        "Downpour", "Shell Up", "Ahead of Storm", "Capacitor", "Thundercloud", "Precognition", "Phase",
        "Tough Training", "Flurry", "Predator", "Light Fingers", "Self-Assembly", "Loyal Guard", "Wind Chime",
        "Healing Light", "Mischief", "Storm Wings", "Tailwind", "Dead Weight",
        "Bloom Blades", "Digest", "Tempered", "Ember Dust", "Riptide", "Regenerate", "Lightning Rod", "Live Wire", "Tortoise Time", "Mirror Mind", "Counter Stance", "Stand Firm", "Scavenge", "Masquerade", "Petrify", "Heavy Lift", "Iron Quills", "Ascend", "Moonlit Grace", "Hoard", "Bastion", "Meteor", "Good Company", "Chromeoflage", "Wind-Up Gift" };

    const char* const trait_descs[trait::count] = {
        "",
        "4+ combos push enemy attacks back",
        "Your matches spread your type",
        "Heals extra after each win",
        "More damage to elites and bosses",
        "Fast switch-in, a burst after it",
        "Garbage may break into your type",
        "Big clears turn blocks your type",
        "First overflow in a battle halved",
        "Extra damage before attacks build",
        "Extra B power uses",
        "Combos charge a lightning strike",
        "Dodges every 4th enemy attack",
        "Garbage may break two rows at once",
        "Clearing the foe's type: ATK up",
        "Chains raise ATK for the battle",
        "Hits harder on foes under half HP",
        "KOs steal B uses, delay next foe",
        "Breaking garbage: ATK and DEF up",
        "Once sent out, shares overflow hits",
        "Overflows hurt less",
        "Chains heal",
        "Resisted blocks hit harder",
        "Water, Lightning hit 1 stage harder",
        "Each switch-in raises ATK",
        "Softer overflows, survives a lethal",
        "Matches of 4+ blocks deal +50%",
        "Breaking garbage heals it",
        "Overflows it takes raise its ATK",
        "Switching out: next match +50%",
        "Switching in pushes attacks back",
        "Slowly recovers HP in battle",
        "Every 3rd enemy attack: +1 B use",
        "Matches near the top deal +50%",
        "Enemy attacks come 10% slower",
        "Foe's own type is super effective",
        "After an overflow: next match +50%",
        "Above 75% HP: overflows halved",
        "Breaking garbage earns B uses",
        "The foe's own type is resisted",
        "Chains freeze enemy attacks",
        "Breaking garbage hits the foe",
        "Overflows also hurt the foe",
        "Heals on switch-in, shield at first",
        "Chains heal the whole party",
        "Unspent B uses: ATK up for the run",
        "Overflows it takes raise its DEF",
        "Once a battle, a x3 chain: meteor!",
        "Heals the bench while it's out",
        "Nothing is super effective on it",
        "Winds up a gift of B uses to pass on" };

    const char* const trait_details[trait::count] = {
        "",
        "Matches of 4+ blocks push the enemy's next attack back by half a second per block. Final form: they also heal it 2%.",
        "When it matches its own type, there is a 45% chance that a block touching its type turns into its type too.",
        "After every won battle it heals an extra 15% of its max HP, on top of the usual heal.",
        "Deals +25% damage to elite and boss creatures. Ordinary foes don't stir it.",
        "Switches in twice as fast. For 5 seconds after it comes out, its matches deal +20% damage.",
        "While it is out, each cell of broken garbage has a 50% chance to become a block of its type.",
        "Clearing 4+ blocks at once (6+ at stage 1, 5+ at stage 2) turns 3 blocks on the bottom row into its type.",
        "The first overflow it takes in each battle does half damage.",
        "While the enemy's attack gauge is under half full, its matches deal +30% damage. Strike early!",
        "The first time it comes out in a battle it brings extra B uses: +1, or +2 in its final form.",
        "Every block cleared in a combo or chain charges its cloud. At 12 blocks, lightning strikes the foe for the damage of 8 of its blocks.",
        "It sees attacks coming: every 4th enemy attack is dodged entirely while it is out.",
        "When garbage breaks, it may break a second row at once (always, at full power).",
        "Clearing blocks of a type it is weak to, or the foe's own type, raises its ATK 15% for the battle (up to +50%).",
        "Each chain raises its ATK 10% for the battle (up to +60%). Final form: knocking out a foe in one combo or chain gains a level.",
        "Deals +60% damage to foes that are below half HP. It smells weakness.",
        "Knocking out a foe steals a B use (up to 3 a battle), and the next foe's first attack comes late.",
        "Every time garbage breaks, its ATK and DEF rise 8% for the battle (up to +40% each).",
        "Once it has been out in a battle, it guards from the bench: it takes half of every overflow aimed at the creature out, and braces to take less.",
        "Its chime gives warning: overflows do 30% less damage while it is out.",
        "Each chain heals it 2% per link. Final form: once a run, a fainting party member is revived with 25% HP.",
        "Blocks the foe resists hit it as hard as neutral blocks while it is out.",
        "It commands the storm: while it is out, water and lightning blocks hit one stage harder. Resisted becomes neutral, neutral becomes super effective.",
        "Every time it switches in, its ATK rises 15% for the battle (up to +60%). Keep it moving.",
        "Overflows do 20% less damage. Once a battle, a hit that would knock it out leaves it at 1 HP instead.",
        "Matches of 4 or more blocks deal +50% damage.",
        "It eats garbage: every time garbage breaks, it heals 2% of its max HP.",
        "Every overflow it takes hardens it: ATK rises 15% for the battle (up to +60%).",
        "When it switches out, it leaves embers behind: the next match after the switch deals +50% damage.",
        "It rides in on a wave: switching it in pushes the enemy's attack back by a quarter of its interval.",
        "It slowly regrows while it is out: 1% of its max HP every 3 seconds.",
        "It draws the foe's attacks: every 3rd enemy attack earns a B use (up to 2 earned uses a battle).",
        "Living on the edge: while the top 3 rows of your stack hold blocks, its matches deal +50% damage.",
        "Time slows around it: the enemy's attack gauge fills 10% slower while it is out.",
        "It turns the foe's power back on it: blocks of the foe's own type are super effective against it.",
        "After it takes an overflow, its next match deals +50% damage.",
        "While its HP is above 75%, overflows do half damage.",
        "It picks through the rubble: every 4th garbage break earns a B use (up to 2 earned uses a battle).",
        "Wearing the foe's own face: blocks of the foe's type are resisted, doing 20% less damage to it.",
        "Its gaze turns time to stone: every chain freezes the enemy's attack gauge for 1.5 seconds.",
        "It hurls garbage at the foe: every garbage break deals damage of half its cells as blocks of its type.",
        "Hitting it hurts: every overflow it takes also strikes the foe for the damage of 4 blocks.",
        "The first time it comes out in a battle, overflows can't hurt it for 5 seconds. Every switch-in heals it 5%.",
        "Chains heal the whole party, more for longer chains: 1% for x2, 3% for x3, 6% for x4 and so on.",
        "Each B use left unspent after a battle adds 3% ATK for the rest of the run (up to +30%). Fainting drops half the hoard.",
        "Every overflow it takes reinforces it: DEF rises 15% for the battle (up to +60%).",
        "Once a battle, a chain of x3 or more calls down a meteor that hits the foe for the damage of 20 blocks.",
        "Everyone feels at ease: while it is out, the creatures on the bench heal 1% every 3 seconds.",
        "Nothing is super effective against it. Final form: the first type it clears against each foe becomes super effective.",
        "While it is out its key winds a gift: +1 B use at 15 seconds, +2 at 40. Switching out hands it to the next creature (2 earned a battle at most)." };

    const char* const power_names[power_count] = {
        "Overgrowth", "Updraft", "Wash Away", "Surge", "Mind Shield", "Warm-Up", "Drain", "Plating", "Blessing",
        "Dragon's Might", "Adapt" };

    const char* const power_descs[power_count] = {
        "Converts 1 more block beside it",
        "Party SPD +10% (max +30%)",
        "The lowest garbage breaks",
        "Double damage for 2 seconds",
        "Next enemy attack 30% smaller",
        "ATK +8% (max +24%)",
        "Drains 3% of the foe's HP",
        "DEF +8% (max +24%)",
        "Heals the whole party 3%",
        "Converted blocks are super",
        "Converts to the foe's weakness" };

    const char* const power_details[power_count] = {
        "Then one more random block beside the pair turns too.",
        "Party SPD +10% (up to 30%): faster switches and B charges.",
        "The lowest garbage on your board starts breaking.",
        "Every match deals double damage for 2 seconds.",
        "The enemy's next attack drops 30% less garbage.",
        "The creature's ATK rises 8% for the battle (up to 24%).",
        "It saps 3% of the foe's max HP and heals 3%.",
        "The creature's DEF rises 8% for the battle (up to 24%).",
        "Every creature in the party heals 3% of its max HP.",
        "Both are marked: super effective on any foe.",
        "They take the type that hits this foe hardest." };

    constexpr int tier_percent[4] = { 0, 50, 75, 100 };

    int level_factor(int level) { return (2 * level) / 5 + 2; }
}

int tier_of(int species)
{
    const species_info& s = gen::species[species];
    return s.evo[0] < 0 ? 3 : (s.stage < 3 ? s.stage : 3);
}

int power_of_type(int type)
{
    return type >= 0 && type < ptype::count ? type : power_adapt;   // the enum follows the type order
}

const char* trait_name(int trait_id)
{
    return trait_id > 0 && trait_id < trait::count ? trait_names[trait_id] : "-";
}

const char* trait_desc(int trait_id, int tier)
{
    if(tier >= 3)
    {
        switch(trait_id)
        {
        case trait::soothing_bloom: return "4+ combos push attacks back, heal";
        case trait::flurry: return "Chains: ATK up. One-hit KO: Lv up";
        case trait::healing_light: return "Chains heal. Auto-revives once a run";
        case trait::chromeoflage: return "No weakness; 1st type cleared: super";
        default: break;
        }
    }

    return trait_id > 0 && trait_id < trait::count ? trait_descs[trait_id] : "";
}

const char* trait_detail(int trait_id)
{
    return trait_id > 0 && trait_id < trait::count ? trait_details[trait_id] : "";
}

const char* power_name(int power_id)
{
    return power_id >= 0 && power_id < power_count ? power_names[power_id] : "-";
}

const char* power_desc(int power_id)
{
    return power_id >= 0 && power_id < power_count ? power_descs[power_id] : "";
}

const char* power_detail(int power_id)
{
    return power_id >= 0 && power_id < power_count ? power_details[power_id] : "";
}

int win_heal_bonus(int species, const options& o)
{
    if(! o.traits || gen::species[species].trait != trait::bloom_after_battle)
    {
        return 0;
    }

    return (15 * tier_percent[tier_of(species)] * o.impact) / 10000;
}

// ------------------------------------------------------------------ engine

int engine::_trait(int i) const
{
    return _o.traits && _party[i].species >= 0 ? gen::species[_party[i].species].trait : trait::none;
}

int engine::_tier(int i) const
{
    return tier_of(_party[i].species);
}

int engine::_eff(int value, int i) const
{
    return (value * tier_percent[_tier(i)] * _o.impact) / 10000;
}

int engine::_rand(int n)
{
    _rng ^= _rng << 13;
    _rng ^= _rng >> 17;
    _rng ^= _rng << 5;
    return n > 0 ? int(_rng % uint32_t(n)) : 0;
}

void engine::_toast(const char* text)
{
    if(_toast_count < 4)
    {
        _toasts[_toast_count++] = text;
    }
}

const char* engine::pop_toast()
{
    if(_toast_count == 0)
    {
        return nullptr;
    }

    const char* t = _toasts[0];
    for(int i = 1; i < _toast_count; ++i)
    {
        _toasts[i - 1] = _toasts[i];
    }
    --_toast_count;
    return t;
}

void engine::_heal(int i, int tenths_of_percent)
{
    fighter& f = _party[i];
    if(! f.hp || *f.hp <= 0 || tenths_of_percent <= 0)
    {
        return;
    }

    int amount = (f.max_hp * tenths_of_percent + 999) / 1000;
    *f.hp += amount;
    if(*f.hp > f.max_hp) *f.hp = f.max_hp;
}

void engine::begin(const options& o, pz::board* board, const fighter* party, int party_count, int active)
{
    *this = engine();
    _o = o;
    _board = board;
    _count = party_count > max_members ? max_members : party_count;
    for(int i = 0; i < _count; ++i)
    {
        _party[i] = party[i];
    }
    _active = active;
    _rng = o.seed ? o.seed : 1;
    for(int& u : _uses)
    {
        u = o.b_mode == b_off ? 0 : o.b_limit;
    }
    _state[_active].been_out = true;
    for(int i = 0; i < _count; ++i)
    {
        _state[i].hoard = party[i].hoard;
    }

    // Ascend: the first time it comes out in a battle, overflows can't hurt it for a while
    if(_has(trait::ascend))
    {
        _ascend_timer = _eff(300, _active);
    }

    // Capacitor: a creature that comes out brings its extra uses (once per battle)
    if(_has(trait::capacitor) && _pool() >= 0)
    {
        _pool() += (_tier(_active) >= 3 ? 2 : 1) * _o.impact / 100;
    }

    _apply_active();
}

// board settings that follow the creature that is out
void engine::_apply_active()
{
    if(! _board)
    {
        return;
    }

    _board->own_garbage_percent = _has(trait::will_o_wisp) ? _eff(50, _active) : 0;
    _board->extra_break_percent = _has(trait::phase) ? _eff(100, _active) : 0;
}

int engine::set_enemy(const fighter& enemy, int* gauge, int period)
{
    _enemy = enemy;
    _gauge = gauge;
    _foresight = 0;
    _reset_dynamic();
    _first_sequence = -1;
    _one_go = true;

    _period = period;

    // Light Fingers: the foe after a knockout starts slow
    if(_delay_next && _gauge)
    {
        *_gauge = -(period * _eff(50, _active)) / 100;
        _delay_next = false;
    }

    return period;
}

void engine::set_member(int index, const fighter& f)
{
    if(index >= 0 && index < _count)
    {
        _party[index] = f;
    }
}

void engine::switch_in(int index)
{
    // Wind-Up Gift: the gift wound up while it was out goes to the creature coming in
    int gift = 0;
    if(_trait(_active) == trait::wind_up_gift)
    {
        gift = (_gift_timer >= gift_small ? 1 : 0) + (_gift_timer >= gift_big ? 1 : 0);
        _gift_timer = 0;
    }

    // Ember Dust: the creature leaving powers up the next match
    if(_trait(_active) == trait::ember_dust)
    {
        _ember_bonus = _eff(50, _active);
        _toast("Ember Dust!");
    }

    _active = index;
    member_state& st = _state[index];
    _stance = false;
    _reset_dynamic();

    if(! st.been_out)
    {
        st.been_out = true;
        if(_has(trait::capacitor) && _pool() >= 0)
        {
            _pool() += (_tier(index) >= 3 ? 2 : 1) * _o.impact / 100;
        }
        if(_has(trait::ascend))
        {
            _ascend_timer = _eff(300, index);
        }
    }

    if(_has(trait::ascend))
    {
        _heal(index, _eff(50, index));
        _toast("Ascend!");
    }

    // Riptide: the wave it rides in on pushes the enemy's attack back (never below the push itself)
    if(_has(trait::riptide) && _gauge)
    {
        int push = (_period * _eff(25, index)) / 100;
        *_gauge = *_gauge - push < -push ? -push : *_gauge - push;
        _toast("Riptide!");
    }

    if(_has(trait::tailwind))
    {
        int cap = _eff(60, index);
        st.atk_pct += _eff(15, index);
        if(st.atk_pct > cap) st.atk_pct = cap;
        _toast("Tailwind! ATK up");
    }

    if(_has(trait::quick_draw))
    {
        st.quick_timer = 300;
    }

    // (through the same per-battle cap as Lightning Rod and Scavenge)
    if(gift > 0 && _o.b_mode != b_off && _pool() >= 0)
    {
        int cap = (2 * _o.impact + 50) / 100;
        int given = 0;
        while(given < gift && _earned < cap)
        {
            ++_earned;
            ++_pool();
            ++given;
        }
        if(given > 0)
        {
            _toast(given == 1 ? "Wind-Up Gift! +1 B use" : "Wind-Up Gift! +2 B uses");
        }
    }

    _apply_active();
}

int engine::switch_need(int base) const
{
    if(_has(trait::quick_draw))
    {
        base = (base * (100 - _eff(50, _active))) / 100;
    }

    // Updraft: the party's SPD bonus shortens every charge
    if(_spd_pct > 0)
    {
        base = (base * 100) / (100 + _spd_pct);
    }

    return base < 1 ? 1 : base;
}

// the battle's match damage formula (hundredths until the end), with an ATK bonus
int engine::_raw_damage(const pz::board_event& e, int atk_pct) const
{
    const fighter& p = _p();
    int atk = (p.atk * (100 + atk_pct + _state[_active].hoard + _state[_active].b_atk)) / 100;
    int def = _enemy.def > 0 ? _enemy.def : 1;
    int lf = level_factor(p.level);
    int mischief = _has(trait::mischief) ? _eff(100, _active) : 0;
    int total = 0;

    for(int t = 0; t < ptype::count; ++t)
    {
        int n = e.counts[t];
        if(n == 0)
        {
            continue;
        }

        int eff = attack_eff(t);
        if(eff < 100 && mischief)
        {
            eff += ((100 - eff) * mischief) / 100;
        }

        // Dragon's Might: marked blocks are super effective against any foe
        int marked = e.might[t] < n ? e.might[t] : n;
        int might_eff = eff < 200 ? 200 : eff;
        int d = (lf * 20 * atk * 100) / (def * 50);
        d = (d * ((n - marked) * eff + marked * might_eff)) / 100;

        if(t == p.type)
        {
            d = (d * 3) / 2;
        }

        total += d;
    }

    if(e.total >= 4)
    {
        total = (total * (100 + (e.total - 3) * 15)) / 100;
    }

    if(e.chain > 1)
    {
        total = (total * (100 + (e.chain - 1) * 50)) / 100;
    }

    return total;
}

int engine::attack_damage(const pz::board_event& e)
{
    const member_state& st = _state[_active];
    int total = _raw_damage(e, st.atk_pct);

    int bonus = 0;
    if(_has(trait::worthy_foe) && _o.elite_or_boss) bonus += _eff(25, _active);
    if(_has(trait::ahead_of_storm) && _gauge && *_gauge * 2 < _period) bonus += _eff(30, _active);
    if(_has(trait::quick_draw) && st.quick_timer > 0) bonus += _eff(20, _active);
    if(_has(trait::bloom_blades) && e.total >= 4) bonus += _eff(50, _active);
    if(_has(trait::live_wire) && _near_top()) bonus += _eff(50, _active);
    if(_has(trait::counter_stance) && _stance) bonus += _eff(50, _active);
    bonus += _ember_bonus;

    if(bonus)
    {
        total = (total * (100 + bonus)) / 100;
    }

    if(_has(trait::predator) && _enemy.hp && *_enemy.hp * 2 < _enemy.max_hp)
    {
        total = (total * (100 + _eff(60, _active))) / 100;
    }

    if(_overcharge > 0)
    {
        total *= 2;
    }

    total = (total / 100) * _o.player_damage / 100;
    return total < 1 ? 1 : total;
}

// damage of some blocks of the creature's own type, for ability strikes
int engine::_blocks_damage(int blocks) const
{
    pz::board_event e = {};
    e.counts[_p().type] = uint8_t(blocks > 24 ? 24 : blocks);
    e.total = 3;   // no combo bonus
    e.chain = 1;
    int total = (_raw_damage(e, _state[_active].atk_pct) / 100) * _o.player_damage / 100;
    return total < 1 ? 1 : total;
}

void engine::on_match(const pz::board_event& e)
{
    const fighter& p = _p();
    member_state& st = _state[_active];

    // one-hit knockouts: every hit on this foe came in one go (one match, or one chain)
    if(e.chain <= 1)
    {
        ++_sequence;
    }
    if(_first_sequence < 0)
    {
        _first_sequence = _sequence;
    }
    else if(_first_sequence != _sequence)
    {
        _one_go = false;
    }

    if(! _o.traits)
    {
        return;
    }

    if(_ember_bonus || _stance)
    {
        _ember_bonus = 0;
        _stance = false;
    }

    // Chromeoflage (final form): the first type it clears against this foe becomes super effective
    if(_has(trait::chromeoflage) && _tier(_active) >= 3 && _dyn_type < 0)
    {
        int best = -1;
        for(int t = 0; t < ptype::count; ++t)
        {
            if(e.counts[t] && (best < 0 || e.counts[t] > e.counts[best]))
            {
                best = t;
            }
        }
        if(best >= 0)
        {
            static const char* const names[ptype::count] = {
                "Chromeoflage: Grass!", "Chromeoflage: Fire!", "Chromeoflage: Water!", "Chromeoflage: Lightning!",
                "Chromeoflage: Psychic!", "Chromeoflage: Fighting!", "Chromeoflage: Darkness!", "Chromeoflage: Metal!",
                "Chromeoflage: Fairy!", "Chromeoflage: Dragon!", "Chromeoflage: Colorless!" };
            _dyn_type = best;
            ++_matchup_version;
            _toast(names[best]);
        }
    }

    int own = e.counts[p.type];

    // Overgrowth: a block next to your type turns into it
    if(_has(trait::overgrowth) && own > 0 && _board && _rand(100) < _eff(45, _active))
    {
        int cand_x[pz::board::rows * pz::board::cols];
        int cand_y[pz::board::rows * pz::board::cols];
        int n = 0;

        for(int y = pz::board::hid; y < pz::board::rows; ++y)
        {
            for(int x = 0; x < pz::board::cols; ++x)
            {
                const pz::cell& c = _board->at(x, y);
                if(c.kind != pz::cell_kind::block || c.state != pz::cell_state::idle || c.type == p.type)
                {
                    continue;
                }

                const int nx[4] = { x - 1, x + 1, x, x };
                const int ny[4] = { y, y, y - 1, y + 1 };
                for(int k = 0; k < 4; ++k)
                {
                    if(nx[k] >= 0 && nx[k] < pz::board::cols && ny[k] >= pz::board::hid && ny[k] < pz::board::rows)
                    {
                        const pz::cell& o = _board->at(nx[k], ny[k]);
                        if(o.kind == pz::cell_kind::block && o.state == pz::cell_state::idle && o.type == p.type)
                        {
                            cand_x[n] = x;
                            cand_y[n] = y;
                            ++n;
                            break;
                        }
                    }
                }
            }
        }

        if(n > 0)
        {
            int k = _rand(n);
            _board->convert_cell(cand_x[k], cand_y[k], p.type);
        }
    }

    // Downpour: a big clear turns bottom-row blocks into your type
    if(_has(trait::downpour) && e.total >= 7 - _tier(_active) && _board)
    {
        int want = (3 * _o.impact + 50) / 100;
        int y = pz::board::rows - 1;
        int done = 0;
        for(int tries = 0; tries < 12 && done < want; ++tries)
        {
            if(_board->convert_cell(_rand(pz::board::cols), y, p.type))
            {
                ++done;
            }
        }
        if(done)
        {
            _toast("Downpour!");
        }
    }

    // Tough Training: clearing a type you are weak to
    if(_has(trait::tough_training))
    {
        for(int t = 0; t < ptype::count; ++t)
        {
            if(e.counts[t] && (_chart(t, p.type) > 100 || t == _enemy.type))
            {
                int cap = _eff(50, _active);
                if(st.atk_pct < cap)
                {
                    st.atk_pct += _eff(15, _active);
                    if(st.atk_pct > cap) st.atk_pct = cap;
                    _toast("Tough Training!");
                }
                break;
            }
        }
    }

    // Soothing Bloom: 4+ combos push the enemy's attack back further (the battle pushes it too)
    if(_has(trait::soothing_bloom) && e.total >= 4 && _gauge)
    {
        *_gauge -= (e.total * 30 * _eff(100, _active)) / 100;
        if(*_gauge < 0) *_gauge = 0;
        if(_tier(_active) >= 3)
        {
            _heal(_active, _eff(20, _active));
        }
    }

    // Thundercloud: combos and chains charge a strike
    if(_has(trait::thundercloud) && (e.total >= 4 || e.chain > 1))
    {
        _cloud += e.total;
        if(_cloud >= 12)
        {
            _cloud = 0;
            int d = _blocks_damage((8 * _eff(100, _active)) / 100);
            _bonus_damage += d;
            _one_go = false;
            _toast("Thundercloud strikes!");
        }
    }
}

void engine::on_chain_end(int chain)
{
    if(! _o.traits || chain < 2)
    {
        return;
    }

    member_state& st = _state[_active];

    // Moonlit Grace: each step of the chain heals the whole party a little more (1%, 2%, 3%, ...)
    if(_has(trait::moonlit_grace))
    {
        int tenths = (_eff(10, _active) * (chain - 1) * chain) / 2;
        for(int i = 0; i < _count; ++i)
        {
            _heal(i, tenths);
        }
        _toast("Moonlit Grace");
    }

    if(_has(trait::petrify) && chain >= 2)
    {
        int frames = _eff(90, _active);
        if(_freeze < frames) _freeze = frames;
        _toast("Petrify! Attacks frozen");
    }

    if(_has(trait::meteor) && chain >= 3 && ! _meteor_used)
    {
        _meteor_used = true;
        _bonus_damage += _blocks_damage(_eff(20, _active));
        _one_go = false;
        _toast("METEOR!");
    }

    if(_has(trait::flurry))
    {
        int cap = _eff(60, _active);
        if(st.atk_pct < cap)
        {
            st.atk_pct += _eff(10, _active);
            if(st.atk_pct > cap) st.atk_pct = cap;
            _toast("Flurry! ATK up");
        }
    }

    if(_has(trait::healing_light))
    {
        _heal(_active, (chain - 1) * _eff(20, _active));
        _toast("Healing Light");
    }
}

void engine::on_garbage_break(int cells)
{
    if(_has(trait::digest))
    {
        _heal(_active, _eff(20, _active));
    }

    if(_has(trait::heavy_lift))
    {
        int blocks = (cells * _eff(50, _active)) / 100;
        _bonus_damage += _blocks_damage(blocks < 1 ? 1 : blocks);
        _one_go = false;
    }

    if(_has(trait::scavenge))
    {
        _earn_use(_scavenge, _eff(25, _active), "Scavenge! +1 B use");
    }

    if(_has(trait::self_assembly))
    {
        member_state& st = _state[_active];
        int cap = _eff(40, _active);
        if(st.atk_pct < cap || st.def_pct < cap)
        {
            st.atk_pct += _eff(8, _active);
            st.def_pct += _eff(8, _active);
            if(st.atk_pct > cap) st.atk_pct = cap;
            if(st.def_pct > cap) st.def_pct = cap;
            _toast("Self-Assembly!");
        }
    }
}

int engine::overflow_preview(const pz::board_event& e) const
{
    const fighter& p = _p();
    const member_state& st = _state[_active];
    int atk = _enemy.atk;
    int def = (p.def * (100 + st.def_pct + st.b_def)) / 100;
    if(def < 1) def = 1;
    int lf = level_factor(_enemy.level);
    int total = 0;

    for(int t = 0; t < ptype::count; ++t)
    {
        int n = e.counts[t];
        if(n == 0)
        {
            continue;
        }

        int d = (lf * 25 * n * atk * 100) / (def * 50);
        total += (d * defend_eff(t)) / 100;
    }

    if(e.garbage)
    {
        int d = (lf * 25 * e.garbage * atk * 100) / (def * 50);
        d = (d * defend_eff(_enemy.type)) / 100;
        total += (d * 3) / 2;
    }

    total = (total / 100) * _o.overflow_damage / 100;
    if(_o.overflow_damage == 0)
    {
        return 0;
    }
    return total < 1 ? 1 : total;
}

int engine::overflow_damage(const pz::board_event& e)
{
    const fighter& p = _p();
    member_state& st = _state[_active];
    int total = overflow_preview(e);
    if(total == 0)
    {
        return 0;
    }

    if(! _o.traits)
    {
        return total;
    }

    if(_has(trait::ascend) && _ascend_timer > 0)
    {
        _toast("Ascend shield!");
        return 0;
    }

    if(_has(trait::stand_firm) && p.hp && *p.hp * 4 > p.max_hp * 3)
    {
        total -= (total * _eff(50, _active)) / 100;
        _toast("Stand Firm!");
    }

    if(_has(trait::shell_up) && ! st.shell_used)
    {
        st.shell_used = true;
        total -= (total * _eff(50, _active)) / 100;
        _toast("Shell Up!");
    }

    // Loyal Guard: a guard on the bench that has been out this battle takes a share
    for(int i = 0; i < _count; ++i)
    {
        if(i != _active && _trait(i) == trait::loyal_guard && _state[i].been_out && _party[i].hp && *_party[i].hp > 0)
        {
            int share = (total * _eff(50, i)) / 100;
            int taken = (share * 2) / 3;   // it braces for the hit
            if(taken > *_party[i].hp) { taken = *_party[i].hp; share = (taken * 3) / 2; }
            *_party[i].hp -= taken;
            total -= share;
            _toast("Loyal Guard!");
            break;
        }
    }

    if(_has(trait::dead_weight))
    {
        total -= (total * _eff(20, _active)) / 100;
    }

    if(_has(trait::wind_chime))
    {
        total -= (total * _eff(30, _active)) / 100;   // its chime gives warning: softer overflows
    }

    // traits that answer a hit
    if(_has(trait::tempered))
    {
        int cap = _eff(60, _active);
        if(st.atk_pct < cap)
        {
            st.atk_pct += _eff(15, _active);
            if(st.atk_pct > cap) st.atk_pct = cap;
            _toast("Tempered! ATK up");
        }
    }

    if(_has(trait::bastion))
    {
        int cap = _eff(60, _active);
        if(st.def_pct < cap)
        {
            st.def_pct += _eff(15, _active);
            if(st.def_pct > cap) st.def_pct = cap;
            _toast("Bastion! DEF up");
        }
    }

    if(_has(trait::counter_stance))
    {
        _stance = true;
        _toast("Counter Stance!");
    }

    if(_has(trait::iron_quills))
    {
        _bonus_damage += _blocks_damage(_eff(4, _active) > 0 ? _eff(4, _active) : 1);
        _one_go = false;
        _toast("Iron Quills!");
    }

    if(_has(trait::dead_weight) && ! st.dead_weight_used && p.hp && total >= *p.hp && *p.hp > 1)
    {
        st.dead_weight_used = true;
        total = *p.hp - 1;
        _toast("Dead Weight holds on!");
    }

    return total < 0 ? 0 : total;
}

bool engine::on_enemy_attack(int& w, int& h)
{
    // Mind Shield: the attack drops 30% less garbage
    if(_shrink_next)
    {
        _shrink_next = false;
        int want = (w * h * 70 + 50) / 100;
        while(w > 1 && w * h > want)
        {
            --w;
        }
        _toast("Mind Shield!");
    }

    if(! _o.traits)
    {
        return true;
    }

    // Precognition: every 4th attack (at full strength) is seen coming and dodged
    if(_has(trait::precognition))
    {
        _foresight += _eff(25, _active);
        if(_foresight >= 100)
        {
            _foresight -= 100;
            _toast("Foreseen! Attack dodged");
            return false;
        }
    }

    if(_has(trait::lightning_rod))
    {
        _earn_use(_rod, _eff(34, _active), "Lightning Rod! +1 B use");
    }

    return true;
}

bool engine::on_enemy_ko()
{
    bool level_up = false;

    if(_has(trait::light_fingers))
    {
        int cap = (3 * _o.impact + 50) / 100;
        if(_pool() >= 0 && _stolen < cap && _o.b_mode != b_off)
        {
            ++_pool();
            ++_stolen;
            _toast("Stole a B use!");
        }
        _delay_next = true;
    }

    if(_has(trait::flurry) && _tier(_active) >= 3 && _one_go && _first_sequence >= 0)
    {
        level_up = true;
        _toast("One-hit KO! Level up");
    }

    return level_up;
}

bool engine::try_revive(int index, bool& revive_used)
{
    if(revive_used || ! _o.traits)
    {
        return false;
    }

    for(int i = 0; i < _count; ++i)
    {
        bool can_sing = i == index || (_party[i].hp && *_party[i].hp > 0);
        if(_trait(i) == trait::healing_light && _tier(i) >= 3 && can_sing)
        {
            revive_used = true;
            fighter& f = _party[index];
            *f.hp = (f.max_hp * _eff(25, i)) / 100;
            if(*f.hp < 1) *f.hp = 1;
            _toast("A healing song! Revived");
            return true;
        }
    }

    return false;
}

void engine::update()
{
    if(_overcharge > 0) --_overcharge;
    if(_freeze > 0) --_freeze;

    for(int i = 0; i < _count; ++i)
    {
        if(_state[i].quick_timer > 0) --_state[i].quick_timer;
    }

    if(_ascend_timer > 0) --_ascend_timer;

    if(! _o.traits)
    {
        return;
    }

    // Regenerate: 1% every 3 seconds (at full strength)
    if(_has(trait::regenerate) && ++_regen_timer >= 180)
    {
        _regen_timer = 0;
        _heal(_active, _eff(10, _active));
    }

    // Wind-Up Gift: the key turns while it stays out (15 s for one use, 40 s for two)
    if(_has(trait::wind_up_gift) && _o.b_mode != b_off && _gift_timer < gift_big)
    {
        int before = _gift_timer;
        _gift_timer += _eff(100, _active);
        if((before < gift_small && _gift_timer >= gift_small) || _gift_timer >= gift_big)
        {
            _toast("The gift is wound up!");
        }
    }

    // Good Company: the bench heals 1% every 3 seconds
    if(_has(trait::good_company) && ++_company_timer >= 180)
    {
        _company_timer = 0;
        for(int i = 0; i < _count; ++i)
        {
            if(i != _active)
            {
                _heal(i, _eff(10, _active));
            }
        }
    }

    // Tortoise Time: the enemy's attack gauge fills 10% slower
    if(_has(trait::tortoise_time) && _gauge && _freeze == 0)
    {
        _slow += _eff(10, _active);
        if(_slow >= 110)
        {
            _slow -= 110;
            --*_gauge;
        }
    }
}

// the top three rows of the stack hold blocks (Live Wire)
bool engine::_near_top() const
{
    return _board && _board->stack_height() >= pz::board::vis - 2;
}

// Chromeoflage's chosen type ends (a new foe, or a switch)
void engine::_reset_dynamic()
{
    if(_dyn_type >= 0)
    {
        _dyn_type = -1;
        ++_matchup_version;
    }
}

// Lightning Rod, Scavenge: a meter that earns a B use when it fills (two a battle at most)
void engine::_earn_use(int& meter, int step, const char* text)
{
    if(_o.b_mode == b_off || _pool() < 0 || step <= 0)
    {
        return;
    }

    meter += step;
    if(meter >= 100)
    {
        meter -= 100;
        int cap = (2 * _o.impact + 50) / 100;
        if(_earned < cap)
        {
            ++_earned;
            ++_pool();
            _toast(text);
        }
    }
}

int engine::attack_eff(int t) const
{
    int e = _chart(t, _enemy.type);
    if(! _o.traits)
    {
        return e;
    }

    // Mirror Mind: the foe's own type turns on it (150 / 175 / 200 by stage)
    if(_has(trait::mirror_mind) && t == _enemy.type)
    {
        int m = 100 + _eff(100, _active);
        if(e < m) e = m;
    }

    if(_has(trait::chromeoflage) && t == _dyn_type && e < 200)
    {
        e = 200;
    }

    // Storm Wings: water and lightning blocks hit one stage harder (resisted to neutral, neutral to super)
    if(_has(trait::storm_wings) && (t == ptype::water || t == ptype::lightning) && e < 200)
    {
        e *= 2;
    }

    return e;
}

int engine::defend_eff(int t) const
{
    int e = _chart(t, _p().type);
    if(! _o.traits)
    {
        return e;
    }

    // Chromeoflage: no weakness
    if(_has(trait::chromeoflage) && e > 100)
    {
        e = 100;
    }

    // Masquerade: wearing the foe's own face, its type is resisted (90 / 85 / 80 by stage)
    if(_has(trait::masquerade) && t == _enemy.type)
    {
        int m = 100 - _eff(20, _active);
        if(e > m) e = m;
    }

    return e;
}

int engine::hoard_gain(int i) const
{
    if(i < 0 || i >= _count || _trait(i) != trait::hoard || ! _state[i].been_out)
    {
        return 0;
    }

    int unspent;
    if(_o.b_mode == b_off)
    {
        unspent = 1;
    }
    else
    {
        int left = _uses[_o.b_per_member ? i : 0];
        unspent = left < 0 ? (_fired[i] == 0 ? 1 : 0) : left;
    }

    int cap = _eff(30, i);
    int gain = unspent * _eff(3, i);
    if(_state[i].hoard + gain > cap) gain = cap - _state[i].hoard;
    return gain < 0 ? 0 : gain;
}

int engine::b_power() const
{
    return power_of_type(_p().type);
}

int engine::convert_type() const
{
    int own = _p().type;
    if(b_power() != power_adapt)
    {
        return own;
    }

    // Adapt: the type whose blocks hit this foe hardest (its own type keeps its 1.5x)
    int best = own;
    int best_value = attack_eff(own) * 150;
    for(int t = 0; t < ptype::count; ++t)
    {
        int value = attack_eff(t) * (t == own ? 150 : 100);
        if(value > best_value)
        {
            best = t;
            best_value = value;
        }
    }

    return best;
}

bool engine::fire_b()
{
    if(_pool() == 0 || _o.b_mode == b_off || ! _board)
    {
        return false;
    }

    int power = b_power();
    if(_board->convert_cursor(convert_type(), power == power_dragons_might) == 0)
    {
        return false;
    }

    _convert_bonus(power, _p().type);
    ++_fired[_active];

    if(_pool() > 0)
    {
        --_pool();
    }

    return true;
}

void engine::_convert_bonus(int power_id, int own)
{
    member_state& st = _state[_active];

    switch(power_id)
    {

    case power_overgrowth:
        _board->convert_beside_cursor(own);
        break;

    case power_updraft:
        _spd_pct = _spd_pct + 10 > 30 ? 30 : _spd_pct + 10;
        break;

    case power_wash_away:
        _board->break_lowest_garbage();
        break;

    case power_surge:
        _overcharge = 120;
        break;

    case power_mind_shield:
        _shrink_next = true;
        break;

    case power_warm_up:
        if(st.b_atk < 24)
        {
            st.b_atk += 8;
        }
        break;

    case power_drain:
    {
        int d = (_enemy.max_hp * 3) / 100;
        _bonus_damage += d < 1 ? 1 : d;
        _heal(_active, 30);
        break;
    }

    case power_plating:
        if(st.b_def < 24)
        {
            st.b_def += 8;
        }
        break;

    case power_blessing:
        for(int i = 0; i < _count; ++i)
        {
            _heal(i, 30);
        }
        break;

    default:   // Dragon's Might and Adapt work through the convert itself
        break;
    }
}

}
