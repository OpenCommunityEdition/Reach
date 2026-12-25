/* ---------- headers */

#include "omaha\tag_files\self_tracking\file_self_track.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable global_self_track_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_self_track_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_self_track_block_struct_definition_vtable_shim(&global_self_track_block_struct_definition_legacy_vtable, &global_self_track_block_struct_definition_manual_fixup);

/* ---------- public code */

bool c_self_log::build_entry(void)
{
    return true;
}

/* ---------- private code */
