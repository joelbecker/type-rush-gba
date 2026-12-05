#ifndef SCENES_H
#define SCENES_H

#include "run_state.h"

enum class title_choice { new_run, dex };
enum class battle_result { won, lost, restart };

// Title screen with the main menu. show_menu skips "PRESS START" (coming back from the Dex).
title_choice title_scene(uint32_t& seed, bool show_menu = false);
battle_result battle_scene(const map_node& node, int floor);
void map_scene_select(int& out_floor, int& out_lane);
void map_scene_view();   // read-only look at the map (B closes)
void starter_scene();
void catch_scene();
void evolve_scene();
void heal_scene();
void party_scene();
void type_chart_scene();
void end_scene(bool victory);
void message_scene(const char* line1, const char* line2 = nullptr, int species = -1);

#endif
