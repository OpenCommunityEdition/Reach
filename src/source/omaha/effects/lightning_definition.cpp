/* ---------- headers */

#include "omaha\effects\lightning_definition.h"

#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const bolt_definition_block_struct_definition_legacy_vtable =
{
    0,
    s_bolt_definition::postprocess_block_proc,
    s_bolt_definition::new_block_proc
};
static s_tag_struct_manual_fixup_definition const bolt_definition_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim bolt_definition_block_struct_definition_vtable_shim(
    &bolt_definition_block_struct_definition_legacy_vtable, &bolt_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const lightning_system_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const lightning_system_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim lightning_system_struct_definition_vtable_shim(
    &lightning_system_struct_definition_legacy_vtable, &lightning_system_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_lightning_system_vtable =
{
    reinterpret_cast<bool (*)(long, bool)>(s_lightning_system_definition::postprocess_proc)
};
s_tag_group_stream_definition legacy_lightning_system_stream_definition;
s_tag_group_sync_definition legacy_lightning_system_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_lightning_system_vtable_shim(
    &legacy_lightning_system_vtable, &legacy_lightning_system_stream_definition, &legacy_lightning_system_xsync_declaration);

/* ---------- public code */

bool s_bolt_definition::new_block_proc(void * block)
{
    return true;
}

bool s_bolt_definition::postprocess_block_proc(long block_index, void * block, bool for_editor)
{
    bool result = true;
    return result;
}

bool s_lightning_system_definition::postprocess_proc(c_tag_index tag_index, bool for_editor)
{
    return true;
}

/* ---------- private code */
