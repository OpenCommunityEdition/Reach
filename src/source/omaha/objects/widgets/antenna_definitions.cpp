/* ---------- headers */

#include "omaha\objects\widgets\antenna_definitions.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- prototypes */

bool antenna_postprocess(long tag_index, antenna_definition * definition, bool for_editor);
bool antenna_vertex_postprocess(long tag_index, antenna_vertex * vertex, bool for_editor);

/* ---------- globals */

static s_tag_struct_legacy_vtable const antenna_vertex_block_struct_definition_legacy_vtable =
{
    0,
    reinterpret_cast<bool (*)(long, void *, bool)>(antenna_vertex_postprocess)
};
static s_tag_struct_manual_fixup_definition const antenna_vertex_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim antenna_vertex_block_struct_definition_vtable_shim(
    &antenna_vertex_block_struct_definition_legacy_vtable, &antenna_vertex_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const antenna_struct_definition_legacy_vtable =
{
    0,
    reinterpret_cast<bool (*)(long, void *, bool)>(antenna_postprocess)
};
static s_tag_struct_manual_fixup_definition const antenna_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim antenna_struct_definition_vtable_shim(
    &antenna_struct_definition_legacy_vtable, &antenna_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_antenna_vtable;
s_tag_group_stream_definition legacy_antenna_stream_definition;
s_tag_group_sync_definition legacy_antenna_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_antenna_vtable_shim(
    &legacy_antenna_vtable, &legacy_antenna_stream_definition, &legacy_antenna_xsync_declaration);

/* ---------- public code */

bool antenna_postprocess(long tag_index, antenna_definition * definition, bool for_editor)
{
    definition->runtime_total_length = 0.0f;
    short vertex_index;
    for (vertex_index = 0; vertex_index < definition->vertices.count; vertex_index++)
    {
        antenna_vertex const * vertex = static_cast<antenna_vertex const *>(
            tag_block_get_element_with_size(&definition->vertices, vertex_index, sizeof(antenna_vertex)));
        definition->runtime_total_length += vertex->length;
    }

    definition->runtime_total_length = MAX(definition->runtime_total_length, k_real_epsilon);
    float start_scale = 1.0f - definition->vertices.count / 20.0f;
    float end_scale = 1.0f + definition->vertices.count / 20.0f;
    float hermite_t = 0.0f;
    for (vertex_index = 0; vertex_index < definition->vertices.count; vertex_index++)
    {
        antenna_vertex * vertex = static_cast<antenna_vertex *>(
            tag_block_get_element_with_size(&definition->vertices, vertex_index, sizeof(antenna_vertex)));
        hermite_t += vertex->length / definition->runtime_total_length *
            interpolate_linear(start_scale, end_scale, float(vertex_index) / definition->vertices.count);
        vertex->hermite_t = hermite_t;
        if (vertex_index == definition->vertices.count - 1)
        {
            vertex->hermite_t = 1.0f;
        }
    }
    return true;
}

bool antenna_vertex_postprocess(long tag_index, antenna_vertex * vertex, bool for_editor)
{
    float sine_pitch = sine(vertex->angles.pitch);
    // The three trailing floats hold the Cartesian offset from the previous vertex.
    vertex->offset_scale = vertex->length * cosine(vertex->angles.yaw) * sine_pitch;
    vertex->width_scale = vertex->length * sine(vertex->angles.yaw) * sine_pitch;
    vertex->reserved_3c = vertex->length * cosine(vertex->angles.pitch);
    return true;
}
