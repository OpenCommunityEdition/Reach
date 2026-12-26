/* ---------- headers */

#include "omaha\effects\shield_impact_definitions.h"

#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const shield_scalar_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const shield_scalar_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim shield_scalar_function_struct_vtable_shim(&shield_scalar_function_struct_legacy_vtable, &shield_scalar_function_struct_manual_fixup);

static s_tag_struct_legacy_vtable const shield_color_function_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const shield_color_function_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim shield_color_function_struct_vtable_shim(&shield_color_function_struct_legacy_vtable, &shield_color_function_struct_manual_fixup);

static s_tag_struct_legacy_vtable shield_impact_struct_definition_legacy_vtable =
{
    NULL,
    s_shield_parameters::postprocess,
    s_shield_parameters::on_new,
};
static s_tag_struct_manual_fixup_definition const shield_impact_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim shield_impact_struct_definition_vtable_shim(&shield_impact_struct_definition_legacy_vtable, &shield_impact_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_shield_impact_vtable;
s_tag_group_stream_definition legacy_shield_impact_stream_definition;
s_tag_group_sync_definition legacy_shield_impact_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_shield_impact_vtable_shim(&legacy_shield_impact_vtable, &legacy_shield_impact_stream_definition, &legacy_shield_impact_xsync_declaration);

/* ---------- public code */

bool s_shield_parameters::on_new(void * data)
{
    s_shield_parameters * parameters = static_cast<s_shield_parameters *>(data);

    parameters->flags = 0;
    parameters->version = 4;
    parameters->depth_fade_range = 0.6f;
    parameters->plasma_depth_fade_range = 0.6f;
    parameters->recent_damage_intensity = 0.4f;
    parameters->current_damage_intensity = 0.6f;

    parameters->edge_outer_fade_radius = 1.0f;
    parameters->edge_center_radius = 0.5f;
    parameters->edge_inner_fade_radius = 0.1f;

    parameters->plasma_outer_fade_radius = 1.0f;
    parameters->plasma_center_radius = 0.5f;
    parameters->plasma_inner_fade_radius = 0.1f;

    tag_reference_initialize(&parameters->plasma_noise_texture_0);
    tag_reference_initialize(&parameters->plasma_noise_texture_1);
    tag_reference_set(&parameters->plasma_noise_texture_0, SHIELD_IMPACT_TAG, "test\\chris\\noise\\blur_noise256_a");
    tag_reference_set(&parameters->plasma_noise_texture_1, SHIELD_IMPACT_TAG, "test\\chris\\noise\\blur_noise256_b");

    parameters->tiling_scale = 1.0f;
    parameters->scroll_speed = 0.5f;
    parameters->edge_sharpness = 4.0f;
    parameters->center_sharpness = 80.0f;

    tag_reference_initialize(&parameters->oscillation_texture_0);
    tag_reference_initialize(&parameters->oscillation_texture_1);
    tag_reference_set(&parameters->oscillation_texture_0, SHIELD_IMPACT_TAG, "test\\chris\\noise\\blur_noise256_a");
    tag_reference_set(&parameters->oscillation_texture_1, SHIELD_IMPACT_TAG, "test\\chris\\noise\\blur_noise256_b");

    parameters->oscillation_tiling_scale = 2.0f;
    parameters->oscillation_scroll_speed = 0.1f;

    init_color_function(&parameters->edge_glow_color, 0x00194CFF);
    init_scalar_function(&parameters->edge_glow_intensity, 0.0f, 0.7f);
    init_color_function(&parameters->plasma_center_color, 0x00194CFF);
    init_scalar_function(&parameters->plasma_center_intensity, 0.0f, 0.07f);
    init_color_function(&parameters->plasma_edge_color, 0x00194CFF);
    init_scalar_function(&parameters->plasma_edge_intensity, 0.0f, 2.5f);
    init_scalar_function(&parameters->extrusion_amount, 0.015f, 0.04f);
    init_scalar_function(&parameters->oscillation_amplitude, 0.0f, 0.1f);

    parameters->hit_time = 1.0f;
    init_color_function(&parameters->hit_color, 0x00FF194C);
    init_scalar_function(&parameters->hit_radius, 0.05f, 0.2f);

    return true;
}

void init_color_function(s_shield_function * shield_function, unsigned long color)
{
    c_function_definition_editor editor(&shield_function->function);
    editor.set_color_graph_type(c_function_definition::_color_graph_two_colors);
    editor.set_function_type(c_function_definition::_function_type_constant);
    editor.calc_default_values();
    editor.set_color(0, color);
    editor.set_color(1, color);
}

void init_scalar_function(s_shield_function * shield_function, float clamp_min, float clamp_max)
{
    c_function_definition_editor editor(&shield_function->function);
    editor.set_color_graph_type(c_function_definition::_color_graph_type_scalar);
    editor.set_function_type(c_function_definition::_function_type_linear);
    editor.calc_default_values();
    editor.set_control_point_y(0, 0, 0.0f);
    editor.set_control_point_y(0, 1, 1.0f);
    editor.set_clamp_range_min(clamp_min);
    editor.set_clamp_range_max(clamp_max);
}

bool s_shield_parameters::postprocess(long tag_index, void * data, bool for_editor)
{
    s_shield_parameters * parameters = static_cast<s_shield_parameters *>(data);

    switch (parameters->version)
    {
    case 0:
    case 1:
        s_shield_parameters::on_new(data);
        parameters->version = 2;
    case 2:
        parameters->plasma_outer_fade_radius = parameters->edge_outer_fade_radius;
        parameters->plasma_center_radius = parameters->edge_center_radius;
        parameters->plasma_inner_fade_radius = parameters->edge_inner_fade_radius;
        parameters->version = 3;
    case 3:
        parameters->plasma_depth_fade_range = parameters->depth_fade_range;
        parameters->version = 4;
        break;
    }

    if (!for_editor)
    {
        parameters->edge_outer_fade_radius = 1.0f - parameters->edge_outer_fade_radius;
        parameters->edge_center_radius = 1.0f - parameters->edge_center_radius;
        parameters->edge_inner_fade_radius = 1.0f - parameters->edge_inner_fade_radius;
        parameters->plasma_outer_fade_radius = 1.0f - parameters->plasma_outer_fade_radius;
        parameters->plasma_center_radius = 1.0f - parameters->plasma_center_radius;
        parameters->plasma_inner_fade_radius = 1.0f - parameters->plasma_inner_fade_radius;

        float outer_edge_fade_scale = 1.0f / (parameters->edge_center_radius - parameters->edge_outer_fade_radius);
        float outer_edge_offset = -parameters->edge_outer_fade_radius * outer_edge_fade_scale;
        float plasma_outer_radius_scale = 1.0f / (parameters->plasma_center_radius - parameters->plasma_outer_fade_radius);
        float plasma_outer_radius_offset = -parameters->plasma_outer_fade_radius * plasma_outer_radius_scale;
        float edge_fade_inner_scale = 1.0f / (parameters->edge_center_radius - parameters->edge_inner_fade_radius);
        float edge_fade_inner_offset = -parameters->edge_inner_fade_radius * edge_fade_inner_scale;
        float inner_plasma_fade_scale = 1.0f / (parameters->plasma_center_radius - parameters->plasma_inner_fade_radius);
        float inner_plasma_fade_offset = -parameters->plasma_inner_fade_radius * inner_plasma_fade_scale;

        set_real_vector4d(&parameters->edge_scales, outer_edge_fade_scale, edge_fade_inner_scale, plasma_outer_radius_scale, inner_plasma_fade_scale);
        set_real_vector4d(&parameters->edge_offsets, outer_edge_offset, edge_fade_inner_offset, plasma_outer_radius_offset, inner_plasma_fade_offset);
        set_real_vector4d(
            &parameters->plasma_scales,
            parameters->tiling_scale,
            parameters->tiling_scale,
            parameters->edge_sharpness - parameters->center_sharpness,
            parameters->center_sharpness);
        set_real_vector4d(
            &parameters->depth_fade_params,
            1.0f / real_max(parameters->depth_fade_range, k_real_epsilon),
            1.0f / real_max(parameters->plasma_depth_fade_range, k_real_epsilon),
            0.0f,
            0.0f);

        parameters->hit_time = 1.0f / real_max(parameters->hit_time, k_real_epsilon);
    }

    return true;
}
