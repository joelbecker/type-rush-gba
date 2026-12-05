#ifndef DIFFICULTY_H
#define DIFFICULTY_H

// Difficulty categories and ratings. Butano-free, so the host tests can use it.

#include "settings.h"

// Category mode: Power and Pace levels 1..7 (4 = the defaults). Each level multiplies the
// related settings by (1 + step %), smoothly; the "late share %" tuning splits that change
// between the start of the run (flat) and its growth over the floors and acts.
//   Power: enemy HP, overflow damage (flat); enemy level growth, act step, elite / boss level
//          bonus (growth).
//   Pace:  rise speed, attack delay, overflow grace (flat; grace takes half); rise / attack speed-up per floor,
//          in-battle rise ramp (growth); the rise speed cap scales with the whole change.
// Writes the effective settings: the custom values in custom mode, otherwise the defaults with
// the categories applied (preferences such as the type preview always come from stored).
void difficulty_apply(const int* stored, int* out);

constexpr int difficulty_levels = 7;
const char* power_level_name(int level);   // 1..7
const char* pace_level_name(int level);

// Ratings of the effective settings, in tenths. The defaults rate 10.0; roughly doubling the
// challenge adds 10, halving it takes off 5.
//   power: how many and how strong the enemies are (HP, levels, damage, healing, party size)
//   pace:  how fast the board plays (rise speed, attack rate, garbage, block types, grace)
int difficulty_power();
int difficulty_pace();

#endif
