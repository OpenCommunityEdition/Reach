/* ---------- headers */

#include "omaha\game\player_rewards\player_medals.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- definitions */

#define GAME_MEDAL_GLOBALS_INDEX (static_cast<s_game_globals const *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get()))->game_medal_globals.index)

/* ---------- globals */

c_tag_struct_vtable<c_game_medal_block_struct_vtable> game_medal_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const game_medal_globals_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const game_medal_globals_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim game_medal_globals_struct_definition_vtable_shim(
    &game_medal_globals_struct_definition_legacy_vtable,
    &game_medal_globals_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_game_medal_globals_vtable;
s_tag_group_stream_definition legacy_game_medal_globals_stream_definition;
s_tag_group_sync_definition legacy_game_medal_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_game_medal_globals_vtable_shim(
    &legacy_game_medal_globals_vtable,
    &legacy_game_medal_globals_stream_definition,
    &legacy_game_medal_globals_xsync_declaration);

/* ---------- public code */

long game_medal_definition_get_count(void)
{
    long count = 0;
    s_game_medal_globals const * medal_globals = GAME_MEDAL_GLOBALS_INDEX != NONE ?
        static_cast<s_game_medal_globals const *>(tag_get(GAME_MEDAL_GLOBALS_TAG, GAME_MEDAL_GLOBALS_INDEX)) : NULL;
    if (medal_globals)
    {
        count = medal_globals->medals.count;
    }
    return count;
}

s_game_medal_definition const * game_medal_definition_get(long medal_index)
{
    s_game_medal_definition const * definition = NULL;
    s_game_medal_globals const * medal_globals = GAME_MEDAL_GLOBALS_INDEX != NONE ?
        static_cast<s_game_medal_globals const *>(tag_get(GAME_MEDAL_GLOBALS_TAG, GAME_MEDAL_GLOBALS_INDEX)) : NULL;
    if (medal_globals && medal_index >= 0 && medal_index < medal_globals->medals.count)
    {
        definition = static_cast<s_game_medal_definition const *>(tag_block_get_element_with_size(
            &medal_globals->medals, medal_index, sizeof(s_game_medal_definition)));
    }
    return definition;
}

long game_medal_definition_find(long medal_name)
{
    long result = NONE;
    for (long medal_index = 0; medal_index < game_medal_definition_get_count(); ++medal_index)
    {
        s_game_medal_definition const * definition = game_medal_definition_get(medal_index);
        if (definition->name == medal_name)
        {
            result = medal_index;
        }
    }
    return result;
}

bool c_game_medal_block_struct_vtable::postprocess_proc(long tag_index, void * address, bool new_tag)
{
    s_game_medal_definition * definition = static_cast<s_game_medal_definition *>(address);
    if (definition->horizontal_scale == 0.0f)
    {
        definition->horizontal_scale = 1.0f;
    }
    if (definition->vertical_scale == 0.0f)
    {
        definition->vertical_scale = 1.0f;
    }
    return true;
}

bool c_game_medal_block_struct_vtable::on_new_proc(void * address)
{
    s_game_medal_definition * definition = static_cast<s_game_medal_definition *>(address);
    definition->maximum_stat_count = 1023;
    return true;
}
