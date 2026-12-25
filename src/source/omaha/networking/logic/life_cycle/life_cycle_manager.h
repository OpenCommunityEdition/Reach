#ifndef __LIFE_CYCLE_MANAGER_H__
#define __LIFE_CYCLE_MANAGER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_qos_listener_data
{
    bool logged_initial; // 0x0
    unsigned char m_pad_01[3];
    unsigned long update_time; // 0x4
    unsigned char qos_listener_stats[28]; // 0x8
}; // 0x24

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIFE_CYCLE_MANAGER_H__

