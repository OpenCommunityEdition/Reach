#pragma once
#ifndef __LIGHTING_INTERFACE_H__
#define __LIGHTING_INTERFACE_H__

/* ---------- headers */

/* ---------- constants */

enum e_pass;

/* ---------- definitions */

struct render_lighting;
struct s_lightmap_sample;

class c_lighting_interface
{
public:
    static void set_lightmap_sample_constants(s_lightmap_sample const * sample, float scale, bool flag);
    static bool setup_object_lighting_for_pass(render_lighting const * lighting, float alpha, e_pass pass);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIGHTING_INTERFACE_H__

