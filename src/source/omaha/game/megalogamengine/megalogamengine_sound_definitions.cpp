/* ---------- headers */

#include "omaha/game/megalogamengine/megalogamengine_sound_definitions.h"

#include "omaha/cseries/cseries.h"
#include "omaha/game/multiplayer_definitions.h"
#include "omaha/tag_files/tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const megalogamengine_sounds_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const megalogamengine_sounds_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim megalogamengine_sounds_struct_definition_vtable_shim(
    &megalogamengine_sounds_struct_definition_legacy_vtable,
    &megalogamengine_sounds_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_megalogamengine_sounds_vtable;
s_tag_group_stream_definition legacy_megalogamengine_sounds_stream_definition;
s_tag_group_sync_definition legacy_megalogamengine_sounds_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_megalogamengine_sounds_vtable_shim(
    &legacy_megalogamengine_sounds_vtable,
    &legacy_megalogamengine_sounds_stream_definition,
    &legacy_megalogamengine_sounds_xsync_declaration);

/* ---------- public code */

long megalogamengine_get_sound_definition_index(e_megalo_sound sound)
{
    long sound_index = NONE;
    if (sound != -1)
    {
        s_multiplayer_runtime_globals_definition const * runtime_globals = scenario_multiplayer_globals_try_and_get_runtime_data();
        if (runtime_globals)
        {
            long group_index = runtime_globals->megalo_sounds.index;
            if (group_index != NONE)
            {
                s_megalogamengine_sound_group const * group = static_cast<s_megalogamengine_sound_group const *>(tag_get(MEGALOGAMENGINE_SOUND_GROUP_TAG, group_index));
                sound_index = group->sounds[sound].index;
            }
        }
    }
    return sound_index;
}
