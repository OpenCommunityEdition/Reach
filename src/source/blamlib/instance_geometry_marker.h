#pragma once
#ifndef __INSTANCE_GEOMETRY_MARKER_H__
#define __INSTANCE_GEOMETRY_MARKER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_structure_globals
{
public:
    bool geometry_mark(long structure_bsp_index, long instance_index, unsigned long instance_marker_index);

private:
    s_static_array<c_big_flags_typed_no_init<long, 8192>, 16> instance_geometry_bit_vector;
    bool instanced_geometry_marker_initialized;
};

/* ---------- prototypes */

extern c_structure_globals * get_structure_globals(void);

extern void structure_instanced_geometry_marker_begin(void);
extern void structure_instanced_geometry_marker_end(void);

/* ---------- globals */

extern __declspec(thread) c_structure_globals * structure_globals_tlsptr;

/* ---------- public code */

#endif // __INSTANCE_GEOMETRY_MARKER_H__

