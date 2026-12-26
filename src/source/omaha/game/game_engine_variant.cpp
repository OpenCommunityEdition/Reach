#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_variant.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_variant.h"

#include <string.h>
#include "blamlib\game_engine_survival_traits.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_sandbox_traits.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\variant_definitions.h"
#include "omaha\math\color_math.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void game_engine_get_string(long string_id, c_static_wchar_string<1024> * buffer);

/* ---------- globals */

/* ---------- public code */

bool game_engine_variant_is_valid(c_game_variant const * variant)
{
#line 39
    assert_tag_debug_untracked_jul_11_2011(39, variant!=NULL);
    c_game_variant test_variant;
    test_variant.copy_from_unsafe(variant);
    bool valid = game_engine_variant_validate(&test_variant);
    return valid;
}

void game_engine_variant_describe_invalidity(c_game_variant const * variant)
{
    if (game_engine_variant_is_valid(variant))
    {
        generate_event(_event_status, "game_engine: variant is valid");
    }
    else
    {
        e_event_level const event_level = _event_warning;
        c_game_variant valid_variant;
        valid_variant.copy_from_and_validate(variant);
        long offset_to_difference;
        for (offset_to_difference = 0; offset_to_difference < sizeof(variant->m_variant_storage); offset_to_difference++)
        {
            if (variant->m_variant_storage[offset_to_difference] != valid_variant.m_variant_storage[offset_to_difference])
            {
                break;
            }
        }
        if (offset_to_difference == sizeof(variant->m_variant_storage))
        {
            offset_to_difference = NONE;
        }
        generate_event(event_level, "game_engine: invalid game variant encountered, contents of variant follow");
        generate_event(event_level, "game_engine: ------------------------------------------------------------");
        generate_event(event_level, "game_engine: game_engine_index= %ld", variant->m_game_engine_index);
        generate_event(event_level, "game_engine: variant_storage hex dump (offset to discrepency= %ld):", offset_to_difference);
        for (long qword_index = 0; qword_index < sizeof(variant->m_variant_storage) / sizeof(unsigned __int64); qword_index++)
        {
            generate_event(event_level, "game_engine: #0x%08lX\tinvalid variant: %02X %02X %02X %02X %02X %02X %02X %02X\tvalidified variant: %02X %02X %02X %02X %02X %02X %02X %02X",
                qword_index * sizeof(unsigned __int64),
                variant->m_variant_storage[qword_index * sizeof(unsigned __int64) + 0],
                variant->m_variant_storage[qword_index * sizeof(unsigned __int64) + 1],
                variant->m_variant_storage[qword_index * sizeof(unsigned __int64) + 2],
                variant->m_variant_storage[qword_index * sizeof(unsigned __int64) + 3],
                variant->m_variant_storage[qword_index * sizeof(unsigned __int64) + 4],
                variant->m_variant_storage[qword_index * sizeof(unsigned __int64) + 5],
                variant->m_variant_storage[qword_index * sizeof(unsigned __int64) + 6],
                variant->m_variant_storage[qword_index * sizeof(unsigned __int64) + 7],
                valid_variant.m_variant_storage[qword_index * sizeof(unsigned __int64) + 0],
                valid_variant.m_variant_storage[qword_index * sizeof(unsigned __int64) + 1],
                valid_variant.m_variant_storage[qword_index * sizeof(unsigned __int64) + 2],
                valid_variant.m_variant_storage[qword_index * sizeof(unsigned __int64) + 3],
                valid_variant.m_variant_storage[qword_index * sizeof(unsigned __int64) + 4],
                valid_variant.m_variant_storage[qword_index * sizeof(unsigned __int64) + 5],
                valid_variant.m_variant_storage[qword_index * sizeof(unsigned __int64) + 6],
                valid_variant.m_variant_storage[qword_index * sizeof(unsigned __int64) + 7]);
        }
        generate_event(event_level, "game_engine: ------------------------------------------------------------");
    }
}

bool game_engine_variant_validate(c_game_variant * variant)
{
    c_game_variant original_variant;
#line 119
    assert_tag_debug_untracked_jul_11_2011(119, variant!=NULL);
    original_variant.copy_from_and_validate(variant);
    bool was_valid = original_variant.is_equal_to(variant);
    *variant = original_variant;
    return was_valid;
}

rgb_color game_engine_variant_get_team_color(c_game_variant const * variant, e_multiplayer_team team)
{
    rgb_color team_color;
    if (!game_engine_variant_team_get_color_override(variant, team, &team_color))
    {
        team_color = network_get_team_color(team);
    }
    return team_color;
}

void game_engine_variant_get_player_and_team_colors(c_game_variant const * variant, e_player_model_choice player_model_choice, e_multiplayer_team team, bool use_white, c_enum_no_init<e_player_color_index, char, -1, 32, s_default_enum_string_resolver> const * const color_indices, rgb_color * const colors)
{
    network_get_player_colors(player_model_choice, color_indices, colors);
    if (use_white)
    {
        colors[0] = *global_real_rgb_white;
        colors[1] = *global_real_rgb_white;
    }
    else if (team != _multiplayer_team_none)
    {
        colors[0] = game_engine_variant_get_team_color(variant, team);
        colors[1] = colors[0];
    }
}

c_game_variant * build_default_game_variant(c_game_variant * buffer, e_game_engine_type game_engine_type)
{
    c_game_variant variant;
    c_static_wchar_string<1024> name;
    variant.set_game_engine_index(game_engine_type);
    variant.get_active_variant()->get_game_engine_name(&name);
    content_item_metadata_set_display_name(variant.get_active_variant_writeable()->get_metadata(), name.get_string());
    game_variant_initialize_built_in_metadata(&variant, 0);
    buffer->copy_from_unsafe(&variant);
    return buffer;
}

long game_engine_tag_defined_variant_get_default_variant_count(e_game_engine_type game_engine_type)
{
    long variant_count = 0;
    s_game_engine_settings_definition const * settings = game_engine_settings_try_and_get();
    if (settings)
    {
        switch (game_engine_type)
        {
        case _game_engine_type_sandbox:
            variant_count = settings->sandbox_variants.count;
            break;
        case _game_engine_type_megalo:
            variant_count = 1;
            break;
        case _game_engine_type_campaign:
            variant_count = 1;
            break;
        case _game_engine_type_survival:
            variant_count = settings->survival_variants.count;
            break;
        }
    }
    return variant_count;
}

bool game_engine_tag_defined_variant_get_built_in_variant(e_game_engine_type game_engine_type, long variant_index, c_game_variant * game_variant)
{
    bool result = false;
    s_game_engine_settings_definition const * settings = game_engine_settings_try_and_get();
    if (settings)
    {
        switch (game_engine_type)
        {
        case _game_engine_type_sandbox:
            if (VALID_INDEX(variant_index, settings->sandbox_variants.count))
            {
                s_game_engine_sandbox_variant_definition const * sandbox_variant = static_cast<s_game_engine_sandbox_variant_definition const *>(
                    tag_block_get_element_with_size(&settings->sandbox_variants, variant_index, sizeof(s_game_engine_sandbox_variant_definition)));
                build_default_game_variant(game_variant, _game_engine_type_sandbox);
                set_variant(sandbox_variant, game_variant->get_active_variant_writeable());
                game_variant_update_built_in_metadata(game_variant);
                result = true;
            }
            break;
        case _game_engine_type_megalo:
        case _game_engine_type_campaign:
            build_default_game_variant(game_variant, game_engine_type);
            result = true;
            break;
        case _game_engine_type_survival:
            if (VALID_INDEX(variant_index, settings->survival_variants.count))
            {
                s_game_engine_survival_variant_definition const * survival_variant = static_cast<s_game_engine_survival_variant_definition const *>(
                    tag_block_get_element_with_size(&settings->survival_variants, variant_index, sizeof(s_game_engine_survival_variant_definition)));
                build_default_game_variant(game_variant, _game_engine_type_survival);
                set_variant(survival_variant, game_variant->get_active_variant_writeable());
                game_variant_update_built_in_metadata(game_variant);
                result = true;
            }
            break;
        }
    }
    return result;
}

long game_engine_tag_defined_variant_get_default_variant_index(c_game_variant const * variant)
{
    long default_variant_index = NONE;
    long variant_count = game_engine_tag_defined_variant_get_default_variant_count(variant->get_game_engine_index());
    for (long variant_index = 0; variant_index < variant_count; variant_index++)
    {
        c_game_variant default_variant;
        if (game_engine_tag_defined_variant_get_built_in_variant(variant->get_game_engine_index(), variant_index, &default_variant) &&
            memcmp(&default_variant, variant, sizeof(default_variant)) == 0)
        {
            default_variant_index = variant_index;
            break;
        }
    }
    return default_variant_index;
}

bool game_engine_tag_defined_variant_get_strings(e_game_engine_type game_engine_type, long variant_index, c_static_wchar_string<48> * name, c_static_wchar_string<256> * description)
{
    bool result = false;
    s_game_engine_settings_definition const * settings = game_engine_settings_try_and_get();
    if (settings)
    {
        switch (game_engine_type)
        {
        case _game_engine_type_megalo:
            name->set(L"custom");
            result = true;
            break;
        case _game_engine_type_campaign:
            name->set(L"campaign");
            description->set(L"campaign default tag variant");
            result = true;
            break;
        case _game_engine_type_survival:
            if (VALID_INDEX(variant_index, settings->survival_variants.count))
            {
                s_game_engine_survival_variant_definition const * survival_variant = static_cast<s_game_engine_survival_variant_definition const *>(
                    tag_block_get_element_with_size(&settings->survival_variants, variant_index, sizeof(s_game_engine_survival_variant_definition)));
                c_static_wchar_string<1024> buffer;
                game_engine_get_string(survival_variant->name, &buffer);
                name->set(buffer.get_string());
                game_engine_get_string(survival_variant->description, &buffer);
                description->set(buffer.get_string());
                result = true;
            }
            break;
        default:
#line 337
            halt_tag_debug_untracked_jul_11_2011(337, "unreachable");
            break;
        }
    }
    return result;
}

/* ---------- private code */
