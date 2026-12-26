#ifndef __CLUSTER_REFERENCE_PACKED_H__
#define __CLUSTER_REFERENCE_PACKED_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\location.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long cluster_reference_packed_get(long bsp_index, long cluster_index);

extern s_cluster_reference cluster_reference_get(long cluster_reference_packed);
extern long cluster_reference_packed_cluster_index_get(long cluster_reference_packed);
extern long cluster_reference_packed_valid_bsp_index_get(long cluster_reference_packed);

/* ---------- globals */

/* ---------- public code */

#endif // __CLUSTER_REFERENCE_PACKED_H__

