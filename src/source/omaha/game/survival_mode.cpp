/* ---------- headers */

#include "omaha\game\survival_mode.h"

#include "omaha\ai\actor_moving_hints.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

c_tag_struct_vtable<c_null_tag_vtable> survival_mode_wave_templates_struct_struct_vtable;

static s_tag_struct_legacy_vtable const survival_spartan_voice_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const survival_spartan_voice_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim survival_spartan_voice_struct_definition_vtable_shim(
    &survival_spartan_voice_struct_definition_legacy_vtable,
    &survival_spartan_voice_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const survival_mode_globals_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const survival_mode_globals_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim survival_mode_globals_struct_definition_vtable_shim(
    &survival_mode_globals_struct_definition_legacy_vtable,
    &survival_mode_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_survival_mode_globals_vtable;
s_tag_group_stream_definition legacy_survival_mode_globals_stream_definition;
s_tag_group_sync_definition legacy_survival_mode_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_survival_mode_globals_vtable_shim(
    &legacy_survival_mode_globals_vtable,
    &legacy_survival_mode_globals_stream_definition,
    &legacy_survival_mode_globals_xsync_declaration);
