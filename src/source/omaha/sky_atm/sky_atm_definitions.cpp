#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sky_atm\\sky_atm_definitions.cpp"

/* ---------- headers */

#include "omaha\sky_atm\sky_atm_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include <math.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable solo_fog_parameters_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition solo_fog_parameters_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim solo_fog_parameters_struct_definition_vtable_shim(&solo_fog_parameters_struct_definition_legacy_vtable, &solo_fog_parameters_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable fog_light_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition fog_light_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim fog_light_struct_definition_vtable_shim(&fog_light_struct_definition_legacy_vtable, &fog_light_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable atmosphere_setting_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition atmosphere_setting_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim atmosphere_setting_block_struct_definition_vtable_shim(&atmosphere_setting_block_struct_definition_legacy_vtable, &atmosphere_setting_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable underwater_setting_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition underwater_setting_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim underwater_setting_block_struct_definition_vtable_shim(&underwater_setting_block_struct_definition_legacy_vtable, &underwater_setting_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable sky_atm_parameters_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sky_atm_parameters_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sky_atm_parameters_struct_definition_vtable_shim(&sky_atm_parameters_struct_definition_legacy_vtable, &sky_atm_parameters_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_sky_atm_parameters_vtable =
{
    c_sky_atm_parameters::postprocess
};
s_tag_group_stream_definition legacy_sky_atm_parameters_stream_definition;
s_tag_group_sync_definition legacy_sky_atm_parameters_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_sky_atm_parameters_vtable_shim(&legacy_sky_atm_parameters_vtable, &legacy_sky_atm_parameters_stream_definition, &legacy_sky_atm_parameters_xsync_declaration);

/* ---------- public code */

c_atmosphere_setting::c_atmosphere_setting(void)
{
}

void c_atmosphere_setting::validate_parameters(void)
{
    sun_intensity = PIN(sun_intensity, 0.0f, 1.0f);
    ground_fog.validate_parameters();
    sky_fog.validate_parameters();
    fog_light.validate_parameters();
}

void c_atmosphere_setting::precompute_runtime_data(void)
{
    if (TEST_BIT(flags, _atmosphere_setting_fog_light_enabled_bit))
    {
        fog_light.precompute_runtime_data();
    }
}

bool c_sky_atm_parameters::postprocess(long tag_index, bool for_editor)
{
    c_sky_atm_parameters * parameters = (c_sky_atm_parameters *)tag_get(SKY_ATM_PARAMETERS_TAG, tag_index);
    bool success = true;

    if (fabsf(parameters->falloff_start_distance) < k_valid_real_epsilon)
    {
        parameters->falloff_start_distance = 2.0f;
    }
    if (fabsf(parameters->cluster_search_radius) < k_valid_real_epsilon)
    {
        parameters->cluster_search_radius = 5.0f;
    }
    if (fabsf(parameters->distance_falloff) < k_valid_real_epsilon)
    {
        parameters->distance_falloff = 100.0f;
    }

    for (long index = 0; index < parameters->atmosphere_settings.count; index++)
    {
        c_atmosphere_setting * setting = (c_atmosphere_setting *)tag_block_get_element_with_size(&parameters->atmosphere_settings, index, sizeof(c_atmosphere_setting));
        if (!for_editor)
        {
            setting->runtime_sky_fog_weight = 0.0f;
            setting->runtime_ground_fog_weight = 0.0f;
            setting->validate_parameters();
            setting->precompute_runtime_data();
        }
    }

    if (!for_editor)
    {
        check_parameter(&parameters->texture_repeat_rate, 0.1f, 100.0f);
        check_parameter(&parameters->distance_between_sheets, 0.1f, 10000.0f);
        check_parameter(&parameters->depth_fade_factor, 0.00001f, 10.0f);
        check_parameter(&parameters->cluster_search_radius, 0.1f, 10.0f);
        check_parameter(&parameters->falloff_start_distance, 0.1f, 10.0f);
        check_parameter(&parameters->distance_falloff, 0.1f, 65535.0f);
    }

    return success;
}

void check_parameter(real * value, real minimum_value, real maximum_value)
{
    if (*value < minimum_value)
    {
        *value = minimum_value;
    }
    if (*value > maximum_value)
    {
        *value = maximum_value;
    }
}

s_old_solo_fog_parameters::s_old_solo_fog_parameters(void)
{
    clear();
}

void s_old_solo_fog_parameters::clear(void)
{
    height = 0.0f;
    base_height = 0.0f;
    thickness = 0.0f;
    max_density = 0.0f;
    set_real_linear_rgb_color(&color, 0.0f, 0.0f, 0.0f);
    color_intensity = 0.0f;
}

real s_old_solo_fog_parameters::get_actual_fog_thickness(void) const
{
    real actual_thickness = thickness;

    if (actual_thickness < 2.0f * k_real_epsilon)
    {
        actual_thickness = MAX(2.0f * (actual_thickness - k_real_epsilon), 0.0f);
    }

    return actual_thickness * 0.01f;
}

bool s_old_solo_fog_parameters::is_fog_visible(void) const
{
    return thickness > k_real_epsilon;
}

void s_old_solo_fog_parameters::additive_blend(s_old_solo_fog_parameters const * rhs, real weight)
{
    assert_tag_debug_untracked_jul_11_2011(351, rhs);

    height += rhs->height * weight;
    base_height += rhs->base_height * weight;
    thickness += rhs->thickness * weight;
    max_density += rhs->max_density * weight;
    linear_colors_additive_blend(&color, &rhs->color, weight, &color);
    color_intensity += rhs->color_intensity * weight;
}

void s_old_solo_fog_parameters::unify(real total_weight)
{
    real inverse_weight = total_weight > k_real_epsilon ? 1.0f / total_weight : 1000.0f;

    height *= inverse_weight;
    base_height *= inverse_weight;
    thickness *= inverse_weight;
    max_density *= inverse_weight;
    linear_color_scale(&color, inverse_weight, &color);
    color_intensity *= inverse_weight;
}

void s_old_solo_fog_parameters::pack_constants(vector4d * constants) const
{
    constants[0].i = color.red * color_intensity;
    constants[0].j = color.green * color_intensity;
    constants[0].k = color.blue * color_intensity;
    constants[0].l = get_actual_fog_thickness();
    constants[1].i = height;
    constants[1].j = base_height;
    constants[1].k = max_density;
}

void s_old_solo_fog_parameters::validate_parameters(void)
{
    if (max_density < k_real_epsilon)
    {
        max_density = 33550.0f;
    }
    if (height < k_real_epsilon)
    {
        height = 0.001f;
    }
}

s_old_fog_light_parameters::s_old_fog_light_parameters(void)
{
    clear();
}

void s_old_fog_light_parameters::clear(void)
{
    pitch = 0.0f;
    yaw = 0.0f;
    angular_extent = 0.0f;
    set_real_linear_rgb_color(&color, 0.0f, 0.0f, 0.0f);
    intensity = 0.0f;
    set_real_vector3d(&direction, 0.0f, 0.0f, 0.0f);
}

void s_old_fog_light_parameters::additive_blend(s_old_fog_light_parameters const * rhs, real weight)
{
    assert_tag_debug_untracked_jul_11_2011(424, rhs);

    angular_extent += rhs->angular_extent * weight;
    linear_colors_additive_blend(&color, &rhs->color, weight, &color);
    intensity += rhs->intensity * weight;
    scale_and_add_vector3d(&rhs->direction, weight, &direction, &direction);
}

void s_old_fog_light_parameters::unify(real total_weight)
{
    real inverse_weight = total_weight > k_real_epsilon ? 1.0f / total_weight : 1000.0f;

    angular_extent *= inverse_weight;
    linear_color_scale(&color, inverse_weight, &color);
    intensity *= inverse_weight;
    normalize3d(&direction);
}

void s_old_fog_light_parameters::validate_parameters(void)
{
    pitch = PIN(pitch, -90.0f, 90.0f);
    yaw = PIN(yaw, 0.0f, 360.0f);
}

void s_old_fog_light_parameters::precompute_runtime_data(void)
{
    real pitch_radians = k_pi * pitch / 180.0f;
    real yaw_radians = k_pi * yaw / 180.0f;

    direction.i = cosf(pitch_radians) * cosf(yaw_radians);
    direction.j = cosf(pitch_radians) * sinf(yaw_radians);
    direction.k = sinf(pitch_radians);
}

void s_old_fog_light_parameters::pack_constants(vector4d * constants) const
{
    real angle = k_pi * angular_extent / 180.0f;
    angle = real_pin(angle, 0.0f, k_pi);
    real cosine_angle = cosf(angle);

    constants[0].i = direction.i;
    constants[0].j = direction.j;
    constants[0].k = direction.k;
    constants[0].l = 1.0f / (1.001f - cosine_angle);
    constants[1].i = color.red * intensity;
    constants[1].j = color.green * intensity;
    constants[1].k = color.blue * intensity;
    constants[1].l = -cosine_angle * constants[0].l;
}

void s_old_patchy_fog_parameters::clear(void)
{
    thickness = 0.0f;
    height = 0.0f;
    density = 0.0f;
    set_real_vector3d(&wind_direction, 0.0f, 0.0f, 0.0f);
    wind_speed = 0.0f;
}

void s_old_patchy_fog_parameters::additive_blend(s_old_patchy_fog_parameters const * rhs, real weight)
{
    thickness += rhs->thickness * weight;
    height += rhs->height * weight;
    density += rhs->density * weight;
    scale_and_add_vector3d(&rhs->wind_direction, weight, &wind_direction, &wind_direction);
    wind_speed += rhs->wind_speed * weight;
}

void s_old_patchy_fog_parameters::unify(real total_weight)
{
    real inverse_weight = total_weight > k_real_epsilon ? 1.0f / total_weight : 1000.0f;

    thickness *= inverse_weight;
    height *= inverse_weight;
    density *= inverse_weight;
    wind_speed *= inverse_weight;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_block_definition sky_atm_parameters_block; // "?sky_atm_parameters_block@@3Us_tag_block_definition@@A"
// struct s_tag_reference_definition global_atmosphere_reference; // "?global_atmosphere_reference@@3Us_tag_reference_definition@@A"
// struct s_tag_group sky_atm_parameters_group; // "?sky_atm_parameters_group@@3Us_tag_group@@A"
