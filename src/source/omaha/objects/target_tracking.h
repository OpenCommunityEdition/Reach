#pragma once
#ifndef __TARGET_TRACKING_H__
#define __TARGET_TRACKING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_aim_target_object;

class c_target_tracking_system
{
public:
    bool is_locked(void) const;
    c_aim_target_object const * get_target(void) const;

private:
    unsigned long m_data[60 / 4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TARGET_TRACKING_H__

