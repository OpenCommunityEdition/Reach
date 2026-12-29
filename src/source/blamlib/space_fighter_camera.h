#pragma once
#ifndef __SPACE_FIGHTER_CAMERA_H__
#define __SPACE_FIGHTER_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\camera.h"

/* ---------- constants */

static e_camera_mode const _camera_mode_space_fighter = static_cast<e_camera_mode>(12);

/* ---------- definitions */

struct s_unit_camera_acceleration;

class c_space_fighter_camera : public c_camera
{
public:
    c_space_fighter_camera(void);
    c_space_fighter_camera(long object_index);

    virtual e_camera_mode get_type(void) const;
    virtual e_director_perspective get_perspective(void) const;
    virtual bool should_draw_reticule(void) const;
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * out_result);
    virtual void assemble_screen_effects(c_global_screen_effect_state * state);

private:
    vector3d m_velocity_offset;              // 0x10
    vector3d m_velocity_offset_velocity;     // 0x1C
    vector3d m_trick_offset;                 // 0x28
    bool m_in_trick;                         // 0x34
    vector3d m_acceleration_offset;          // 0x38
    vector3d m_acceleration_offset_velocity; // 0x44
    float m_speed;                           // 0x50
    float m_speed_velocity;                  // 0x54
};

/* ---------- prototypes */

extern void space_fighter_camera_compute_acceleration(
    vector3d * out_displacement,
    vector3d const * forward,
    vector3d const * up,
    vector3d const * angular_velocity,
    vector3d const * linear_velocity,
    long object_index,
    s_unit_camera_acceleration const * acceleration);

/* ---------- globals */

/* ---------- public code */

#endif // __SPACE_FIGHTER_CAMERA_H__

