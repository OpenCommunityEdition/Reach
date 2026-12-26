#pragma once
#ifndef __TRACKED_TARGET_CAMERA_H__
#define __TRACKED_TARGET_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\camera.h"

/* ---------- constants */

/* ---------- definitions */

class c_tracked_target_camera :
    public c_camera
{
public:
    c_tracked_target_camera(void);
    c_tracked_target_camera(long object_index);
    virtual e_camera_mode get_type(void) const;
    virtual e_director_perspective get_perspective(void) const;
    virtual bool should_draw_reticule(void) const;
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * result);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TRACKED_TARGET_CAMERA_H__

