#pragma once
#ifndef __LIGHTS_H__
#define __LIGHTS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

enum e_output_user_index;

/* ---------- definitions */

struct light_datum
{
    union
    {
        struct
        {
    unsigned short identifier;
    unsigned char pad_02[0xC0 - 0x02];
        };
        struct
        {
            unsigned char unknown_00[0xB4];
            rgb_color animated_color;
        };
    };
};

/* ---------- prototypes */

extern light_datum * animated_uber_light(long uber_light_index);
extern long light_new_unattached(long definition_index, long object_index, short node_index, real_point3d const * position, vector3d const * forward, vector3d const * up, real scale, long, long);

extern __declspec(thread) struct s_data_array * light_data;
extern void light_delete(long light_index);

extern long light_marker_begin(void);
extern void light_marker_end(long marker);
extern bool light_unmarked(long light_index, long marker);
extern bool light_mark(long light_index, long marker);
extern bool light_theoretically_produces_light(long light_index, e_output_user_index user_index, long player_window_index);
extern void light_calculate_priority_and_fade(long light_index, real_point3d const * camera_position, float max_distance, float * priority, float * fade);
extern bool light_update_from_scenario(long scenario_light_index);
extern void light_deleted_from_scenario(long scenario_light_index);
extern void light_get_bounding_sphere(long light_index, real_point3d * center, float * radius);

#endif // __LIGHTS_H__
