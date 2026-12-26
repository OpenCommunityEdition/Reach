/* ---------- headers */

#include "omaha\game\game_engine_group.h"

#include <string.h>

#include "blamlib\game_engine_campaign_traits.h"
#include "blamlib\game_engine_survival_traits.h"

#include "omaha\game\game_engine_event_definitions.h"
#include "omaha\game\game_engine_sandbox_traits.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\variant_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

static char const *k_map_override_option_flags_strings[k_number_of_map_override_option_flags] =
{
    "grenades on map",
    "shortcuts on map",
    "equipment on map",
    "powerups on map",
    "turrets on map",
    "indestructible vehicles",
};

/* ---------- definitions */

/* ---------- prototypes */


/* ---------- globals */

c_tag_struct_vtable<c_null_tag_vtable> game_engine_ai_traits_struct_struct_vtable;

s_tag_struct_legacy_vtable const game_engine_ai_traits_list_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_ai_traits_list_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_ai_traits_list_block_struct_definition_vtable_shim(
    &game_engine_ai_traits_list_block_legacy_vtable,
    &game_engine_ai_traits_list_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_miscellaneous_options_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_miscellaneous_options_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_miscellaneous_options_block_struct_definition_vtable_shim(
    &game_engine_miscellaneous_options_block_legacy_vtable,
    &game_engine_miscellaneous_options_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_respawn_options_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_respawn_options_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_respawn_options_block_struct_definition_vtable_shim(
    &game_engine_respawn_options_block_legacy_vtable,
    &game_engine_respawn_options_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_social_options_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_social_options_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_social_options_block_struct_definition_vtable_shim(
    &game_engine_social_options_block_legacy_vtable,
    &game_engine_social_options_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_map_override_options_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_map_override_options_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_map_override_options_block_struct_definition_vtable_shim(
    &game_engine_map_override_options_block_legacy_vtable,
    &game_engine_map_override_options_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_team_options_team_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_team_options_team_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_team_options_team_block_struct_definition_vtable_shim(
    &game_engine_team_options_team_block_legacy_vtable,
    &game_engine_team_options_team_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_team_options_block_legacy_vtable =
{
    NULL,
    NULL,
    game_engine_team_options_new_block_proc,
    NULL,
    NULL,
    NULL,
    NULL
};
s_tag_struct_manual_fixup_definition const game_engine_team_options_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_team_options_block_struct_definition_vtable_shim(
    &game_engine_team_options_block_legacy_vtable,
    &game_engine_team_options_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_sandbox_variant_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_sandbox_variant_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_sandbox_variant_block_struct_definition_vtable_shim(
    &game_engine_sandbox_variant_block_legacy_vtable,
    &game_engine_sandbox_variant_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_survival_set_properties_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_survival_set_properties_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_survival_set_properties_block_struct_definition_vtable_shim(
    &game_engine_survival_set_properties_block_legacy_vtable,
    &game_engine_survival_set_properties_block_manual_fixup);

s_tag_struct_legacy_vtable const survival_wave_squad_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const survival_wave_squad_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim survival_wave_squad_block_struct_definition_vtable_shim(
    &survival_wave_squad_block_legacy_vtable,
    &survival_wave_squad_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_survival_wave_properties_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_survival_wave_properties_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_survival_wave_properties_struct_vtable_shim(
    &game_engine_survival_wave_properties_legacy_vtable,
    &game_engine_survival_wave_properties_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_survival_bonus_wave_properties_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_survival_bonus_wave_properties_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_survival_bonus_wave_properties_struct_vtable_shim(
    &game_engine_survival_bonus_wave_properties_legacy_vtable,
    &game_engine_survival_bonus_wave_properties_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_survival_round_properties_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_survival_round_properties_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_survival_round_properties_block_struct_definition_vtable_shim(
    &game_engine_survival_round_properties_block_legacy_vtable,
    &game_engine_survival_round_properties_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_survival_custom_skull_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_survival_custom_skull_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_survival_custom_skull_block_struct_definition_vtable_shim(
    &game_engine_survival_custom_skull_block_legacy_vtable,
    &game_engine_survival_custom_skull_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_survival_variant_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_survival_variant_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_survival_variant_block_struct_definition_vtable_shim(
    &game_engine_survival_variant_block_legacy_vtable,
    &game_engine_survival_variant_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_campaign_variant_block_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_campaign_variant_block_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_campaign_variant_block_struct_definition_vtable_shim(
    &game_engine_campaign_variant_block_legacy_vtable,
    &game_engine_campaign_variant_block_manual_fixup);

s_tag_struct_legacy_vtable const game_engine_settings_definition_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_settings_definition_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_settings_definition_struct_definition_vtable_shim(
    &game_engine_settings_definition_legacy_vtable,
    &game_engine_settings_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_game_engine_settings_definition_vtable = { 0 };
s_tag_group_stream_definition legacy_game_engine_settings_definition_stream_definition = { 0 };
s_tag_group_sync_definition legacy_game_engine_settings_definition_xsync_declaration = { 0 };
c_legacy_tag_group_vtable_shim legacy_game_engine_settings_definition_vtable_shim(
    &legacy_game_engine_settings_definition_vtable,
    &legacy_game_engine_settings_definition_stream_definition,
    &legacy_game_engine_settings_definition_xsync_declaration);

s_tag_struct_legacy_vtable const game_engine_globals_legacy_vtable = { 0 };
s_tag_struct_manual_fixup_definition const game_engine_globals_manual_fixup = { 0 };
c_legacy_tag_struct_vtable_shim game_engine_globals_struct_definition_vtable_shim(
    &game_engine_globals_legacy_vtable,
    &game_engine_globals_manual_fixup);

s_tag_group_legacy_vtable legacy_game_engine_globals_vtable = { 0 };
s_tag_group_stream_definition legacy_game_engine_globals_stream_definition = { 0 };
s_tag_group_sync_definition legacy_game_engine_globals_xsync_declaration = { 0 };
c_legacy_tag_group_vtable_shim legacy_game_engine_globals_vtable_shim(
    &legacy_game_engine_globals_vtable,
    &legacy_game_engine_globals_stream_definition,
    &legacy_game_engine_globals_xsync_declaration);

/* ---------- public code */

#line 32 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_group.cpp"
void s_map_override_option_string_resolver::to_string(e_map_override_option_flags value, c_static_string<64> *buffer)
{
    assert(VALID_INDEX(value, k_number_of_map_override_option_flags));
    buffer->set(k_map_override_option_flags_strings[value]);
}

bool game_engine_team_options_new_block_proc(void *block)
{
    s_game_engine_team_options_definition *team_options = static_cast<s_game_engine_team_options_definition *>(block);

    for (unsigned long team_index = 0; team_index < k_maximum_game_engine_teams; team_index++)
    {
        team_options->teams[static_cast<long>(team_index)].initial_designator = static_cast<e_multiplayer_team_designator>(team_index);
    }

    return true;
}

s_game_engine_settings_definition const *game_engine_settings_try_and_get(void)
{
    s_game_engine_settings_definition const *settings = NULL;
    s_game_globals const *game_globals = scenario_try_and_get_game_globals();
    if (game_globals != NULL)
    {
        s_game_engine_globals_definition const *game_engine_globals =
            game_globals->game_engine_globals.index != NONE
            ? static_cast<s_game_engine_globals_definition const *>(tag_get(GAME_ENGINE_GLOBALS_DEFINITION_TAG, game_globals->game_engine_globals.index))
            : NULL;
        if (game_engine_globals != NULL)
        {
            long settings_tag_index = game_engine_globals->game_engine_settings.index;
            if (settings_tag_index != NONE)
            {
                settings = static_cast<s_game_engine_settings_definition const *>(tag_get(GAME_ENGINE_SETTINGS_DEFINITION_TAG, settings_tag_index));
            }
        }
    }

    return settings;
}

s_game_engine_ai_traits const *game_engine_settings_ai_traits_get_by_name(long name)
{
    s_game_engine_settings_definition const *settings = game_engine_settings_try_and_get();
    s_game_engine_ai_traits const *traits = NULL;
    if (settings != NULL)
    {
        for (long index = 0; index < settings->ai_traits.count; index++)
        {
            s_game_engine_ai_traits_list const *entry = static_cast<s_game_engine_ai_traits_list const *>(
                tag_block_get_element_with_size(&settings->ai_traits, index, sizeof(s_game_engine_ai_traits_list)));
            if (entry->name == name)
            {
                traits = &entry->traits;
                break;
            }
        }
    }

    return traits;
}

s_game_engine_player_traits const *game_engine_settings_player_traits_get_by_name(long name)
{
    s_game_engine_settings_definition const *settings = game_engine_settings_try_and_get();
    s_game_engine_player_traits const *traits = NULL;
    if (settings != NULL)
    {
        for (long index = 0; index < settings->player_traits.count; index++)
        {
            s_game_engine_player_traits_list const *entry = static_cast<s_game_engine_player_traits_list const *>(
                tag_block_get_element_with_size(&settings->player_traits, index, sizeof(s_game_engine_player_traits_list)));
            if (entry->name == name)
            {
                traits = &entry->traits;
                break;
            }
        }
    }

    return traits;
}

s_game_engine_sandbox_variant_definition const *game_engine_settings_sandbox_variant_definition_get_by_name(long name)
{
    s_game_engine_settings_definition const *settings = game_engine_settings_try_and_get();
    s_game_engine_sandbox_variant_definition const *definition = NULL;
    if (name != k_string_id_invalid && name != _string_id_empty_string && settings != NULL)
    {
        definition = static_cast<s_game_engine_sandbox_variant_definition const *>(
            game_engine_settings_variant_definition_get_by_name(name, &settings->sandbox_variants, sizeof(s_game_engine_sandbox_variant_definition)));
    }

    return definition;
}

s_game_engine_sandbox_variant_definition const *game_engine_settings_sandbox_variant_definition_get_by_name(char const *name)
{
    s_game_engine_settings_definition const *settings = game_engine_settings_try_and_get();
    s_game_engine_sandbox_variant_definition const *definition = NULL;
    if (*name != '\0' && settings != NULL)
    {
        definition = static_cast<s_game_engine_sandbox_variant_definition const *>(
            game_engine_settings_variant_definition_get_by_name(name, &settings->sandbox_variants, sizeof(s_game_engine_sandbox_variant_definition)));
    }

    return definition;
}

s_game_engine_survival_variant_definition const *game_engine_settings_survival_variant_definition_get_by_name(long name)
{
    s_game_engine_settings_definition const *settings = game_engine_settings_try_and_get();
    s_game_engine_survival_variant_definition const *definition = NULL;
    if (name != k_string_id_invalid && name != _string_id_empty_string && settings != NULL)
    {
        definition = static_cast<s_game_engine_survival_variant_definition const *>(
            game_engine_settings_variant_definition_get_by_name(name, &settings->survival_variants, sizeof(s_game_engine_survival_variant_definition)));
    }

    return definition;
}

s_game_engine_survival_variant_definition const *game_engine_settings_survival_variant_definition_get_by_name(char const *name)
{
    s_game_engine_settings_definition const *settings = game_engine_settings_try_and_get();
    s_game_engine_survival_variant_definition const *definition = NULL;
    if (*name != '\0' && settings != NULL)
    {
        definition = static_cast<s_game_engine_survival_variant_definition const *>(
            game_engine_settings_variant_definition_get_by_name(name, &settings->survival_variants, sizeof(s_game_engine_survival_variant_definition)));
    }

    return definition;
}

s_game_engine_campaign_variant_definition const *game_engine_settings_campaign_variant_definition_get_by_name(long name)
{
    s_game_engine_settings_definition const *settings = game_engine_settings_try_and_get();
    s_game_engine_campaign_variant_definition const *definition = NULL;
    if (name != k_string_id_invalid && name != _string_id_empty_string && settings != NULL)
    {
        definition = static_cast<s_game_engine_campaign_variant_definition const *>(
            game_engine_settings_variant_definition_get_by_name(name, &settings->campaign_variants, sizeof(s_game_engine_campaign_variant_definition)));
    }

    return definition;
}

s_game_engine_campaign_variant_definition const *game_engine_settings_campaign_variant_definition_get_by_name(char const *name)
{
    s_game_engine_settings_definition const *settings = game_engine_settings_try_and_get();
    s_game_engine_campaign_variant_definition const *definition = NULL;
    if (*name != '\0' && settings != NULL)
    {
        definition = static_cast<s_game_engine_campaign_variant_definition const *>(
            game_engine_settings_variant_definition_get_by_name(name, &settings->campaign_variants, sizeof(s_game_engine_campaign_variant_definition)));
    }

    return definition;
}

#line 698 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_group.cpp"
s_game_engine_base_variant_definition const *game_engine_settings_variant_definition_get_by_name(long name, s_tag_block const *tag_block, long variant_size)
{
    s_game_engine_base_variant_definition const *definition = NULL;

    assert(name);
    assert(tag_block);

    for (long index = 0; index < tag_block->count; index++)
    {
        s_game_engine_base_variant_definition const *variant = static_cast<s_game_engine_base_variant_definition const *>(
            tag_block_get_element_with_size(tag_block, index, variant_size));
        if (variant->name == name)
        {
            definition = variant;
            break;
        }
    }

    return definition;
}

#line 722 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_group.cpp"
s_game_engine_base_variant_definition const *game_engine_settings_variant_definition_get_by_name(char const *name, s_tag_block const *tag_block, long variant_size)
{
    s_game_engine_base_variant_definition const *definition = NULL;

    assert(name);
    assert(tag_block);

    for (long index = 0; index < tag_block->count; index++)
    {
        s_game_engine_base_variant_definition const *variant = static_cast<s_game_engine_base_variant_definition const *>(
            tag_block_get_element_with_size(tag_block, index, variant_size));
        if (strcmp(string_id_get_string_const(variant->name), name) == 0)
        {
            definition = variant;
            break;
        }
    }

    return definition;
}

/* ---------- private code */
