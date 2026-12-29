#pragma once
#ifndef __IMPOSTER_SNAPSHOT_STRUCTURE_H__
#define __IMPOSTER_SNAPSHOT_STRUCTURE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_pass;
enum e_render_method_extern;

class c_lights_view
{
public:
    struct s_simple_light;
    static void submit_light_draw_list_to_shader(s_simple_light const * lights, long count);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __IMPOSTER_SNAPSHOT_STRUCTURE_H__

