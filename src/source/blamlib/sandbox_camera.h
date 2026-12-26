#pragma once
#ifndef __SANDBOX_CAMERA_H__
#define __SANDBOX_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\camera.h"

/* ---------- constants */

/* ---------- definitions */

class c_sandbox_camera :
    public c_camera
{
public:
    c_sandbox_camera(void);
    c_sandbox_camera(long player_index);

    virtual e_camera_mode get_type(void) const;
    virtual e_director_perspective get_perspective(void) const;
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * command);
    virtual bool should_draw_reticule(void) const;

    float get_deterministic(real_point3d * position, vector3d * forward);

private:
    long m_player_index; // 0x10
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SANDBOX_CAMERA_H__

