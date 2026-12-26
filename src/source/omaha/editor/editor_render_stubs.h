#pragma once
#ifndef __EDITOR_RENDER_STUBS_H__
#define __EDITOR_RENDER_STUBS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_window_index;
union short_rectangle2d;

/* ---------- prototypes */

extern void editor_render_debug(void);
extern void editor_render_scene(long user_index);
extern void editor_render_ui(e_window_index window_index, short_rectangle2d const *bounds);

/* ---------- globals */

/* ---------- public code */

#endif // __EDITOR_RENDER_STUBS_H__

