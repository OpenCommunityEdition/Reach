#pragma once
#ifndef __VEHICLE_BOAT_DEFINITIONS_H__
#define __VEHICLE_BOAT_DEFINITIONS_H__

#include "omaha\units\vehicle_definitions.h"

/* ---------- definitions */

struct s_vehicle_boat_definition
{
    enum e_flags
    {
        _brick_on_throttle_bit = 0,
        _use_tank_controls_bit,
    };

    unsigned char boat_flags;                               // 0x00
    float forward_arc;                                      // 0x04
    s_vehicle_steering_control_definition steering;         // 0x08
    s_vehicle_turning_control_definition turning;           // 0x10
    float gravity_scale;                                    // 0x1C
    s_vehicle_engine_definition engine;                     // 0x20
    s_tag_block boat_engines;                               // 0x50

    long hull_marker_name;                                  // 0x5C

    bool pegs_throttle(void) const;
    bool use_tank_controls(void) const;
};

/* ---------- prototypes */

extern s_vehicle_boat_definition const * vehicle_get_boat_definition(long definition_index);

#endif // __VEHICLE_BOAT_DEFINITIONS_H__
