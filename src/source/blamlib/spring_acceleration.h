#pragma once
#ifndef __SPRING_ACCELERATION_H__
#define __SPRING_ACCELERATION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

template<typename t_type, long k_size, long k_alignment>
class c_opaque_data
{
public:
    t_type const * get_const(void) const
    {
        t_type const * result = reinterpret_cast<t_type const *>(
            (reinterpret_cast<unsigned long>(m_storage) + (k_alignment - 1)) & ~(k_alignment - 1));
        return result;
    }

protected:
    unsigned char m_storage[k_size];
};

struct s_spring_acceleration_linear_definition
{
    float acceleration_range;                                                 // 0x00
    float inverse_acceleration_range;                                         // 0x04
    float world_acceleration_scale;                                           // 0x08
    c_opaque_data<c_function_definition, 20, 4> spring_damping;               // 0x0C
    float velocity_domain;                                                    // 0x20
    c_opaque_data<c_function_definition, 20, 4> spring_acceleration;          // 0x24
};

struct s_spring_acceleration_definition
{
    s_tag_block linear_accelerations;                                         // 0x00
    short axis_indices[3];                                                    // 0x0C
    unsigned short padding;                                                   // 0x12
};

struct s_spring_acceleration_state
{
    vector3d output;                                                          // 0x00
    vector3d displacement;                                                    // 0x0C
    vector3d velocity;                                                        // 0x18
    vector3d previous_position;                                               // 0x24
};

extern void spring_acceleration_state_update(
    s_spring_acceleration_state * state,
    long definition_index,
    vector3d const * position,
    bool reset);

#endif // __SPRING_ACCELERATION_H__

