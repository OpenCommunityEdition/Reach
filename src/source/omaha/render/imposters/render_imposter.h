#pragma once
#ifndef __RENDER_IMPOSTER_H__
#define __RENDER_IMPOSTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_imposter_renderer
{
public:
    static void render_object_imposters_begin(long render_mode, long flags);
    static void render_object_imposters_end(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_IMPOSTER_H__

