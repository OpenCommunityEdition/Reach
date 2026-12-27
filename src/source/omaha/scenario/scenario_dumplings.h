#pragma once
#ifndef __SCENARIO_DUMPLINGS_H__
#define __SCENARIO_DUMPLINGS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\ai\ai_hint_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_scenario_dumpling_sector
{
    _scenario_dumpling_sector_inner = 0,
    _scenario_dumpling_sector_outer,

    k_scenario_dumpling_sector_count
};

/* ---------- definitions */

struct s_scenario_dumpling
{
    s_tag_block sectors[k_scenario_dumpling_sector_count];
    real height;
    real sink;
    real maximum_weight;
    real minimum_weight;
    real_point3d center;
    real radius_squared;
    union
    {
    unsigned char pad_38[0x3C - 0x38];
        short atmosphere_index;
    };
};

/* ---------- prototypes */

extern s_sector_point_template<real_point3d> * scenario_dumpling_get_sector_point(s_scenario_dumpling const & dumpling, long sector_index, long point_index);
extern void scenario_dumpling_get_position(s_scenario_dumpling const & dumpling, real_point3d * position);
extern void scenario_dumpling_set_position(s_scenario_dumpling * dumpling, real_point3d const & position);
extern real scenario_dumpling_get_max_z(s_scenario_dumpling const & dumpling);
extern real scenario_dumpling_get_min_z(s_scenario_dumpling const & dumpling);
extern real scenario_dumpling_get_height(s_scenario_dumpling const & dumpling);
extern real scenario_dumpling_get_sink(s_scenario_dumpling const & dumpling);
extern real scenario_dumpling_get_top(s_scenario_dumpling const & dumpling);
extern real scenario_dumpling_get_bottom(s_scenario_dumpling const & dumpling);
extern bool scenario_dumpling_test_point(s_scenario_dumpling const & dumpling, real_point3d const & point, real * weight);
extern void scenario_dumpling_postprocess(s_scenario_dumpling * dumpling);
extern real scenario_dumpling_get_weight(s_scenario_dumpling const & dumpling, real t);
extern void render_debug_weather_dumplings(void);
extern void render_debug_atmosphere_dumplings(void);

class c_scenario_dumpling_struct_vtable
{
public:
    static bool postprocess_proc(long tag_index, void * element, bool new_tag)
    {
        if (!new_tag)
        {
            scenario_dumpling_postprocess(static_cast<s_scenario_dumpling *>(element));
        }
        return true;
    }

    static bool on_new_proc(void * element)
    {
        s_scenario_dumpling * dumpling = static_cast<s_scenario_dumpling *>(element);
        dumpling->height = 1.0f;
        dumpling->maximum_weight = 1.0f;
        dumpling->minimum_weight = 0.0f;
        return true;
    }
};

/* ---------- globals */

extern bool g_render_debug_weather_dumplings;
extern bool g_render_debug_atmosphere_dumplings;
extern c_tag_struct_vtable<c_scenario_dumpling_struct_vtable> scenario_dumpling_struct_struct_vtable;

/* ---------- public code */

#endif // __SCENARIO_DUMPLINGS_H__
