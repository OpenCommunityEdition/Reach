/* ---------- headers */

#include "omaha\physics\spring_acceleration_definitions.h"

#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const spring_linear_acceleration_block_struct_definition_legacy_vtable =
{
    NULL,
    spring_acceleration_linear_postprocess
};
static s_tag_struct_manual_fixup_definition const spring_linear_acceleration_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim spring_linear_acceleration_block_struct_definition_vtable_shim(
    &spring_linear_acceleration_block_struct_definition_legacy_vtable,
    &spring_linear_acceleration_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const spring_acceleration_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const spring_acceleration_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim spring_acceleration_struct_definition_vtable_shim(
    &spring_acceleration_struct_definition_legacy_vtable,
    &spring_acceleration_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_spring_acceleration_vtable;
s_tag_group_stream_definition legacy_spring_acceleration_stream_definition;
s_tag_group_sync_definition legacy_spring_acceleration_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_spring_acceleration_vtable_shim(
    &legacy_spring_acceleration_vtable,
    &legacy_spring_acceleration_stream_definition,
    &legacy_spring_acceleration_xsync_declaration);

/* ---------- public code */

bool spring_acceleration_linear_postprocess(long tag_index, void * element, bool for_editor)
{
    if (!for_editor)
    {
        s_spring_acceleration_linear_definition * definition = static_cast<s_spring_acceleration_linear_definition *>(element);
        if (definition->world_acceleration_scale == 0.0f)
            definition->world_acceleration_scale = 1.0f;

        if (!realcmp(definition->acceleration_range, 0.0f))
            definition->inverse_acceleration_range = 1.0f / definition->acceleration_range;
        else
            definition->inverse_acceleration_range = 0.0f;
    }
    return true;
}
