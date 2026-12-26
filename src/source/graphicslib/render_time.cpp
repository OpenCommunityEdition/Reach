/* ---------- headers */

#include "graphicslib\render_time.h"
#include "graphicslib\render_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

// Each unsigned clock wraps after one full period.
#define RENDER_TICKS_PER_PERIOD 4294967296.0f

/* ---------- globals */

s_render_time g_render_time;

/* ---------- public code */

void s_render_time::init(void)
{
    total_time = 0.0f;
    half_hour_ticks = 0;
    four_hour_ticks = 0;
    day_ticks = 0;
    half_hour_time = 0.0f;
    four_hour_time = 0.0f;
    day_time = 0.0f;
}

void s_render_time::update(float elapsed_seconds)
{
    elapsed_seconds = real_pin(elapsed_seconds, 0.0f, 1024.0f);

    delta_time = game_ticks_to_seconds((float)game_time_get());
    game_delta_time = game_ticks_to_seconds((float)c_render_globals::get_frame_index());
    total_time = real_pin(elapsed_seconds, 0.0f, 0.1f);

    minute_ticks += (unsigned long)(elapsed_seconds * (RENDER_TICKS_PER_PERIOD / 60.0f));
    half_hour_ticks += (unsigned long)(elapsed_seconds * (RENDER_TICKS_PER_PERIOD / 1800.0f));
    four_hour_ticks += (unsigned long)(elapsed_seconds * (RENDER_TICKS_PER_PERIOD / 14400.0f));
    day_ticks += (unsigned long)(elapsed_seconds * (RENDER_TICKS_PER_PERIOD / 86400.0f));
    fixed_time += (unsigned long)(elapsed_seconds * 65536.0f);

    game_time += elapsed_seconds;
    game_time -= floor(game_time);

    minute_time = (float)minute_ticks * (60.0f / RENDER_TICKS_PER_PERIOD);
    half_hour_time = (float)half_hour_ticks * (1800.0f / RENDER_TICKS_PER_PERIOD);
    four_hour_time = (float)four_hour_ticks * (14400.0f / RENDER_TICKS_PER_PERIOD);
    day_time = (float)day_ticks * (86400.0f / RENDER_TICKS_PER_PERIOD);
}
