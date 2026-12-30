#pragma once
#ifndef __MAIN_H__
#define __MAIN_H__

/* ---------- headers */

enum e_game_mode;
enum e_map_id;
enum e_campaign_id;

/* ---------- constants */

enum e_single_threaded_request_flags
{
    _single_threaded_for_user_request = 1,
    _single_threaded_request_fire_teams = 6
};

/* ---------- definitions */

struct s_game_tick_time_samples
{
    float sample_00;
    float sample_04;
    float sample_08;
    float delta_time;
    void reset(void);
};

struct s_level_datum;

enum e_collision_hierarchy_lights_type
{
    _collision_hierarchy_lights_static = 0,
    _collision_hierarchy_lights_dynamic = 1,
};

class c_wait_for_render_thread
{
public:
    c_wait_for_render_thread(char const * file, long line);
    ~c_wait_for_render_thread(void);

private:
    long m_token;
};

/* ---------- prototypes */

extern void main_deactivate_cinematic_zone(long cinematic_zone_index);
extern void main_set_active_designer_zone_mask(unsigned long designer_zone_mask);

extern bool render_thread_is_halted_waiting_for_lock(void);
extern void main_lights_reset(void);
extern void main_reload_active_zone_set(void);
extern void main_switch_zone_set(char const * zone_set_name);
extern void main_switch_zone_set(long zone_set_index);
extern bool main_is_switching_zone_sets(void);
extern void main_switch_zone_set_by_mask(unsigned long structure_bsp_mask, unsigned long structure_design_mask);
extern void main_status(char const * status_name, char const * format, ...);
extern bool main_events_pending(void);
extern void main_reset_map(void);
extern void main_cheat_drop_tag(long tag_index, long variant_name, struct s_model_customization_region_permutation const * permutations, long permutation_count);
extern void main_cheat_update_dropped_tag_permutation(long object_index, struct s_model_customization_region_permutation const * permutations, long permutation_count);
extern void main_reset_map_debug(void);
extern void main_revert_map_user(void);
extern void main_set_single_thread_request_flag(e_single_threaded_request_flags flag, bool enable);
extern void main_clear_global_pending_zone_activation(long game_state_proc_flags);
extern void main_synchronous_networking_request_vblank_slip(void);
extern unsigned long _internal_halt_render_thread_and_lock_resources(char const * file, long line);
extern void unlock_resources_and_resume_render_thread(unsigned long lock_token);
extern void main_loop_pregame(void);
extern void main_loop_pregame_disable_push(void);
extern void main_loop_pregame_disable_pop(void);
extern void main_write_stack_to_crash_info_status_file(char const * text, void * context);
extern void main_halt_and_catch_fire(void);
extern bool main_save_map_pending(void);
extern void main_save_map(void);
extern bool main_halted_with_errors(void);
extern e_game_mode main_game_pending_game_mode(void);
extern e_map_id main_game_pending_map_id(void);
extern bool levels_try_and_get_campaign_map(e_map_id map_id, s_level_datum * out_level_datum);
extern __int64 main_time_get_target_display_vblank_index(void);
extern void main_time_throttle(__int64 target_vblank);
extern bool restricted_region_mirror_locked_for_current_thread(long region);
extern bool simulation_starting_up(void);
extern unsigned long game_get_active_structure_bsp_mask(void);
extern unsigned long global_structure_bsp_active_mask_get(void);
extern void collision_hierarchy_light_overlaped_instance_bit_vector_compute(struct s_scenario_instance_bit_vector * out_vector, e_collision_hierarchy_lights_type type);
extern void structures_context_cache_validate(void);
extern void objects_render_thread_update(void);
extern void reset_object_render_message_queue(void);
extern void effects_frame_advance(float dt);
extern void effects_frame_advance_gpu(float dt);
extern void effects_assert_no_pending_messages(void);
extern void effects_process_render_thread_messages(void);
extern void reset_effect_render_message_queues(bool clear_all);
extern void texture_cache_update_for_render(void);
extern bool texture_cache_is_blocking(void);
extern float screenshot_get_frame_update_time_delta(void);
extern void overlapped_render(void);
extern void controllers_render(void);
extern bool bink_playback_active(void);
extern void bink_playback_update(void);
extern void bink_playback_check_for_terminate(void);
extern void bink_playback_render(void);
extern void game_engine_render_frame_watermarks(bool pregame);
extern bool cinematic_in_progress(void);
extern long events_get_recent(long event_count, long buffer_size, char * buffer);
extern bool user_interface_networking_get_start_game_when_ready(void);
extern bool user_interface_squad_get_map(e_campaign_id * out_campaign_id, e_map_id * out_map_id);
extern long user_interface_squad_get_machine_count(void);
extern bool user_interface_get_session_precaching_progress(unsigned short * out_progress, enum e_session_game_start_status * out_status, enum e_session_game_start_error * out_error);

/* ---------- globals */

extern bool debug_no_drawing;
extern __declspec(thread) s_game_tick_time_samples * g_main_render_timing_data;

/* ---------- public code */

#endif // __MAIN_H__
