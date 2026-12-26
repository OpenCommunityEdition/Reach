#pragma once
#ifndef __RESPAWNING_CAMERA_H__
#define __RESPAWNING_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\camera.h"

/* ---------- constants */

/* ---------- definitions */

struct s_unit_camera;
struct s_unit_camera_acceleration;

class c_respawning_camera :
    public c_camera
{
public:
    c_respawning_camera(void);
    c_respawning_camera(long object_index);
    virtual e_camera_mode get_type(void) const;
    virtual e_director_perspective get_perspective(void) const;
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * result);
    virtual void set_target(long object_index);

private:
    float m_distance_scale;
    vector3d m_acceleration_offset;
    long m_last_object_index;
    bool m_look_enabled;
    bool m_movement_enabled;
    bool m_zoom_enabled;
    bool m_has_acceleration;
    bool m_first_update;
    short m_transition_ticks;
    short m_last_seat_index;
    euler_angles2d m_orientation;
    float m_distance;
    euler_angles2d m_angular_velocity;
};

/* ---------- prototypes */

void respawning_camera_deterministic(long object_index, real_point3d * position, vector3d * forward);

/* ---------- globals */

/* ---------- public code */

#endif // __RESPAWNING_CAMERA_H__

