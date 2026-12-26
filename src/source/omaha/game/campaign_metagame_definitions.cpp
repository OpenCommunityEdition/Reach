#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\campaign_metagame_definitions.cpp"

/* ---------- headers */

#include "omaha\game\campaign_metagame_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\game.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_options.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable campaign_metagame_bucket_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition campaign_metagame_bucket_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim campaign_metagame_bucket_block_struct_definition_vtable_shim(&campaign_metagame_bucket_block_struct_definition_legacy_vtable, &campaign_metagame_bucket_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable campaign_metagame_scenario_bonuses_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition campaign_metagame_scenario_bonuses_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim campaign_metagame_scenario_bonuses_block_struct_definition_vtable_shim(&campaign_metagame_scenario_bonuses_block_struct_definition_legacy_vtable, &campaign_metagame_scenario_bonuses_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable campaign_metagame_scenario_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition campaign_metagame_scenario_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim campaign_metagame_scenario_block_struct_definition_vtable_shim(&campaign_metagame_scenario_block_struct_definition_legacy_vtable, &campaign_metagame_scenario_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable campaign_metagame_style_type_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition campaign_metagame_style_type_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim campaign_metagame_style_type_block_struct_definition_vtable_shim(&campaign_metagame_style_type_block_struct_definition_legacy_vtable, &campaign_metagame_style_type_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable campaign_metagame_difficulty_scale_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, campaign_metagame_difficulty_format };
static s_tag_struct_manual_fixup_definition campaign_metagame_difficulty_scale_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim campaign_metagame_difficulty_scale_block_struct_definition_vtable_shim(&campaign_metagame_difficulty_scale_block_struct_definition_legacy_vtable, &campaign_metagame_difficulty_scale_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable campaign_metagame_skull_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, campaign_metagame_skull_format };
static s_tag_struct_manual_fixup_definition campaign_metagame_skull_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim campaign_metagame_skull_block_struct_definition_vtable_shim(&campaign_metagame_skull_block_struct_definition_legacy_vtable, &campaign_metagame_skull_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable campaign_metagame_globals_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition campaign_metagame_globals_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim campaign_metagame_globals_block_struct_definition_vtable_shim(&campaign_metagame_globals_block_struct_definition_legacy_vtable, &campaign_metagame_globals_block_struct_definition_manual_fixup);

/* ---------- public code */

char * campaign_metagame_difficulty_format(long tag_index, __int64 field_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(151, VALID_INDEX(element_index, k_campaign_difficulty_levels_count));

    csnzprintf(buffer, buffer_size, "difficulty: %s", global_campaign_difficulty_level_names[element_index]);
    return buffer;
}

char * campaign_metagame_skull_format(long tag_index, __int64 field_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(174, VALID_INDEX(element_index, k_game_skull_count));

    csnzprintf(buffer, buffer_size, "Skull: %s", global_skull_names[element_index]);
    return buffer;
}

s_campaign_metagame_globals * campaign_metagame_globals_get(void)
{
    s_game_globals * game_globals = scenario_try_and_get_game_globals();
    s_campaign_metagame_globals * metagame_globals = NULL;

    if (game_globals && game_globals->campaign_metagame_globals.count == k_maximum_campaign_metagame_globals_count)
    {
        metagame_globals = static_cast<s_campaign_metagame_globals *>(tag_block_get_element_with_size(&game_globals->campaign_metagame_globals, 0, sizeof(s_campaign_metagame_globals)));
    }

    return metagame_globals;
}

/* ---------- private code */

/* ---------- reverse engineering */

// char const **k_campaign_metagame_bucket_class_enum_strings; // "?k_campaign_metagame_bucket_class_enum_strings@@3PAPBDA"
// struct s_string_list_definition campaign_metagame_bucket_type_enum; // "?campaign_metagame_bucket_type_enum@@3Us_string_list_definition@@A"
// char const **k_campaign_metagame_bucket_type_enum_strings; // "?k_campaign_metagame_bucket_type_enum_strings@@3PAPBDA"
// struct s_string_list_definition campaign_metagame_bucket_class_enum; // "?campaign_metagame_bucket_class_enum@@3Us_string_list_definition@@A"
// char const **campaign_metagame_bucket_type_enum_strings; // "?campaign_metagame_bucket_type_enum_strings@@3PAPBDA"
// char const **campaign_metagame_bucket_class_enum_strings; // "?campaign_metagame_bucket_class_enum_strings@@3PAPBDA"
// struct s_string_list_definition campaign_metagame_bucket_type_with_none_enum; // "?campaign_metagame_bucket_type_with_none_enum@@3Us_string_list_definition@@A"
// char const **campaign_metagame_bucket_type_with_none_enum_strings; // "?campaign_metagame_bucket_type_with_none_enum_strings@@3PAPBDA"
// char const **campaign_metagame_bucket_class_with_none_enum_strings; // "?campaign_metagame_bucket_class_with_none_enum_strings@@3PAPBDA"
// struct s_string_list_definition campaign_metagame_bucket_class_with_none_enum; // "?campaign_metagame_bucket_class_with_none_enum@@3Us_string_list_definition@@A"
// struct s_tag_struct_definition campaign_metagame_bucket_block_struct_definition; // "?campaign_metagame_bucket_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition campaign_metagame_bucket_block; // "?campaign_metagame_bucket_block@@3Us_tag_block_definition@@A"
// struct s_tag_struct_definition campaign_metagame_scenario_block_struct_definition; // "?campaign_metagame_scenario_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition campaign_metagame_scenario_block; // "?campaign_metagame_scenario_block@@3Us_tag_block_definition@@A"
// struct s_tag_struct_definition campaign_metagame_globals_block_struct_definition; // "?campaign_metagame_globals_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition campaign_metagame_globals_block; // "?campaign_metagame_globals_block@@3Us_tag_block_definition@@A"
