#pragma once
#ifndef __LOCATION_H__
#define __LOCATION_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cluster_reference
{
    union
    {
        struct
        {
            char bsp_index;
            unsigned char cluster_index;
        };
        short packed_value;
    };
};

struct s_location
{
    s_cluster_reference cluster_reference;
};

struct s_portal_reference
{
    short bsp_index;
    short portal_index;
};

/* ---------- prototypes */

extern bool location_valid(s_location location);
extern s_cluster_reference const * cluster_reference_set(s_cluster_reference * cluster_reference, long bsp_index, long cluster_index);
extern bool cluster_reference_valid(s_cluster_reference cluster_reference);
extern bool cluster_references_equal(s_cluster_reference a, s_cluster_reference b);
extern bool portal_reference_valid(s_portal_reference reference);
extern s_portal_reference const * portal_reference_set(s_portal_reference * portal_reference, long bsp_index, long portal_index);

/* ---------- globals */

/* ---------- public code */

inline s_location * location_invalidate(s_location * location)
{
    location->cluster_reference.packed_value = NONE;
    return location;
}

#endif // __LOCATION_H__
