#pragma once
#ifndef __DEBUG_DIRECTOR_H__
#define __DEBUG_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\director.h"
#include "omaha\input\input.h"
#include "omaha\input\input_abstraction.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_director : public c_director
{
public:
    c_debug_director(void);
    c_debug_director(e_output_user_index output_user_index);

    virtual e_director_mode get_type(void) const;
    virtual void update(float dt);
    virtual bool should_draw_hud_normal(void) const;
    virtual bool should_draw_hud_saved_film(void) const;
    virtual bool inhibits_input(void) const;
    virtual bool inhibits_facing(void) const;

    void cycle_camera(void);
    bool finished_cycle(void) const;
    void set_input_inhibited(bool inhibited);

private:
    void changed_camera(void);

    long m_last_object_index;
    long m_current_camera_mode_index;
    bool m_input_inhibited;
};

/* ---------- prototypes */

extern e_gamepad_button debug_director_get_camera_mode_change_button(void);
extern bool debug_director_should_camera_mode_change(s_game_input_state * input_state);

/* ---------- globals */

extern bool g_debug_director_camera_switch_fast;
extern bool g_debug_director_camera_switch_disable;

/* ---------- public code */

#endif // __DEBUG_DIRECTOR_H__

