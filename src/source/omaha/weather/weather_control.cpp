#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\weather\\weather_control.cpp"

/* ---------- headers */

#include "omaha\weather\weather_control.h"
#include "omaha\weather\weather_definition.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\scenario\scenario.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\render\views\render_player_view.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include <string.h>

/* ---------- constants */

enum
{
    WEATHER_GLOBALS_TAG = 'wxcg',
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable global_textures_refs_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_textures_refs_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_textures_refs_block_struct_definition_vtable_shim(&global_textures_refs_block_struct_definition_legacy_vtable, &global_textures_refs_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable rain_ripple_setting_block_legacy_vtable;
static s_tag_struct_manual_fixup_definition rain_ripple_setting_block_manual_fixup;
static c_legacy_tag_struct_vtable_shim rain_ripple_setting_block_vtable_shim(&rain_ripple_setting_block_legacy_vtable, &rain_ripple_setting_block_manual_fixup);

static s_tag_struct_legacy_vtable weather_globals_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition weather_globals_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim weather_globals_struct_definition_vtable_shim(&weather_globals_struct_definition_legacy_vtable, &weather_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_weather_globals_vtable = { s_weather_globals::postprocess, NULL, NULL, NULL };
s_tag_group_stream_definition legacy_weather_globals_stream_definition;
s_tag_group_sync_definition legacy_weather_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_weather_globals_vtable_shim(&legacy_weather_globals_vtable, &legacy_weather_globals_stream_definition, &legacy_weather_globals_xsync_declaration);

/* ---------- public code */

s_weather_globals const * s_weather_globals::get(void)
{
    s_weather_globals const * result = NULL;
    s_game_globals * game_globals = scenario_get_game_globals();

    if (game_globals && game_globals->weather_globals.index != NONE)
    {
        result = static_cast<s_weather_globals const *>(tag_get(WEATHER_GLOBALS_TAG, game_globals->weather_globals.index));
    }
    else
    {
        generate_event(_event_warning, "fail to load game globals or global weather setting\n");
    }

    return result;
}

void s_rain_parameters::reset(void)
{
    memset(this, 0, sizeof(*this));
    particle_system_index = NONE;
    effects.screen_effect = NONE;
    effects.screen_effect2 = NONE;
    splash_effect_index = NONE;
    screen_effect_enabled = 0;
    occlusion_enabled = false;
    sheet_shader_index = NONE;
    ripple_texture_index = NONE;
    light_volume_shader_index = NONE;
    ripple_count = 0;
    ambient_sound_index = NONE;
}

void s_rain_parameters::accum(s_rain_definition const * definition, real weight)
{
    total_weight += weight;

    if (!definition)
    {
        return;
    }

    this->weight += definition->weight * weight;
    weight *= definition->weight;
    accumulated_weight += weight;

    if (weight > maximum_weight)
    {
        particle_system_index = definition->particle_system.index;
        splash_effect_index = definition->splash_effect.index;
        screen_effect_enabled = TEST_BIT(definition->flags, _rain_definition_screen_effect_enabled_bit) != 0;
        occlusion_enabled = TEST_BIT(definition->flags, _rain_definition_occlusion_enabled_bit) != 0;
        sheet_shader_index = definition->sheet_shader.index;
        ripple_texture_index = definition->ripple_texture.index;
        light_volume_shader_index = definition->light_volume_shader.index;
        ripple_count = definition->ripple_count;
        ambient_sound_index = definition->ambient_sound.index;
        maximum_weight = weight;
    }

    if (weight > 0.0f && definition->screen_effect.index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(88, effects.screen_effect_weight >= effects.screen_effect_weight2);

        if (weight > effects.screen_effect_weight2)
        {
            if (weight > effects.screen_effect_weight)
            {
                effects.screen_effect2 = effects.screen_effect;
                effects.screen_effect_weight2 = effects.screen_effect_weight;
                effects.screen_effect = definition->screen_effect.index;
                effects.screen_effect_weight = weight;
            }
            else
            {
                effects.screen_effect2 = definition->screen_effect.index;
                effects.screen_effect_weight2 = weight;
            }
        }
    }

    occlusion_intensity += weight * definition->occlusion_intensity;
    point_from_line3d((real_point3d const *)&wind_velocity, &definition->wind_velocity, weight, (real_point3d *)&wind_velocity);
    drop_size += weight * definition->drop_size;
    drop_speed += weight * definition->drop_speed;
    drop_density += weight * definition->drop_density;
    drop_length += weight * definition->drop_length;
    drop_width += weight * definition->drop_width;
    drop_color.red += weight * definition->drop_color.red * definition->drop_color_intensity;
    drop_color.green += weight * definition->drop_color.green * definition->drop_color_intensity;
    drop_color.blue += weight * definition->drop_color.blue * definition->drop_color_intensity;
    sheet_speed += weight * definition->sheet_speed;
    sheet_density += weight * definition->sheet_density;
    sheet_opacity += weight * definition->sheet_opacity;
    sheet_depth += weight * definition->sheet_depth;
    sheet_fade_distance += weight * definition->sheet_fade_distance;
    sheet_width += weight * definition->sheet_width;
    sheet_length += weight * definition->sheet_length;
    sheet_color.red += weight * definition->sheet_color.red * definition->sheet_color_intensity;
    sheet_color.green += weight * definition->sheet_color.green * definition->sheet_color_intensity;
    sheet_color.blue += weight * definition->sheet_color.blue * definition->sheet_color_intensity;
    splash_density += weight * definition->splash_density;
    splash_lifetime += weight * definition->splash_lifetime;
    splash_size += weight * definition->splash_size;
    splash_speed += weight * definition->splash_speed;
    splash_scale += weight * definition->splash_scale;
    light_volume_intensity += weight * definition->light_volume_intensity;
    light_volume_depth += weight * definition->light_volume_depth;
    light_volume_fade_distance += weight * definition->light_volume_fade_distance;
    light_volume_scroll_speed += weight * definition->light_volume_scroll_speed;
    light_volume_tiling += weight * definition->light_volume_tiling;
    light_volume_brightness += weight * definition->light_volume_brightness;
    light_volume_falloff += weight * definition->light_volume_falloff;
    light_volume_opacity += weight * definition->light_volume_opacity;
    ripple_intensity += weight * definition->ripple_intensity;
    ripple_size += weight * definition->ripple_size;
    ripple_speed += weight * definition->ripple_speed;
    ripple_density += weight * definition->ripple_density;
    ripple_lifetime += weight * definition->ripple_lifetime;
    wetness_intensity += weight * definition->wetness_intensity;
    wetness_speed += weight * definition->wetness_speed;
    wetness_sharpness += weight * definition->wetness_sharpness;
    wetness_darkness += weight * (1.0f - definition->wetness_darkness);
    wetness_reflectivity += weight * (1.0f - definition->wetness_reflectivity);
    wetness_puddle_coverage += weight * (1.0f - definition->wetness_puddle_coverage);
}

void s_rain_parameters::normalize(void)
{
    if (!normalized)
    {
        real one_over_total_weight = 1.0f / real_max(total_weight, k_real_epsilon);
        weight = real_pin_0_1(weight * one_over_total_weight);
        wetness_darkness = real_pin_0_1(1.0f - wetness_darkness * one_over_total_weight);
        wetness_reflectivity = real_pin_0_1(1.0f - wetness_reflectivity * one_over_total_weight);
        wetness_puddle_coverage = real_pin_0_1(1.0f - wetness_puddle_coverage * one_over_total_weight);
        total_weight = 1.0f;

        if (accumulated_weight > 0.0f)
        {
            real scale = 1.0f / accumulated_weight;
            if (scale != 1.0f)
            {
                occlusion_intensity *= scale;
                scale_vector3d(&wind_velocity, scale, &wind_velocity);
                drop_size *= scale;
                drop_speed *= scale;
                drop_density *= scale;
                drop_length *= scale;
                drop_width *= scale;
                real_rgb_color_scale(&drop_color, scale, &drop_color);
                sheet_speed *= scale;
                sheet_density *= scale;
                sheet_opacity *= scale;
                sheet_depth *= scale;
                sheet_fade_distance *= scale;
                sheet_width *= scale;
                sheet_length *= scale;
                real_rgb_color_scale(&sheet_color, scale, &sheet_color);
                splash_density *= scale;
                splash_lifetime *= scale;
                splash_size *= scale;
                splash_speed *= scale;
                splash_scale *= scale;
                light_volume_intensity *= scale;
                light_volume_depth *= scale;
                light_volume_fade_distance *= scale;
                light_volume_scroll_speed *= scale;
                light_volume_tiling *= scale;
                light_volume_brightness *= scale;
                light_volume_falloff *= scale;
                light_volume_opacity *= scale;
                wetness_speed *= scale;
                wetness_sharpness *= scale;
                ripple_intensity *= scale;
                ripple_size *= scale;
                ripple_speed *= scale;
                ripple_density *= scale;
                ripple_lifetime *= scale;
                wetness_intensity *= scale;
            }
        }

        real occlusion_height = MAX(occlusion_intensity, light_volume_fade_distance) * 2.03f;
        occlusion_settings.occlusion_height = occlusion_height;
        accumulated_weight = 1.0f;
        normalized = true;
    }
}

void s_rain_parameters_deterministic::reset(void)
{
    memset(this, 0, sizeof(*this));
}

void s_rain_parameters_deterministic::accum(s_rain_definition const * definition, real weight)
{
    total_weight += weight;

    if (!definition)
    {
        return;
    }

    this->weight += definition->weight * weight;
    weight *= definition->weight;
    accumulated_weight += weight;

    if (weight > maximum_weight)
    {
        maximum_weight = weight;
    }

    wetness_speed += weight * definition->wetness_speed;
    wetness_sharpness += weight * definition->wetness_sharpness;
}

void s_rain_parameters_deterministic::normalize(void)
{
    weight /= real_max(total_weight, k_real_epsilon);
    total_weight = 1.0f;

    if (accumulated_weight > 0.0f)
    {
        real scale = 1.0f / accumulated_weight;
        if (scale != 1.0f)
        {
            wetness_speed *= scale;
            wetness_sharpness *= scale;
        }
        accumulated_weight = 1.0f;
    }
}

bool s_weather_globals::postprocess(long tag_index, bool verify)
{
    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_reference_definition global_weather_globals_reference; // "?global_weather_globals_reference@@3Us_tag_reference_definition@@A"
// struct s_tag_block_definition weather_globals_block; // "?weather_globals_block@@3Us_tag_block_definition@@A"
// struct s_tag_group weather_globals_group; // "?weather_globals_group@@3Us_tag_group@@A"
