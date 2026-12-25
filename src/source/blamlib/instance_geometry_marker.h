#pragma once
#ifndef __INSTANCE_GEOMETRY_MARKER_H__
#define __INSTANCE_GEOMETRY_MARKER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_structure_globals
{
public:
    bool geometry_mark(long structure_bsp_index, long instance_index, unsigned long instance_marker_index);
};

/* ---------- prototypes */

extern void structure_instanced_geometry_marker_begin(void);
extern void structure_instanced_geometry_marker_end(void);

/* ---------- globals */

extern __declspec(thread) c_structure_globals * structure_globals_tlsptr;

/* ---------- public code */

#endif // __INSTANCE_GEOMETRY_MARKER_H__

