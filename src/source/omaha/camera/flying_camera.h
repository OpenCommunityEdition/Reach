#pragma once
#ifndef __FLYING_CAMERA_H__
#define __FLYING_CAMERA_H__

/* ---------- headers */

#include "omaha\camera\camera.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_flying_camera :
    public c_camera
{
public:
    enum e_flags
    {
        _zoomed = 0,
        _lock_in_plane,
        _has_collision,
        _orientation_enabled,
        _movement_enabled,
        _panning_enabled,
        k_number_of_flags
    };

    c_flying_camera(e_output_user_index output_user_index);
    c_flying_camera(void);

    virtual e_camera_mode get_type(void) const
    {
        // Retail/debug c_flying_camera::get_type returns 2; live camera.h maps _camera_mode_flying = 5
        // to match animation_debug_director.cpp's retail comparison (0x8349C894).
        return static_cast<e_camera_mode>(2);
    }

    virtual e_director_perspective get_perspective(void) const
    {
        return static_cast<e_director_perspective>(3); // _director_perspective_neutral
    }

    virtual bool should_apply_player_effects(void) const
    {
        return false;
    }

    virtual void update(e_output_user_index output_user_index, float dt, s_observer_command * result);
    virtual void set_target(long object_index);

    virtual void set_position(real_point3d const * position)
    {
        m_position = *position;
    }

    virtual void set_forward(vector3d const * forward)
    {
        euler_angles2d_from_vector3d(&m_orientation, forward);
    }

    virtual void set_roll(float roll)
    {
        m_roll = roll;
    }

    virtual void enable_orientation(bool enable)
    {
        m_flags.set(_orientation_enabled, enable);
    }

    virtual void enable_movement(bool enable)
    {
        m_flags.set(_movement_enabled, enable);
    }

    void set_lock_in_xy_plane(bool locked);
    void set_collision(bool enabled);
    float get_field_of_view(void) const;

private:
    real_point3d m_position;
    euler_angles2d m_orientation;
    float m_roll;
    float m_time_boosting;
    float m_time_moving_vertical;
    c_flags_no_init<e_flags, long, k_number_of_flags> m_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FLYING_CAMERA_H__

