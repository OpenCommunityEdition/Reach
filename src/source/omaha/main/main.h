#pragma once
#ifndef __MAIN_H__
#define __MAIN_H__

/* ---------- headers */

/* ---------- constants */

enum e_single_threaded_request_flags
{
    _single_threaded_for_user_request = 1,
    _single_threaded_request_fire_teams = 6
};

/* ---------- definitions */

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
extern unsigned long _internal_halt_render_thread_and_lock_resources(char const * file, long line);
extern void unlock_resources_and_resume_render_thread(unsigned long lock_token);
extern void main_loop_pregame_disable_push(void);
extern void main_loop_pregame_disable_pop(void);
extern void main_write_stack_to_crash_info_status_file(char const * text, void * context);
extern void main_halt_and_catch_fire(void);

/* ---------- globals */

/* ---------- public code */

#endif // __MAIN_H__
