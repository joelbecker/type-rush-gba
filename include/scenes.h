#ifndef SCENES_H
#define SCENES_H

#include "run_state.h"

enum class title_choice { new_run, dex, records };
enum class battle_result { won, lost, give_up };

// Title screen with the main menu. show_menu skips "PRESS START" (coming back from a menu).
// menu_index is the item selected first.
title_choice title_scene(uint32_t& seed, bool show_menu = false, int menu_index = 0);
battle_result battle_scene(const map_node& node, int floor);
// Map: the player picks the next node. Returns false if the player gave up the run instead.
bool map_scene_select(int& out_floor, int& out_lane);
void map_scene_view();   // read-only look at the map (B closes)
void starter_scene();
void catch_scene();
void evolve_scene();
void heal_scene();
void party_scene();
void type_chart_scene();

// START menu on the map: resume, party, Puzdex, types, give up. Returns true to give up the run.
bool map_menu_scene();

// The run's results. gave_up: the player quit (from a menu) rather than losing.
void end_scene(bool victory, bool gave_up = false);
void message_scene(const char* line1, const char* line2 = nullptr, int species = -1);

#endif
