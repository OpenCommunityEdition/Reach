#pragma once
#ifndef __OBSERVER_DIRECTOR_H__
#define __OBSERVER_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\director.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_input_state;

class c_observer_director :
    public c_director
{
public:
    c_observer_director(void);
    c_observer_director(e_output_user_index output_user_index);

    virtual e_director_mode get_type(void) const;
    virtual void update(float dt);
    virtual bool should_draw_hud_normal(void) const;
    virtual bool should_draw_hud_saved_film(void) const;
    virtual bool inhibits_input(void) const;
    virtual void select_fallback_target(void);
    virtual bool inhibits_facing(void) const;

    void set_desired_camera_mode(e_camera_mode camera_mode)
    {
        m_desired_camera_mode = camera_mode;
    }

protected:
    void update_game_changing_cameras(void);
    void update_user_changing_cameras(s_game_input_state * input_state);
    void check_for_teleport(void);

    e_camera_mode m_desired_camera_mode;
    long m_show_hud_state;
    unsigned char m_current_camera_mode_index;
    bool m_ever_had_target;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __OBSERVER_DIRECTOR_H__

