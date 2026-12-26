#pragma once
#ifndef __EFFECT_GLOBALS_H__
#define __EFFECT_GLOBALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_effect_globals_definition_tag = 'effg',
};

enum e_effect_priority
{
    _effect_priority_normal = 0,
    _effect_priority_high,
    _effect_priority_essential,
    k_effect_priority_max,
};

enum e_effect_holdback_type
{
    _effect_holdback_type_effect = 0,
    _effect_holdback_type_event,
    _effect_holdback_type_location,
    _effect_holdback_type_lightprobe,
    _effect_holdback_type_effect_message,
    _effect_holdback_type_beam_system,
    _effect_holdback_type_beam_location,
    _effect_holdback_type_beam,
    _effect_holdback_type_beam_profile_row,
    _effect_holdback_type_contrail_system,
    _effect_holdback_type_contrail_location,
    _effect_holdback_type_contrail,
    _effect_holdback_type_contrail_profile_row,
    _effect_holdback_type_decal_system,
    _effect_holdback_type_decal,
    _effect_holdback_type_decal_vertex,
    _effect_holdback_type_decal_index,
    _effect_holdback_type_light_volume_system,
    _effect_holdback_type_light_volume_location,
    _effect_holdback_type_light_volume,
    _effect_holdback_type_light_volume_profile_row,
    _effect_holdback_type_particle_system,
    _effect_holdback_type_particle_location,
    _effect_holdback_type_particle_emitter,
    _effect_holdback_type_cpu_particle,
    _effect_holdback_type_gpu_particle_row,
    _effect_holdback_type_contrail_queue,
    _effect_holdback_type_particle_queue,
    k_effect_holdback_type_max,
};

/* ---------- definitions */

struct s_tag_reference_definition;

struct s_effect_component_holdbacks
{
    struct s_holdback
    {
        long priority_type;
        unsigned long absolute_count;
        float relative_percentage;
        long available_count;
    };

    long holdback_type;
    unsigned long overall_budget;
    s_tag_block priorities;

    s_holdback *get_holdback_modifiable(long index);
    s_holdback const *get_holdback(long index) const;

    static bool holdback_compare_proc(void const *a, void const *b, void const *context);
    static bool postprocess_block_proc(long tag_index, void *element, bool for_editor);
};

struct s_effect_global_spawn_effects
{
    s_tag_reference biped_spawn_effect;
    s_tag_reference vehicle_spawn_effect;
    s_tag_reference weapon_spawn_effect;
};

struct s_effect_globals_definition
{
    s_tag_block holdbacks;
    s_tag_reference grunt_birthday_effect;
    s_tag_block multiplayer;
    s_tag_block survival;
    s_tag_block campaign;

    s_effect_component_holdbacks *get_component_holdback_modifiable(long index);
    s_effect_component_holdbacks const *get_component_holdback(long index) const;

    static bool component_holdback_compare_proc(void const *a, void const *b, void const *context);
    static bool postprocess_proc(c_tag_index tag_index, bool for_editor);
};

/* ---------- prototypes */

extern char const *effect_globals_get_priority_name(unsigned char priority);

/* ---------- globals */

extern s_effect_globals_definition const *const effect_globals;
extern char const *g_effect_priority_names[k_effect_priority_max];
extern s_tag_reference_definition global_effect_reference;
extern s_tag_reference_definition global_effect_globals_reference;
extern s_tag_block_definition effect_globals_block;
extern struct s_tag_group effect_globals_group;

/* ---------- public code */

#endif // __EFFECT_GLOBALS_H__

