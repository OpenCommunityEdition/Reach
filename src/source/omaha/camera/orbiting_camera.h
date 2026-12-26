#pragma once
#ifndef __ORBITING_CAMERA_H__
#define __ORBITING_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\camera.h"

/* ---------- constants */

/* ---------- definitions */

class c_orbiting_camera :
    public c_camera
{
public:
    c_orbiting_camera(void);
    c_orbiting_camera(long object_index);
    virtual e_camera_mode get_type(void) const;
    virtual e_director_perspective get_perspective(void) const;
    virtual void update(e_output_user_index output_user_index, float dt, s_observer_command * result);
    virtual void set_target(long object_index);
    virtual void set_forward(vector3d const * forward);
    virtual void enable_orientation(bool enabled);
    virtual void enable_movement(bool enabled);
    virtual bool should_apply_player_effects(void) const;

    void get_orientation(euler_angles2d * angles)
    {
        *angles = m_orientation;
    }

    void set_orientation(euler_angles2d const * angles);
    void set_distance(float distance);
    void set_vertical_offset(float vertical_offset);
    void set_horizontal_offset(float horizontal_offset);

private:
    euler_angles2d m_orientation; // 0x10
    float m_distance;             // 0x18
    float m_vertical_offset;      // 0x1C
    float m_horizontal_offset;    // 0x20
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ORBITING_CAMERA_H__
