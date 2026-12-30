#ifndef __RENDER_TRANSPARENTS_H__
#define __RENDER_TRANSPARENTS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_TRANSPARENTS_H__

