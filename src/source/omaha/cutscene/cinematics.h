#pragma once
#ifndef __CINEMATICS_H__
#define __CINEMATICS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\hs\hs.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_letter_box_style
{
    _letter_box_16x9 = 0,
    _letter_box_academy,
    _letter_box_anamorphic_scope,
    k_number_of_letter_box_styles,
};

enum e_cinematic_channel_type
{
    _cinematic_channel_type_letterbox = 0,
    _cinematic_channel_type_briefing,
    _cinematic_channel_type_perspective,
    _cinematic_channel_type_vignette,
    _cinematic_channel_type_bink,
    k_number_of_cinematic_channel_types,
};

enum e_scene_object_attachment_flags
{
    _scene_object_attachment_flag_invisible_bit = 0,
    k_number_of_scene_object_attachment_flags = 1,
};

enum e_cinematic_reference_flags
{
    _cinematic_reference_flag_reverts_when_skipped_bit = 0,
    k_number_of_cinematic_reference_flags = 1,
};

static long const k_cinematic_object_max = 200;
static long const k_cinematic_screen_effect_max = 5;
static long const k_cinematic_clip_max = 32;
static unsigned long const k_maximum_scene_shot_clip_plane_count = 32;
static long const k_cinematic_clip_object_max = 24;

/* ---------- definitions */

enum e_cinematic_early_exit_state
{
    _cinematic_early_exit_state_none = 0,
    _cinematic_early_exit_state_exiting,
    _cinematic_early_exit_state_script_done,

    k_number_of_cinematic_early_exit_states
};

struct s_cinematic_title_datum
{
    short title_index;
    short title_timer;
    bool forced;
    bool reserved;
};

struct s_subtitle
{
    long string;
    float total_duration;
    float current_duration;
    long character;
};

struct s_cinematic_globals
{
    float letter_box_amount;
    bool letter_box;
    bool cinematic_in_progress;
    bool cinematic_skip_in_progress;
    bool cinematic_suppress_bsp_object_creation;
    s_cinematic_title_datum active_titles[4];
    short letter_box_type;
    bool cinematic_is_outro;
    bool cinematic_should_prefetch_next_level;
    bool cinematic_fade_active_for_user_skip;
    bool cinematic_fade_in;
    short reserved_26;
    long cinematic_fade_start_time;
    long cinematic_fade_stop_time;
    argb_color cinematic_fade_color;
};

struct s_cinematic_globals_non_deterministic
{
    s_subtitle subtitle;
};

struct s_cinematic_object
{
    long object_name;
    long object_index;
    unsigned long creation_flags;
};

struct s_cinematic_screen_effect
{
    long scene_index;
    long shot_index;
    long screen_effect_index;
    long start_time;
};

struct s_cinematic_clip_global
{
    real_point3d plane_center;
    real_vector3d plane_forward;
    long start_tick;
    long end_tick;
    long object_count;
    s_static_array<long, k_cinematic_clip_object_max> object_indices;
};

struct s_cinematic_new_globals_definition
{
    long post_core_load_transition_tag_index;
    long cinematic_tag_index;
    long scene_tag_index;
    long shot_index;
    long early_exit;
    long object_count;
    s_static_array<s_cinematic_object, k_cinematic_object_max> objects;
    s_static_array<s_cinematic_screen_effect, k_cinematic_screen_effect_max> screen_effects;
    long clip_count;
    s_static_array<s_cinematic_clip_global, k_cinematic_clip_max> clips;
};

struct s_cinematic_status_line
{
    c_static_string<100> text;
    long display_time_start;
};

class c_hs_compile_dump_cinematic_error_listener : public c_hs_compile_error_listener
{
public:
    c_hs_compile_dump_cinematic_error_listener(void) {}
    virtual ~c_hs_compile_dump_cinematic_error_listener(void) {}
    virtual void handle_error(
        char const * file_name,
        long line_number,
        char const * error_message,
        char const * error_source,
        c_wrapped_array<char const> * line_text,
        char const * additional_info);
};

class c_game_system_resource_registrar
{
public:
    virtual ~c_game_system_resource_registrar(void);
    virtual void register_resource(long zone_type, long tag_index, long object_name);
};

struct s_game_non_bsp_zone_set
{
    unsigned long unused;
    unsigned long active_cinematics_mask;
};

struct s_cinematic_static_globals
{
    long cinematic_hs_thread_index;
    bool looping;
    bool user_stopped;
    bool reserved_06;
    bool reserved_07;
    c_hs_compile_dump_cinematic_error_listener error_listener;
    bool debug_mode;
};

struct s_cinematic_tag_scene_ref
{
    long unused_00;
    long unused_04;
    long unused_08;
    long tag_index;
};

struct s_scenario_cinematic_reference
{
    unsigned long flags;
    s_tag_reference cinematic;
};

struct s_cinematic_tag_layout
{
    unsigned char header_data[0x28];
    long name;
    unsigned char middle_data[0x48 - 0x2C];
    long skip_transition_tag_index;
    unsigned char post_transition_data[0x78 - 0x4C];
    long bink_tag_index;
    unsigned char pre_scenes_data[0x90 - 0x7C];
    long scene_count;
    void * scene_address;
};

struct s_cinematic_scene_layout
{
    unsigned char header_data[0x20];
    long object_count;
    void * object_address;
    unsigned char pre_shots_data[0x2C - 0x28];
    long shot_count;
    void * shot_address;
    void * shot_definition;
    long data_block_count;
};

struct s_scene_shot_clip_def
{
    real_point3d plane_center;
    real_vector3d plane_forward;
    long start_tick;
    long end_tick;
    long object_index_count;
    void * object_index_address;
    void * object_index_definition;
};

struct s_scene_object_layout
{
    long name;
    unsigned char pre_anim_data[0x18 - 0x04];
    long animation_graph_index;
    unsigned char pre_tag_data[0x28 - 0x1C];
    long tag_index;
    long flags;
    long lightmap_shadow_shots;
    unsigned long override_creation_flags;
    unsigned char pre_attachments_data[0x50 - 0x38];
    long attachment_count;
    void * attachment_address;
    void * attachment_definition;
};

struct s_scene_shot_layout
{
    unsigned char header_data[0x28];
    long lighting_count;
    void * lighting_address;
    void * lighting_definition;
    union
    {
        struct
        {
            long clip_count;
            void * clip_address;
            void * clip_definition;
        };
        struct
        {
            unsigned long count;
            void * address;
            void * definition;
        } clip;
    };
    long dialogue_count;
    void * dialogue_address;
    void * dialogue_definition;
    long music_count;
    void * music_address;
    void * music_definition;
    long effect_count;
    void * effect_address;
    void * effect_definition;
    unsigned char mid_data[0x70 - 0x64];
    long screen_effect_count;
    void * screen_effect_address;
    void * screen_effect_definition;
    unsigned char post_fx_data[0xA8 - 0x7C];
    long frame_count;
    unsigned char pre_cam_data[0xB8 - 0xAC];
    long camera_frame_count;
    void * camera_frame_address;
    void * camera_frame_definition;
    unsigned char tail_data[0xD0 - 0xC4];
};

struct s_cutscene_flag_layout
{
    long unused_00;
    long name;
    real_point3d position;
    euler_angles2d facing;
    long unused_1C;
};

struct s_cutscene_title_layout
{
    long name;
    unsigned char mid_data[0x28 - 0x04];
    float up_time;
    long unused_2C;
};

struct s_cinematic_transition_layout
{
    unsigned char header_data[0xB8];
    float fade_color[3];
};

struct s_cinematic_globals_block_layout
{
    unsigned char header_data[0x0C];
    long anchor_tag_index;
    float film_aperture;
    float skip_ui_up_time;
    unsigned char tail_data[0x4C - 0x18];
};

struct s_object_marking_data
{
    s_object_marking_data(void);

    long count;
    unsigned char marked_bits[256];
};

class c_scenario_resource_registry;
class c_tag_resource_collector
{
public:
    virtual ~c_tag_resource_collector(void);
    virtual void unused_vfunc_1(void);
    virtual void unused_vfunc_2(void);
    virtual void unused_vfunc_3(void);
    virtual void add_resource(struct s_tag_resource * resource);
};

/* ---------- prototypes */

extern struct s_cinematic_light_globals * get_cinematic_light_globals(void);
extern struct s_cinematic_scene * global_cinematic_scene_try_and_get(void);
extern long cinematic_get_shot_index(void);
extern long cinematic_object_try_and_get_by_index(long object_index);

extern bool cinematic_in_progress(void);
extern void cinematic_game_pause_handler(bool paused);
extern void cinematic_load_from_game_state(long game_state_proc_flags);
extern void cinematics_handle_tag_reload(void);
extern long cinematic_get_tag_index(void);
extern long cinematic_get_early_exit(void);
extern void cinematic_fade_out(float red, float green, float blue, long ticks);
extern bool cinematic_get_debug_mode(void);
extern void cinematic_object_create_from_cinematic_scene(long object_name);
extern long cinematic_object_get_internal(long object_name);
extern long cinematic_tag_reference_get_scene(long scene_index);
extern void cinematic_set_shot(long scene_tag_index, long shot_index);
extern void cinematic_clips_destroy(void);
extern void cinematic_print(char const * string);
extern long cinematic_get_local_player_to_display(void);
extern void cinematic_screen_effect_new(long scene_index, long shot_index, long screen_effect_index);
extern void cinematic_screen_effect_destroy(long scene_index, long shot_index, long screen_effect_index);
extern void hs_subtitle(long subtitle, float duration, long character);

extern void cinematic_render_prepare_for_window(void);

extern void cinematic_render(bool render_chud, bool render_ui);
extern void draw_quad(union short_rectangle2d const * bounds, unsigned long color);

extern void cinematic_set_title_delayed(short title_index, float delay);
extern long cinematic_tag_reference_get_screen_effect(long scene_index, long shot_index, long screen_effect_index);
extern long cinematic_tag_reference_get_music(long cinematic_index, long scene_index, long shot_index, long music_index);
extern void cinematic_objects_destroy_all(void);
extern void get_cinematic_bounds(union short_rectangle2d * bounds, union short_rectangle2d * upper_bound, union short_rectangle2d * lower_bound);
extern void get_cinematic_bounds_screen_space(union short_rectangle2d * bounds, union short_rectangle2d * upper_bound, union short_rectangle2d * lower_bound);
extern void cinematic_destroy(void);
extern long cinematic_object_create(long object_name, long object_index, long tag_index, unsigned long flags);
extern long cinematic_get_scene_index(long cinematic_tag_index, long scene_tag_index);
extern long cinematic_scene_object_try_and_get_by_name(long name);
extern bool cinematic_skip_ui_get_active(void);
extern void cinematic_set_chud_objective(short title_index);
extern void cinematic_set_chud_objective(long object_index, short title_index);
extern void cinematic_attach_resources_to_bsp_zone(long a, long b, class c_game_system_resource_registrar * registrar);
extern void cinematic_prepare_for_non_bsp_zone_set_switch(struct s_game_non_bsp_zone_set const * old_set, struct s_game_non_bsp_zone_set const * new_set, class c_scenario_resource_registry * registry);
extern long cinematic_tag_reference_get_cinematic(long cinematic_index);
extern long cinematic_tag_reference_get_effect(long cinematic_index, long scene_index, long shot_index, long effect_index);
extern long cinematic_tag_reference_get_dialogue(long cinematic_index, long scene_index, long shot_index, long dialogue_index);
extern long cinematic_tag_reference_get_animation(long object_index, long scene_index, long cinematic_index);
extern long cinematic_tag_reference_get_bink(long cinematic_index);
extern void cinematic_object_destroy(long object_name);
extern void cinematic_clips_initialize_for_shot(long shot_index);
extern void cinematic_object_create_cinematic_anchor(long flag_index);
extern void cinematic_reset(void);
extern void cinematics_game_tick(void);
extern long scenario_get_cinematic_index(long scenario_tag_index, long cinematic_tag_index);
extern long cinematic_get_cinematic_player_index_from_object(long object_index);
extern short cinematic_get_descriptor(void);
extern void cinematic_try_to_add_facial_animation_tag_resource(class c_tag_resource_collector * collector, long sound_tag_index);
extern void cinematic_predict_shot(struct s_cinematic_scene * scene, long shot_index, long frame, class c_tag_resource_collector * collector);
extern void iterate_future_shots(long max_frames, void (* callback)(struct s_cinematic_scene *, long, long, class c_tag_resource_collector *), class c_tag_resource_collector * collector);
extern void cinematic_demand_important_resources(class c_tag_resource_collector * collector);
extern void cinematic_demand_predicted_resources(class c_tag_resource_collector * collector);
extern void cinematic_start_user_skip_fade_out(void);
extern long cinematic_find_cinematic_by_name(long name);

/* ---------- globals */

/* ---------- public code */

#endif // __CINEMATICS_H__

