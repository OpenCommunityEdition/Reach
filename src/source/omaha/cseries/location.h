#pragma once
#ifndef __LOCATION_H__
#define __LOCATION_H__

/* ---------- headers */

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
        short packed;
    };
};

struct s_location
{
    s_cluster_reference cluster_reference;
};

/* ---------- prototypes */

extern bool location_valid(s_location location);

/* ---------- globals */

/* ---------- public code */

#endif // __LOCATION_H__
