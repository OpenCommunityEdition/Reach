/* ---------- headers */

#include "omaha\sky_atm\atmosphere_definition.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include <math.h>

/* ---------- globals */

static s_tag_struct_legacy_vtable solo_fog_parameters_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition solo_fog_parameters_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim solo_fog_parameters_struct_definition_vtable_shim(&solo_fog_parameters_struct_definition_legacy_vtable, &solo_fog_parameters_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable fog_light_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition fog_light_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim fog_light_struct_definition_vtable_shim(&fog_light_struct_definition_legacy_vtable, &fog_light_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable atmosphere_definition_block_struct_definition_legacy_vtable =
{
    0,
    s_atmosphere_definition::postprocess,
    s_atmosphere_definition::on_new
};
static s_tag_struct_manual_fixup_definition atmosphere_definition_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim atmosphere_definition_block_struct_definition_vtable_shim(&atmosphere_definition_block_struct_definition_legacy_vtable, &atmosphere_definition_block_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_atmosphere_fog_vtable;
s_tag_group_stream_definition legacy_atmosphere_fog_stream_definition;
s_tag_group_sync_definition legacy_atmosphere_fog_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_atmosphere_fog_vtable_shim(&legacy_atmosphere_fog_vtable, &legacy_atmosphere_fog_stream_definition, &legacy_atmosphere_fog_xsync_declaration);

/* ---------- public code */

real s_solo_fog_parameters::get_actual_fog_thickness(void) const
{
    real actual_thickness = thickness;
    if (actual_thickness < 2.0f * k_real_epsilon)
    {
        actual_thickness = MAX(2.0f * (actual_thickness - k_real_epsilon), 0.0f);
    }
    return actual_thickness * 0.01f;
}

void s_solo_fog_parameters::postprocess(void)
{
    rgb.red *= color_intensity;
    rgb.green *= color_intensity;
    rgb.blue *= color_intensity;
    color_intensity = color_intensity > 0.0f ? 1.0f : 0.0f;
}

void s_fog_light_parameters::postprocess(void)
{
    real pitch_radians = k_pi * direction.i / 180.0f;
    real yaw_radians = k_pi * direction.j / 180.0f;
    real angle = k_pi * real_pin_0_1(direction.k / 180.0f);
    real scale = 1.0f - 0.9f * cosf(angle);

    direction.i = scale * cosf(pitch_radians) * cosf(yaw_radians);
    direction.j = scale * cosf(pitch_radians) * sinf(yaw_radians);
    direction.k = scale * sinf(pitch_radians);

    rgb.red *= intensity;
    rgb.green *= intensity;
    rgb.blue *= intensity;
    intensity = intensity > 0.0f ? 1.0f : 0.0f;
}

void s_patchy_fog_parameters::postprocess(void)
{
    color_lower.red *= color_intensity;
    color_lower.green *= color_intensity;
    color_lower.blue *= color_intensity;
    color_upper.red *= color_intensity;
    color_upper.green *= color_intensity;
    color_upper.blue *= color_intensity;
    color_intensity = 1.0f;
}

void s_solo_fog_parameters::accum(s_solo_fog_parameters const * parameters, real weight)
{
    base_height += weight * parameters->base_height;
    height += weight * parameters->height;
    thickness += weight;
    max_density += weight * parameters->max_density;
    rgb.red += weight * parameters->rgb.red;
    rgb.green += weight * parameters->rgb.green;
    rgb.blue += weight * parameters->rgb.blue;
    color_intensity += weight;
}

void s_solo_fog_parameters::normalize(real inverse_thickness, real inverse_weight)
{
    base_height *= inverse_thickness;
    height *= inverse_thickness;
    thickness *= inverse_weight;
    max_density *= inverse_thickness;
    rgb.red *= inverse_thickness;
    rgb.green *= inverse_thickness;
    rgb.blue *= inverse_thickness;
    color_intensity *= inverse_thickness;
}

void s_fog_light_parameters::accum(s_fog_light_parameters const * parameters, real weight)
{
    direction.i += weight * parameters->direction.i;
    direction.j += weight * parameters->direction.j;
    direction.k += weight * parameters->direction.k;
    falloff.x += weight * parameters->falloff.x;
    falloff.y += weight * parameters->falloff.y;
    falloff.z += weight * parameters->falloff.z;
    rgb.red += weight * parameters->rgb.red;
    rgb.green += weight * parameters->rgb.green;
    rgb.blue += weight * parameters->rgb.blue;
    intensity += weight;
}

void s_fog_light_parameters::normalize(real inverse_intensity, real inverse_weight)
{
    direction.i *= inverse_intensity;
    direction.j *= inverse_intensity;
    direction.k *= inverse_intensity;
    falloff.x *= inverse_intensity;
    falloff.y *= inverse_intensity;
    falloff.z *= inverse_intensity;
    rgb.red *= inverse_intensity;
    rgb.green *= inverse_intensity;
    rgb.blue *= inverse_intensity;
    intensity *= inverse_weight;
}

void s_patchy_fog_parameters::accum(s_patchy_fog_parameters const * parameters, real weight)
{
    thickness += weight;
    color_lower.red += weight * parameters->color_lower.red;
    color_lower.green += weight * parameters->color_lower.green;
    color_lower.blue += weight * parameters->color_lower.blue;
    color_upper.red += weight * parameters->color_upper.red;
    color_upper.green += weight * parameters->color_upper.green;
    color_upper.blue += weight * parameters->color_upper.blue;
    height += weight * parameters->height;
    density += weight * parameters->density;
    wind_direction.i += weight * parameters->wind_direction.i;
    wind_direction.j += weight * parameters->wind_direction.j;
    wind_direction.k += weight * parameters->wind_direction.k;
    wind_speed += weight * parameters->wind_speed;
}

void s_patchy_fog_parameters::normalize(real inverse_thickness, real inverse_weight)
{
    thickness *= inverse_weight;
    color_lower.red *= inverse_thickness;
    color_lower.green *= inverse_thickness;
    color_lower.blue *= inverse_thickness;
    color_upper.red *= inverse_thickness;
    color_upper.green *= inverse_thickness;
    color_upper.blue *= inverse_thickness;
    height *= inverse_thickness;
    density *= inverse_thickness;
    wind_direction.i *= inverse_thickness;
    wind_direction.j *= inverse_thickness;
    wind_direction.k *= inverse_thickness;
    wind_speed *= inverse_thickness;
}

bool s_atmosphere_definition::on_new(void * data)
{
    s_atmosphere_definition * definition = static_cast<s_atmosphere_definition *>(data);
    definition->fog_flags = FLAG(_atmosphere_sky_fog_bit);
    definition->version = 2;
    definition->distance_bias = 0.0f;
    definition->sun_intensity = 0.0f;

    definition->sky_fog.base_height = 0.0f;
    definition->sky_fog.height = 50.0f;
    definition->sky_fog.thickness = 2.0f;
    definition->sky_fog.max_density = 50.0f;
    definition->sky_fog.rgb.red = 0.5f;
    definition->sky_fog.rgb.green = 0.5f;
    definition->sky_fog.rgb.blue = 0.5f;
    definition->sky_fog.color_intensity = 1.0f;

    definition->ground_fog.base_height = 0.0f;
    definition->ground_fog.height = 10.0f;
    definition->ground_fog.thickness = 1.0f;
    definition->ground_fog.max_density = 100.0f;
    definition->ground_fog.rgb.red = 0.5f;
    definition->ground_fog.rgb.green = 0.1f;
    definition->ground_fog.rgb.blue = 0.8f;
    definition->ground_fog.color_intensity = 1.0f;

    definition->fog_light.direction.i = 0.0f;
    definition->fog_light.direction.j = 45.0f;
    definition->fog_light.direction.k = 60.0f;
    definition->fog_light.rgb.red = 0.9f;
    definition->fog_light.rgb.green = 0.9f;
    definition->fog_light.rgb.blue = 0.45f;
    definition->fog_light.intensity = 0.5f;
    definition->fog_light.falloff.x = 2.0f;
    definition->fog_light.falloff.y = 2.0f;
    definition->fog_light.falloff.z = 0.0f;

    definition->patchy_fog.thickness = 0.5f;
    definition->patchy_fog.color_lower.red = 1.0f;
    definition->patchy_fog.color_lower.green = 1.0f;
    definition->patchy_fog.color_lower.blue = 1.0f;
    definition->patchy_fog.color_upper.red = 1.0f;
    definition->patchy_fog.color_upper.green = 1.0f;
    definition->patchy_fog.color_upper.blue = 1.0f;
    definition->patchy_fog.color_intensity = 1.0f;
    definition->patchy_fog.height = 10.0f;
    definition->patchy_fog.density = 40.0f;
    definition->patchy_fog.wind_direction.i = -0.05f;
    definition->patchy_fog.wind_direction.j = -0.07f;
    definition->patchy_fog.wind_direction.k = 0.19f;
    definition->patchy_fog.wind_speed = 0.0f;

    tag_reference_initialize(&definition->patchy_fog_texture);
    return true;
}

bool s_atmosphere_definition::postprocess(long tag_index, void * data, bool for_editor)
{
    s_atmosphere_definition * definition = static_cast<s_atmosphere_definition *>(data);
    switch (definition->version)
    {
    case 0:
        definition->version = 1;
        // Fall through to upgrade the patchy fog colors as well.
    case 1:
        definition->patchy_fog.color_lower.red = 1.0f;
        definition->patchy_fog.color_lower.green = 1.0f;
        definition->patchy_fog.color_lower.blue = 1.0f;
        definition->patchy_fog.color_upper.red = 1.0f;
        definition->patchy_fog.color_upper.green = 1.0f;
        definition->patchy_fog.color_upper.blue = 1.0f;
        definition->patchy_fog.color_intensity = 1.0f;
        definition->version = 2;
        break;
    }

    if (!for_editor)
    {
        definition->sky_fog.thickness = TEST_BIT(definition->fog_flags, _atmosphere_sky_fog_bit) ? definition->sky_fog.thickness : 0.0f;
        definition->ground_fog.thickness = TEST_BIT(definition->fog_flags, _atmosphere_ground_fog_bit) ? definition->ground_fog.thickness : 0.0f;
        definition->fog_light.intensity = TEST_BIT(definition->fog_flags, _atmosphere_fog_light_bit) ? definition->fog_light.intensity : 0.0f;
        definition->patchy_fog.thickness = TEST_BIT(definition->fog_flags, _atmosphere_patchy_fog_bit) ? definition->patchy_fog.thickness : 0.0f;

        definition->sky_fog.postprocess();
        definition->ground_fog.postprocess();
        definition->fog_light.postprocess();
        definition->patchy_fog.postprocess();

        if (definition->sky_fog.thickness > 0.0f && definition->ground_fog.thickness <= 0.0f)
        {
            s_solo_fog_parameters sky_fog = definition->sky_fog;
            definition->sky_fog = definition->ground_fog;
            definition->ground_fog = sky_fog;
            SET_FLAG(definition->fog_flags, _atmosphere_sky_fog_bit, false);
            SET_FLAG(definition->fog_flags, _atmosphere_ground_fog_bit, true);
        }
    }

    if (!TEST_BIT(definition->fog_flags, _atmosphere_override_sun_intensity_bit))
    {
        real sky_brightness = real_rgb_color_brightness(&definition->sky_fog.rgb);
        real ground_brightness = real_rgb_color_brightness(&definition->ground_fog.rgb);
        real light_brightness = real_rgb_color_brightness(&definition->fog_light.rgb);
        real max_brightness = real_max(real_max(sky_brightness, ground_brightness), light_brightness);
        definition->sun_intensity = 0.0125f * pow(real_pin(max_brightness, k_real_epsilon, 100.0f), -0.45f);
        definition->sun_intensity = real_pin(definition->sun_intensity, 0.008f, 0.038f);
    }

    definition->sun_intensity = real_pin_0_1(definition->sun_intensity);
    return true;
}
