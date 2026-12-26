/* ---------- headers */

#include "omaha\rasterizer\rasterizer_loading_screen_definitions.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const load_screen_data_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const load_screen_data_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim load_screen_data_block_struct_definition_vtable_shim(&load_screen_data_block_struct_definition_legacy_vtable, &load_screen_data_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const load_screen_globals_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const load_screen_globals_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim load_screen_globals_struct_definition_vtable_shim(&load_screen_globals_struct_definition_legacy_vtable, &load_screen_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_load_screen_globals_vtable;
s_tag_group_stream_definition legacy_load_screen_globals_stream_definition;
s_tag_group_sync_definition legacy_load_screen_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_load_screen_globals_vtable_shim(&legacy_load_screen_globals_vtable, &legacy_load_screen_globals_stream_definition, &legacy_load_screen_globals_xsync_declaration);

/* ---------- public code */

/* ---------- private code */
