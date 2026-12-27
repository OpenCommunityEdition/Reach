#pragma once
#ifndef __CUBEMAP_SAMPLE_H__
#define __CUBEMAP_SAMPLE_H__

/* ---------- headers */

#include "omaha\cseries\location.h"

/* ---------- constants */

/* ---------- definitions */

union real_point3d;
struct structure_bsp;

class c_dynamic_cubemap_sample
{
public:
    static long get_cluster_cubemap_index(s_cluster_reference cluster_reference);
    bool search_for_cubemap_sample_in_cluster(s_cluster_reference cluster_reference, real_point3d const * current_position, float hysteresis);
    bool search_for_cubemap_sample(real_point3d const * current_position, float hysteresis);
    void update_cubemap_sample(float delta);
    void set_defaults(void);

    friend class c_camera_space_cubemaps;
    friend class c_cubemap_debug;

private:
    struct s_sample
    {
        s_cluster_reference cluster_reference;
        short cluster_cubemap_index;
        short reference_index;
        short cubemap_bitmap_index;
    };

    union
    {
    unsigned char m_data[0x14];
        struct
        {
            s_sample m_current;
            s_sample m_previous;
            float m_blend;
        };
    };
};

/* ---------- prototypes */

extern structure_bsp const * global_structure_bsp_try_and_get(long bsp_index);
extern s_cluster_reference invalid_cluster_reference_get(void);
extern s_cluster_reference scenario_cluster_reference_from_point(real_point3d const * point);

/* ---------- globals */

/* ---------- public code */

#endif // __CUBEMAP_SAMPLE_H__

