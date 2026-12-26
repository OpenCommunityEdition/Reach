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

enum e_output_user_index;

/* ---------- definitions */

class c_object_renderer
{
public:
    static void initialize(void);
    static void render_single_pass_lighting(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_static_lighting(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_albedo(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_z_prepass(c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
    static void render_lights(e_pass pass, c_flags<e_object_entry_point_flags, unsigned long, k_object_entry_point_flag_count> entry_points);
};

/* ---------- prototypes */

extern void render_objects_initialize(void);
extern void render_objects_initialize_for_new_map(void);
extern void render_objects_dispose_from_old_map(void);
extern void render_objects_dispose(void);
extern void render_objects_prepare_for_window(e_output_user_index user_index);
extern void render_object_invalidate_render_state(long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_OBJECTS_H__

