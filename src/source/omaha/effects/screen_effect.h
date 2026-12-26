#ifndef __SCREEN_EFFECT_H__
#define __SCREEN_EFFECT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\color_math.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

enum e_output_user_index;

/* ---------- constants */

enum
{
    k_maximum_global_screen_effects = 10,
    k_maximum_screen_effect_shaders = 8,
};

/* ---------- definitions */

struct s_screen_effect_settings
{
    float exposure_boost;               // 0x00
    float exposure_deboost;             // 0x04
    float hue_left;                     // 0x08
    float hue_right;                    // 0x0C
    float saturation;                   // 0x10
    float desaturation;                 // 0x14
    float contrast_enhance;             // 0x18
    float gamma_enhance;                // 0x1C
    float gamma_reduce;                 // 0x20
    float bright_noise;                 // 0x24
    float dark_noise;                   // 0x28
    real_linear_rgb_color color_filter; // 0x2C
    real_linear_rgb_color color_floor;  // 0x38
    float tron;                         // 0x44
    float motion_suck;                  // 0x48
    vector3d motion_suck_direction;     // 0x4C
    float horizontal_blur;              // 0x58
    float vertical_blur;                // 0x5C
    float vision_mode;                  // 0x60
    float hud_fade;                     // 0x64

    void set_defaults(void);
    void accumulate_settings(s_screen_effect_settings const * source, vector3d const * direction, float falloff);
};

struct s_screen_effect_camera_settings
{
    float fov_in;        // 0x00
    float fov_out;       // 0x04
    float screen_shake;  // 0x08

    void set_defaults(void);
    void accumulate_settings(s_screen_effect_camera_settings const * source, vector3d const * direction, float falloff);
};

struct s_screen_effect_shader_settings
{
    s_tag_reference screen_shader; // 0x00 (index at 0x0C)
};

struct s_screen_effect_shader_sample_entry
{
    long tag_index;    // 0x00
    float falloff;     // 0x04
    float time;        // 0x08
    long sort_order;   // 0x0C
    long object_index; // 0x10
};

struct s_screen_effect_shader_sample_result
{
    s_screen_effect_shader_sample_entry shaders[k_maximum_screen_effect_shaders]; // 0x00
    long shader_count; // 0xA0

    void set_defaults(void);
    void accumulate_settings(s_screen_effect_shader_settings const * settings, float falloff, float time, long object_index);
};

struct s_single_screen_effect_definition
{
    enum e_flags
    {
        _single_screen_effect_debug_disable_bit = 0,
        _single_screen_effect_allow_effect_outside_radius_bit,
        _single_screen_effect_unattached_bit,
        _single_screen_effect_first_person_only_bit,
        _single_screen_effect_third_person_only_bit,
        _single_screen_effect_disable_distance_angle_falloff_bit,
        _single_screen_effect_only_affects_attached_object_bit,
        k_single_screen_effect_flag_count,
    };

    enum e_hidden_flags
    {
        _single_screen_effect_hidden_update_thread_bit = 0,
        _single_screen_effect_hidden_render_thread_bit,
        k_single_screen_effect_hidden_flag_count,
    };

    long name; // 0x00
    c_flags_no_init<e_flags, unsigned short, k_single_screen_effect_flag_count, s_default_enum_string_resolver> flags;  // 0x04
    c_flags_no_init<e_hidden_flags, unsigned short, k_single_screen_effect_hidden_flag_count, s_default_enum_string_resolver> hidden_flags; // 0x06
    float radius; // 0x08
    c_function_definition distance_falloff; // 0x0C
    float time_delay; // 0x20
    float lifetime; // 0x24
    c_function_definition time_falloff; // 0x28
    c_function_definition angle_falloff; // 0x3C
    long object_falloff_input; // 0x50
    long object_falloff_range_input; // 0x54
    c_function_definition object_falloff; // 0x58
    s_screen_effect_settings settings; // 0x6C
    s_screen_effect_camera_settings camera_settings; // 0xD4
    s_screen_effect_shader_settings shader_settings; // 0xE0

    bool is_visible(float time, long attached_object_index, e_output_user_index output_user_index) const;
    float evaluate_falloff(float distance_world, float angle_radians, float time_seconds, long object_index, float * out_time_input) const;
    static bool on_new(void * element);
    static bool postprocess(long tag_index, void * element, bool for_editor);
};

struct s_area_screen_effect_definition
{
    enum { k_maximum_effects_per_tag = 8 };

    enum e_flags
    {
        _area_screen_effect_play_sequentially_bit = 0,
        _area_screen_effect_debug_this_screen_effect_bit,
        _area_screen_effect_force_delete_when_attached_to_dead_object_bit,
        _area_screen_effect_allow_only_one_instance_per_object_bit,
        k_area_screen_effect_flag_count,
    };

    enum e_hidden_flags
    {
        _area_screen_effect_hidden_update_thread_bit = 0,
        _area_screen_effect_hidden_render_thread_bit,
        k_area_screen_effect_hidden_flag_count,
    };

    c_flags_no_init<e_flags, unsigned short, k_area_screen_effect_flag_count, s_default_enum_string_resolver> flags;    // 0x00
    c_flags_no_init<e_hidden_flags, unsigned short, k_area_screen_effect_hidden_flag_count, s_default_enum_string_resolver> hidden_flags; // 0x02
    s_tag_block effects; // 0x04

    static s_area_screen_effect_definition const * get(long tag_index);
    s_single_screen_effect_definition const * get_effect(long index) const;
    s_single_screen_effect_definition * get_effect_modifiable(long index) const;
    static bool on_new(void * element);
    static bool postprocess(long tag_index, void * element, bool for_editor);
};

struct s_screen_effect_datum
{
    enum e_position_type
    {
        _position_fixed_worldspace = 0,
        _position_attached_to_object,
    };

    enum e_flags
    {
        _screen_effect_datum_persist_if_object_dies_bit = 0,
        _screen_effect_datum_bit_1,
        _screen_effect_datum_die_if_object_dead_bit,
        k_screen_effect_datum_flag_count,
    };

    short identifier; // 0x00
    unsigned char position_type; // 0x02
    c_flags_no_init<e_flags, unsigned char, k_screen_effect_datum_flag_count, s_default_enum_string_resolver> flags;      // 0x03
    long definition_index; // 0x04
    float time_accumulator; // 0x08
    real_point3d world_position; // 0x0C
    union
    {
        struct
        {
            long object_index;          // 0x00
            short node_index;           // 0x04
            short pad;                  // 0x06
            real_point3d node_position; // 0x08
        } attached_to_object;           // 0x00
    } position;                         // 0x18

    bool update_position(void);
    long get_attached_object_index(void);
    static s_screen_effect_datum * get(long screen_effect_datum_index);
};

struct s_global_screen_effect_entry
{
    long tag_index;
    float alpha;
    float time_input;
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\effects\\screen_effect.h"

class c_global_screen_effect_state
{
public:
    c_global_screen_effect_state(void);
    void add_screen_effect(long tag_index, float time_input);
    long get_tag_index(long screen_effect_index)
    {
        if (!(screen_effect_index >= 0 && static_cast<unsigned long>(screen_effect_index) < k_maximum_global_screen_effects))
        {
            if (!assert_handle("VALID_INDEX(screen_effect_index, NUMBEROF(m_screen_effects))", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 57))
            {
                if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
            }
        }
        return m_screen_effects[screen_effect_index].tag_index;
    }
    long get_time_input(long screen_effect_index)
    {
        if (!(screen_effect_index >= 0 && static_cast<unsigned long>(screen_effect_index) < k_maximum_global_screen_effects))
        {
            if (!assert_handle("VALID_INDEX(screen_effect_index, NUMBEROF(m_screen_effects))", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 73))
            {
                if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); }
            }
        }
        return static_cast<long>(m_screen_effects[screen_effect_index].time_input);
    }

private:
    s_global_screen_effect_entry m_screen_effects[k_maximum_global_screen_effects];
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

extern void screen_effect_initialize(void);
extern void screen_effect_initialize_for_new_map(void);
extern void screen_effect_dispose_from_old_map(void);
extern void screen_effect_dispose(void);
extern void screen_effect_reset(void);
extern void screen_effect_update(float dt);
extern void screen_effect_destroy(long screen_effect_datum_index);
extern long screen_effect_new(long definition_index, long object_index, short node_index, real_point3d const * position);
extern void screen_effect_sample(e_output_user_index output_user_index, real_point3d const * sample_position, vector3d const * sample_forward, s_screen_effect_settings * result, s_screen_effect_shader_sample_result * shader_result);
extern void screen_effect_sample_camera(e_output_user_index output_user_index, real_point3d const * sample_position, vector3d const * sample_forward, s_screen_effect_camera_settings * result);
extern float screen_effect_apply_field_of_view_scale(e_output_user_index output_user_index, real_point3d const * sample_position, vector3d const * sample_forward, float field_of_view);
extern void screen_effect_get_camera_shake(e_output_user_index output_user_index, float * out_primary_shake, float * out_secondary_shake);
extern void screen_effect_set_hud_alpha_scale(float scale);
extern float screen_effect_get_hud_alpha_scale(void);

/* ---------- globals */

struct s_tag_reference_definition;
extern s_tag_reference_definition global_screen_shader_reference;
extern s_tag_block_definition area_screen_effect_block;
extern s_tag_group area_screen_effect_group;
extern s_tag_reference_definition global_area_screen_effect_reference;

extern bool g_render_debug_screen_effects;
extern bool g_render_screen_effects;
extern float g_screen_effect_hud_alpha_scale;

/* ---------- public code */

#endif // __SCREEN_EFFECT_H__

