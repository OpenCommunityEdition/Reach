#ifndef __RENDER_TRANSPARENTS_H__
#define __RENDER_TRANSPARENTS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_transparency_renderer
{
public:
    static void reset(void);
    static void push_marker(void);
    static void pop_marker(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_TRANSPARENTS_H__

