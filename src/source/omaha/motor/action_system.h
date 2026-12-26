#pragma once
#ifndef __ACTION_SYSTEM_H__
#define __ACTION_SYSTEM_H__

/* ---------- headers */

#include "omaha\ai\ai_sector_structures.h"

/* ---------- constants */

enum e_action
{
    _action_none = -1,
    _action_vehicle_exit = 12,
    _action_vehicle_exit_immediate = 21,
    _action_primary_weapon_overheat_enter = 83,
    _action_primary_weapon_overheat_loop = 84,
    _action_primary_weapon_overheat_exit = 85,
    _action_secondary_weapon_overheat_enter = 86,
    _action_secondary_weapon_overheat_loop = 87,
    _action_secondary_weapon_overheat_exit = 88,
    k_action_count = 89,
};

enum e_action_type
{
    _action_posture = 10,
};

/* ---------- definitions */

class c_interaction_target
{
public:
    union
    {
        unsigned long m_data;
        long m_object_index;
        c_hint_ref m_hint_ref;
    };
    bool m_object_interaction;

    bool valid(void) const;
    void clear(void);
    void set_object(long object_index);
    void set_hint(c_hint_ref hint_ref)
    {
        m_hint_ref = hint_ref;
        m_object_interaction = false;
    }
};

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
    union
    {
    unsigned char pad_00[0x98];
        struct
        {
            unsigned char m_data_00[6];
            signed char throw_state;
            unsigned char m_data_07[0x10 - 0x07];
            long throw_object_index;
            long throw_type_index;
            unsigned char m_data_18[0x1C - 0x18];
            long smash_object_index;
        };
    };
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
