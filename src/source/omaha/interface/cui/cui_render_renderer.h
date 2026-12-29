#pragma once
#ifndef __CUI_RENDER_RENDERER_H__
#define __CUI_RENDER_RENDERER_H__

/* ---------- headers */

#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_render_buffer;

/* ---------- prototypes */

extern void cui_render(e_surface surface, e_window_index window_index, c_cui_render_buffer * render_buffer, bool skip_non_essential);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_RENDER_RENDERER_H__

