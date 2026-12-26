#pragma once
#ifndef __LIGHT_VOLUME_DEFINITIONS_H__
#define __LIGHT_VOLUME_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_light_volume_definition
{
public:
    unsigned long get_used_states(void) const;
};

class c_light_volume_system_definition
{
public:
    long get_light_volume_count(void) const;
    c_light_volume_definition const * get_light_volume_definition(long block_index) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIGHT_VOLUME_DEFINITIONS_H__

