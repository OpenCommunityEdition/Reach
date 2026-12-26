#pragma once
#ifndef __RENDER_OBJECTS_H__
#define __RENDER_OBJECTS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_object_entry_point_flags
{
    _object_entry_point_flag_bit_2 = 2,
    _object_entry_point_flag_bit_3 = 3,
    _object_entry_point_flag_bit_4 = 4,
    _object_entry_point_flag_bit_5 = 5,
    k_object_entry_point_flag_count = 8,
};

enum e_pass
{
    _pass_first_person_lights = 5,
};

/* ---------- definitions */

class c_object_renderer
{
public:
    static void render_single_pass_lighting(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_static_lighting(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_albedo(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_z_prepass(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_lights(e_pass pass, c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
};

/* ---------- prototypes */

extern void render_object_invalidate_render_state(long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_OBJECTS_H__

