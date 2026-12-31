#ifndef __RENDER_TRANSPARENTS_H__
#define __RENDER_TRANSPARENTS_H__
#pragma once

/* ---------- headers */
#include "omaha\math\real_math.h"
#include "omaha\math\integer_math.h"


/* ---------- constants */

/* ---------- definitions */
enum e_transparent_sort_layer;
enum e_transparent_sort_layer
{
    _transparent_sort_layer_shield = 2,
};

union real_point3d;
struct plane3d;
enum e_transparent_sort_layer;

class c_transparency_renderer
{
public:
    static void reset(void);
    static long add_element(real_point3d const * position, plane3d const * plane, float radius,
        e_transparent_sort_layer layer, void (*callback)(void const *, long, short, short),
        void const * data, long index, short sub_index, short flags, float bias, bool first_person);
    static void push_marker(void);
    static void pop_marker(void);
    static void set_active_camo_bounds(short_rectangle2d const * viewport_bounds, short_rectangle2d const * render_bounds);
    static void sort(void);
    static void render(void);
    static void render(bool a1);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_TRANSPARENTS_H__

