#pragma once
#ifndef __ACTIVITIES_H__
#define __ACTIVITIES_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_max_activity_variants = 10,
};

enum e_ai_posture
{
    _ai_posture_none = 0,
    k_ai_posture_count = 54,
};

enum e_posture_category
{
    _posture_category_none = 0,
    _posture_category_closed = 1,
    _posture_category_open = 2,
};

enum e_activity_type
{
    _activity_type_none = 0,
    _activity_type_behavior = 1,
    _activity_type_posture = 2,
};

enum e_activity_default_stance
{
    _activity_default_stand = 0,
    _activity_default_crouch = 1,
};

enum e_activity_exit_condition
{
    _activity_exit_never = 0,
    _activity_exit_active = 1,
    _activity_exit_visible = 2,
    _activity_exit_bumped_by_player = 3,
    k_activity_exit_count = 4,
};

enum e_activity_weapon_state
{
    _activity_weapon_stowed = 0,
    _activity_weapon_drawn = 1,
    _activity_weapon_default = 2,
};

enum e_activity
{
    _activity_none = 0,
    _activity_sleep = 19,
    k_activity_count = 31,
};

enum e_patrol_definition_types
{
    _patrol_definition_fire_team = 0,
    _patrol_definition_cell = 1,
    _patrol_definition_spawn_point = 2,
    k_patrol_definition_type_count = 3,
};

enum
{
    NUMBER_OF_ACTOR_COMBAT_STATUS_LEVELS = 10,
    _actor_combat_status_alert = 2,
    _actor_combat_status_certain = 6,
};

/* ---------- definitions */

struct s_posture_info
{
    e_ai_posture posture;
    long posture_name;
    e_posture_category category;
    short vocalization;
    bool use_posture_physics;
    bool flag_1;
    bool flag_2;
};

struct s_activity_info
{
    e_activity_type type;
    e_activity_default_stance default_stance;
    e_activity_exit_condition exit_condition;
    e_activity_weapon_state weapon_state;
};

struct s_location;

/* ---------- prototypes */

extern void activities_initialize(void);
extern s_posture_info const * posture_info_get(e_ai_posture posture_index);
extern e_ai_posture posture_get_by_name(long name);
extern s_posture_info const * posture_info_get_by_name(long name);
extern long activity_get_posture_name(long activity_index, long variant_index);
extern bool activity_index_get_by_name(long name, short * activity_index_ref, short * variant_index_ref);
extern bool actor_activity_set(long actor_index, long activity_name, short point_set_index, e_patrol_definition_types patrol_definition_type);
extern bool actor_activity_set(long actor_index, short activity_index, short variant_index, short point_set_index, e_patrol_definition_types patrol_definition_type);
extern void actor_activity_reset(long actor_index);
extern s_tag_block const * actor_get_patrol_block(long actor_index, short * mode_ref);
extern void activity_handle_spawn_point_change(short squad_index, short spawn_point_index);

// Missing prototypes from existing Reach headers (avoid modifying Reach\src):
extern vector3d * vector3d_from_euler_angles2d(vector3d * result, euler_angles2d const * angles);
extern void object_set_position(long object_index, real_point3d const * position, vector3d const * forward, vector3d const * up, s_location const * location);

/* ---------- globals */

extern long const g_activity_names[k_activity_count];
extern e_ai_posture const g_activity_posture_variants[k_activity_count][k_max_activity_variants];
extern s_activity_info const g_activity_info[k_activity_count];
extern s_posture_info const g_posture_info[k_ai_posture_count];
extern short g_activity_exit_combat_status[k_activity_exit_count];
extern short g_variant_counts[k_activity_count];

/* ---------- public code */

#endif // __ACTIVITIES_H__
