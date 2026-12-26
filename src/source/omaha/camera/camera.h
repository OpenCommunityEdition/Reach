#pragma once
#ifndef __CAMERA_H__
#define __CAMERA_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

static float const k_horizontal_field_of_view_min = 1.0f * k_degrees_to_radians;
static float const k_horizontal_field_of_view_max = 150.0f * k_degrees_to_radians;

/* ---------- definitions */

enum e_camera_mode;
enum e_director_perspective;
enum e_output_user_index;
class c_global_screen_effect_state;
struct s_observer_command;

class c_camera
{
public:
    c_camera(void);

    virtual e_camera_mode get_type(void) const = 0;
    virtual e_director_perspective get_perspective(void) const = 0;
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * command) = 0;
    virtual long get_target(void) const;
    virtual void set_target(long object_index);
    virtual void set_position(real_point3d const * position);
    virtual void set_forward(vector3d const * forward);
    virtual void set_roll(float roll);
    virtual void enable_orientation(bool enable);
    virtual void enable_movement(bool enable);
    virtual void enable_roll(bool enable);
    virtual bool should_draw_reticule(void) const;
    virtual bool should_apply_player_effects(void) const;
    virtual long get_camera_hidden_object_index(e_output_user_index user_index) const;
    virtual void handle_deleted_player(long player_index);
    virtual void handle_deleted_object(long object_index);
    virtual void assemble_screen_effects(c_global_screen_effect_state * screen_effect_state);

private:
    long m_object_index; // 0x4
    long m_flags; // 0x8
    long m_move_instantly_ticks; // 0xC
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CAMERA_H__

