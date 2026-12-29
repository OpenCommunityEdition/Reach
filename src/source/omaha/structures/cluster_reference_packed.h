#ifndef __CLUSTER_REFERENCE_PACKED_H__
#define __CLUSTER_REFERENCE_PACKED_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\location.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\cluster_reference_packed.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long cluster_reference_packed_get(long bsp_index, long cluster_index);

extern s_cluster_reference cluster_reference_get(long cluster_reference_packed);
extern long cluster_reference_packed_bsp_index_get(long cluster_reference_packed);
extern long cluster_reference_packed_cluster_index_get(long cluster_reference_packed);
extern long cluster_reference_packed_valid_bsp_index_get(long cluster_reference_packed);

/* ---------- globals */

/* ---------- public code */

inline long cluster_reference_packed_get(long bsp_index, long cluster_index)
{
    long cluster_reference_packed = cluster_index | (bsp_index << 8);
    assert_tag_debug_untracked_jul_11_2011(77, cluster_reference_get(cluster_reference_packed).cluster_index==cluster_index);
    assert_tag_debug_untracked_jul_11_2011(78, cluster_reference_get(cluster_reference_packed).bsp_index==bsp_index);
    return cluster_reference_packed;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CLUSTER_REFERENCE_PACKED_H__

