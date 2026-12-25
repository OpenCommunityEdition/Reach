#ifndef __PARTICLE_SYSTEM_DEFINITIONS_H__
#define __PARTICLE_SYSTEM_DEFINITIONS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_particle_emitter_definition;

class c_particle_system_definition
{
public:
    c_particle_emitter_definition const * get_emitter(long index) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PARTICLE_SYSTEM_DEFINITIONS_H__
