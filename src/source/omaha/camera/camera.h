#pragma once
#ifndef __CAMERA_H__
#define __CAMERA_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

#ifndef __HORIZONTAL_FIELD_OF_VIEW_LIMITS_DEFINED__
#define __HORIZONTAL_FIELD_OF_VIEW_LIMITS_DEFINED__
static float const k_horizontal_field_of_view_min = 1.0f * k_degrees_to_radians;
static float const k_horizontal_field_of_view_max = 150.0f * k_degrees_to_radians;
#endif

enum e_camera_mode
{
    _camera_mode_none = -1,
    _camera_mode_following = 0,
    _camera_mode_orbiting = 1,
    _camera_mode_flying = 2,
    _camera_mode_first_person = 3,
    _camera_mode_dead = 4,
    _camera_mode_static = 5,
    _camera_mode_scripted = 6,
    _camera_mode_authored = 7,
    _camera_mode_respawning = 8,
    _camera_mode_animated_trick = 9,
    _camera_mode_tracked_target = 10,
    _camera_mode_sandbox = 11
};

enum e_director_perspective;
enum e_output_user_index;
enum e_controller_index;

/* ---------- definitions */

class c_global_screen_effect_state;
struct s_observer_command;

class c_camera
{
public:
    c_camera(void);
    c_camera & operator=(c_camera const & other)
    {
        m_object_index = other.m_object_index;
        m_base_camera_flags = other.m_base_camera_flags;
        m_move_instantly_ticks = other.m_move_instantly_ticks;
        return *this;
    }

    virtual e_camera_mode get_type(void) const = 0;
    virtual e_director_perspective get_perspective(void) const = 0;
    virtual void update(e_output_user_index user_index, float dt, s_observer_command * command) = 0;
    virtual long get_target(void) const;
    virtual void set_target(long object_index);
    virtual void set_position(real_point3d const * position);
    virtual void set_forward(vector3d const * forward);
    virtual void set_roll(float roll);
    virtual void enable_orientation(bool enable);
    virtual void enable_movement(bool enable);
    virtual void enable_roll(bool enable);
    virtual bool should_draw_reticule(void) const;
    virtual bool should_apply_player_effects(void) const;
    virtual long get_camera_hidden_object_index(e_output_user_index user_index) const;
    virtual void handle_deleted_player(long player_index);
    virtual void handle_deleted_object(long object_index);
    virtual void assemble_screen_effects(c_global_screen_effect_state * screen_effect_state);

    void pre_update(void);
    void post_update(s_observer_command * result);
    void set_next_move_instantly(void);

private:
    friend class c_animated_trick_camera;
    friend class c_dead_camera;
    friend class c_first_person_camera;
    friend class c_flying_camera;
    friend class c_orbiting_camera;
    friend class c_respawning_camera;
    friend class c_tracked_target_camera;
    friend class c_sandbox_camera;
    friend class c_static_camera;
    friend class c_space_fighter_camera;

    enum e_base_camera_flags
    {
        _move_instantly = 0,
        k_number_of_base_camera_flags
    };

    long m_object_index; // 0x4
    union
    {
    long m_flags; // 0x8
        c_flags_no_init<e_base_camera_flags, long, k_number_of_base_camera_flags> m_base_camera_flags;
    };
    long m_move_instantly_ticks; // 0xC
};

/* ---------- prototypes */

extern bool camera_input_inhibited(e_controller_index controller_index);

/* ---------- globals */

extern char const * global_camera_mode_names[];

/* ---------- public code */

#endif // __CAMERA_H__
