#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_player_globals.cpp"

/* ---------- headers */

#include "omaha\game\game_player_globals.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * global_player_character_enum_strings[k_player_character_type_count] =
{
    "spartan",
    "elite",
    "monitor",
};

static s_tag_struct_legacy_vtable player_information_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition player_information_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim player_information_block_struct_definition_vtable_shim(&player_information_block_struct_definition_legacy_vtable, &player_information_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable player_representation_block_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    format_player_character_block_names,
};
static s_tag_struct_manual_fixup_definition player_representation_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim player_representation_block_struct_definition_vtable_shim(&player_representation_block_struct_definition_legacy_vtable, &player_representation_block_struct_definition_manual_fixup);

/* ---------- public code */

char * format_player_character_block_names(long tag_index, __int64 locator, s_tag_block * block, long block_index, char * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(40, VALID_INDEX(block_index, k_player_character_type_count));
    return csstrnzcpy(buffer, global_player_character_enum_strings[block_index], buffer_size);
}

void prune_player_information(s_game_globals_player_information * player_information)
{
    tag_reference_clear(&player_information->coop_countdown_sound);
    tag_reference_clear(&player_information->coop_respawn_sound);
    tag_reference_clear(&player_information->coop_respawn_effect);
    tag_reference_clear(&player_information->hologram_death_effect);
    for (long sound_index = 0; sound_index < k_night_vision_sound_count; sound_index++)
    {
        tag_reference_clear(&player_information->night_vision_sounds[sound_index]);
    }
}

void prune_player_representation(s_game_globals_player_representation * player_representation)
{
    tag_reference_clear(&player_representation->chud_globals);
    tag_reference_clear(&player_representation->first_person_hands);
    tag_reference_clear(&player_representation->first_person_body);
    tag_reference_clear(&player_representation->third_person_unit);
    tag_reference_clear(&player_representation->binoculars_zoom_in_sound);
    tag_reference_clear(&player_representation->binoculars_zoom_out_sound);
}
