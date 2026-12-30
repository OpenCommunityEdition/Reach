#pragma once
#ifndef __RENDER_TRON_EFFECT_H__
#define __RENDER_TRON_EFFECT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

union real_rectangle2d;
union short_rectangle2d;

class c_tron_effect
{
public:
    static bool get_z_camera_active(void);
    static void resolve_z_camera(short_rectangle2d const * rectangle);
    static void process_z_camera(void);
    static bool render_tron_objects(float red, float green, float blue);

    static real_rectangle2d valid_texture_rectangle;
    static short_rectangle2d adjusted_rectangle;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_TRON_EFFECT_H__

