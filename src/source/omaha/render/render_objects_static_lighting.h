#pragma once
#ifndef __RENDER_OBJECTS_STATIC_LIGHTING_H__
#define __RENDER_OBJECTS_STATIC_LIGHTING_H__

/* ---------- globals */

extern bool debug_objects;

/* ---------- prototypes */

struct render_lighting;

extern void render_objects_reset_render_state(long game_state_proc_flags);
extern render_lighting const * object_get_cached_render_lighting(long object_index);
extern void render_object_invalidate_cached_render_state(long object_index);

#endif // __RENDER_OBJECTS_STATIC_LIGHTING_H__
