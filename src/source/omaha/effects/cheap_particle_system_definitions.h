#pragma once
#ifndef __CHEAP_PARTICLE_SYSTEM_DEFINITIONS_H__
#define __CHEAP_PARTICLE_SYSTEM_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_cheap_particle_emitter_type_count = 4,
    k_cheap_particle_emitter_version = 3,
    CHEAP_PARTICLE_EMITTER_TAG = 'cpem',
    CHEAP_PARTICLE_TYPE_LIBRARY_TAG = 'cptl',
};

/* ---------- definitions */

struct s_cheap_particle_type
{
    long name;
    float drag;
    float gravity;
    float turbulence;
    float collision_depth_range;
    float collision_elasticity;
    float collision_death;
    long collision_type_index;
    long orientation;
    float alpha;
    float red;
    float green;
    float blue;
    float intensity;
    float fade_start;
    float size_min;
    float size_max;
    float motion_blur_stretch;
    long texture_index;
    float texture_y_scale;

    static bool postprocess(long tag_index, void * element, bool new_tag);
    static bool on_new(void * element);
};

struct s_cheap_particle_type_library
{
    s_tag_block types;
    s_tag_block textures;
    s_tag_reference random;
    s_tag_reference turbulence;
    float turbulence_du_dt;
    float turbulence_dv_dt;
    float turbulence_du_dp;
    float turbulence_dv_dp;
    s_tag_reference type_texture;
    s_tag_reference render_texture;

    static s_cheap_particle_type_library const * get(long tag_index);
    s_cheap_particle_type const * get_type(long type_index) const;
    long find_type_by_name(long name) const;
};

struct s_cheap_particle_type_weight
{
    long name;
    float weight;
};

struct s_cheap_particle_scalar_object_function
{
    long input_variable;
    long range_variable;
    c_function_definition mapping;
};

struct s_cheap_particle_emitter
{
    short flags;
    short version;
    float spawn_rate;
    s_cheap_particle_scalar_object_function spawn_rate_function;
    float lod_fade_start;
    float lod_fade_end;
    s_cheap_particle_type_weight types[k_cheap_particle_emitter_type_count];
    float lifetime_min;
    float lifetime_max;
    s_tag_reference position_texture;
    float position_scale;
    float position_flatten;
    s_tag_reference velocity_texture;
    float directionality_min;
    float directionality_max;
    float speed_scale_min;
    float speed_scale_max;
    float subframe_offset_min;
    float subframe_offset_max;
    float rotation_randomness;
    float particle_scale_modifier;
    float lighting_contrast;
    float lighting_offset;
    float lighting_min;
    float lighting_max;
    vector4d spawn_params0;
    vector4d spawn_params1;
    vector4d spawn_params2;
    vector4d spawn_params3;
    vector4d spawn_params4;
    s_tag_reference type_library;

    static bool on_new(void * element);
    static void on_save(long tag_index);
    static s_cheap_particle_emitter * get_modifiable(long tag_index);
    static bool postprocess(long tag_index, bool new_tag);
    float calculate_LOD_scale(float distance) const;
};

/* ---------- prototypes */

void type_library_compile_callback(long tag_index, long field_index, char * buffer, long buffer_size);

/* ---------- globals */

/* ---------- public code */

#endif // __CHEAP_PARTICLE_SYSTEM_DEFINITIONS_H__

