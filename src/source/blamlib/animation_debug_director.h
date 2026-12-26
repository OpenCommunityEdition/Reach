#pragma once
#ifndef __ANIMATION_DEBUG_DIRECTOR_H__
#define __ANIMATION_DEBUG_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\director.h"

/* ---------- constants */

/* ---------- definitions */

class c_animation_debug_director :
    public c_director
{
public:
    c_animation_debug_director(void);
    c_animation_debug_director(e_output_user_index output_user_index);
    virtual e_director_mode get_type(void) const;
    virtual void update(float dt);
    virtual bool should_draw_hud_normal(void) const;
    virtual bool should_draw_hud_saved_film(void) const;
    virtual bool inhibits_facing(void) const;
    virtual bool inhibits_input(void) const;

private:
    void initialize(void);

    long m_camera_mode_index;  // 0x184
    bool m_inhibit_input;      // 0x188
    float m_vertical_offset;   // 0x18C
    float m_horizontal_offset; // 0x190
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_DEBUG_DIRECTOR_H__
