#ifndef DEX_H
#define DEX_H

// T-Mon Dex: which species the player has seen and caught, across runs. Saved to SRAM after
// the settings (its own block at a fixed offset, so saves from before the Dex still load).

void dex_load();
bool dex_seen(int species);
bool dex_caught(int species);
int dex_caught_count();
int dex_seen_count();

// Mark a species; saves only when something changed. Catching also marks it as seen.
void dex_record_seen(int species);
void dex_record_caught(int species);

// Browse screen, opened from the title menu. Returns when the player presses B.
void dex_scene();

#endif
