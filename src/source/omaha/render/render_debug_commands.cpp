/* ---------- headers */

#include "omaha\render\render_debug_commands.h"
#include "omaha\main\main_time.h"
#include "omaha\rasterizer\rasterizer_globals.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static bool render_infinite_framerate_setup(bool on, bool last);

/* ---------- globals */

bool render_debug_infinite_framerate = false;
bool g_last_render_debug_infinite_framerate = false;
long render_debug_toggle_default_lightmaps_texaccum = 0;

/* ---------- public code */

void render_update_debug_commands(void)
{
    g_last_render_debug_infinite_framerate = render_infinite_framerate_setup(
        render_debug_infinite_framerate,
        g_last_render_debug_infinite_framerate);
}

/* ---------- private code */

static bool render_infinite_framerate_setup(bool on, bool last)
{
    if (on != last)
    {
        debug_disable_frame_rate_throttle = on;
        display_framerate = true;
        rasterizer_set_presentation_interval(on ? c_rasterizer::_presentation_interval_immediate : c_rasterizer::_presentation_interval_default);
        c_rasterizer::get_device()->SetRenderState(D3DRS_PRESENTINTERVAL, rasterizer_get_d3d_presentation_interval());
    }
    return on;
}
