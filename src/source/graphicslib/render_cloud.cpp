/* ---------- headers */

#include "graphicslib\render_cloud.h"

#include <math.h>
#include "graphicslib\render_time.h"
#include "omaha\scenario\scenario.h"

/* ---------- constants */

static double const k_cloud_pi = 3.14159266;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void get_analytical_light_cloud_texture_parameter(float * scale, float * speed, float * direction)
{
    *scale = 1.0f;

    scenario const * scenario = global_scenario_get();
    if (scenario->sky_references.count > 0)
    {
        long sky_index = 0;
        s_scenario_sky_reference const * sky_reference = static_cast<s_scenario_sky_reference const *>(
            tag_block_get_element_with_size(&scenario->sky_references, sky_index, sizeof(s_scenario_sky_reference)));
        *scale = sky_reference->cloud_texture_scale;
        *speed = sky_reference->cloud_texture_speed;
        *direction = sky_reference->cloud_texture_direction;
    }
    else
    {
        *scale = 1.0f;
        *speed = 0.0f;
        *direction = 0.0f;
    }
}

void fill_analytical_light_cloud_constant(vector4d * constant, float scale, float speed, float direction)
{
    constant->j = 1.0f / (scale < 1.0f ? 1.0f : scale);

    float render_time = g_render_time.four_hour_time;
    float distance = render_time * speed;
    constant->k = float(distance * cos(direction / 360.0f * 2.0f * k_cloud_pi) * constant->j);
    constant->l = float(distance * sin(direction / 360.0f * 2.0f * k_cloud_pi) * constant->j);
}
