#pragma once
#ifndef __ACTOR_TYPE_ELITE_H__
#define __ACTOR_TYPE_ELITE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


class c_behavior_state;

class Behavior_impulse
{
public:
    Behavior_impulse(short id, long condition_flags, short (*get_impulse)(long, c_behavior_state *));

private:
    short m_id;
    short m_pad;
    long m_condition_flags;
    short (*m_get_impulse)(long, c_behavior_state *);
};

extern short berserk_get_impulse(long actor_index, c_behavior_state * state);
extern Behavior_impulse charge_when_cornered_impulse;

#endif // __ACTOR_TYPE_ELITE_H__

