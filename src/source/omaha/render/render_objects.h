#pragma once
#ifndef __RENDER_OBJECTS_H__
#define __RENDER_OBJECTS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\render_methods\render_method_submit.h"

/* ---------- constants */

enum e_object_entry_point_flags
{
    _object_entry_point_flag_bit_2 = 2,
    _object_entry_point_flag_bit_3 = 3,
    _object_entry_point_flag_bit_4 = 4,
    _object_entry_point_flag_bit_5 = 5,
    k_object_entry_point_flag_count = 8,
};

enum e_pass
{
    _pass_albedo = 0,
    _pass_static_lighting = 2,
    _pass_z_only = 3,
    _pass_first_person_lights = 5,
    _pass_shadow_generate = 6,
    _pass_water = 11,
};

enum e_output_user_index;

/* ---------- definitions */

struct s_visible_object_render_visibility;
struct s_mesh;
struct s_render_geometry;

struct s_data_array;

struct object_render_state
{
    union
    {
    unsigned char pad0[0x118];
        struct
        {
            unsigned char unknown_00[5];
            unsigned char suppress_probe_sampling;
        };
    };
    s_shader_extern_info render_info;   // 0x118 (280)
};

struct render_first_person_model
{
    long render_model_index;            // 0x00
    long object_index;                  // 0x04
    long pad8;                          // 0x08
    real_matrix4x3 node_matrices[120];  // 0x0C
};

struct s_render_object_first_person_globals
{
    unsigned char pad0[0x08];
    long first_person_model_count;      // 0x08
    render_first_person_model first_person_models[1]; // 0x0C
};

class c_object_renderer
{
public:
    static void render_occlusions(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void initialize(void);
    static void render_shadows_generate(long shadow_index, c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points, long render_mode, bool use_stencil);
    static void render_object_widgets(e_pass pass);
    static void render_unattached_widgets(e_pass pass);
    static void render_attachments(e_output_user_index user_index);
    static void render_object_attachments(e_output_user_index user_index, long object_index);
    static void render_single_pass_lighting(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_static_lighting(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_albedo(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_object_occlusion_boxes(long player_window_index);
    static void render_z_prepass(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_lights(e_pass pass, c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_imposters(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points, long render_mode);
    static void render_albedo_decals(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void submit_and_render_sky(long a1, long player_window_index);
    static void render_transparents(void);

protected:
    friend class c_render_shield;
    friend struct s_render_shield_parts;

    static void setup_conditional_render(long render_index);
    static void end_conditional_render(long render_index);
    static void setup_shared_state_for_mesh_part(
        s_visible_object_render_visibility const * visibility_object,
        s_render_geometry const * render_geometry,
        s_mesh const * mesh,
        long region_index,
        bool is_instance,
        bool is_transparent);
    static void setup_shared_state_after_mesh_part(
        s_render_geometry const * render_geometry,
        s_mesh const * mesh);

    friend struct s_render_fur_parts;
};

/* ---------- prototypes */

extern bool render_object_is_first_person_or_child_weapon(e_output_user_index output_user_index, long object_index);
extern bool render_object_is_third_person(e_output_user_index output_user_index, long object_index);

extern void render_objects_initialize(void);
extern void render_objects_initialize_for_new_map(void);
extern void render_objects_dispose_from_old_map(void);
extern void render_objects_dispose(void);
extern void render_objects_prepare_for_window(e_output_user_index user_index);
extern long object_get_cached_render_state(long object_index);
extern void render_object_invalidate_render_state(long object_index);

/* ---------- globals */

extern __declspec(thread) s_data_array * cached_object_render_states;
extern s_render_object_first_person_globals render_object_globals;

/* ---------- public code */

#endif // __RENDER_OBJECTS_H__

