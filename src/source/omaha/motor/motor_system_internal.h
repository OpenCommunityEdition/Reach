#pragma once
#ifndef __MOTOR_SYSTEM_INTERNAL_H__
#define __MOTOR_SYSTEM_INTERNAL_H__

#include "omaha\objects\objects.h"

// Motor-specific fields within the object and biped data.
union s_motor_object_datum
{
    s_object_data object;
    struct
    {
        unsigned char m_unknown_00[0xD8];
        long last_motion_time;
    };
    struct
    {
        unsigned char m_unknown_biped[0xA0A];
        unsigned char stun_ticks;
        unsigned char m_unknown_A0B[0xA50 - 0xA0B];
        short character_physics_flags;
    };
};

enum
{
    _character_physics_no_contact_with_ground_bit = 1,
};

extern void object_set_requires_motion(long object_index);

#endif // __MOTOR_SYSTEM_INTERNAL_H__
