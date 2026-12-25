#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sky_atm\\atmosphere_control.cpp"

/* ---------- headers */

#include "omaha\sky_atm\atmosphere_control.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sky_atm\atmosphere_definition.h"
#include "omaha\tag_files\tag_groups.h"

#include <math.h>
#include <string.h>

/* ---------- constants */

#define LUT_Z_FLOOR z_bottom
#define LUT_Z_CEILING z_ceiling

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void s_atmosphere_parameters::reset(void)
{
    memset(this, 0, sizeof(*this));
}

void s_atmosphere_parameters::accum(long atmosphere_index, real weight)
{
    scenario * scenario = global_scenario_get();

    total_weight += weight;
    atmosphere_index = MAX(atmosphere_index, 0);

    if (weight > 0.0f && VALID_INDEX(atmosphere_index, scenario->atmosphere.count))
    {
        s_scenario_atmosphere_palette_entry * entry = (s_scenario_atmosphere_palette_entry *)tag_block_get_element_with_size(&scenario->atmosphere, atmosphere_index, sizeof(s_scenario_atmosphere_palette_entry));
        if (entry->atmosphere_definition.index != NONE)
        {
            s_atmosphere_definition const * definition = s_atmosphere_definition::get(entry->atmosphere_definition.index);

            if (VALID_INDEX(atmosphere_index, k_maximum_atmosphere_weights))
            {
                atmosphere_weights[atmosphere_index] += weight;
            }

            real sky_fog_weight = weight * definition->sky_fog.thickness;
            real ground_fog_weight = weight * definition->ground_fog.thickness;
            real fog_light_weight = weight * definition->fog_light.intensity;
            real patchy_fog_weight = weight * definition->patchy_fog.thickness;

            total_sky_fog_weight += sky_fog_weight;
            total_ground_fog_weight += ground_fog_weight;
            total_fog_light_weight += fog_light_weight;
            total_patchy_fog_weight += patchy_fog_weight;
            distance_bias += weight * definition->distance_bias;
            sun_intensity += weight * definition->sun_intensity;

            sky_fog.accum(&definition->sky_fog, sky_fog_weight);
            ground_fog.accum(&definition->ground_fog, ground_fog_weight);
            fog_light.accum(&definition->fog_light, fog_light_weight);
            patchy_fog.accum(&definition->patchy_fog, patchy_fog_weight);
        }
    }
}

void s_atmosphere_parameters::normalize(void)
{
    if (!normalized)
    {
        real inverse_weight = 1.0f / real_max(total_weight, k_real_epsilon);

        distance_bias *= inverse_weight;
        sun_intensity *= inverse_weight;
        sun_intensity = real_pin_0_1(1.0f - sun_intensity);

        sky_fog.normalize(1.0f / real_max(total_sky_fog_weight, k_real_epsilon), inverse_weight);
        ground_fog.normalize(1.0f / real_max(total_ground_fog_weight, k_real_epsilon), inverse_weight);
        fog_light.normalize(1.0f / real_max(total_fog_light_weight, k_real_epsilon), inverse_weight);
        patchy_fog.normalize(1.0f / real_max(total_patchy_fog_weight, k_real_epsilon), inverse_weight);

        normalized = true;
    }
}

void s_atmosphere_parameters::precalculate_runtime_constants(real_point3d const * camera_position)
{
    calculate_screen_fog_LUT_constants(this, camera_position, screen_fog_LUT_constants);

    sky_fog_color = sky_fog.color;
    sky_fog_thickness = sky_fog.get_actual_fog_thickness();
    sky_fog_height = sky_fog.height;
    sky_fog_base_height = sky_fog.base_height;
    sky_fog_max_density = sky_fog.max_density;
    sky_fog_distance_bias = distance_bias;

    ground_fog_color = ground_fog.color;
    ground_fog_thickness = ground_fog.get_actual_fog_thickness();
    ground_fog_height = ground_fog.height;
    ground_fog_base_height = ground_fog.base_height;
    ground_fog_max_density = ground_fog.max_density;
    ground_fog_sun_intensity = sun_intensity;

    real angle = (normalize3d(&fog_light.direction) - 1.0f) / -0.9f;
    fog_light_direction = fog_light.direction;
    fog_light_angle_scale = 1.0f / (1.001f - angle);
    fog_light_color = fog_light.color;
    fog_light_angle_offset = -angle * fog_light_angle_scale;
    fog_light_falloff_x = fog_light.falloff.x;
    fog_light_falloff_y = fog_light.falloff.y;
    fog_light_falloff_z = fog_light.falloff.z;
    fog_light_unused = 0.0f;

    fog_enabled = fog_active();
    fog_lights_enabled = fog_lights_active();

    fog_mode = _atmosphere_fog_mode_none;
    if (fog_enabled)
    {
        if (fog_lights_enabled)
        {
            fog_mode = _atmosphere_fog_mode_fog_and_lights;
        }
        else
        {
            fog_mode = _atmosphere_fog_mode_fog;
        }
    }
}

bool s_atmosphere_parameters::fog_active(void) const
{
    return sky_fog_active() || ground_fog_active();
}

bool s_atmosphere_parameters::fog_lights_active(void) const
{
    return fog_light_1_active();
}

bool s_atmosphere_parameters::sky_fog_active(void) const
{
    return total_sky_fog_weight > 0.0f;
}

bool s_atmosphere_parameters::ground_fog_active(void) const
{
    return total_ground_fog_weight > 0.0f;
}

bool s_atmosphere_parameters::fog_light_1_active(void) const
{
    return total_fog_light_weight > 0.0f;
}

void calculate_screen_fog_LUT_constants(s_atmosphere_parameters const * parameters, real_point3d const * camera_position, vector4d * constants)
{
    bool ground_fog_active_flag;
    bool sky_fog_enabled;
    real camera_elevation;
    real falloff_exponent;
    real log_fraction;
    real log_z_range;
    real range_z;
    real log_mid;
    real lut_z_middle;
    real lower_fog_top;
    real ground_fog_actual_thickness;
    real sky_fog_range;
    real z_ceiling;
    real curve_scale;
    real log_min_density;
    real sky_bottom;
    real sky_falloff;
    real ground_falloff;
    real z_bottom;
    real middle_distance;
    real lower_size;
    real upper_height;

    memset(constants, 0, sizeof(vector4d) * 4);

    assert_tag_debug_untracked_jul_11_2011(97, parameters);

    ground_fog_active_flag = parameters->ground_fog_active();
    lower_fog_top = parameters->ground_fog.height + parameters->ground_fog.base_height;
    ground_fog_actual_thickness = ground_fog_active_flag ? parameters->ground_fog.get_actual_fog_thickness() : 0.0f;

    sky_fog_enabled = parameters->sky_fog_active();
    sky_bottom = parameters->sky_fog.height + parameters->sky_fog.base_height;
    sky_fog_range = sky_fog_enabled ? parameters->sky_fog.get_actual_fog_thickness() : 0.0f;

    log_min_density = -(logf(0.001f) / logf(2.0f));
    ground_falloff = ground_fog_actual_thickness > k_double_epsilon ? log_min_density / ground_fog_actual_thickness : 100.0f;
    sky_falloff = sky_fog_range > k_double_epsilon ? log_min_density / sky_fog_range : 100.0f;

    if (!ground_fog_active_flag)
    {
        lower_fog_top = sky_bottom - 1.0f;
        ground_falloff = sky_falloff;
    }

    if (!sky_fog_enabled)
    {
        sky_bottom = lower_fog_top + 1.0f;
        sky_falloff = ground_falloff;
    }

    camera_elevation = camera_position->z;

    if (sky_bottom < lower_fog_top + 30.0f)
    {
        sky_bottom = lower_fog_top + 30.0f;
    }

    z_bottom = MIN(lower_fog_top, camera_elevation) - ground_falloff;
    z_ceiling = MIN(sky_bottom, camera_elevation + sky_falloff);

    assert_tag_debug_untracked_jul_11_2011(139, LUT_Z_CEILING > LUT_Z_FLOOR);
    if (!ground_fog_active_flag || !sky_fog_enabled)
    {
        lut_z_middle = (z_ceiling + z_bottom) * 0.5f;
    }
    else
    {
        lut_z_middle = lower_fog_top;
    }
    lut_z_middle = MIN(lut_z_middle, (z_ceiling + z_bottom) * 0.5f);

    range_z = z_ceiling - z_bottom;
    middle_distance = lut_z_middle - z_bottom;
    log_z_range = logf(range_z) / logf(2.0f);
    log_mid = logf(middle_distance) / logf(2.0f);
    log_fraction = logf(0.5f) / logf(2.0f);
    falloff_exponent = powf(2.0f, log_fraction * log_z_range / (log_mid - log_z_range));
    curve_scale = (log_mid - log_z_range) / log_fraction;

    constants[0].i = 10000.0f;
    constants[0].j = 0.0001f;
    constants[0].k = z_bottom;
    constants[0].l = z_ceiling;

    constants[1].i = falloff_exponent;
    constants[1].j = curve_scale;
    constants[1].k = PIN(camera_elevation, z_bottom, z_ceiling);
    constants[1].l = lut_z_middle;

    constants[2].i = 1.0f / curve_scale;
    constants[2].j = logf(falloff_exponent) / logf(2.0f);
    constants[2].k = logf(falloff_exponent) / logf(2.0f);
    constants[2].l = 0.0f;

    upper_height = z_ceiling - lut_z_middle;
    lower_size = lut_z_middle - z_bottom;
    constants[3].i = 1.0f / upper_height;
    constants[3].j = -lut_z_middle / upper_height;
    constants[3].k = 1.0f / lower_size;
    constants[3].l = -z_bottom / lower_size;
}

/* ---------- private code */
