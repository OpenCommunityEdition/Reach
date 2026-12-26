#pragma once
#ifndef __AI_ACTIONS_H__
#define __AI_ACTIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern void actor_stow_weapon(long actor_index, bool stow, bool immediate);
extern bool actor_exit_posture(long actor_index);

class c_ai_point3d;

class c_ai_direction
{
public:
    c_ai_direction(void);
    bool valid(void) const;
    void to_ai_point(c_ai_point3d const * point);
    void to_object(long object_index);

private:
    long m_type;
    unsigned char m_direction[16];
};

class c_ai_action
{
public:
    void clear(void);
    bool setup_animation(long actor_index, c_ai_direction const * direction, long animation_name);

private:
    long m_type;
    unsigned char m_data_04[0x14 - 0x04];
    unsigned char m_point[0x10];
    unsigned char m_direction[sizeof(c_ai_direction)];
};

#endif // __AI_ACTIONS_H__

