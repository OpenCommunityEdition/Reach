#pragma once
#ifndef __DIRECTOR_H__
#define __DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\camera.h"

/* ---------- constants */

enum e_director_mode
{
    _director_mode_game = 0,
    _director_mode_saved_film,
    _director_mode_observer,
    _director_mode_debug,
    _director_mode_unused,
    _director_mode_editor,
    _director_mode_animation_debug,
    k_number_of_director_modes
};

enum e_director_perspective
{
    _director_perspective_first_person = 0,
    _director_perspective_third_person = 1,
    _director_perspective_neutral = 3,
};

enum e_seat_state
{
    _seat_state_none = 0
};

enum e_output_user_index;
enum e_controller_index;

/* ---------- definitions */

struct s_observer_result;
struct s_observer_command;
class c_game_team;

class c_director
{
public:
    c_director(void);
    c_director(e_output_user_index output_user_index);
    virtual e_director_mode get_type(void) const = 0;
    virtual void update(float dt);
    virtual bool should_draw_hud_normal(void) const;
    virtual bool should_draw_hud_saved_film(void) const;
    virtual bool should_draw_reticule(void) const;
    virtual bool should_apply_player_effects(void) const;
    virtual bool inhibits_facing(void) const;
    virtual bool inhibits_input(void) const;
    virtual void handle_deleted_player(long player_index);
    virtual void handle_deleted_object(long object_index);
    virtual bool can_use_camera_mode(e_camera_mode camera_mode) const;

    void assemble_screen_effects(c_global_screen_effect_state * state);
    void get_position(real_point3d * position);
    e_output_user_index get_output_user_index(void) const;
    c_camera * get_camera(void);
    c_camera const * get_camera(void) const;
    bool get_camera_as(e_camera_mode camera_mode, c_camera ** out_camera);
    bool set_camera_mode(e_camera_mode camera_mode, float transition_time);
    bool in_free_camera_mode(void) const;
    long get_watched_player(void) const;
    long get_currently_viewed_player(void) const;
    void set_watched_player(long player_index);

protected:
    e_controller_index get_controller_index(void) const;
    void update_perspective(void);
    s_observer_command const * get_last_observer_command(void) const;
    bool player_switch_update(void);
    void player_switch_gui_create_or_update(void);
    bool player_switch_gui_destroy(void);
    static long player_get_next_player_with_a_unit(long, long, long, long, bool, bool, bool, long *);

private:
    unsigned char m_camera_storage[0x68];             // 0x004
    unsigned char m_last_observer_command[0x104];     // 0x06C
    float m_change_camera_pause;                      // 0x170
    e_output_user_index m_output_user_index;          // 0x174
    long m_watched_player_index;                      // 0x178
    long m_currently_viewed_player_index;             // 0x17C
    bool m_player_switch_gui_activated;               // 0x180
};

/* ---------- prototypes */

extern c_director * director_get(e_output_user_index output_user_index);

extern void director_notify_map_reset(void);

extern e_director_perspective director_game_camera_deterministic(long unit_index, union real_point3d * position, union vector3d * forward);
extern bool director_in_unit_perspective(e_output_user_index output_user_index);
extern e_director_perspective director_get_perspective(e_output_user_index user_index);
extern void director_synchronize_with_remote_camera(struct s_observer_result const * camera);
extern void director_fix_vtables_for_saved_game(long game_state_proc_flags);
extern void director_initialize_for_saved_game(long game_state_proc_flags);

extern void director_get_position(enum e_output_user_index user_index, union real_point3d * position);

enum e_director_perspective;

extern void director_render(void);
extern bool director_get_show_saved_film_control_pad(void);
extern void director_set_show_saved_film_control_pad(bool show);
extern void director_set_fade_timer(float timer);
extern bool director_in_scripted_camera(void);
extern c_game_team director_player_get_team_index(long player_index);

extern void director_reset(void);
extern e_director_perspective director_game_desired_perspective(long unit_index, e_seat_state * seat_state);

/* ---------- globals */

extern float g_objective_dead_cam_respawning_respawn_time_on_player_seconds;

/* ---------- public code */

#endif // __DIRECTOR_H__
