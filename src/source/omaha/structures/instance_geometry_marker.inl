#pragma once
#ifndef __INSTANCE_GEOMETRY_MARKER_INL__
#define __INSTANCE_GEOMETRY_MARKER_INL__

/* ---------- headers */

#include "blamlib\instance_geometry_marker.h"
#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\instance_geometry_marker.inl"

/* ---------- public code */

inline bool structure_instanced_geometry_mark(long structure_bsp_index, long instance_index, unsigned long instance_marker_index)
{
    assert_tag_debug_untracked_jul_11_2011(106, structure_globals_tlsptr!=NULL);
    return structure_globals_tlsptr->geometry_mark(structure_bsp_index, instance_index, instance_marker_index);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __INSTANCE_GEOMETRY_MARKER_INL__
