#pragma once
#ifndef __EDITOR_DIRECTOR_H__
#define __EDITOR_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\director.h"

/* ---------- constants */

/* ---------- definitions */

class c_editor_director : public c_director
{
public:
    c_editor_director(e_output_user_index user_index);
    c_editor_director(void);
    virtual e_director_mode get_type(void) const;
    virtual void update(float dt);
    virtual bool should_draw_hud_normal(void) const;
    virtual bool should_draw_hud_saved_film(void) const;
    virtual void handle_deleted_object(long object_index);

    void get_focus(real_point3d * position, euler_angles2d * angles);
    void move_to_point(real_point3d const * position);
    void set_position(real_point3d const * position, euler_angles2d const * angles);
    void set_position_and_roll(real_point3d const * position, euler_angles3d const * angles);
    void set_focus(real_point3d const * position, euler_angles2d const * angles);
    void bump_speed(void);
    static float get_speed(void);
    bool use_roll(bool enable);
    void set_unit_focus(long unit_index);
    long get_unit_focus(void) const;
    void set_scripted(bool scripted);
    bool get_scripted(void) const;

private:
    long m_unit_focus;
    bool m_is_scripted;
    bool m_use_roll;
};

/* ---------- prototypes */

extern bool editor_director_valid(void);
extern c_editor_director * get_editor_director(void);
extern void editor_director_set_position(real_point3d const * position, euler_angles2d const * orientation);
extern void editor_director_save_position(void);

/* ---------- globals */

/* ---------- public code */

#endif // __EDITOR_DIRECTOR_H__

