#pragma once
#ifndef __JOINT_BEHAVIOR_H__
#define __JOINT_BEHAVIOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct joint_state_datum
{
    unsigned short identifier;
    unsigned char pad_02[0xAC - 0x02];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __JOINT_BEHAVIOR_H__

