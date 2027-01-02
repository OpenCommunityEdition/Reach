/* ---------- headers */

#include "omaha/game/game_engine_communication_sound_definitions.h"

#include "core/corelib/cseries/cseries_events.h"
#include "omaha/cseries/cseries.h"
#include "omaha/game/multiplayer_definitions.h"
#include "omaha/tag_files/tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const communication_sounds_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const communication_sounds_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim communication_sounds_struct_definition_vtable_shim(
    &communication_sounds_struct_definition_legacy_vtable,
    &communication_sounds_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_communication_sounds_vtable;
s_tag_group_stream_definition legacy_communication_sounds_stream_definition;
s_tag_group_sync_definition legacy_communication_sounds_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_communication_sounds_vtable_shim(
    &legacy_communication_sounds_vtable,
    &legacy_communication_sounds_stream_definition,
    &legacy_communication_sounds_xsync_declaration);

/* ---------- public code */

long communication_get_sound_definition_index(e_communication_sound sound)
{
    long sound_index = NONE;
    if (sound != -1)
    {
        s_multiplayer_runtime_globals_definition const * runtime_globals = scenario_multiplayer_globals_try_and_get_runtime_data();
        if (runtime_globals)
        {
            long group_index = runtime_globals->communication_sounds.index;
            if (group_index != NONE)
            {
                s_communication_sound_group const * group = static_cast<s_communication_sound_group const *>(tag_get(COMMUNICATION_SOUNDS_TAG, group_index));
                sound_index = group->sounds[sound].index;
            }
        }
    }
    return sound_index;
}

long communication_get_location_sound_index(c_static_wchar_string<32> const * location_name)
{
    long sound_index = NONE;
    for (long location_index = 0; location_index < k_communication_location_sound_count; ++location_index)
    {
        if (false)
        {
            sound_index = communication_get_sound_definition_index(static_cast<e_communication_sound>(_communication_sound_location_first + location_index));
        }
    }

    if (sound_index == NONE)
    {
        generate_event(_event_error, "sound: No voice-over sound to play for location '%S'", location_name->get_string());
    }
    return sound_index;
}
