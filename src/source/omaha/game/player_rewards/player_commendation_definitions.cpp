#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\player_commendation_definitions.cpp"

/* ---------- headers */

#include "omaha\game\player_rewards\player_commendation_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\incidents\incident_definitions.h"
#include "omaha\memory\crc.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\text\text_group.h"

/* ---------- prototypes */

extern bool game_is_campaign(void);

/* ---------- globals */

static s_tag_struct_legacy_vtable const commendation_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const commendation_block_struct_definition_manual_fixup = {};
static s_tag_struct_legacy_vtable const commendation_globals_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const commendation_globals_definition_struct_definition_manual_fixup = {};

s_tag_group_legacy_vtable legacy_commendation_globals_definition_vtable;
s_tag_group_stream_definition legacy_commendation_globals_definition_stream_definition;
s_tag_group_sync_definition legacy_commendation_globals_definition_xsync_declaration;

static c_legacy_tag_struct_vtable_shim commendation_block_struct_definition_vtable_shim(
    &commendation_block_struct_definition_vtable,
    &commendation_block_struct_definition_manual_fixup);
static c_legacy_tag_struct_vtable_shim commendation_globals_definition_struct_definition_vtable_shim(
    &commendation_globals_definition_struct_definition_vtable,
    &commendation_globals_definition_struct_definition_manual_fixup);
c_legacy_tag_group_vtable_shim legacy_commendation_globals_definition_vtable_shim(
    &legacy_commendation_globals_definition_vtable,
    &legacy_commendation_globals_definition_stream_definition,
    &legacy_commendation_globals_definition_xsync_declaration);

/* ---------- public code */

long commendation_globals_get_commendation_definition_index_by_name(s_commendation_globals_definition const * commendation_globals, long name)
{
    long result = NONE;
    assert_tag_debug_untracked_jul_11_2011(36, commendation_globals);
    for (long index = 0; index < commendation_globals->commendations.count; ++index)
    {
        s_commendation_definition const * commendation = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&commendation_globals->commendations, index, sizeof(s_commendation_definition)));
        if (commendation->name == name)
            result = index;
    }
    return result;
}

s_commendation_definition const * commendation_globals_get_commendation_definition_by_name(s_commendation_globals_definition const * commendation_globals, long name)
{
    assert_tag_debug_untracked_jul_11_2011(58, commendation_globals);
    return static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&commendation_globals->commendations,
        commendation_globals_get_commendation_definition_index_by_name(commendation_globals, name), sizeof(s_commendation_definition)));
}

s_commendation_definition const * commendation_globals_try_and_get_commendation_definition_by_name(s_commendation_globals_definition const * commendation_globals, long name)
{
    assert_tag_debug_untracked_jul_11_2011(69, commendation_globals);
    s_commendation_definition const * result = NULL;
    long definition_index = commendation_globals_get_commendation_definition_index_by_name(commendation_globals, name);
    if (commendation_globals && VALID_INDEX(definition_index, commendation_globals->commendations.count))
        result = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&commendation_globals->commendations, definition_index, sizeof(s_commendation_definition)));
    return result;
}

e_commendation_progression_level commendation_definition_get_progress_level(s_commendation_definition const * commendation_definition, long progress)
{
    e_commendation_progression_level level = _commendation_progression_level_clear;
    assert_tag_debug_untracked_jul_11_2011(91, commendation_definition);
    for (long index = 0; index < k_commendation_progression_level_count - 1; ++index)
    {
        if (progress >= commendation_definition->progression_level_goals[index])
            level = static_cast<e_commendation_progression_level>(index + 1);
    }
    return level;
}

e_commendation_progression_level commendation_definition_get_next_progress_level(s_commendation_definition const * commendation_definition, long progress)
{
    assert_tag_debug_untracked_jul_11_2011(111, commendation_definition);
    e_commendation_progression_level current_level = commendation_definition_get_progress_level(commendation_definition, progress);
    e_commendation_progression_level next_level = static_cast<e_commendation_progression_level>(current_level + 1);
    if (!VALID_INDEX(next_level, k_commendation_progression_level_count))
        next_level = k_commendation_progression_level_none;
    return next_level;
}

long commendation_definition_get_progress_level_minimum(s_commendation_definition const * commendation_definition, e_commendation_progression_level level)
{
    long minimum = 0;
    assert_tag_debug_untracked_jul_11_2011(131, commendation_definition);
    if (VALID_INDEX(level - 1, NUMBEROF(commendation_definition->progression_level_goals)))
        minimum = commendation_definition->progression_level_goals[level - 1];
    return minimum;
}

unsigned long commendation_globals_generate_checksum(void)
{
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    unsigned long checksum = crc_new();
    if (commendation_globals)
    {
        checksum = fast_checksum(checksum, &commendation_globals->commendations.count);
        for (long index = 0; index < commendation_globals->commendations.count; ++index)
        {
            s_commendation_definition const * commendation = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&commendation_globals->commendations, index, sizeof(s_commendation_definition)));
            checksum = fast_checksum(checksum, &commendation->name);
        }
    }
    return checksum;
}

s_commendation_globals_definition const * commendation_globals_try_and_get(void)
{
    s_commendation_globals_definition const * commendation_globals = NULL;
    if (global_scenario_game_globals_index_get() != NONE)
    {
        s_game_globals const * game_globals = static_cast<s_game_globals const *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get()));
        if (game_globals && game_globals->incident_global_properties.index != NONE)
        {
            s_incident_global_properties_definition const * incident_global_properties = static_cast<s_incident_global_properties_definition const *>(
                tag_get(game_globals->incident_global_properties.group_tag, game_globals->incident_global_properties.index));
            if (incident_global_properties && incident_global_properties->commendation_globals.index != NONE)
                commendation_globals = static_cast<s_commendation_globals_definition const *>(tag_get('comg', incident_global_properties->commendation_globals.index));
        }
    }
    return commendation_globals;
}

bool commendation_globals_get_game_type_color(argb_color * out_color)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(212, out_color);
    s_commendation_globals_definition const * commendation_globals_definition = commendation_globals_try_and_get();
    if (commendation_globals_definition)
    {
        if (game_is_campaign())
            *out_color = commendation_globals_definition->campaign_color;
        else if (game_is_survival())
            *out_color = commendation_globals_definition->firefight_color;
        else if (game_is_multiplayer())
            *out_color = commendation_globals_definition->multiplayer_color;
        success = true;
    }
    return success;
}

argb_color const * commendation_globals_get_game_type_color_reference(void)
{
    argb_color const * color = NULL;
    s_commendation_globals_definition const * commendation_globals_definition = commendation_globals_try_and_get();
    if (commendation_globals_definition)
    {
        if (game_is_campaign())
            color = &commendation_globals_definition->campaign_color;
        else if (game_is_survival())
            color = &commendation_globals_definition->firefight_color;
        else if (game_is_multiplayer())
            color = &commendation_globals_definition->multiplayer_color;
    }
    return color;
}

bool commendation_globals_get_level_color(e_commendation_progression_level level, argb_color * out_color)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(271, out_color);
    s_commendation_globals_definition const * commendation_globals_definition = commendation_globals_try_and_get();
    if (commendation_globals_definition)
    {
        vassert_tag_debug_untracked_jul_11_2011(278, VALID_INDEX(level, NUMBEROF(commendation_globals_definition->level_colors)), "VALID_INDEX(level, NUMBEROF(commendation_globals_definition->level_color))");
        *out_color = commendation_globals_definition->level_colors[level];
        success = true;
    }
    return success;
}

argb_color const * commendation_globals_get_level_color_reference(e_commendation_progression_level level)
{
    argb_color const * color = NULL;
    s_commendation_globals_definition const * commendation_globals_definition = commendation_globals_try_and_get();
    if (commendation_globals_definition)
    {
        vassert_tag_debug_untracked_jul_11_2011(298, VALID_INDEX(level, NUMBEROF(commendation_globals_definition->level_colors)), "VALID_INDEX(level, NUMBEROF(commendation_globals_definition->level_color))");
        color = &commendation_globals_definition->level_colors[level];
    }
    return color;
}

bool commendation_globals_get_commendation_text(s_commendation_globals_definition const * commendation_globals, long string_id, c_static_wchar_string<256> * out_text)
{
    bool success = false;
    if (commendation_globals->commendation_text.index != NONE && string_id != -1 && string_id != 0)
        success = string_list_get_normal_string(commendation_globals->commendation_text.index, string_id, out_text, NULL);
    return success;
}
