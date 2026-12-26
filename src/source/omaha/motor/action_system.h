#pragma once
#ifndef __ACTION_SYSTEM_H__
#define __ACTION_SYSTEM_H__

/* ---------- headers */

/* ---------- constants */

enum e_action
{
    _action_vehicle_exit = 12,
    _action_vehicle_exit_immediate = 21,
};

enum e_action_type
{
    _action_posture = 10,
};

/* ---------- definitions */

struct s_posture_action_request
{
    bool point_and_alignment_valid;
    unsigned char pad_01[0x03];
    long mode_name;
    bool immediate;
    bool use_posture_physics;
    unsigned char pad_0A[0x02];
};

struct action_request
{
    action_request(void);

    long type;
    unsigned char pad_04[0x18];
    s_posture_action_request posture;
    unsigned char pad_28[0x20];
};

struct s_action_state
{
    unsigned char pad_00[0x98];
    long assassination_object_index; // 0x98
    unsigned char pad_9C[0xA3 - 0x9C];
    bool assassination_primary_damage_dealt; // 0xA3
};

/* ---------- prototypes */

extern bool action_submit(long unit_index, action_request const * request);
extern bool action_submit(long unit_index, enum e_action action);

/* ---------- globals */

/* ---------- public code */

#endif // __ACTION_SYSTEM_H__
