#pragma once
#ifndef __RENDER_DEBUG_COMMANDS_H__
#define __RENDER_DEBUG_COMMANDS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void render_update_debug_commands(void);

/* ---------- globals */

extern bool render_debug_infinite_framerate;
extern bool g_last_render_debug_infinite_framerate;
extern long render_debug_toggle_default_lightmaps_texaccum;

/* ---------- public code */

#endif // __RENDER_DEBUG_COMMANDS_H__
