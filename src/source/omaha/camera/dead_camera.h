#pragma once
#ifndef __DEAD_CAMERA_H__
#define __DEAD_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\director.h"

/* ---------- constants */

/* ---------- definitions */

class c_dead_camera :
    public c_camera
{
public:
    c_dead_camera(void);
    c_dead_camera(e_output_user_index user_index);
    virtual e_camera_mode get_type(void) const { return _camera_mode_dead; }
    virtual e_director_perspective get_perspective(void) const { return _director_perspective_third_person; }
    virtual void set_target(long object_index);
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * result);
    virtual void handle_deleted_player(long player_index);
    virtual void handle_deleted_object(long object_index);

private:
    long get_target_unit_index(void);
    long get_target_player_index(void);
    bool get_killer_position(real_point3d * position);

    real_point3d m_falling_camera_position; // 0x10
    euler_angles2d m_orientation; // 0x1C
    float m_distance; // 0x24
    float m_field_of_view; // 0x28
    float m_timer; // 0x2C
    long m_player_index; // 0x30
    long m_killer_object_index; // 0x34
    bool m_unit_fell_to_death; // 0x38
    e_output_user_index m_user_index; // 0x3C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEAD_CAMERA_H__

