#pragma once
#ifndef __PARTICLE_EVENT_DEFINITIONS_H__
#define __PARTICLE_EVENT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_particle_collision_event
{
public:
    void initialize(real_point3d const * position, vector3d const * direction, vector3d const * normal, c_global_material_type material_type);
    real_point3d const * get_collision_point() const;
    vector3d const * get_collision_forward() const;
    vector3d const * get_collision_normal() const;
    c_global_material_type get_material_type() const;

private:
    real_point3d m_position;
    vector3d m_direction;
    vector3d m_normal;
    c_global_material_type m_material_type;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_EVENT_DEFINITIONS_H__

