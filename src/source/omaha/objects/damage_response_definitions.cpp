#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\damage_response_definitions.cpp"

/* ---------- headers */

#include "omaha\objects\damage_response_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_player_profile.h"

/* ---------- constants */

static float const k_minimum_area_control_distance = 0.0001f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable damage_response_directional_flash_struct_legacy_vtable =
{
    NULL,
    postprocess_damage_response_directional_flash,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};
static s_tag_struct_manual_fixup_definition const damage_response_directional_flash_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim damage_response_directional_flash_struct_vtable_shim(
    &damage_response_directional_flash_struct_legacy_vtable,
    &damage_response_directional_flash_struct_manual_fixup);

static s_tag_struct_legacy_vtable const damage_response_motion_sensor_ping_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const damage_response_motion_sensor_ping_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim damage_response_motion_sensor_ping_vtable_shim(
    &damage_response_motion_sensor_ping_legacy_vtable,
    &damage_response_motion_sensor_ping_manual_fixup);

static s_tag_struct_legacy_vtable const area_control_scalar_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const area_control_scalar_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim area_control_scalar_function_struct_vtable_shim(
    &area_control_scalar_function_struct_legacy_vtable,
    &area_control_scalar_function_struct_manual_fixup);

static s_tag_struct_legacy_vtable const area_control_scalar_object_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const area_control_scalar_object_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim area_control_scalar_object_function_struct_vtable_shim(
    &area_control_scalar_object_function_struct_legacy_vtable,
    &area_control_scalar_object_function_struct_manual_fixup);

c_tag_struct_vtable<c_area_control_definition_vtable> area_control_block_struct_struct_vtable;

c_tag_struct_vtable<c_null_tag_vtable> damage_response_global_sound_effect_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const damage_response_class_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const damage_response_class_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim damage_response_class_block_struct_definition_vtable_shim(
    &damage_response_class_block_struct_definition_legacy_vtable,
    &damage_response_class_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const damage_response_definition_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const damage_response_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim damage_response_definition_struct_definition_vtable_shim(
    &damage_response_definition_struct_definition_legacy_vtable,
    &damage_response_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_damage_response_definition_vtable = { NULL, NULL, NULL, NULL };
s_tag_group_stream_definition legacy_damage_response_definition_stream_definition = { NULL, NULL };
s_tag_group_sync_definition legacy_damage_response_definition_xsync_declaration = { 0, 0, NULL };
c_legacy_tag_group_vtable_shim legacy_damage_response_definition_vtable_shim(
    &legacy_damage_response_definition_vtable,
    &legacy_damage_response_definition_stream_definition,
    &legacy_damage_response_definition_xsync_declaration);

/* ---------- public code */

bool postprocess_damage_response_directional_flash(long tag_index, void * address, bool new_tag)
{
    if (!new_tag)
    {
        s_damage_response_directional_flash_definition * definition =
            static_cast<s_damage_response_directional_flash_definition *>(address);
        if (definition->center_alpha == 0.0f)
        {
            definition->center_alpha = 1.0f;
        }
        if (definition->offscreen_alpha == 0.0f)
        {
            definition->offscreen_alpha = 1.0f;
        }
        if (definition->arrow_color.alpha == 0.0f)
        {
            definition->arrow_color.red = 1.0f;
            definition->arrow_color.green = 0.0f;
            definition->arrow_color.blue = 0.0f;
            definition->arrow_color.alpha = 1.0f;
        }
    }

    return true;
}

bool c_area_control_definition_vtable::postprocess_proc(long tag_index, void * address, bool new_tag)
{
    if (!new_tag)
    {
        s_area_control_definition * definition =
            static_cast<s_area_control_definition *>(address);
        definition->maximum_distance =
            definition->maximum_distance > k_minimum_area_control_distance ? definition->maximum_distance : k_minimum_area_control_distance;
    }

    return true;
}

bool c_area_control_definition_vtable::on_new_proc(void * address)
{
    s_area_control_definition * definition =
        static_cast<s_area_control_definition *>(address);

    c_function_definition_editor radius_editor(&definition->distance_falloff.mapping);
    radius_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    radius_editor.set_function_type(c_function_definition::_function_type_linear);
    radius_editor.calc_default_values();
    radius_editor.set_control_point_y(0, 0, 1.0f);
    radius_editor.set_control_point_y(0, 1, 0.0f);
    radius_editor.set_clamp_range_min(0.0f);
    radius_editor.set_clamp_range_max(1.0f);

    c_function_definition_editor orientation_editor(&definition->angle_falloff.mapping);
    orientation_editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    orientation_editor.set_function_type(c_function_definition::_function_type_linear);
    orientation_editor.calc_default_values();
    orientation_editor.set_control_point_y(0, 0, 1.0f);
    orientation_editor.set_control_point_y(0, 1, 0.0f);
    orientation_editor.set_clamp_range_min(0.0f);
    orientation_editor.set_clamp_range_max(1.0f);

    c_function_definition_editor object_falloff(&definition->object_falloff.mapping);
    object_falloff.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    object_falloff.set_function_type(c_function_definition::_function_type_constant);
    object_falloff.calc_default_values();
    object_falloff.set_clamp_range_min(1.0f);
    object_falloff.set_clamp_range_max(1.0f);

    return true;
}

/* ---------- private code */
