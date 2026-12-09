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
        "Bloom Blades", "Digest", "Tempered", "Ember Dust", "Riptide", "Regenerate", "Lightning Rod", "Live Wire", "Tortoise Time", "Mirror Mind", "Counter Stance", "Stand Firm", "Scavenge", "Masquerade", "Petrify", "Heavy Lift", "Iron Quills", "Ascend", "Moonlit Grace", "Hoard", "Bastion", "Meteor", "Good Company", "Chromeoflage" };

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
        "Enemy garbage comes narrower",
        "Each switch-in raises ATK",
        "Softer overflows, survives a lethal",
        "Matches of 5+ blocks deal +30%",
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
        "x3+ chains freeze enemy attacks",
        "Breaking garbage hits the foe",
        "Overflows also hurt the foe",
        "Heals on switch-in, shield at first",
        "Chains heal the whole party",
        "Unspent B uses: ATK up for the run",
        "Overflows it takes raise its DEF",
        "Once a battle, a x3 chain: meteor!",
        "Heals the bench while it's out",
        "Nothing is super effective on it" };

    const char* const power_names[power_count] = {
        "Graft", "Scorch", "Tide", "Overcharge", "Foresight", "Counter", "Shadow Steal", "Bulwark", "Charm",
        "Roar", "Mimic", "Convert" };

    const char* const power_descs[power_count] = {
        "Your weakest blocks become yours",
        "Your type fills the bottom row",
        "All garbage starts breaking",
        "Double damage for 6 seconds",
        "Freezes attacks and the stack",
        "Throws back the next attack",
        "Next garbage breaks into yours",
        "Blocks the next 2 overflows",
        "Resets enemy attack, heals 15%",
        "Clears every block of your type",
        "Uses the enemy type's power",
        "Turns the 2 blocks at the cursor" };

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
    return type >= 0 && type < ptype::count ? type : power_convert;   // the enum follows the type order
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
        case trait::storm_wings: return "Narrower, slower enemy attacks";
        case trait::chromeoflage: return "No weakness; 1st type cleared: super";
        default: break;
        }
    }

    return trait_id > 0 && trait_id < trait::count ? trait_descs[trait_id] : "";
}

const char* power_name(int power_id)
{
    return power_id >= 0 && power_id < power_count ? power_names[power_id] : "-";
}

const char* power_desc(int power_id)
{
    return power_id >= 0 && power_id < power_count ? power_descs[power_id] : "";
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

    // Storm Wings (final form): slower enemy attacks
    if(_has(trait::storm_wings) && _tier(_active) >= 3)
    {
        period += (period * _eff(5, _active)) / 100;
    }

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

    _apply_active();
}

int engine::switch_need(int base) const
{
    if(_has(trait::quick_draw))
    {
        base = (base * (100 - _eff(50, _active))) / 100;
    }

    return base < 1 ? 1 : base;
}

// the battle's match damage formula (hundredths until the end), with an ATK bonus
int engine::_raw_damage(const pz::board_event& e, int atk_pct) const
{
    const fighter& p = _p();
    int atk = (p.atk * (100 + atk_pct + _state[_active].hoard)) / 100;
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

        int d = (lf * 20 * n * atk * 100) / (def * 50);
        d = (d * eff) / 100;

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
    if(_has(trait::bloom_blades) && e.total >= 5) bonus += _eff(30, _active);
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

    if(_has(trait::petrify) && chain >= 3)
    {
        int frames = _eff(180, _active);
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
    int def = (p.def * (100 + st.def_pct)) / 100;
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

    if(_shield)
    {
        --_shield;
        _toast("Bulwark held!");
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
        _bonus_damage += _blocks_damage(_eff(8, _active) > 0 ? _eff(8, _active) : 1);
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
    if(_counter_ready)
    {
        _counter_ready = false;
        _bonus_damage += _blocks_damage(w * h);
        _one_go = false;
        _toast("Counter!");
        return false;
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

    if(_has(trait::storm_wings) && w > 2 && _rand(100) < _eff(40, _active))
    {
        --w;
    }

    (void) h;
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

    // Masquerade: wearing the foe's own face, its type is resisted (75 / 62 / 50 by stage)
    if(_has(trait::masquerade) && t == _enemy.type)
    {
        int m = 100 - _eff(50, _active);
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
    if(_o.b_mode == b_typed)
    {
        return power_of_type(_p().type);
    }

    return power_convert;
}

bool engine::fire_b()
{
    if(_pool() == 0 || _o.b_mode == b_off || ! _board)
    {
        return false;
    }

    int own = _p().type;
    bool done = _o.b_mode == b_convert ? _board->convert_cursor(own) > 0 : _fire(power_of_type(own), own);

    if(done)
    {
        ++_fired[_active];
    }

    if(done && _pool() > 0)
    {
        --_pool();
    }

    return done;
}

bool engine::_fire(int power_id, int own)
{
    switch(power_id)
    {

    case power_graft:
    {
        // the blocks that do the least against this foe become your type
        int want = 4;
        int done = 0;
        for(int pass = 0; pass < 3 && done < want; ++pass)
        {
            int limit = pass == 0 ? 50 : pass == 1 ? 100 : 200;
            for(int y = pz::board::hid; y < pz::board::rows && done < want; ++y)
            {
                for(int x = 0; x < pz::board::cols && done < want; ++x)
                {
                    const pz::cell& c = _board->at(x, y);
                    if(c.kind == pz::cell_kind::block && c.state == pz::cell_state::idle && c.type != own &&
                       _chart(c.type, _enemy.type) <= limit)
                    {
                        done += _board->convert_cell(x, y, own) ? 1 : 0;
                    }
                }
            }
        }
        return done > 0;
    }

    case power_scorch:
    {
        bool any = false;
        for(int x = 0; x < pz::board::cols; ++x)
        {
            any = _board->convert_cell(x, pz::board::rows - 1, own) || any;
        }
        return any;
    }

    case power_tide:
        return _board->break_all_garbage() > 0;

    case power_overcharge:
        _overcharge = 360;
        return true;

    case power_foresight:
        _freeze = 480;
        _board->add_stop(480);
        return true;

    case power_counter:
        if(_counter_ready)
        {
            return false;
        }
        _counter_ready = true;
        return true;

    case power_shadow_steal:
        _board->own_garbage_cells += 12;
        return true;

    case power_bulwark:
        if(_shield)
        {
            return false;
        }
        _shield = 2;
        return true;

    case power_charm:
        if(_gauge)
        {
            *_gauge = 0;
        }
        _heal(_active, 150);
        return true;

    case power_roar:
        return _board->force_clear(own) > 0;

    case power_mimic:
    {
        int copied = power_of_type(_enemy.type);
        return _fire(copied == power_mimic ? power_graft : copied, own);
    }

    default:
        return _board->convert_cursor(own) > 0;
    }
}

}
