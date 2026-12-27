#ifndef __ACTOR_STIMULUS_H__
#define __ACTOR_STIMULUS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct c_stimulus_type
{
    c_stimulus_type & operator=(long const & value);

    unsigned long m_low;
    unsigned long m_high;
};

/* ---------- prototypes */

extern bool actor_stimulus_test(long actor_index, c_stimulus_type stimulus);

/* ---------- globals */

/* ---------- public code */

#endif // __ACTOR_STIMULUS_H__

