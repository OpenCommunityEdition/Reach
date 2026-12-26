/* ---------- headers */

#include "omaha\render_methods\mux_generator.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const mux_generator_material_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const mux_generator_material_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim mux_generator_material_block_struct_definition_vtable_shim(
    &mux_generator_material_block_struct_definition_vtable,
    &mux_generator_material_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const mux_generator_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const mux_generator_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim mux_generator_struct_definition_vtable_shim(
    &mux_generator_struct_definition_vtable,
    &mux_generator_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_mux_generator_vtable = {};
s_tag_group_stream_definition legacy_mux_generator_stream_definition = {};
s_tag_group_sync_definition legacy_mux_generator_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_mux_generator_vtable_shim(
    &legacy_mux_generator_vtable,
    &legacy_mux_generator_stream_definition,
    &legacy_mux_generator_xsync_declaration);

/* ---------- public code */

void mux_generate_callback(long tag_index, long command, char * buffer, long buffer_size)
{
    switch (command)
    {
    case 0:
        csnzprintf(buffer, buffer_size, "%s", tag_get_name(tag_index));
        break;
    }
}
