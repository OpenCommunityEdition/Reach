#pragma once
#ifndef __COLLISION_USAGE_H__
#define __COLLISION_USAGE_H__

/* ---------- headers */

/* ---------- constants */

enum e_collision_period
{
    _collision_period_network_receive = 3,
    _collision_period_network_send = 4,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void collision_log_begin_period(short period);
extern void collision_log_end_period(void);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISION_USAGE_H__

