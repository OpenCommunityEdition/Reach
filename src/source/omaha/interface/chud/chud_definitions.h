#pragma once
#ifndef __CHUD_DEFINITIONS_H__
#define __CHUD_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

enum e_chud_widget_state_flags
{
    _chud_widget_state_invert_condition_bit,
    k_chud_widget_state_flag_count
};

enum e_chud_widget_base_flags
{
    _chud_widget_die_on_active,
    _chud_widget_skip_input_update_when_unreadying,
    _chud_widget_reset_timer_on_input_change,
    _chud_widget_inherit_sort_layer,
    _chud_widget_special_saved_film_layer,
    _chud_widget_no_curvature,
    k_chud_widget_base_flag_count
};

enum e_chud_scripting_class
{
    _chud_scripting_class_undefined,
    _chud_scripting_class_weapon_stats,
    _chud_scripting_class_crosshair,
    _chud_scripting_class_shield,
    _chud_scripting_class_grenades,
    _chud_scripting_class_messages,
    _chud_scripting_class_motion_sensor,
    _chud_scripting_class_chapter_title,
    _chud_scripting_class_cinematics,
    k_chud_scripting_class_count
};

enum e_widget_state
{
    _widget_state_initializing,
    _widget_state_active,
    _widget_state_flashing,
    _widget_state_readying,
    _widget_state_unreadying,
    k_widget_state_count
};

enum e_chud_shader_type;
enum e_widget_render_external_input;
enum e_alpha_blend_mode;

struct s_chud_widget_state_or
{
    c_flags_no_init<e_chud_widget_state_flags, unsigned char, k_chud_widget_state_flag_count> flags;
    long condition;
};

struct s_chud_widget_state_and
{
    s_tag_block or_states;
};

struct s_chud_widget_state_expression_element
{
    unsigned long flags;
    long type;
    long condition;
    short parent;
    short first_child;
    short next_sibling;
};

struct s_chud_widget_state_data_base
{
    s_tag_block active_state;
    s_tag_block flash_state;
    s_tag_block hidden_state;
    short active_state_editor_root;
    short flash_state_editor_root;
    short hidden_state_editor_root;
    s_tag_block state_editor_data;
};

struct s_chud_widget_state_bit_mapping
{
    long bit;
    long condition;
};

struct s_chud_widget_state_data_v1
{
    unsigned long game_state;
    unsigned short skin_state;
    unsigned short game_team;
    unsigned short window_state;
    unsigned short game_engine_state;
    unsigned long misc_state;
    unsigned short sandbox_state;
    unsigned short metagame_player_state;
    unsigned short hindsight_state;
    unsigned short skull_state;
    unsigned long mp_objective_state;
    unsigned long mp_objective_fireteam_member_state;
    unsigned long mp_objective_fireteam_member_3_state;
    unsigned long mp_objective_objectives_state;
    unsigned long mp_objective_objectives_state_2;
    unsigned short unit_impulse_state;
    unsigned short unit_zoom_state;
    unsigned long unit_misc_state;
    unsigned short unit_armed_state;
    unsigned short reserved;
    unsigned short weapon_impulse_state;
    unsigned short weapon_armed_state;
    unsigned short weapon_crosshair_state;
    unsigned short weapon_misc_state;
    unsigned short non_weapon_flash;
    unsigned short weapon_flash;
    unsigned short hidden_state;
};

enum e_chud_window_state;
enum e_anchor_type;
enum { k_chud_window_state_count = 5 };

struct s_chud_datasource_position_definition
{
    real_point2d origin_offset;
    vector2d widget_scale;
};

struct s_chud_widget_state_data_template
{
    s_tag_block state_data;
};

struct s_chud_widget_placement_data_template
{
    s_tag_block placement_data;
};

struct s_chud_widget_datasource_template
{
    s_tag_block datasource;
};

struct s_chud_widget_render_data_template
{
    s_tag_block render_data;
};

struct s_chud_widget_animation_data_template
{
    s_tag_block animation_data;
};

extern bool duplicate_recursive_tag_block(s_tag_block const * source_block, long source_index, s_tag_block * destination_block, long destination_index);

struct s_chud_widget_placement_data_base
{
    c_flags_no_init<e_chud_window_state, unsigned char, k_chud_window_state_count> window_state;
    c_enum_no_init<e_anchor_type, unsigned char, 0, 51> anchor_type;
    unsigned char anchor_flags;
    real_point2d widget_origin;
    real_point2d origin_offset;
    vector2d widget_scale;
};

struct s_chud_widget_animation_block
{
    unsigned char flags;
    char input_type;
    s_tag_reference animation;
};

struct s_chud_widget_animation_data_base
{
    s_chud_widget_animation_block animations[k_widget_state_count];

    float compute_type_duration_msec(long type) const;
};

struct s_chud_widget_animation_data_v1
{
    s_chud_widget_animation_block animations[6];
};

struct s_chud_widget_render_data_base_v1
{
    short shader_type;
    short reserved;
    short external_inputs[2];
    unsigned long custom_colors[4];
    float custom_scalars[4];
    short color_outputs[6];
    short scalar_outputs[6];
    short_rectangle2d scissor_rect;
};

struct s_chud_widget_render_data_base_v2
{
    short shader_type;
    unsigned long custom_colors[4];
    float custom_scalars[4];
    short color_outputs[6];
    short scalar_outputs[6];
    short_rectangle2d scissor_rect;
};

struct s_chud_widget_render_data_base
{
    c_enum<e_chud_shader_type, char, 0, 21> shader_type;
    argb_color custom_colors[4];
    float custom_scalars[4];
    short color_outputs[6];
    short scalar_outputs[6];
    short_rectangle2d scissor_rect;
    c_enum<e_alpha_blend_mode, short, 0, 18> alpha_blend_mode;
};

struct s_chud_widget_state_data
{
    s_tag_reference state_data_template;
    s_tag_block state_data;
};

struct s_chud_widget_placement_data
{
    s_tag_reference placement_data_template;
    s_tag_block placement_data;
};

struct s_chud_widget_animation_data
{
    s_tag_reference animation_data_template;
    s_tag_block animation_data;
};

struct s_chud_widget_render_data
{
    s_tag_reference render_data_template;
    s_tag_block render_data;
};

enum e_chud_widget_base_layer
{
    _chud_widget_base_layer_background,
    _chud_widget_base_layer_flashes,
    _chud_widget_base_layer_parent,
    _chud_widget_base_layer_middle,
    _chud_widget_base_layer_child,
    _chud_widget_base_layer_foreground,
    _chud_widget_base_layer_inherited,
    _chud_widget_base_layer_saved_film,
    k_chud_widget_base_layer_count
};

enum { _widget_state_impulse_v1 = k_widget_state_count };

struct s_chud_widget_base_v1
{
    long artist_name;
    short scripting_class;
    c_flags_no_init<e_chud_widget_base_flags, unsigned char, k_chud_widget_base_flag_count> base_flags;
    char sort_layer;
    long datasource_name;
    s_tag_block state_data;
    s_tag_block placement_data;
    s_tag_block animation_data;
    s_tag_block render_data;
};

struct s_chud_widget_base_v2
{
    long artist_name;
    short scripting_class;
    c_flags_no_init<e_chud_widget_base_flags, unsigned char, k_chud_widget_base_flag_count> base_flags;
    char sort_layer;
    long datasource_name;
    s_chud_widget_state_data templatized_state_data;
    s_chud_widget_placement_data templatized_placement_data;
    s_chud_widget_animation_data templatized_animation_data;
    s_chud_widget_render_data templatized_render_data;
};

struct s_chud_widget_base
{
    long artist_name;
    c_enum_no_init<e_chud_scripting_class, char, 0, k_chud_scripting_class_count> scripting_class;
    char postprocessed_intermediate_list_index;
    c_flags_no_init<e_chud_widget_base_flags, unsigned char, k_chud_widget_base_flag_count> base_flags;
    char sort_layer;
    c_enum<e_widget_render_external_input, short, 0, 151> external_inputs[2];
    s_chud_widget_state_data templatized_state_data;
    s_chud_widget_placement_data templatized_placement_data;
    s_chud_widget_animation_data templatized_animation_data;
    s_chud_widget_render_data templatized_render_data;

    float compute_state_duration_msec(e_widget_state state) const;
    bool state_animation_exists(e_widget_state state) const;
};

enum e_chud_widget_text_flags;

struct s_chud_widget_text : s_chud_widget_base
{
    c_flags_no_init<e_chud_widget_text_flags, unsigned short, 16> flags;
    short font_type;
    long input_string;
};

enum e_chud_widget_type
{
    _chud_widget_bitmap,
    _chud_widget_text,
    _chud_widget_object_highlight,
    k_chud_widget_type_count
};

enum e_chud_widget_bitmap_flags;

struct s_chud_widget_bitmap : s_chud_widget_base
{
    c_flags_no_init<e_chud_widget_bitmap_flags, unsigned long, 24> flags;
    s_tag_reference bitmap;
    char sequence_index;
    unsigned char reserved[3];
    short_rectangle2d manual_texture_coordinates;
};

struct s_chud_widget_object_highlight : s_chud_widget_base
{
    float intensity_multiplier;
};

struct s_chud_widget_datasource
{
    s_tag_reference datasource_template;
    s_tag_block datasource;
};

struct s_chud_widget_collection : s_chud_widget_base
{
    enum { k_maximum_state_cache_count = 13 };

    s_chud_widget_datasource templatized_datasource;
    s_tag_block bitmap_widgets;
    s_tag_block text_widgets;
    s_tag_block object_highlight_widgets;
    unsigned char hidden_state_cache_start_index;
    short reserved;
    c_flags_no_init<short, short, k_maximum_state_cache_count> state_invert_cache;
    short state_cache[k_maximum_state_cache_count];

    s_chud_widget_base * get_widget_by_index(long widget_index);
    e_chud_widget_type get_widget_type_by_index(long widget_index);
    long get_widget_count(void) const;
};

struct s_chud_widget_update_cache
{
    enum { k_maximum_state_cache_count = 29 };

    c_enum_no_init<e_chud_scripting_class, char, 0, k_chud_scripting_class_count> scripting_class;
    c_flags_no_init<e_chud_widget_base_flags, unsigned char, k_chud_widget_base_flag_count> base_flags;
    char intermediate_list_index;
    c_flags_no_init<e_widget_state, char, k_widget_state_count> animation_exists_flags;
    float animation_state_duration[k_widget_state_count];
    c_enum_no_init<e_widget_render_external_input, short, 0, 151> external_inputs[2];
    c_flags_no_init<long, long, k_maximum_state_cache_count> state_invert_cache;
    char flashing_state_cache_start_index;
    char hidden_state_cache_start_index;
    short state_cache[k_maximum_state_cache_count];
};

struct s_chud_definition_info
{
    long low_ammo_loaded_threshold;
    long low_ammo_reserve_threshold;
    long low_battery_threshold;
    long fireteam_member_weapon_sequence;
};

struct s_chud_definition
{
    s_tag_block widget_collections;
    s_chud_definition_info info;
    s_tag_block update_cache;
};

struct s_tag_struct_definition;
class c_tag_allocator;
template<typename t_type> class c_basic_buffer;

class c_chud_widget_state_data_base_block_vtable
{
public:
    static bool postprocess_proc(long, void *, bool);
    static char * format_proc(long, __int64, struct s_tag_block *, long, char *, long);
    static struct s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_tag_allocator *, bool);
    static bool fixup_old_struct_proc(struct s_chud_widget_state_data_v1 *, struct s_chud_widget_state_data_base *);
    static void fixup_state_bit(long, long, long, struct s_chud_widget_state_and *);
};

class c_chud_widget_render_data_base_block_vtable
{
public:
    static bool on_new_proc(void *);
    static struct s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_tag_allocator *, bool);
    static bool fixup_old_struct_proc(struct s_chud_widget_render_data_base_v2 *, struct s_chud_widget_render_data_base *);
};

class c_chud_widget_render_data_struct_vtable
{
public:
    static struct s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_tag_allocator *, bool);
};

class c_chud_widget_render_data_base_block_v2_vtable
{
public:
    static bool fixup_old_struct_proc(struct s_chud_widget_render_data_base_v1 *, struct s_chud_widget_render_data_base_v2 *);
    static struct s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_tag_allocator *, bool);
};

class c_chud_widget_base_struct_vtable
{
public:
    static struct s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_tag_allocator *, bool);
};

class c_chud_widget_text_block_vtable
{
public:
    static struct s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_tag_allocator *, bool);
    static enum e_font_id convert_font_type(short);
};

class c_chud_definition_vtable
{
public:
    static bool postprocess_tag(long, bool);
};

class c_chud_widget_base_struct_vtable_v2
{
public:
    static struct s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_basic_buffer<void> &, struct s_tag_struct_definition const *, class c_tag_allocator *, bool);
};

extern vector4d * set_real_vector4d(vector4d * v, float i, float j, float k, float w);
extern void scalars_interpolate(float a, float b, float t, float * result);

struct s_chud_keyframe_base
{
    float time_offset_msec;
};

struct s_chud_keyframe_position : s_chud_keyframe_base
{
    real_point3d position;

    static void lerp(real_point3d const * a, real_point3d const * b, float t, real_point3d * result);
    static void initialize_result(real_point3d * result);
};

struct s_chud_keyframe_rotation : s_chud_keyframe_base
{
    euler_angles3d angles;

    static void lerp(euler_angles3d const * a, euler_angles3d const * b, float t, euler_angles3d * result);
    static void initialize_result(euler_angles3d * result);
};

struct s_chud_keyframe_scale : s_chud_keyframe_base
{
    vector2d scale;

    static void lerp(vector2d const * a, vector2d const * b, float t, vector2d * result);
    static void initialize_result(vector2d * result);
};

struct s_chud_keyframe_color : s_chud_keyframe_base
{
    static void lerp(short const * a, short const * b, float t, argb_color * result);
    static void initialize_result(argb_color * result);
};

struct s_chud_keyframe_scalar : s_chud_keyframe_base
{
    float scalar;

    static void lerp(float const * a, float const * b, float t, float * result);
    static void initialize_result(float * result);
};

struct s_chud_keyframe_scalar_zero : s_chud_keyframe_base
{
    float scalar;

    static void lerp(float const * a, float const * b, float t, float * result);
    static void initialize_result(float * result);
};

struct s_chud_keyframe_texture : s_chud_keyframe_base
{
    vector2d scale;
    vector2d offset;

    static void lerp(vector4d const * a, vector4d const * b, float t, vector4d * result);
    static void initialize_result(vector4d * result);
};

enum e_chud_animation_flags;
enum e_chud_animation_type
{
    _chud_animation_position,
    _chud_animation_rotation,
    _chud_animation_scale,
    _chud_animation_color,
    _chud_animation_alpha,
    _chud_animation_flash,
    _chud_animation_texture,
    _chud_animation_external_input_a,
    _chud_animation_external_input_b,
    k_chud_animation_type_count
};

e_chud_animation_type operator++(e_chud_animation_type & type, int);

struct s_chud_animation
{
    s_tag_block keyframe_block;
    c_function_definition color_function;
};

struct s_chud_animation_definition
{
    c_flags_no_init<e_chud_animation_flags, unsigned char, 6> flags;
    s_tag_block animations[k_chud_animation_type_count];
    float runtime_period_msec;

    float get_period_msec(void) const;
    static long get_type_block_size(long type);
};

extern s_chud_widget_render_data_base const * chud_widget_get_render_data(s_chud_widget_base const * widget);
extern s_chud_widget_animation_data_base const * chud_widget_get_animation_data(s_chud_widget_base const * widget, long animation_index);
extern long chud_widget_get_animation_data_count(s_chud_widget_base const * widget);

/* ---------- prototypes */

enum { k_intermediate_widget_list_count = 22 };

bool chud_widget_state_data_propogate_templatized_data(s_chud_widget_state_data * state_data);
bool chud_widget_placement_data_propogate_templatized_data(s_chud_widget_placement_data * placement_data);
bool chud_widget_placement_data_sort_by_resolution(s_chud_widget_placement_data * placement_data);
bool chud_widget_animation_data_propogate_templatized_data(s_chud_widget_animation_data * animation_data);
bool chud_widget_render_data_propogate_templatized_data(s_chud_widget_render_data * render_data);
bool chud_widget_datasource_propogate_templatized_data(s_chud_widget_datasource * datasource);
long chud_definition_postprocess_sort_layer(s_chud_widget_base * widget, s_chud_widget_collection * collection);
void add_to_widget_update_cache(s_tag_block * update_cache, s_chud_widget_collection * collection, s_chud_widget_base * widget);


/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_DEFINITIONS_H__

