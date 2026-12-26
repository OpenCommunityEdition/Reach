#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\chud\\chud_globals_definitions.cpp"

/* ---------- headers */

#include "omaha/cseries/cseries.h"
#include "omaha/game/player_rewards/player_medals.h"
#include "omaha/interface/chud/chud_globals_definitions.h"
#include "omaha/tag_files/tag_group_definitions.h"
#include "omaha/units/units.h"
#include "core/corelib/cseries/cseries_asserts.h"
#include "core/corelib/cseries/cseries_events.h"
#include "core/corelib/cseries/cseries_macros.h"

#include <math.h>

/* ---------- constants */

static float const k_game_tick_length = 1.0f / 30.0f;
static float const k_maximum_state_timer_msec = k_real_max / 2.0f;
static float const k_longer_than_instant_event_duration = k_game_tick_length * (1.0f + k_real_epsilon);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_tag_group_legacy_vtable legacy_chud_globals_definition_vtable;
s_tag_group_stream_definition legacy_chud_globals_definition_stream_definition;
s_tag_group_sync_definition legacy_chud_globals_definition_xsync_declaration;

static s_tag_struct_legacy_vtable const screen_transform_basis_array_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const screen_transform_basis_array_definition_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim screen_transform_basis_array_definition_struct_definition_vtable_shim(
    &screen_transform_basis_array_definition_struct_definition_vtable,
    &screen_transform_basis_array_definition_struct_definition_fixup);

static s_tag_struct_legacy_vtable chud_curvature_info_block_struct_definition_vtable =
{
    0,
    chud_curvature_info_postprocess,
    0,
    0,
    0,
    0,
    0
};
static s_tag_struct_manual_fixup_definition const chud_curvature_info_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_curvature_info_block_struct_definition_vtable_shim(
    &chud_curvature_info_block_struct_definition_vtable,
    &chud_curvature_info_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const chud_sound_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_sound_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_sound_block_struct_definition_vtable_shim(
    &chud_sound_block_struct_definition_vtable,
    &chud_sound_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const chud_config_info_block_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_config_info_block_struct_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_config_info_block_struct_vtable_shim(
    &chud_config_info_block_struct_vtable,
    &chud_config_info_block_struct_fixup);

static s_tag_struct_legacy_vtable const chud_damage_tracker_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_damage_tracker_struct_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_damage_tracker_struct_vtable_shim(
    &chud_damage_tracker_struct_vtable,
    &chud_damage_tracker_struct_fixup);

static s_tag_struct_legacy_vtable const chud_scripted_object_priority_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_scripted_object_priority_definition_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_scripted_object_priority_definition_struct_definition_vtable_shim(
    &chud_scripted_object_priority_definition_struct_definition_vtable,
    &chud_scripted_object_priority_definition_struct_definition_fixup);

static s_tag_struct_legacy_vtable const chud_globals_color_function_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_globals_color_function_struct_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_globals_color_function_struct_vtable_shim(
    &chud_globals_color_function_struct_vtable,
    &chud_globals_color_function_struct_fixup);

c_tag_struct_vtable<c_chud_skin_info_block_vtable> chud_skin_info_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const chud_shader_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_shader_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_shader_block_struct_definition_vtable_shim(
    &chud_shader_block_struct_definition_vtable,
    &chud_shader_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const chud_suck_profile_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_suck_profile_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_suck_profile_block_struct_definition_vtable_shim(
    &chud_suck_profile_block_struct_definition_vtable,
    &chud_suck_profile_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable const chud_state_category_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const chud_state_category_block_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_state_category_block_struct_definition_vtable_shim(
    &chud_state_category_block_struct_definition_vtable,
    &chud_state_category_block_struct_definition_fixup);

static s_tag_struct_legacy_vtable chud_globals_definition_struct_definition_vtable =
{
    0,
    postprocess_chud_globals_definition_block,
    0,
    0,
    0,
    0,
    0
};
static s_tag_struct_manual_fixup_definition const chud_globals_definition_struct_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim chud_globals_definition_struct_definition_vtable_shim(
    &chud_globals_definition_struct_definition_vtable,
    &chud_globals_definition_struct_definition_fixup);

c_legacy_tag_group_vtable_shim legacy_chud_globals_definition_vtable_shim(
    &legacy_chud_globals_definition_vtable,
    &legacy_chud_globals_definition_stream_definition,
    &legacy_chud_globals_definition_xsync_declaration);

/* ---------- public code */

bool chud_curvature_info_postprocess(long tag_index, void * block, bool on_load)
{
    s_chud_curvature_info * curvature_info = static_cast<s_chud_curvature_info *>(block);
    if (curvature_info->points[8].x < k_real_epsilon &&
        curvature_info->points[8].y < k_real_epsilon &&
        curvature_info->points[0].x < k_real_epsilon &&
        curvature_info->points[0].y < k_real_epsilon)
    {
        generate_event(_event_warning, "Curvature points are invalid.  Defaulting to no curvature");
        set_real_point2d(&curvature_info->points[0], -1.0f, -1.0f);
        set_real_point2d(&curvature_info->points[1], -1.0f, 0.0f);
        set_real_point2d(&curvature_info->points[2], -1.0f, 1.0f);
        set_real_point2d(&curvature_info->points[3], 0.0f, -1.0f);
        set_real_point2d(&curvature_info->points[4], 0.0f, 0.0f);
        set_real_point2d(&curvature_info->points[5], 0.0f, 1.0f);
        set_real_point2d(&curvature_info->points[6], 1.0f, -1.0f);
        set_real_point2d(&curvature_info->points[7], 1.0f, 0.0f);
        set_real_point2d(&curvature_info->points[8], 1.0f, 1.0f);
    }

    curvature_info->coefficients[0].x =
        0.25f * curvature_info->points[0].x -
        0.5f * curvature_info->points[1].x +
        0.25f * curvature_info->points[2].x -
        0.5f * curvature_info->points[3].x +
        1.0f * curvature_info->points[4].x -
        0.5f * curvature_info->points[5].x +
        0.25f * curvature_info->points[6].x -
        0.5f * curvature_info->points[7].x +
        0.25f * curvature_info->points[8].x;
    curvature_info->coefficients[1].x =
        -0.25f * curvature_info->points[0].x +
        0.25f * curvature_info->points[2].x +
        0.5f * curvature_info->points[3].x -
        0.5f * curvature_info->points[5].x -
        0.25f * curvature_info->points[6].x +
        0.25f * curvature_info->points[8].x;
    curvature_info->coefficients[2].x =
        0.5f * curvature_info->points[1].x -
        1.0f * curvature_info->points[4].x +
        0.5f * curvature_info->points[7].x;
    curvature_info->coefficients[3].x =
        -0.25f * curvature_info->points[0].x +
        0.5f * curvature_info->points[1].x -
        0.25f * curvature_info->points[2].x +
        0.25f * curvature_info->points[6].x -
        0.5f * curvature_info->points[7].x +
        0.25f * curvature_info->points[8].x;
    curvature_info->coefficients[4].x =
        0.25f * curvature_info->points[0].x -
        0.25f * curvature_info->points[2].x -
        0.25f * curvature_info->points[6].x +
        0.25f * curvature_info->points[8].x;
    curvature_info->coefficients[5].x =
        -0.5f * curvature_info->points[1].x +
        0.5f * curvature_info->points[7].x;
    curvature_info->coefficients[6].x =
        0.5f * curvature_info->points[3].x -
        1.0f * curvature_info->points[4].x +
        0.5f * curvature_info->points[5].x;
    curvature_info->coefficients[7].x =
        -0.5f * curvature_info->points[3].x +
        0.5f * curvature_info->points[5].x;
    curvature_info->coefficients[8].x =
        1.0f * curvature_info->points[4].x;

    curvature_info->coefficients[0].y =
        0.25f * curvature_info->points[0].y -
        0.5f * curvature_info->points[1].y +
        0.25f * curvature_info->points[2].y -
        0.5f * curvature_info->points[3].y +
        1.0f * curvature_info->points[4].y -
        0.5f * curvature_info->points[5].y +
        0.25f * curvature_info->points[6].y -
        0.5f * curvature_info->points[7].y +
        0.25f * curvature_info->points[8].y;
    curvature_info->coefficients[1].y =
        -0.25f * curvature_info->points[0].y +
        0.25f * curvature_info->points[2].y +
        0.5f * curvature_info->points[3].y -
        0.5f * curvature_info->points[5].y -
        0.25f * curvature_info->points[6].y +
        0.25f * curvature_info->points[8].y;
    curvature_info->coefficients[2].y =
        0.5f * curvature_info->points[1].y -
        1.0f * curvature_info->points[4].y +
        0.5f * curvature_info->points[7].y;
    curvature_info->coefficients[3].y =
        -0.25f * curvature_info->points[0].y +
        0.5f * curvature_info->points[1].y -
        0.25f * curvature_info->points[2].y +
        0.25f * curvature_info->points[6].y -
        0.5f * curvature_info->points[7].y +
        0.25f * curvature_info->points[8].y;
    curvature_info->coefficients[4].y =
        0.25f * curvature_info->points[0].y -
        0.25f * curvature_info->points[2].y -
        0.25f * curvature_info->points[6].y +
        0.25f * curvature_info->points[8].y;
    curvature_info->coefficients[5].y =
        -0.5f * curvature_info->points[1].y +
        0.5f * curvature_info->points[7].y;
    curvature_info->coefficients[6].y =
        0.5f * curvature_info->points[3].y -
        1.0f * curvature_info->points[4].y +
        0.5f * curvature_info->points[5].y;
    curvature_info->coefficients[7].y =
        -0.5f * curvature_info->points[3].y +
        0.5f * curvature_info->points[5].y;
    curvature_info->coefficients[8].y =
        1.0f * curvature_info->points[4].y;

    return true;
}

bool postprocess_chud_globals_definition_block(long tag_index, void * block, bool on_load)
{
    if (!on_load)
    {
        s_chud_globals_definition * definition = static_cast<s_chud_globals_definition *>(block);
        if (definition->shaders.count != k_chud_shader_type_count)
        {
            generate_event(_event_error, "Shader in the chud_global_definition does not match the code!!!");
        }
    }
    return true;
}

s_chud_shader const * s_chud_globals_definition::get_shaders(e_chud_shader_type shader_type)
{
    return static_cast<s_chud_shader const *>(tag_block_get_element_with_size(&shaders, shader_type, sizeof(s_chud_shader)));
}

s_tag_reference const * s_chud_globals_definition::get_vertex_shader_ref(e_chud_shader_type shader_type)
{
    s_tag_reference const * result = 0;
    if (VALID_INDEX(shader_type, shaders.count))
    {
        result = &get_shaders(shader_type)->vertex_shader;
    }
    return result;
}

s_tag_reference const * s_chud_globals_definition::get_pixel_shader_ref(e_chud_shader_type shader_type)
{
    s_tag_reference const * result = 0;
    if (VALID_INDEX(shader_type, shaders.count))
    {
        result = &get_shaders(shader_type)->pixel_shader;
    }
    return result;
}

s_game_medal_definition const * s_chud_globals_definition::get_medal_definition(long medal_name)
{
    s_game_medal_definition const * result = 0;
    long medal_index = game_medal_definition_find(medal_name);
    if (medal_index != NONE)
    {
        result = game_medal_definition_get(medal_index);
    }
    return result;
}

void s_chud_globals_definition::get_skin_color(long skin_index, e_chud_skin_color color_index, argb_color * out_skin_color)
{
    assert_tag_debug_untracked_jul_11_2011(1004, out_skin_color);
    assert_tag_debug_untracked_jul_11_2011(1005, VALID_INDEX(skin_index, skins.count));
    assert_tag_debug_untracked_jul_11_2011(1006, VALID_INDEX(skin_index, k_chud_skin_color_count));
    assert_tag_debug_untracked_jul_11_2011(1008, skins.count>0);

    s_chud_skin_info * skin_info = static_cast<s_chud_skin_info *>(tag_block_get_element_with_size(&skins, skin_index, sizeof(s_chud_skin_info)));
    *out_skin_color = skin_info->colors[color_index];
}

argb_color const * s_chud_globals_definition::get_skin_color_reference(long skin_index, e_chud_skin_color color_index)
{
    assert_tag_debug_untracked_jul_11_2011(1023, VALID_INDEX(skin_index, skins.count));
    assert_tag_debug_untracked_jul_11_2011(1024, VALID_INDEX(skin_index, k_chud_skin_color_count));
    assert_tag_debug_untracked_jul_11_2011(1026, skins.count>0);

    s_chud_skin_info * skin_info = static_cast<s_chud_skin_info *>(tag_block_get_element_with_size(&skins, skin_index, sizeof(s_chud_skin_info)));
    return &skin_info->colors[color_index];
}

float s_chud_globals_definition::reparameterize_motion_sensor_height_offset(long skin_index, float height_offset)
{
    s_chud_skin_info * skin_info = static_cast<s_chud_skin_info *>(tag_block_get_element_with_size(&skins, skin_index, sizeof(s_chud_skin_info)));
    float parameter = (PIN(height_offset, skin_info->min_height_offset, skin_info->max_height_offset) - skin_info->min_height_offset) / (skin_info->max_height_offset - skin_info->min_height_offset);
    float result = skin_info->motion_sensor_height_curve.evaluate_scalar(parameter, 0.0f);
    return result;
}

unsigned long s_chud_globals_definition::get_skin_motion_sensor_blip_color(long skin_index, e_chud_motion_sensor_blip_color color_index, float height_offset)
{
    unsigned long result = 0;
    assert_tag_debug_untracked_jul_11_2011(1054, VALID_INDEX(skin_index, skins.count));
    assert_tag_debug_untracked_jul_11_2011(1055, VALID_INDEX(color_index, k_chud_motion_sensor_blip_color_count));
    assert_tag_debug_untracked_jul_11_2011(1057, skins.count>0);

    s_chud_skin_info * skin = static_cast<s_chud_skin_info *>(tag_block_get_element_with_size(&skins, skin_index, sizeof(s_chud_skin_info)));
    float t = reparameterize_motion_sensor_height_offset(skin_index, height_offset);
    result = skin->motion_sensor_blip_color_functions[color_index].evaluate_color(t, 0.0f);
    return result;
}

float s_chud_suck_dial::eval(float t_in)
{
    float t = pow(t_in, dial_power == 0.0f ? 1.0f : dial_power);
    float result = static_cast<float>((1.0 - t) * dial_min + t * dial_max);
    return result;
}

bool c_chud_skin_info_block_vtable::postprocess_proc(long tag_index, void * block, bool on_load)
{
    s_chud_skin_info * skin_info = static_cast<s_chud_skin_info *>(block);
    for (long index = 0; index < k_chud_motion_sensor_blip_color_count; index++)
    {
        c_function_definition_editor editor(&skin_info->motion_sensor_blip_color_functions[index]);
        if (editor.get_color_graph_type() == c_function_definition::_color_graph_type_scalar)
        {
            set_defaults(&editor);
        }
    }
    return true;
}

void c_chud_skin_info_block_vtable::set_defaults(c_function_definition_editor * editor)
{
    editor->set_color_graph_type(c_function_definition::_color_graph_three_colors);
    editor->set_function_type(c_function_definition::_function_type_linear);
    editor->set_clamped(true);
    editor->calc_default_values();
}

bool c_chud_skin_info_block_vtable::on_new_proc(void * block)
{
    s_chud_skin_info * skin_info = static_cast<s_chud_skin_info *>(block);
    for (long index = 0; index < k_chud_motion_sensor_blip_color_count; index++)
    {
        c_function_definition_editor editor(&skin_info->motion_sensor_blip_color_functions[index]);
        set_defaults(&editor);
    }
    return true;
}

/* ---------- private code */
