#pragma once
#ifndef __GAME_ENGINE_COOP_SPAWNING_H__
#define __GAME_ENGINE_COOP_SPAWNING_H__

/* ---------- headers */

#include "omaha\game\game_coop_spawning_globals.h"
#include "omaha\game\players.h"

/* ---------- constants */

/* ---------- definitions */

enum e_loadout_palette_type;

class c_coop_spawning
{
public:
    static void initialize(void);
    static void dispose(void);
    static void initialize_for_new_map(void);
    static void dispose_from_old_map(void);

    static long get_player_cooldown_time_ticks(void);
    static long get_backfield_cooldown_time_ticks(void);
    static long get_unsafe_spawn_time_ticks(void);
    static long get_teammate_damage_time_ticks(void);
    static long get_dead_body_switch_time_ticks(void);
    static long get_loadout_menu_suppression_time_ticks(void);
    static long get_loadout_menu_cooldown_time_ticks(void);
    static long get_loadout_initial_choice_time_ticks(void);
    static long get_maximum_spawn_suppression_time_ticks(void);

    static bool push_to_spawn_enabled(void);
    static bool should_show_marker(void);
    static bool extermination_synchs_timers(void);
    static bool extermination_synchs_location(void);
    static bool rotation_allowed_on_player(void);
    static bool rotation_allowed_on_object(void);
    static bool should_display_loadout_menu(e_loadout_palette_type old_palette_type, e_loadout_palette_type new_palette_type);
    static bool player_can_respawn_on_players(long player_index);
    static bool player_can_respawn_on_objects(long player_index);

    static void set_loadout_menu_suppression_time_seconds(long seconds);
    static void set_loadout_menu_cooldown_time_seconds(long seconds);
    static void set_loadout_initial_choice_time_seconds(long seconds);
    static void set_maximum_spawn_suppression_time_seconds(long seconds);

    static e_player_respawn_failure get_player_safety_status(long player_index);
    static bool target_is_near_enemy(long player_index, long object_index);
    static bool player_is_valid_respawn_target(long dead_player_index, long target_player_index);
    static bool object_is_valid_respawn_target(long dead_player_index, long object_index);
    static void player_get_next_respawn_target(long dead_player_index, long current_player_index, long current_object_index, long search_direction, long * player_index_out, long * object_index_out);
    static void player_changed_respawn_target(long player_index);

    static float get_nearby_enemy_cylinder_height(void);
    static float get_nearby_enemy_cylinder_radius(void);
    static bool safety_check_in_use(e_player_respawn_failure check);
    static bool safety_check_prevents_spawn(e_player_respawn_failure check);
    static bool player_is_in_soft_kill_volume(long player_index);
    static bool player_is_in_enemy_territory(long player_index);
    static bool player_is_recently_damaged(long player_index);
    static bool player_is_near_enemy(long player_index);
    static bool player_is_near_projectiles(long player_index);
    static long player_get_next_respawn_target_player(long dead_player_index, long current_player_index, long search_direction);
    static long player_get_next_respawn_target_object(long dead_player_index, long current_object_index, long search_direction);
};

/* ---------- prototypes */

extern s_coop_spawning_globals_definition const * try_and_get_coop_spawning_globals(void);
extern s_coop_spawning_globals_definition const * get_runtime_coop_spawning_globals(void);
extern s_coop_spawning_globals_definition * get_runtime_coop_spawning_globals_writeable(void);

/* ---------- globals */

extern bool g_render_coop_spawn_safety_status_tests;

/* ---------- public code */

#endif // __GAME_ENGINE_COOP_SPAWNING_H__
