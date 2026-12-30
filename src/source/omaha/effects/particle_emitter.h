#pragma once
#ifndef __PARTICLE_EMITTER_H__
#define __PARTICLE_EMITTER_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    _emission_shape_boat_hull = 12,
    _emission_shape_jetwash = 17,
};

/* ---------- definitions */

class c_particle_emitter_definition
{
public:
    long get_emission_shape(void) const;
    unsigned long get_used_particle_states() const;

    unsigned char pad0[0x1C];
    s_tag_reference m_custom_shape;
};

class c_particle_emitter
{
public:
    struct s_property_values
    {
        real_point3d m_translational_offset;
        vector3d m_direction;
        float m_emission_radius;
        float m_emission_angle;
        float m_particle_axis_angle;
        float m_particle_lifespan;
        float m_particle_speed;
        float m_particle_angular_velocity;
        float m_emission_rate;
        float m_starting_count;
        float m_max_count;
    };

    static c_particle_emitter * get(long datum_index);
    long get_parent_location_index(void) const;
    long get_definition_block_index(void);
    s_property_values const * get_property_values(void) const
    {
        return &m_property_values;
    }

private:
    unsigned char m_emitter_header[0x20];
    s_property_values m_property_values;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_EMITTER_H__
