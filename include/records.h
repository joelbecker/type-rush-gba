#ifndef RECORDS_H
#define RECORDS_H

// Score, difficulty ratings and the high score table (saved to SRAM in its own block, after the
// settings and the Puzdex, so older saves still load).

#include <stdint.h>
#include "run_state.h"

// Points for knocking out an enemy creature: its level times the HP it took to bring it down
// (its max HP, scaled by the "Your damage %" setting). Tougher foes, from any setting, are
// worth more.
int score_for_ko(int level, int max_hp);

// Difficulty ratings of the current settings, in tenths. The defaults rate 10.0; roughly doubling
// the challenge adds 10, halving it takes off 5.
//   power: how many and how strong the enemies are (HP, levels, damage, healing, party size)
//   speed: how fast the board plays (rise speed, attack rate, garbage, block types, grace)
int difficulty_power();
int difficulty_speed();

struct score_record
{
    int32_t score;
    int16_t power;     // difficulty ratings, tenths
    int16_t speed;
    uint8_t act;       // act reached (0-based)
    uint8_t cleared;   // 1: beat the final boss
    uint8_t battles_won;
    uint8_t party_count;
    int16_t species[max_party];
    uint8_t levels[max_party];
};

constexpr int max_records = 8;

void records_load();
int records_count();
const score_record& record_at(int rank);

// Adds the finished run (g_run). Returns its rank (0 = best) or -1 if it did not make the table.
int records_add_run(bool cleared);

// Viewer, opened from the title menu. Returns when the player presses B.
void records_scene();

#endif
