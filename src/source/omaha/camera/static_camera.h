#pragma once
#ifndef __STATIC_CAMERA_H__
#define __STATIC_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\director.h"

/* ---------- constants */

/* ---------- definitions */

class c_static_camera :
    public c_camera
{
public:
    c_static_camera(void);
    c_static_camera(e_output_user_index user_index);
    virtual e_camera_mode get_type(void) const { return _camera_mode_static; }
    virtual e_director_perspective get_perspective(void) const { return _director_perspective_neutral; }
    virtual bool should_apply_player_effects(void) const { return false; }
    virtual void set_position(real_point3d const * position) { m_position = *position; }
    virtual void set_forward(vector3d const * forward) { m_forward = *forward; }
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * result);
    virtual void set_target(long object_index);

private:
    real_point3d m_position; // 0x10
    vector3d m_forward; // 0x1C
    float m_field_of_view; // 0x28
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_CAMERA_H__

