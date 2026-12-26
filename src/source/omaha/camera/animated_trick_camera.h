#pragma once
#ifndef __ANIMATED_TRICK_CAMERA_H__
#define __ANIMATED_TRICK_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\camera.h"

/* ---------- constants */

/* ---------- definitions */

class c_animated_trick_camera : public c_camera
{
public:
    c_animated_trick_camera(void);
    c_animated_trick_camera(long unit_index);

    virtual e_camera_mode get_type(void) const;
    virtual e_director_perspective get_perspective(void) const;
    virtual bool should_draw_reticule(void) const;
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * out_result);
};

/* ---------- prototypes */

/* ---------- globals */

extern long debug_vehicle_animated_trick_camera_name;
extern long debug_vehicle_animated_trick_animation_name;

/* ---------- public code */

#endif // __ANIMATED_TRICK_CAMERA_H__

