#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_active_camo_globals.cpp"

/* ---------- headers */

#include "omaha\game\game_active_camo_globals.h"

#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable active_camo_level_definition_block_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    format_active_camo_level,
};
static s_tag_struct_manual_fixup_definition active_camo_level_definition_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim active_camo_level_definition_block_struct_definition_vtable_shim(&active_camo_level_definition_block_struct_definition_legacy_vtable, &active_camo_level_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable active_camo_globals_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition active_camo_globals_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim active_camo_globals_block_struct_definition_vtable_shim(&active_camo_globals_block_struct_definition_legacy_vtable, &active_camo_globals_block_struct_definition_manual_fixup);

/* ---------- public code */

char * format_active_camo_level(long tag_index, __int64 locator, s_tag_block * block, long block_index, char * buffer, long buffer_size)
{
    switch (block_index)
    {
    case _active_camo_level_none:
        csstrnzcpy(buffer, "none", buffer_size);
        break;
    case _active_camo_level_poor:
        csstrnzcpy(buffer, "poor", buffer_size);
        break;
    case _active_camo_level_good:
        csstrnzcpy(buffer, "good", buffer_size);
        break;
    case _active_camo_level_excellent:
        csstrnzcpy(buffer, "excellent", buffer_size);
        break;
    case _active_camo_level_invisible:
        csstrnzcpy(buffer, "invisible", buffer_size);
        break;
    case _active_camo_level_ai:
        csstrnzcpy(buffer, "ai", buffer_size);
        break;
    }

    return buffer;
}
