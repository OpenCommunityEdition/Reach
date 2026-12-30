#pragma once
#ifndef __EFFECTS_H__
#define __EFFECTS_H__

/* ---------- headers */

#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_match_all_markers
{
    _match_all_markers_no = 0,
    _match_all_markers_yes
};

enum e_effect_deterministic
{
    _effect_not_deterministic = 0,
    _effect_deterministic
};

/* ---------- definitions */

struct s_damage_owner;
union rgb_color;

enum { k_common_effect_vector_count = 7 };

struct effect_vector_field
{
    void * identifier;
    void (* translational)(vector3d *, real_point3d const *, void *);
    void (* angular)(vector3d *, real_point3d const *, void *);
};

struct s_effect_vector
{
    real_point3d position;
    vector3d forward;
    long name;
};

struct effect_datum
{
    unsigned short identifier;
    unsigned char pad_02[0xB0 - 0x02];
};

struct event_datum
{
    unsigned short identifier;
    unsigned char flags;
    unsigned char block_index;
    unsigned short counter;
    long next_datum_index;
    float time;
    float duration;
};

struct effect_location_datum
{
    unsigned short identifier;
    unsigned char pad_02[0x4C - 0x02];
};

/* ---------- prototypes */

extern long effect_new_unattached_from_markers_lite(c_tag_index definition_index, s_damage_owner const * owner, struct s_damage_reporting_info const & reporting, long vector_count, s_effect_vector const * vectors, plane3d const * plane, s_location const * location, e_effect_deterministic deterministic);

extern long effect_new_from_object(
    c_tag_index effect_definition_index,
    struct s_damage_owner const * damage_owner,
    struct s_damage_reporting_info const & damage_reporting_info,
    long object_index,
    float velocity,
    float angular_velocity,
    union rgb_color const * color,
    effect_vector_field const * vector_field,
    e_effect_deterministic deterministic);

extern long effect_new_attached_from_marker_name(
    c_tag_index effect_definition_index,
    struct s_damage_owner const * damage_owner,
    struct s_damage_reporting_info const & damage_reporting_info,
    long object_index,
    short node_index,
    long marker_name,
    float velocity,
    float angular_velocity,
    union rgb_color const * color,
    struct effect_vector_field const * vector_field,
    long flags,
    e_effect_deterministic deterministic,
    bool force_local);

extern void effects_handle_game_state_after_load(long game_state_proc_flags);
extern void effects_globals_initialize_from_tags(void);
extern void effects_handle_tag_changes(void);
extern long effect_new_from_point_vector(class c_tag_index effect_definition_index, union real_point3d const * point, union vector3d const * up, union vector3d const * forward, e_match_all_markers match_all_markers, e_effect_deterministic deterministic, struct plane3d const * plane, struct s_location const * location);
extern long effect_new_from_point_vector_damage(c_tag_index effect_definition_index, struct s_damage_reporting_info const & damage_reporting_info, struct s_damage_owner const * damage_owner, union real_point3d const * point, union vector3d const * up, union vector3d const * forward, e_match_all_markers match_all_markers, e_effect_deterministic deterministic, struct plane3d const * plane, struct s_location const * location);

extern void build_common_effect_vectors(real_point3d const * position, vector3d const * direction, vector3d const * normal, s_effect_vector * effect_vectors);
extern long effect_new_unattached_from_markers_ex(
    c_tag_index definition_index,
    s_damage_owner const * damage_owner,
    long marker_name,
    vector3d const * velocity,
    long effect_vector_count,
    s_effect_vector const * effect_vectors,
    plane3d const * location_constraint_plane,
    s_location const * location,
    float scale_a,
    float scale_b,
    rgb_color const * color,
    effect_vector_field const * impulse_field,
    long unknown,
    e_effect_deterministic deterministic);

extern bool dangerous_effects_near_player(void);

/* ---------- globals */

/* ---------- public code */

extern long effect_new_weather(c_tag_index tag_index);
extern void effect_refresh_location(long effect_index, s_cluster_reference const * cluster_reference);
extern void effect_handle_deleted_atmosphere(long effect_index);
extern bool effect_ping(long effect_index, long effect_definition_index, float scale_a, float scale_b, bool loop);
extern void effect_delete(long effect_index);
extern void effect_new_attached_from_particle(c_tag_index effect_definition_index, long object_index, unsigned char primary_scale_input, unsigned char secondary_scale_input, real_point3d const * position, vector3d const * forward, vector3d const * normal, float scale_a, float scale_b, s_location const * location);

#endif // __EFFECTS_H__

