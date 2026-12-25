#pragma once
#ifndef __VEHICLE_DEFINITIONS_H__
#define __VEHICLE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\objects\object_definitions.h"
#include "omaha\physics\havok_vehicle_physics_definitions.h"

/* ---------- constants */

enum
{
    VEHICLE_DEFINITION_TAG = 'vehi',
};

/* ---------- definitions */

struct vehicle_definition
{
    s_object_definition_fields object;                          // 0x000
    unsigned char m_pad_15C[0x5D0 - 0x15C];
    s_havok_vehicle_physics_definition havok_vehicle_physics;   // 0x5D0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLE_DEFINITIONS_H__

