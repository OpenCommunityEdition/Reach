#pragma once
#ifndef __PARTICLE_MODEL_DEFINITIONS_H__
#define __PARTICLE_MODEL_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\geometry\geometry_definitions.h"

/* ---------- constants */

/* ---------- definitions */

class c_particle_model_definition
{
public:
    static e_vertex_buffer_usage const x_vertex_buffer_usage;

    bool get_has_mesh(void) const;
    float get_bounding_radius(void) const;
    void set_vertex_stream(void) const;

private:
    s_render_geometry m_render_geometry;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_MODEL_DEFINITIONS_H__

