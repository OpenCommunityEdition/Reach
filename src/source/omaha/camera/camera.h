#pragma once
#ifndef __CAMERA_H__
#define __CAMERA_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

#ifndef __HORIZONTAL_FIELD_OF_VIEW_LIMITS_DEFINED__
#define __HORIZONTAL_FIELD_OF_VIEW_LIMITS_DEFINED__
static float const k_horizontal_field_of_view_min = 1.0f * k_degrees_to_radians;
static float const k_horizontal_field_of_view_max = 150.0f * k_degrees_to_radians;
#endif

enum e_camera_mode
{
    _camera_mode_none = -1,
    _camera_mode_following = 0,
    _camera_mode_orbiting = 1,
    _camera_mode_flying = 5
};

enum e_director_perspective;
enum e_output_user_index;
enum e_controller_index;

/* ---------- definitions */

struct s_observer_command;
class c_global_screen_effect_state;

class c_camera
{
public:
    c_camera(void);
    virtual e_camera_mode get_type(void) const = 0;
    virtual e_director_perspective get_perspective(void) const = 0;
    virtual void update(e_output_user_index output_user_index, float dt, s_observer_command * result) = 0;
    virtual long get_target(void) const;
    virtual void set_target(long object_index);
    virtual void set_position(real_point3d const * position);
    virtual void set_forward(vector3d const * forward);
    virtual void set_roll(float roll);
    virtual void enable_orientation(bool enabled);
    virtual void enable_movement(bool enabled);
    virtual void enable_roll(bool enabled);
    virtual bool should_draw_reticule(void) const;
    virtual bool should_apply_player_effects(void) const;
    virtual long get_camera_hidden_object_index(e_output_user_index output_user_index) const;
    virtual void handle_deleted_player(long player_index);
    virtual void handle_deleted_object(long object_index);

    void pre_update(void);
    void post_update(s_observer_command * result);
    void set_next_move_instantly(void);

protected:
    long m_target_object_index; // 0x04

private:
    long m_base_camera_flags; // 0x08
    long m_move_instant_ticks; // 0x0C
};

/* ---------- prototypes */

extern bool camera_input_inhibited(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __CAMERA_H__
