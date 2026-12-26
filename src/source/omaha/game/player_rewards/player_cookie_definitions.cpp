#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\player_cookie_definitions.cpp"

/* ---------- headers */

#include "omaha\game\player_rewards\player_cookie_definitions.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\incidents\incident_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const cookie_award_definition_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cookie_award_definition_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cookie_award_definition_block_struct_definition_vtable_shim(&cookie_award_definition_block_struct_definition_legacy_vtable, &cookie_award_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cookie_globals_definition_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cookie_globals_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim cookie_globals_definition_struct_definition_vtable_shim(&cookie_globals_definition_struct_definition_legacy_vtable, &cookie_globals_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_cookie_globals_definition_vtable;
s_tag_group_stream_definition legacy_cookie_globals_definition_stream_definition;
s_tag_group_sync_definition legacy_cookie_globals_definition_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_cookie_globals_definition_vtable_shim(&legacy_cookie_globals_definition_vtable, &legacy_cookie_globals_definition_stream_definition, &legacy_cookie_globals_definition_xsync_declaration);

/* ---------- public code */

long cookie_globals_get_cookie_award_definition_index_by_name(s_cookie_globals_definition const * globals, long name)
{
    long result = NONE;
    s_cookie_globals_definition const * cookie_globals = cookie_globals_try_and_get();
    if (cookie_globals)
    {
        for (long index = 0; index < cookie_globals->cookie_awards.count; ++index)
        {
            s_cookie_award_definition const * definition = static_cast<s_cookie_award_definition const *>(tag_block_get_element_with_size(&cookie_globals->cookie_awards, index, sizeof(s_cookie_award_definition)));
            if (definition->name == name)
                result = index;
        }
    }
    return result;
}

s_cookie_award_definition const * cookie_globals_get_cookie_award_definition_by_name(s_cookie_globals_definition const * globals, long name)
{
    return static_cast<s_cookie_award_definition const *>(tag_block_get_element_with_size(&globals->cookie_awards, cookie_globals_get_cookie_award_definition_index_by_name(globals, name), sizeof(s_cookie_award_definition)));
}

s_cookie_globals_definition const * cookie_globals_try_and_get(void)
{
    s_cookie_globals_definition const * result = NULL;
    if (global_scenario_game_globals_index_get() != NONE)
    {
        s_game_globals const * game_globals = static_cast<s_game_globals const *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get()));
        if (game_globals && game_globals->incident_global_properties.index != NONE)
        {
            s_incident_global_properties_definition const * incident_globals = static_cast<s_incident_global_properties_definition const *>(tag_get(game_globals->incident_global_properties.group_tag, game_globals->incident_global_properties.index));
            if (incident_globals && incident_globals->cookie_globals.index != NONE)
                result = static_cast<s_cookie_globals_definition const *>(tag_get(COOKIE_GLOBALS_DEFINITION_TAG, incident_globals->cookie_globals.index));
        }
    }
    return result;
}
