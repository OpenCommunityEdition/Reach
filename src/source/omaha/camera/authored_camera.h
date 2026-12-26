#pragma once
#ifndef __AUTHORED_CAMERA_H__
#define __AUTHORED_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\first_person_camera.h"

/* ---------- constants */

/* ---------- definitions */

class c_authored_camera :
    public c_camera
{
public:
    c_authored_camera(e_output_user_index user_index);
    c_authored_camera(void);
    virtual e_camera_mode get_type(void) const;
    virtual e_director_perspective get_perspective(void) const;
    virtual long get_target(void) const;
    virtual void set_target(long object_index);
    virtual bool should_draw_reticule(void) const;
    virtual bool should_apply_player_effects(void) const;
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * result);
    virtual void handle_deleted_object(long object_index);

private:
    bool m_last_update_first_person;
    bool m_last_zoomed;
    c_first_person_camera m_first_person_camera;
    real_point3d m_position;
    vector3d m_forward;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline e_camera_mode c_authored_camera::get_type(void) const
{
    return _camera_mode_authored;
}

#endif // __AUTHORED_CAMERA_H__

