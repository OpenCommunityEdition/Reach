/* ---------- headers */

#include "omaha\objects\widgets\stereo_system.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const stereo_system_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const stereo_system_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim stereo_system_struct_definition_vtable_shim(
    &stereo_system_struct_definition_legacy_vtable,
    &stereo_system_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_stereo_system_vtable;
s_tag_group_stream_definition legacy_stereo_system_stream_definition;
s_tag_group_sync_definition legacy_stereo_system_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_stereo_system_vtable_shim(
    &legacy_stereo_system_vtable,
    &legacy_stereo_system_stream_definition,
    &legacy_stereo_system_xsync_declaration);

/* ---------- public code */

// The stereo widget is inactive in this build. Its tag registration is still present.

void stereo_system_initialize(void)
{
}

void stereo_system_dispose(void)
{
}

void stereo_system_initialize_for_new_map(void)
{
}

void stereo_system_dispose_from_old_map(void)
{
}

long stereo_system_new(long definition_index, long object_index)
{
    return NONE;
}

void stereo_system_delete(long stereo_system_index)
{
}

void stereo_system_render(long stereo_system_index, long object_index)
{
}

void stereo_system_update(float dt)
{
}

bool stereo_system_can_be_controlled(e_controller_index controller_index)
{
    return false;
}

wchar_t const * stereo_system_get_current_soundtrack_name(void)
{
    return NULL;
}

wchar_t const * stereo_system_get_current_track_name(void)
{
    return NULL;
}

long stereo_system_get_current_track_time_elapsed_seconds(void)
{
    return NONE;
}

float stereo_system_get_volume(void)
{
    return 0.0f;
}

void stereo_system_turn_on(void)
{
}

void stereo_system_toggle_power(void)
{
}

void stereo_system_toggle_pause(void)
{
}

void stereo_system_volume_up(void)
{
}

void stereo_system_volume_down(void)
{
}

void stereo_system_next_track(void)
{
}

void stereo_system_previous_track(void)
{
}

void stereo_system_next_soundtrack(void)
{
}

void stereo_system_previous_soundtrack(void)
{
}
