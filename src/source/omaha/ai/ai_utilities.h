#pragma once
#ifndef __AI_UTILITIES_H__
#define __AI_UTILITIES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

union real_point3d;

/* ---------- prototypes */

extern bool create_runtime_point_set(char const * name);
extern bool add_runtime_point_to_set(char const * point_set_name, char const * point_name, float x, float y, float yaw, float pitch);
extern bool add_runtime_point_to_set_from_camera(char const * point_set_name, char const * point_name, float yaw, float pitch);
extern bool add_spawn_point_to_squad_from_pointref(char const * squad_name, char const * spawn_point_name, long cell_index, long point_ref);
extern bool add_spawn_point_to_squad_from_camera(char const * squad_name, char const * spawn_point_name, long cell_index, float distance);
extern bool add_spawn_point_to_squad(char const * squad_name, char const * spawn_point_name, long cell_index, real_point3d const * position);
extern bool create_runtime_squad(char const * squad_name);
extern long add_cell_to_runtime_squad(char const * squad_name, long character_tag_index);
extern bool set_squad_team_index(char const * squad_name, short team_index);
extern bool set_spawn_point_variants(long ai_index, long actor_variant, long vehicle_variant);
extern long get_squad_cell_count(char const * squad_name);
extern bool set_cell_spawn_count(char const * squad_name, long cell_index, long count);
extern bool set_spawn_point_weapons(long ai_index, long primary_weapon_tag_index, long secondary_weapon_tag_index);
extern bool set_spawn_point_vehicle(long ai_index, long vehicle_tag_index);

extern float ai_get_situation_danger_score(long actor_index);
extern float ai_get_weapon_score(long actor_index, long weapon_index, float maximum_distance);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_UTILITIES_H__

