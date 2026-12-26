#pragma once
#ifndef __FIRST_PERSON_CAMERA_H__
#define __FIRST_PERSON_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\director.h"

/* ---------- constants */

enum e_first_person_camera_type
{
    _first_person_camera_default = 0,
    _first_person_camera_desired_aiming = 1,
};

/* ---------- definitions */

class c_first_person_camera :
    public c_camera
{
public:
    c_first_person_camera(long unit_index);
    c_first_person_camera(void);
    virtual e_camera_mode get_type(void) const { return _camera_mode_first_person; }
    virtual e_director_perspective get_perspective(void) const { return _director_perspective_first_person; }
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * result);
    virtual void set_target(long object_index);
    virtual bool should_draw_reticule(void) const;
    void set_allow_controlled_facing(bool enable);
    virtual void assemble_screen_effects(c_global_screen_effect_state * state);

private:
    float m_last_horizontal_field_of_view;
    euler_angles2d m_orientation_offset;
    bool m_allow_controlled_facing;
};

/* ---------- prototypes */

extern void first_person_camera_deterministic(long unit_index, real_point3d * position, vector3d * forward, e_first_person_camera_type type);
extern void first_person_camera_fake(long unit_index, s_observer_command * result);

/* ---------- globals */

/* ---------- public code */

#endif // __FIRST_PERSON_CAMERA_H__

