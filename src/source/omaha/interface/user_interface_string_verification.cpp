#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_string_verification.cpp"

/* ---------- headers */

#include "omaha\interface\user_interface_string_verification.h"

#include "blamlib\game_engine_survival_traits.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_engine_sandbox_traits.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\variant_definitions.h"
#include "omaha\main\levels.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- prototypes */

extern void levels_get_campaign_map_ids(e_campaign_id campaign_id, e_map_id * map_ids, long * map_count);
extern void levels_get_firefight_map_ids(e_map_id * map_ids, long * map_count);
extern void levels_get_multiplayer_map_ids(e_map_id * map_ids, long * map_count);

bool verify_against_campaign_levels(wchar_t const * string);
bool verify_against_firefight_levels(wchar_t const * string);
bool verify_against_multiplayer_levels(wchar_t const * string);
bool verify_against_game_engine_settings_variants(wchar_t const * string);
bool verify_against_variant_globals(wchar_t const * string);

/* ---------- public code */

bool user_interface_verify_string(wchar_t const * string)
{
#line 38
    assert_tag_debug_untracked_jul_11_2011(38, string);
    return verify_against_campaign_levels(string) ||
        verify_against_firefight_levels(string) ||
        verify_against_multiplayer_levels(string) ||
        verify_against_game_engine_settings_variants(string) ||
        verify_against_variant_globals(string);
}

/* ---------- private code */

bool verify_against_level_datum(s_level_datum const * level, wchar_t const * string)
{
    return ustrnicmp(string, level->name, NUMBEROF(level->name)) == 0 ||
        ustrnicmp(string, reinterpret_cast<wchar_t const *>(level->m_data_048), 128) == 0;
}

bool verify_against_campaign_levels(wchar_t const * string)
{
    e_map_id map_ids[64];
    long map_count = NUMBEROF(map_ids);
    bool result = false;
    levels_get_campaign_map_ids(_campaign_id_default, map_ids, &map_count);
    for (long map_index = 0; map_index < map_count; map_index++)
    {
        s_level_datum level;
        if (levels_try_and_get_campaign_map(map_ids[map_index], &level) &&
            verify_against_level_datum(&level, string))
        {
            result = true;
            break;
        }
    }
    return result;
}

bool verify_against_firefight_levels(wchar_t const * string)
{
    e_map_id map_ids[64];
    long map_count = NUMBEROF(map_ids);
    bool result = false;
    levels_get_firefight_map_ids(map_ids, &map_count);
    for (long map_index = 0; map_index < map_count; map_index++)
    {
        s_level_datum level;
        if (levels_try_and_get_firefight_map(map_ids[map_index], &level) &&
            verify_against_level_datum(&level, string))
        {
            result = true;
            break;
        }
    }
    return result;
}

bool verify_against_multiplayer_levels(wchar_t const * string)
{
    e_map_id map_ids[50];
    long map_count = NUMBEROF(map_ids);
    bool result = false;
    levels_get_multiplayer_map_ids(map_ids, &map_count);
    for (long map_index = 0; map_index < map_count; map_index++)
    {
        s_level_datum level;
        if (levels_try_and_get_multiplayer_map(map_ids[map_index], &level) &&
            verify_against_level_datum(&level, string))
        {
            result = true;
            break;
        }
    }
    return result;
}

bool verify_against_game_engine_string(long string_id, wchar_t const * string)
{
    c_static_wchar_string<1024> engine_string;
    game_engine_get_string(string_id, &engine_string);
    return ustrnicmp(string, engine_string.get_string(), 1024) == 0;
}

bool verify_against_game_engine_base_variant_string(s_game_engine_base_variant_definition const * variant, wchar_t const * string)
{
    return verify_against_game_engine_string(variant->name, string) ||
        verify_against_game_engine_string(variant->description, string);
}

bool verify_against_game_engine_settings_variants(wchar_t const * string)
{
    s_game_engine_settings_definition const * settings = game_engine_settings_try_and_get();
    bool result = false;
    if (settings)
    {
        for (long variant_index = 0; variant_index < settings->sandbox_variants.count; variant_index++)
        {
            s_game_engine_sandbox_variant_definition const * variant = static_cast<s_game_engine_sandbox_variant_definition const *>(
                tag_block_get_element_with_size(&settings->sandbox_variants, variant_index, sizeof(s_game_engine_sandbox_variant_definition)));
            if (verify_against_game_engine_base_variant_string(variant, string))
            {
                result = true;
                break;
            }
        }
        if (!result)
        {
            for (long variant_index = 0; variant_index < settings->survival_variants.count; variant_index++)
            {
                s_game_engine_survival_variant_definition const * variant = static_cast<s_game_engine_survival_variant_definition const *>(
                    tag_block_get_element_with_size(&settings->survival_variants, variant_index, sizeof(s_game_engine_survival_variant_definition)));
                if (verify_against_game_engine_base_variant_string(variant, string))
                {
                    result = true;
                    break;
                }
            }
        }
        if (!result)
        {
            for (long variant_index = 0; variant_index < settings->campaign_variants.count; variant_index++)
            {
                s_game_engine_base_variant_definition const * variant = static_cast<s_game_engine_base_variant_definition const *>(
                    tag_block_get_element_with_size(&settings->campaign_variants, variant_index, sizeof(s_game_engine_base_variant_definition)));
                if (verify_against_game_engine_base_variant_string(variant, string))
                {
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}

bool verify_against_utf8_string(utf8 const * utf8_string, wchar_t const * string)
{
    c_static_wchar_string<1024> wide_string;
    utf8_string_to_wchar_string(utf8_string, wide_string.get_buffer(), 1024, NULL);
    return ustrnicmp(string, wide_string.get_string(), 1024) == 0;
}

bool verify_against_variant_globals_map_variants(s_variant_globals_definition const * globals, wchar_t const * string)
{
    bool result = false;
    for (long variant_index = 0; variant_index < globals->map_variants.count; variant_index++)
    {
        s_single_variant_definition const * variant = static_cast<s_single_variant_definition const *>(
            tag_block_get_element_with_size(&globals->map_variants, variant_index, sizeof(s_single_variant_definition)));
        c_content_item_metadata metadata;
        if (variant->get_metadata(&metadata) &&
            (ustrnicmp(string, (metadata.*&s_content_item_metadata::display).name, NUMBEROF(metadata.display.name)) == 0 ||
             ustrnicmp(string, (metadata.*&s_content_item_metadata::display).description, NUMBEROF(metadata.display.description)) == 0))
        {
            result = true;
            break;
        }
    }
    return result;
}

bool verify_against_variant_globals_game_variants(s_variant_globals_definition const * globals, wchar_t const * string)
{
    bool result = false;
    for (long variant_index = 0; variant_index < globals->game_variants.count; variant_index++)
    {
        s_single_variant_definition const * definition = static_cast<s_single_variant_definition const *>(
            tag_block_get_element_with_size(&globals->game_variants, variant_index, sizeof(s_single_variant_definition)));
        c_game_variant game_variant;
        if (variant_definition_decode_custom_game_variant(definition, &game_variant))
        {
            c_game_engine_custom_variant const * custom_variant = game_variant.get_custom_variant();
            if (verify_against_utf8_string(custom_variant->get_category_name(), string) ||
                verify_against_utf8_string(custom_variant->get_engine_base_name(), string) ||
                verify_against_utf8_string(custom_variant->get_engine_name(), string) ||
                verify_against_utf8_string(custom_variant->get_engine_description(), string))
            {
                result = true;
                break;
            }
        }
    }
    return result;
}

bool verify_against_variant_globals(wchar_t const * string)
{
    s_variant_globals_definition const * globals = variant_globals_try_and_get();
    bool result = false;
    if (globals)
    {
        result = verify_against_variant_globals_map_variants(globals, string) ||
            verify_against_variant_globals_game_variants(globals, string);
    }
    return result;
}
