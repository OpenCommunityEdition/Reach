#pragma once
#ifndef __USER_INTERFACE_H__
#define __USER_INTERFACE_H__

/* ---------- headers */

#include "omaha\interface\user_interface_messages.h"
#include "omaha\input\controllers.h"

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_controller_index;
enum e_output_user_index;
enum e_window_index;
enum e_surface;
enum e_map_id;
enum e_campaign_id;
enum e_alpha_configuration_ui_level
{
    _alpha_ui_level_locked = 0,
    _alpha_ui_level_main = 1,
    _alpha_ui_level_internal_beta = 2,
    _alpha_ui_level_external_beta = 3
};

enum e_user_interface_sound
{
    _ui_global_sound_effect_button_x = 14,
    _ui_global_sound_effect_failure = 64,
    k_user_interface_sound_count = 87
};

enum e_controller_component;
enum e_event_type;

enum e_event_type
{
    _event_type_none = 0,
    _event_type_tab_up,
    _event_type_tab_left,
    _event_type_tab_down,
    _event_type_tab_right,
    _event_type_alt_stick_up,
    _event_type_alt_stick_left,
    _event_type_alt_stick_down,
    _event_type_alt_stick_right,
    _event_type_alt_tab_up,
    _event_type_alt_tab_left,
    _event_type_alt_tab_down,
    _event_type_alt_tab_right,
    _event_type_button_press,
    _event_type_button_release,
    _event_type_stick_magnitude,
    _event_type_automation,
    k_number_of_event_types,
};

enum e_controller_component
{
    _controller_component_button_a = 0,
    _controller_component_button_b,
    _controller_component_button_x,
    _controller_component_button_y,
    _controller_component_button_right_shoulder,
    _controller_component_button_left_shoulder,
    _controller_component_button_left_trigger,
    _controller_component_button_right_trigger,
    _controller_component_button_dpad_up,
    _controller_component_button_dpad_down,
    _controller_component_button_dpad_left,
    _controller_component_button_dpad_right,
    _controller_component_button_start,
    _controller_component_button_back,
    _controller_component_button_left_stick,
    _controller_component_button_right_stick,
    _controller_component_stick_left_thumb,
    _controller_component_stick_right_thumb,
    _controller_component_stick_left_stick_left,
    _controller_component_stick_left_stick_right,
    _controller_component_stick_left_stick_up,
    _controller_component_stick_left_stick_down,
    _controller_component_stick_right_stick_left,
    _controller_component_stick_right_stick_right,
    _controller_component_stick_right_stick_up,
    _controller_component_stick_right_stick_down,
    _controller_component_stick_left_x,
    _controller_component_stick_left_y,
    _controller_component_stick_right_x,
    _controller_component_stick_right_y,
    k_number_of_controller_components,
};

/* ---------- definitions */

union short_rectangle2d;
struct s_user_interface_shared_globals;
struct s_content_cross_title_enumeration_result;
struct s_cui_pgcr_incident;

struct s_event_record;

struct s_event_record
{
    e_event_type type;
    e_controller_index controller;
    e_controller_component component;
    short event_value;
};

struct s_user_interface_tag_globals
{
    union
    {
    s_tag_block unused_blocks[5];
        unsigned char header[0x3C];
        struct
        {
            s_tag_reference shared_globals;
            s_tag_reference multiplayer_variant_settings_interface_reference;
        };
    };
    union
    {
    s_tag_block cui_overlay_cameras;
        s_tag_block overlay_cameras;
    };
    s_tag_block player_model_camera_settings;
    s_tag_block player_model_input_settings;
    s_tag_block player_model_camera_transition_settings;
    union
    {
    unsigned char m_pad_6c[0x94 - 0x6C];
        s_tag_reference cookie_purchase_globals;
    };
    long pgcr_enemy_to_category_mapping_tag_index; // 0x94
};

/* ---------- prototypes */

extern void user_interface_initialize(void);
extern void user_interface_dispose(void);
extern void user_interface_initialize_for_new_map(void);
extern void user_interface_dispose_from_old_map(void);
extern void input_disable_claw_button_combos(bool disable);
extern void user_interface_time_step(float time_step);
extern void user_interface_update_toast_position(void);
extern void user_interface_update(float shell_seconds_elapsed);
extern void user_interface_render_begin(e_surface render_surface);
extern void user_interface_render_end(void);
extern void user_interface_render(
    e_controller_index controller,
    e_output_user_index user_index,
    e_window_index window,
    short_rectangle2d const * viewport_bounds,
    long rasterizer_render_surface,
    bool is_screenshot);
extern void user_interface_render_quad_in_window(short_rectangle2d const * bounds, unsigned long color);
extern void user_interface_render_quad_in_viewport(short_rectangle2d const * viewport_bounds, unsigned long color);
extern bool user_interface_non_dead_cam_active_for_game_player_controller(e_controller_index controller_index);
extern bool user_interface_requests_unlocked_framerate(void);
extern void user_interface_get_projection_plane_distances(float * near_clip_plane_distance, float * projection_plane_distance, float * far_clip_plane_distance);
extern void user_interface_enter_game_shell(void);
extern void user_interface_set_selected_campaign_id(e_campaign_id campaign_id);
extern void user_interface_set_selected_campaign_map_id(e_map_id map_id);
extern void user_interface_set_selected_campaign_difficulty(long difficulty);
extern void user_interface_set_reload_from_persistent_storage(e_controller_index controller_index);
extern e_campaign_id user_interface_get_selected_campaign_id(void);
extern e_map_id user_interface_get_selected_campaign_map_id(void);
extern long user_interface_get_selected_campaign_difficulty(void);
extern e_controller_index user_interface_get_reload_from_persistent_storage(void);
extern char * user_interface_get_selected_campaign_path(char * path, long maximum_characters);
extern void debug_enable_text_bounds(bool enable);
extern void debug_render_title_safe_bounds(bool enable);
extern void set_debug_frame_element_bounds(bool enable);
extern bool get_debug_frame_element_bounds(void);
extern bool get_is_alpha_version(void);
extern bool get_alpha_is_external_beta(void);
extern bool get_alpha_is_internal_beta(void);
extern bool get_alpha_eula_accepted(void);
extern bool get_alpha_custom_games_disabled(void);
extern bool can_use_claws(void);
extern e_alpha_configuration_ui_level get_alpha_locked_down_state(void);
extern void user_interface_recover_from_tag_load(void);
extern unsigned long user_interface_milliseconds_at_last_event(void);
extern long controller_mask_from_controller(e_controller_index controller_index);
extern long user_interface_get_main_menu_music_fade_time_milliseconds(void);
extern void user_interface_music_manager_toggle_debug_render_music_state(bool rendering_active);
extern bool user_interface_should_render_fancy(void);
extern void user_interface_set_bad_download_flag(bool flag);
extern bool user_interface_get_bad_download_flag(void);
extern bool user_interface_should_render_at_origin(void);
extern unsigned __int64 user_interface_get_player_hash_bits(e_controller_index controller_index, long bit_count);
extern void user_interface_get_number_of_render_windows(e_output_user_index user_index, long * horizontal_window_count, long * vertical_window_count);
extern void user_interface_set_storage_device_selection_deferred(bool defer);
extern bool user_interface_get_storage_device_selection_deferred(void);
extern void user_interface_shut_down(void);
extern void user_interface_launch_cross_title_image(s_content_cross_title_enumeration_result const & result);
extern void user_interface_show_campaign_custom_music_warning_if_needed(bool * out_warning_was_shown);
extern long user_interface_find_pgcr_incident(long incident_id);
extern s_cui_pgcr_incident const * user_interface_get_pgcr_incident(long index);

extern bool user_interface_automation_is_active(void);
extern void user_interface_main_menu_music_initialize_for_saved_game(long game_state_proc_flags);
extern void user_interface_prepare_for_tag_reload(void);
extern bool get_alpha_is_locked_down(void);
extern unsigned long user_interface_milliseconds(void);
extern bool user_interface_is_shutting_down(void);
extern void user_interface_non_idle_event_occured(void);
extern bool user_interface_play_input_event_sound(s_event_record const * event, long sound_override);
extern bool user_interface_play_input_event_sound(e_event_type event_type, e_controller_component component, long sound_override);

extern s_user_interface_tag_globals const * user_interface_tag_globals_try_and_get(void);

extern void interface_draw_fullscreen_overlays(void);
extern void closed_caption_render(void);
extern bool user_interface_play_sound(e_user_interface_sound sound, long controller_index);
extern bool film_farm_is_active(void);

/* ---------- globals */

extern e_alpha_configuration_ui_level g_user_interface_alpha_locked_down_state;
extern long g_user_interface_alpha_custom_games_enabled;
extern float g_ui_time_scale;
extern long g_fake_precache_percentage;
extern long g_gui_network_force_error_index;
extern long g_gui_network_force_warning_index;
extern bool g_gui_debug_text_bounds;
extern bool g_gui_debug_bitmap_bounds;
extern bool g_gui_debug_model_bounds;
extern float g_ui_time_step;
extern bool g_gui_debug_list_item_bounds;
extern bool g_gui_debug_list_bounds;
extern bool g_gui_debug_group_bounds;
extern bool g_gui_debug_screen_bounds;

extern bool g_eula_accepted;
extern bool g_user_interface_is_alpha;

/* ---------- public code */

#endif // __USER_INTERFACE_H__
