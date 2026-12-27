#pragma once
#ifndef __GAME_ENGINE_UTIL_H__
#define __GAME_ENGINE_UTIL_H__

/* ---------- headers */

#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* Absolute indices below zero stand for a choice instead of an entry of the global multiplayer object type list. */
enum e_multiplayer_object_selection
{
    _multiplayer_object_selection_none = -1,
    _multiplayer_object_selection_default = -2,
    _multiplayer_object_selection_unchanged = -3,
    _multiplayer_object_selection_random = -4,
};

enum e_multiplayer_object_selection_string_id
{
    _multiplayer_object_selection_string_id_invalid = -1,
    _multiplayer_object_selection_string_id_empty = 0,
    _multiplayer_object_selection_string_id_default = 0x1,
    _multiplayer_object_selection_string_id_none = 0x14D,
    _multiplayer_object_selection_string_id_unchanged = 0x20376,
    _multiplayer_object_selection_string_id_random = 0x120003,
};

enum e_game_engine_game_object
{
    _game_engine_editor_biped_object = 0,
    _game_engine_editor_helper_object,
    _game_engine_game_object_ball,
    _game_engine_game_object_flag,
    _game_engine_game_object_bomb,
    _game_engine_game_object_influence_area,
    k_game_engine_game_object_count
};

enum e_weapon_addition_method;
enum e_weapon_set;
enum e_game_engine_round_condition;

/* ---------- definitions */

struct s_incident_metadata;
union real_point3d;

template<long k_maximum_count>
class c_static_string;

template<long k_maximum_count>
class c_static_wchar_string;

/* ---------- prototypes */

extern bool build_multiplayer_string(long player_index, wchar_t const * format, s_incident_metadata const * metadata, long buffer_size, wchar_t * buffer);
extern void game_engine_get_player_name(long player_index, c_static_wchar_string<256> * text);
extern long game_engine_add_starting_weapon_to_player(long unit_index, long weapon_definition_index, e_weapon_addition_method mode);

extern long game_engine_get_object_definition_index_from_global_object_type_index(long object_type_index);
extern long game_engine_get_global_object_type_count(void);
extern long game_engine_get_multiplayer_object_type_name(long object_type_index);
extern long game_engine_get_multiplayer_weapon_selection_absolute_index(long name);
extern long game_engine_get_multiplayer_weapon_selection_name(long absolute_index);
extern long game_engine_weapon_item_definition_index_from_absolute_weapons_selection_block_index(long absolute_index, e_weapon_set weapon_set);
extern long game_engine_get_multiplayer_equipment_selection_absolute_index(long name);
extern long game_engine_get_multiplayer_equipment_selection_name(long absolute_index);
extern long game_engine_get_multiplayer_equipment_definition_index(long absolute_index);
extern long game_engine_get_multiplayer_vehicle_selection_absolute_index(long name);
extern long game_engine_get_multiplayer_vehicle_selection_name(long absolute_index);
extern long game_engine_get_multiplayer_vehicle_definition_index(long absolute_index);
extern long game_engine_get_game_object_definition_index(long game_object_index);

extern void game_engine_handle_time_messages(long player_index, long new_score);
extern void game_engine_get_scenario_string(long string_id, c_static_wchar_string<256> * text);
extern bool game_engine_point_within_disc(real_point3d const * point, real_point3d const * center, float radius, float lower_height, float upper_height);
extern long player_get_composite_score(long player_index);
extern void get_living_or_connecting_team_count(long * out_living_player_index, long * out_living_or_connecting_team_count, long * out_total_team_count);
extern bool game_engine_round_condition_test(e_game_engine_round_condition condition);

template<long k_maximum_count>
void print_timer_seconds_to_string(long seconds, c_static_string<k_maximum_count> * string);

/* ---------- globals */

extern bool g_debug_suppress_all_game_engine_player_names;

/* ---------- public code */

template<long k_maximum_count>
void print_timer_seconds_to_wchar_string(long seconds, c_static_wchar_string<k_maximum_count> * string)
{
    long minutes = seconds / 60;
    long hours = minutes / 60;
    if (hours > 0)
    {
        string->append_print(L"%i:%02i:%02i", hours, minutes % 60, seconds % 60);
    }
    else if (minutes > 0)
    {
        string->append_print(L"%i:%02i", minutes, seconds % 60);
    }
    else
    {
        string->append_print(L"0:%02i", seconds);
    }
}
#endif // __GAME_ENGINE_UTIL_H__
