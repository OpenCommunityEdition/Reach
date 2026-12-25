#pragma once
#ifndef __STIMULUS_H__
#define __STIMULUS_H__

/* ---------- headers */

/* ---------- constants */

enum e_stimulus
{
    _stimulus_activity = 37,
};

enum e_stimulus_desire
{
    _desire_important = 3,
};

/* ---------- definitions */

class c_stimulus_payload
{
public:
    c_stimulus_payload(void);
    void set(e_stimulus stimulus, short desire);

    unsigned char m_data[0x18];
};

/* ---------- globals */

extern __declspec(thread) struct s_data_array * stimulus_data;

/* ---------- prototypes */

extern void stimulus_remove(long stimulus_index);
extern void stimulus_ref_remove(long stimulus_ref);
extern bool actor_stimulus_test(long actor_index, e_stimulus stimulus);
extern void stimulus_register_on_actor(c_stimulus_payload const * payload, long actor_index);

#endif // __STIMULUS_H__
