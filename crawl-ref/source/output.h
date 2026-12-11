/**
 * @file
 * @brief Functions used to print player related info.
**/

#pragma once

class formatted_string;
struct item_def;

#ifdef DGL_SIMPLE_MESSAGING
void update_message_status();
#endif

void reset_hud();
int contamination_hud_clear_width(bool compact, int contamination_percent = 200);

void update_turn_count();

void print_stats();
void print_stats_level();
void draw_border();

int wielded_weapon_colour(const item_def &weapon);
formatted_string status_light_text(int status, bool top_bar);

#ifndef USE_TILE_LOCAL
void smallterm_warning();
#endif

#ifdef USE_TILE_LOCAL
// The status of the light at the given coordinates, or -1 if none.
int status_light_at(int x, int y);
#endif

void redraw_screen(bool show_updates = true);

string mpr_monster_list(bool past = false, bool show_glyphs = false);
int update_monster_pane();

int equip_slot_by_name(const char *s);

int stealth_pips();

vector<string> player_passive_effects();

void print_overview_screen();

vector<formatted_string> get_overview_resistances(vector<char> &equip_chars,
                                                  int sw, bool wrap_items);

string dump_overview_screen();
