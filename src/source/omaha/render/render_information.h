#pragma once
#ifndef __RENDER_INFORMATION_H__
#define __RENDER_INFORMATION_H__

/* ---------- headers */

#include "omaha\cubemaps\cubemap_sample.h"
#include "omaha\geometry\geometry_sampling.h"
#include "omaha\math\color_math.h"
#include "omaha\visibility\visibility_collection.h"

/* ---------- constants */

enum e_pass;

/* ---------- definitions */

struct s_shader_extern_lighting_info
{
    real_vector3d shadow_direction;
    s_geometry_sample lightprobe_sample;
    c_dynamic_cubemap_sample cubemap_state;
    long cinematic_sh_light_index;
    union
    {
    unsigned char reserved[0x14];
        unsigned long change_colors[4];
    };
};

struct s_shader_extern_info
{
    long context;
    long unused_04;
    s_shader_extern_lighting_info lighting;
    long memory_pool_designator;
    long cpu_memory_pool_designator;
    long secondary_memory_pool_designator;
    long tertiary_memory_pool_designator;
    real_vector4d dynamic_parameters_0;
    real_vector4d dynamic_parameters_1;
};

struct s_render_fullscreen_text_context
{
    char const * string;
    real_rgb_color const * text_color;
    real_rgb_color const * shadow_color;
    float font_scale;
};

#ifndef __PROFILE_ENVIRONMENT_ARTIST_DATA_DEFINED__
#define __PROFILE_ENVIRONMENT_ARTIST_DATA_DEFINED__
struct s_profile_environment_artist_data
{
    float gpu_ms;
    long object_vertices_k;
    long object_vertices_max_k;
    long object_indices_k;
    long object_indices_max_k;
    long object_types[4];
    long bwv_objects_max;
    long other_objects_max;
    long object_shader_count;
    long object_shader_max;
    long object_imposter_count;
    long object_imposter_max;
    long object_imposter_vertices_k;
    long object_imposter_indices_k;
    long object_imposter_indices_max_k;
    long object_imposter_vertices_max_k;
    long skinning_current_k;
    long skinning_max_k;
    long skinning_peak_k;
    long cpu_dynamic_light_count[4];
    long cpu_dynamic_light_max_count;
    long gpu_dynamic_light_count[4];
    long gpu_dynamic_light_max_count;
    long screenspace_dynamic_light_count[4];
    long screenspace_dynamic_light_max_count;
    long dynamic_shadow_count;
    long shadow_generate_count;
    long instance_count;
    long instance_max;
    long instance_vertices_k;
    long instance_vertices_max_k;
    long instance_indices_k;
    long instance_indices_max_k;
    long instance_imposter_group_count;
    long instance_imposter_individual_count;
    long instance_imposter_group_max;
    long instance_imposter_individual_max;
    long instance_imposter_vertices_k;
    long instance_imposter_indices_k;
    long instance_imposter_vertices_max_k;
    long instance_imposter_indices_max_k;
    long cluster_count;
    long cluster_max;
    long cluster_vertices_k;
    long cluster_vertices_max_k;
    long cluster_indices_k;
    long cluster_indices_max_k;
    long env_shader_count;
    long env_shader_max;
    long decorators_rendered;
    long decorators_vertices_k;
    long decorators_decimated_vertices_k;
    long decorators_dp_calls;
    long decorators_vertices_max_k;
    long lighting_raycast_count;
    long single_pass_rendered;
    long instance_setup;
};
#endif

class c_render_information
{
public:
    enum e_attribution
    {
        _attribution_structure = 0,
        _attribution_instance,
        _attribution_decorator,
        _attribution_object,
        _attribution_instance_imposter,
        _attribution_object_imposter,
        k_number_of_attribution_sources,
    };

    enum e_modifier
    {
        _modifier_albedo = 0,
        _modifier_static_lighting,
        _modifier_dynamic_light,
        _modifier_dynamic_shadow,
        _modifier_transparent,
        _modifier_single_pass,
        k_number_of_modifiers,
    };

    enum e_render_object_type
    {
        _render_object_type_biped = 0,
        _render_object_type_vehicle,
        _render_object_type_weapon,
        _render_object_type_other,
        k_number_of_render_object_types,
    };

    static void add_index_count(long count);
    static void add_vertex_count(long count);
    static void add_shader_count(long count);
    static void clear_frame(void);
    static void set_attribution(e_attribution attributee, e_modifier modifyee);
    static void add_shadow_count(long count);
    static void add_raycast_count(long count);
    static e_modifier pass_to_modifier(e_pass pass);
    static void add_visibility_counters(e_collection_type collection_type);

    static e_attribution current_attributee;
    static e_modifier current_modifyee;
    static long indices_counters[k_number_of_attribution_sources][k_number_of_modifiers];
    static long vertices_counters[k_number_of_attribution_sources][k_number_of_modifiers];
    static long object_types[k_number_of_render_object_types][k_number_collection_types];
    static long total_object_count[k_number_collection_types];
    static long object_imposter_count[k_number_collection_types];
    static long shader_count[k_number_of_attribution_sources];
    static long cpu_dynamic_light_count[4];
    static long gpu_dynamic_light_count[4];
    static long screenspace_dynamic_light_count[4];
    static long dynamic_shadow_count;
    static long cluster_count[k_number_collection_types];
    static long instance_count[k_number_collection_types];
    static long instance_imposter_group_count[k_number_collection_types];
    static long instance_imposter_individual_count[k_number_collection_types];
    static long sky_count;
    static long lighting_raycast_count;
};

/* ---------- prototypes */

extern void profile_environment_artist_display(char * buffer, long buffer_size);
extern void profile_environment_artist_fetch(s_profile_environment_artist_data * data);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_INFORMATION_H__

