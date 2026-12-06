#!/usr/bin/env python3
"""Summarises balance_sim results (see tools/balance_sim.cpp).

Usage: python3 tools/balance_report.py results.csv [--compare other.csv] [--matrix]

Each battle is scored for the player creature as
    performance = 1 - (HP fraction lost) - (enemy HP fraction left, if the player fainted)
so 1.0 is a flawless win, 0 a win at the last HP (or a loss that nearly finished the foe), and
below 0 a loss. HP carries over between battles in a run, so HP lost is the real cost of a fight.
"""

import csv
import sys
from collections import defaultdict


def load(path):
    rows = list(csv.DictReader(open(path)))
    by_pair = defaultdict(list)
    info = {}
    for r in rows:
        hp_lost = 1 - int(r['hp_left']) / int(r['max_hp'])
        lost = int(r['hp_left']) <= 0
        ehp = int(r['enemy_hp_left'])
        etotal = int(r['dealt']) + max(ehp, 0)
        e_left = max(ehp, 0) / etotal if etotal else 0
        perf = 1 - hp_lost - (e_left if lost else 0)
        by_pair[(r['player'], r['enemy'])].append(dict(
            perf=perf, win=0 if lost or ehp > 0 else 1, secs=int(r['frames']) / 60,
            topouts=int(r['topouts']), converted=int(r['converted'])))
        info[r['player']] = r['ptype']
    return by_pair, info


def mean(xs):
    xs = list(xs)
    return sum(xs) / len(xs) if xs else 0


def pair_stats(by_pair):
    return {k: dict(perf=mean(x['perf'] for x in v), win=mean(x['win'] for x in v),
                    secs=mean(x['secs'] for x in v), converted=mean(x['converted'] for x in v))
            for k, v in by_pair.items()}


def short(t):
    return t[:3]


def main():
    args = sys.argv[1:]
    path = args[0]
    compare = args[args.index('--compare') + 1] if '--compare' in args else None
    show_matrix = '--matrix' in args

    by_pair, ptype = load(path)
    ps = pair_stats(by_pair)
    mons = sorted(ptype, key=lambda m: (ptype[m], m))
    types = sorted(set(ptype.values()), key=lambda t: mons.index(next(m for m in mons if ptype[m] == t)))

    # ---- per creature, as the player's creature
    off = {m: mean(ps[(m, e)]['perf'] for e in mons) for m in mons}
    win = {m: mean(ps[(m, e)]['win'] for e in mons) for m in mons}
    secs = {m: mean(ps[(m, e)]['secs'] for e in mons) for m in mons}
    # as an enemy: how much it costs the player to beat it (higher = tougher foe)
    foe = {e: mean(1 - ps[(m, e)]['perf'] for m in mons) for e in mons}

    # niche: opponents against which this creature is among the best answers
    top_n = 3
    niche = defaultdict(list)
    for e in mons:
        # ties (flawless wins are common) go to the faster knockout
        ranked = sorted(mons, key=lambda m: (-round(ps[(m, e)]['perf'], 2), ps[(m, e)]['secs']))
        for m in ranked[:top_n]:
            niche[m].append(e)

    print(f"{'creature':12s} {'type':10s} {'perf':>6s} {'win%':>5s} {'secs':>5s} {'as foe':>6s}  top-{top_n} answer to")
    for m in sorted(mons, key=lambda m: -off[m]):
        print(f"{m:12s} {ptype[m]:10s} {off[m]:6.2f} {win[m]*100:5.0f} {secs[m]:5.1f} {foe[m]:6.2f}  "
              f"{', '.join(niche[m]) if niche[m] else '-'}")

    # ---- per type
    print()
    print(f"{'type':10s} {'avg':>6s} {'best':>6s}  creatures")
    tavg = {}
    for t in types:
        ms = [m for m in mons if ptype[m] == t]
        tavg[t] = mean(off[m] for m in ms)
        print(f"{t:10s} {tavg[t]:6.2f} {max(off[m] for m in ms):6.2f}  "
              + ', '.join(f"{m} {off[m]:.2f}" for m in sorted(ms, key=lambda m: -off[m])))

    # ---- type vs type (averaged over the creatures of each type)
    if show_matrix or len(mons) == len(types):
        print()
        print("type vs type, player (rows) against enemy (columns): performance")
        print(' ' * 10 + ''.join(f"{short(t):>6s}" for t in types) + '   avg')
        for a in types:
            cells = []
            for b in types:
                vals = [ps[(m, e)]['perf'] for m in mons if ptype[m] == a for e in mons if ptype[e] == b]
                cells.append(mean(vals))
            print(f"{a:10s}" + ''.join(f"{c:6.2f}" for c in cells) + f" {mean(cells):5.2f}")

    if compare:
        by2, _ = load(compare)
        ps2 = pair_stats(by2)
        print()
        print(f"compared with {compare}: performance change per creature (this file minus that one)")
        for m in sorted(mons, key=lambda m: -(off[m] - mean(ps2[(m, e)]['perf'] for e in mons))):
            other = mean(ps2[(m, e)]['perf'] for e in mons)
            conv = mean(ps[(m, e)]['converted'] for e in mons)
            print(f"  {m:12s} {ptype[m]:10s} {off[m]:6.2f} vs {other:6.2f}  {off[m]-other:+.2f}   converted/battle {conv:4.1f}")


if __name__ == '__main__':
    main()
