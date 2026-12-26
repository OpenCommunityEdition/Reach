#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_util.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_util.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_statborg.h"
#include "omaha\game\incidents\incident.h"
#include "omaha\game\multiplayer_definitions.h"
#include "omaha\game\multiplayer_object_list_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\interface\user_interface_text_parser.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\text_group.h"
#include "omaha\text\unicode.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long parse_multiplayer_string_token(long player_index, wchar_t const * token, long token_length, s_incident_metadata const * metadata, wchar_t * destination, long available_characters_to_write, bool * token_recognized);
extern long ustrnfullcmp(wchar_t const * string1, wchar_t const * string2, long length);
extern long multiplayer_string_token_get_player_name(long player_index, wchar_t * destination, long available_characters_to_write);
extern long multiplayer_string_token_get_team_name(c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team_index, wchar_t * destination, long available_characters_to_write);
extern long multiplayer_string_token_get_object_name(long object_index, wchar_t * destination, long available_characters_to_write);

/* ---------- globals */

bool g_debug_suppress_all_game_engine_player_names = false;

/* ---------- public code */

bool build_multiplayer_string(long player_index, wchar_t const * format, s_incident_metadata const * metadata, long buffer_size, wchar_t * buffer)
{
    bool success = true;
    wchar_t const * source_ptr = format;
    wchar_t * dest_ptr = buffer;
    bool done = false;
    long available_characters_to_write = buffer_size - 1;
    while (!done)
    {
        wchar_t const * token_start = ustrchr(source_ptr, L'#');
        if (token_start == NULL)
        {
            long source_length = ustrlen(source_ptr);
            ustrncpy(dest_ptr, source_ptr, CEILING(source_length, available_characters_to_write));
            dest_ptr += source_length;
            available_characters_to_write -= source_length;
            done = true;
        }
        else
        {
            long characters_before_token = token_start - source_ptr;
            wchar_t const * token_end = token_start + 1;
            bool token_was_valid = false;
            for (;;)
            {
                if (*token_end >= L'a' && *token_end <= L'z')
                {
                    // letters are part of the token
                }
                else if (*token_end == L'_')
                {
                    // and so are underscores
                }
                else
                {
                    break;
                }
                token_end++;
            }
            long token_length;
            if (token_end == NULL)
            {
                token_length = ustrlen(token_start);
            }
            else
            {
                token_length = token_end - token_start;
            }
            long characters_writable_before_token = CEILING(characters_before_token, available_characters_to_write);
            ustrncpy(dest_ptr, source_ptr, characters_writable_before_token);
            dest_ptr += characters_writable_before_token;
            available_characters_to_write -= characters_writable_before_token;
            long translated_token_length = parse_multiplayer_string_token(player_index, token_start, token_length, metadata, dest_ptr, available_characters_to_write, &token_was_valid);
            dest_ptr += translated_token_length;
            available_characters_to_write -= translated_token_length;
            if (!token_was_valid)
            {
                success = false;
            }
            if (token_end == NULL)
            {
                done = true;
            }
            else
            {
                source_ptr = token_end;
            }
        }
    }
#line 168
    assert_tag_debug_untracked_jul_11_2011(168, (long)(dest_ptr - buffer)<buffer_size);
    *dest_ptr = 0;
    return success;
}

long parse_multiplayer_string_token(long player_index, wchar_t const * token, long token_length, s_incident_metadata const * metadata, wchar_t * destination, long available_characters_to_write, bool * token_recognized)
{
    long characters_written = 0;
    *token_recognized = true;
    if (ustrnfullcmp(L"#cause_object", token, token_length) == 0 && metadata && metadata->cause_object_index != NONE)
    {
        characters_written = multiplayer_string_token_get_object_name(metadata->cause_object_index, destination, available_characters_to_write);
        if (characters_written == 0)
        {
            characters_written = multiplayer_string_token_get_player_name(metadata->cause_player_index, destination, available_characters_to_write);
        }
    }
    else if (ustrnfullcmp(L"#effect_object", token, token_length) == 0 && metadata && metadata->effect_object_index != NONE)
    {
        characters_written = multiplayer_string_token_get_object_name(metadata->effect_object_index, destination, available_characters_to_write);
        if (characters_written == 0)
        {
            characters_written = multiplayer_string_token_get_player_name(metadata->effect_player_index, destination, available_characters_to_write);
        }
    }
    else if (ustrnfullcmp(L"#cause_player", token, token_length) == 0 && metadata && metadata->cause_player_index != NONE)
    {
        characters_written = multiplayer_string_token_get_player_name(metadata->cause_player_index, destination, available_characters_to_write);
    }
    else if (ustrnfullcmp(L"#effect_player", token, token_length) == 0 && metadata && metadata->effect_player_index != NONE)
    {
        characters_written = multiplayer_string_token_get_player_name(metadata->effect_player_index, destination, available_characters_to_write);
    }
    else if (ustrnfullcmp(L"#cause_team", token, token_length) == 0 && metadata)
    {
        characters_written = multiplayer_string_token_get_team_name(metadata->cause_multiplayer_team, destination, available_characters_to_write);
    }
    else if (ustrnfullcmp(L"#effect_team", token, token_length) == 0 && metadata)
    {
        characters_written = multiplayer_string_token_get_team_name(metadata->effect_multiplayer_team, destination, available_characters_to_write);
    }
    else if (ustrnfullcmp(L"#winning_team", token, token_length) == 0)
    {
        c_static_wchar_string<256> winning_team_name;
        c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> winning_team;
        winning_team = game_engine_get_winning_team();
        if (winning_team == k_multiplayer_team_count)
        {
            generate_event(_event_warning, "networking:game_event: parse_multiplayer_string_token wanted #winning_team in a tie game");
            winning_team = _multiplayer_team_first;
        }
        characters_written = multiplayer_string_token_get_team_name(winning_team, destination, available_characters_to_write);
    }
    else if (ustrnfullcmp(L"#winning_player", token, token_length) == 0)
    {
        c_static_wchar_string<256> winning_player_name;
        long winning_player = game_engine_get_winning_player();
#line 351
        assert_tag_debug_untracked_jul_11_2011(351, winning_player!=NONE);
        characters_written = multiplayer_string_token_get_player_name(winning_player, destination, available_characters_to_write);
    }
    else if (ustrnfullcmp(L"#current_round", token, token_length) == 0)
    {
        c_static_wchar_string<256> round_buffer;
        round_buffer.print(L"%d", game_engine_get_round() + 1);
        characters_written = usnprintf(destination, available_characters_to_write, L"%s", round_buffer.get_string());
        if (characters_written < 0)
        {
            characters_written = available_characters_to_write;
        }
    }
    else if (ustrnfullcmp(L"#total_rounds", token, token_length) == 0)
    {
        if (current_game_variant())
        {
            c_static_wchar_string<256> round_buffer;
            round_buffer.print(L"%d", current_game_variant()->get_active_variant()->get_miscellaneous_options()->get_round_limit());
            characters_written = usnprintf(destination, available_characters_to_write, L"%s", round_buffer.get_string());
            if (characters_written < 0)
            {
                characters_written = available_characters_to_write;
            }
        }
    }
    else if (ustrnfullcmp(L"#cause_team_score", token, token_length) == 0 && metadata && metadata->cause_multiplayer_team != _multiplayer_team_none)
    {
        c_static_wchar_string<256> score_buffer;
        game_engine_get_score_string(game_engine_get_team_score(metadata->cause_multiplayer_team), &score_buffer);
        characters_written = usnprintf(destination, available_characters_to_write, L"%s", score_buffer.get_string());
        if (characters_written < 0)
        {
            characters_written = available_characters_to_write;
        }
    }
    else if (ustrnfullcmp(L"#cause_team_opponent_score", token, token_length) == 0 && game_engine_has_teams() && metadata)
    {
        c_static_wchar_string<256> score_buffer;
        long best_enemy_team_score = LONG_MIN;
        for (e_multiplayer_team enemy_team_index = _multiplayer_team_first; enemy_team_index < k_multiplayer_team_count; enemy_team_index++)
        {
            if (game_engine_is_team_active(enemy_team_index) && enemy_team_index != metadata->cause_multiplayer_team)
            {
                best_enemy_team_score = int_max(best_enemy_team_score, game_engine_get_team_score(enemy_team_index));
            }
        }
        game_engine_get_score_string(best_enemy_team_score, &score_buffer);
        characters_written = usnprintf(destination, available_characters_to_write, L"%s", score_buffer.get_string());
        if (characters_written < 0)
        {
            characters_written = available_characters_to_write;
        }
    }
    else if (ustrnfullcmp(L"#local_player_score", token, token_length) == 0)
    {
        if (player_index != NONE)
        {
            c_static_wchar_string<256> score_buffer;
            game_engine_get_score_string(game_engine_get_player_score(player_index), &score_buffer);
            characters_written = usnprintf(destination, available_characters_to_write, L"%s", score_buffer.get_string());
            if (characters_written < 0)
            {
                characters_written = available_characters_to_write;
            }
        }
    }
    else if (ustrnfullcmp(L"#local_team_score", token, token_length) == 0 && game_engine_has_teams())
    {
        if (player_index != NONE)
        {
            player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
            if (player->team.multiplayer_team_valid())
            {
                c_static_wchar_string<256> score_buffer;
                game_engine_get_score_string(game_engine_get_team_score(player->team.get_multiplayer_team()), &score_buffer);
                characters_written = usnprintf(destination, available_characters_to_write, L"%s", score_buffer.get_string());
                if (characters_written < 0)
                {
                    characters_written = available_characters_to_write;
                }
            }
        }
    }
    else if (ustrnfullcmp(L"#score_to_win", token, token_length) == 0)
    {
        c_static_wchar_string<256> score_buffer;
        game_engine_get_score_string(game_engine_get_score_to_win_round(), &score_buffer);
        characters_written = usnprintf(destination, available_characters_to_write, L"%s", score_buffer.get_string());
        if (characters_written < 0)
        {
            characters_written = available_characters_to_write;
        }
    }
    else if (ustrnfullcmp(L"#local_spawn_time", token, token_length) == 0)
    {
        if (player_index != NONE)
        {
            player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
            characters_written = usnprintf(destination, available_characters_to_write, L"%d", player->respawn_timer_seconds);
            if (characters_written < 0)
            {
                characters_written = available_characters_to_write;
            }
        }
    }
    else if (ustrnfullcmp(L"#local_lives_remaining", token, token_length) == 0)
    {
        if (player_index != NONE)
        {
            player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
            long lives_remaining = player->remaining_lives;
            characters_written = usnprintf(destination, available_characters_to_write, L"%d", lives_remaining);
            if (characters_written < 0)
            {
                characters_written = available_characters_to_write;
            }
        }
    }
    else if (ustrnfullcmp(L"#switch_side_time", token, token_length) == 0)
    {
        long time_left_in_seconds = game_engine_globals->round_timer.get_seconds_left_for_display();
        characters_written = usnprintf(destination, available_characters_to_write, L"%d", time_left_in_seconds);
        if (characters_written < 0)
        {
            characters_written = available_characters_to_write;
        }
    }
    else if (ustrnfullcmp(L"#custom_value", token, token_length) == 0)
    {
        characters_written = usnprintf(destination, available_characters_to_write, L"%d", metadata->custom_value);
        if (characters_written < 0)
        {
            characters_written = available_characters_to_write;
        }
    }
    else
    {
        long game_engine_characters_written = current_game_engine() ?
            current_game_engine()->parse_multiplayer_string_token(player_index, token, token_length, metadata, destination, available_characters_to_write) : 0;
        if (game_engine_characters_written != 0)
        {
            characters_written = game_engine_characters_written;
        }
        else
        {
            characters_written = CEILING(available_characters_to_write, token_length);
            ustrncpy(destination, token, characters_written);
            *token_recognized = false;
        }
    }
    return characters_written;
}

long ustrnfullcmp(wchar_t const * string1, wchar_t const * string2, long length)
{
    long return_value = 0;
    long string1_length = ustrlen(string1);
    return_value = ustrncmp(string1, string2, length);
    if (return_value == 0 && length != string1_length)
    {
        return_value = SIGN(length - string1_length);
    }
    return return_value;
}

long multiplayer_string_token_get_player_name(long player_index, wchar_t * destination, long available_characters_to_write)
{
    long characters_written = 0;
    c_static_wchar_string<256> player_name;
    game_engine_get_player_name(player_index, &player_name);
    long player_name_length = ustrlen(player_name.get_string());
    characters_written = CEILING(available_characters_to_write, player_name_length);
    ustrncpy(destination, player_name.get_string(), characters_written);
    return characters_written;
}

long multiplayer_string_token_get_team_name(c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team_index, wchar_t * destination, long available_characters_to_write)
{
    long characters_written = 0;
    c_static_wchar_string<256> team_name;
    if (team_index != _multiplayer_team_none)
    {
        game_engine_get_team_name(team_index, &team_name);
        long team_name_length = ustrlen(team_name);
        characters_written = CEILING(available_characters_to_write, team_name_length);
        ustrncpy(destination, team_name, characters_written);
    }
    return characters_written;
}

long multiplayer_string_token_get_object_name(long object_index, wchar_t * destination, long available_characters_to_write)
{
    long characters_written = 0;
    c_static_wchar_string<256> object_name;
    if (object_try_and_get_and_verify_type(object_index, NONE))
    {
        object_get_game_engine_event_name(object_index, object_name.get_buffer(), object_name.max_length());
        long object_name_length = ustrlen(object_name.get_string());
        characters_written = CEILING(available_characters_to_write, object_name_length);
        ustrncpy(destination, object_name.get_string(), characters_written);
    }
    return characters_written;
}

void game_engine_get_player_name(long player_index, c_static_wchar_string<256> * text)
{
    player_datum const * player = static_cast<player_datum const *>(datum_try_and_get(player_data, player_index));
    if (player)
    {
        c_static_wchar_string<1024> player_name;
        if (g_debug_suppress_all_game_engine_player_names)
        {
            player_name.print(L"Player%d", DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
        }
        else
        {
            player_name.set(player->current_configuration.host.name);
        }
        user_interface_parse_interface_string(k_no_controller, &player_name);
        text->set(player_name.get_string());
    }
    else
    {
        text->set(L"???");
    }
}

long game_engine_add_starting_weapon_to_player(long unit_index, long weapon_definition_index, e_weapon_addition_method mode)
{
    long item_index = NONE;
#line 644
    assert_tag_debug_untracked_jul_11_2011(644, 0<=mode && mode<k_unit_add_weapon_modes_count);
    if (weapon_definition_index != NONE)
    {
        s_object_placement_data placement_data;
        long variant_name = _multiplayer_object_selection_string_id_empty;
        object_placement_data_new(&placement_data, weapon_definition_index, NONE, NULL);
        placement_data.variant_name = variant_name;
        item_index = object_new(&placement_data);
        if (item_index != NONE)
        {
            s_object_data const * item = static_cast<s_object_data const *>(object_get_and_verify_type(item_index, _object_type_mask_weapon | _object_type_mask_equipment));
            if (!unit_has_weapon_definition_index(unit_index, item->definition_index))
            {
                unit_add_weapon_to_inventory(unit_index, item_index, mode);
            }
            else
            {
                object_delete(item_index);
                item_index = NONE;
            }
        }
    }
    return item_index;
}

long game_engine_get_object_definition_index_from_global_object_type_index(long object_type_index)
{
    long definition_index = NONE;
    if (object_type_index != NONE)
    {
        s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
        s_multiplayer_object_type const * object_type = type_list->get_multiplayer_object_type(object_type_index);
        definition_index = object_type->object.index;
    }
    return definition_index;
}

long game_engine_get_global_object_type_count(void)
{
    s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
    long object_type_count = 0;
    if (type_list)
    {
        object_type_count = type_list->get_total_object_type_count();
    }
    return object_type_count;
}

long game_engine_get_multiplayer_object_type_name(long object_type_index)
{
    long name = _multiplayer_object_selection_string_id_empty;
    s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
    if (type_list)
    {
        s_multiplayer_object_type const * object_type = type_list->get_multiplayer_object_type(object_type_index);
        name = object_type->name;
    }
    return name;
}

long game_engine_get_multiplayer_weapon_selection_absolute_index(long name)
{
    long result_index = _multiplayer_object_selection_none;
    switch (name)
    {
    case _multiplayer_object_selection_string_id_invalid:
    case _multiplayer_object_selection_string_id_default:
        result_index = _multiplayer_object_selection_default;
        break;
    case _multiplayer_object_selection_string_id_empty:
    case _multiplayer_object_selection_string_id_unchanged:
        result_index = _multiplayer_object_selection_unchanged;
        break;
    case _multiplayer_object_selection_string_id_random:
        result_index = _multiplayer_object_selection_random;
        break;
    case _multiplayer_object_selection_string_id_none:
        result_index = _multiplayer_object_selection_none;
        break;
    default:
        {
            s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
            if (type_list)
            {
                result_index = type_list->find_multiplayer_weapon_index_by_name(name);
            }
        }
        break;
    }
    return result_index;
}

long game_engine_get_multiplayer_weapon_selection_name(long absolute_index)
{
    long selection_name = _multiplayer_object_selection_string_id_none;
    if (absolute_index == _multiplayer_object_selection_random)
    {
        selection_name = _multiplayer_object_selection_string_id_random;
    }
    else if (absolute_index == _multiplayer_object_selection_default)
    {
        selection_name = _multiplayer_object_selection_string_id_default;
    }
    else if (absolute_index == _multiplayer_object_selection_unchanged)
    {
        selection_name = _multiplayer_object_selection_string_id_unchanged;
    }
    else if (absolute_index != _multiplayer_object_selection_none)
    {
        s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
        if (type_list && VALID_INDEX(absolute_index, type_list->get_multiplayer_weapon_count()))
        {
            s_multiplayer_object_collection_entry const * entry = type_list->get_multiplayer_weapon(absolute_index);
            selection_name = type_list->get_multiplayer_object_type(entry->object_type_index)->name;
        }
    }
    return selection_name;
}

long game_engine_weapon_item_definition_index_from_absolute_weapons_selection_block_index(long absolute_index, e_weapon_set weapon_set)
{
    long weapon_definition_index = NONE;
    if (absolute_index == _multiplayer_object_selection_none)
    {
        weapon_definition_index = NONE;
    }
    else if (absolute_index == _multiplayer_object_selection_default)
    {
        long const starting_profile_index = 0;
        struct scenario const * scenario = global_scenario_get();
        scenario_starting_profile const * starting_profile = VALID_INDEX(starting_profile_index, scenario->starting_profiles.count) ?
            static_cast<scenario_starting_profile const *>(tag_block_get_element_with_size(&scenario->starting_profiles, starting_profile_index, sizeof(scenario_starting_profile))) : NULL;
        if (starting_profile)
        {
#line 817
            assert_tag_debug_untracked_jul_11_2011(817, VALID_INDEX(weapon_set, NUMBEROF(starting_profile->starting_weapons)));
            weapon_definition_index = starting_profile->starting_weapons[weapon_set].weapon.index;
        }
    }
    else if (absolute_index != _multiplayer_object_selection_unchanged)
    {
        s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
        if (type_list)
        {
            if (absolute_index == _multiplayer_object_selection_random)
            {
                c_weighted_randomizer<long, 2048> randomizer;
                for (long weapon_index = 0; weapon_index < type_list->get_multiplayer_weapon_count(); weapon_index++)
                {
                    s_multiplayer_object_collection_entry const * weapon_entry = type_list->get_multiplayer_weapon(weapon_index);
                    randomizer.set_entry(weapon_index, weapon_entry->weight);
                }
                long random_weapon_index = randomizer.get_random_entry("random-weapon-absolute-index");
                s_multiplayer_object_collection_entry const * entry = type_list->get_multiplayer_weapon(random_weapon_index);
                weapon_definition_index = game_engine_get_object_definition_index_from_global_object_type_index(entry->object_type_index);
            }
            else if (VALID_INDEX(absolute_index, type_list->get_multiplayer_weapon_count()))
            {
                s_multiplayer_object_collection_entry const * entry = type_list->get_multiplayer_weapon(absolute_index);
                weapon_definition_index = game_engine_get_object_definition_index_from_global_object_type_index(entry->object_type_index);
            }
        }
    }
    return weapon_definition_index;
}

long game_engine_get_multiplayer_equipment_selection_absolute_index(long name)
{
    long result_index = _multiplayer_object_selection_none;
    switch (name)
    {
    case _multiplayer_object_selection_string_id_invalid:
    case _multiplayer_object_selection_string_id_default:
        result_index = _multiplayer_object_selection_default;
        break;
    case _multiplayer_object_selection_string_id_empty:
    case _multiplayer_object_selection_string_id_unchanged:
        result_index = _multiplayer_object_selection_unchanged;
        break;
    case _multiplayer_object_selection_string_id_random:
        result_index = _multiplayer_object_selection_random;
        break;
    case _multiplayer_object_selection_string_id_none:
        result_index = _multiplayer_object_selection_none;
        break;
    default:
        {
            s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
            if (type_list)
            {
                result_index = type_list->find_multiplayer_equipment_index_by_name(name);
            }
        }
        break;
    }
    return result_index;
}

long game_engine_get_multiplayer_equipment_selection_name(long absolute_index)
{
    long selection_name = _multiplayer_object_selection_string_id_none;
    switch (absolute_index)
    {
    case _multiplayer_object_selection_none:
        selection_name = _multiplayer_object_selection_string_id_none;
        break;
    case _multiplayer_object_selection_unchanged:
        selection_name = _multiplayer_object_selection_string_id_unchanged;
        break;
    case _multiplayer_object_selection_default:
        selection_name = _multiplayer_object_selection_string_id_default;
        break;
    case _multiplayer_object_selection_random:
        selection_name = _multiplayer_object_selection_string_id_random;
        break;
    default:
        {
            s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
            if (type_list && VALID_INDEX(absolute_index, type_list->get_multiplayer_equipment_count()))
            {
                s_multiplayer_object_collection_entry const * entry = type_list->get_multiplayer_equipment(absolute_index);
                selection_name = type_list->get_multiplayer_object_type(entry->object_type_index)->name;
            }
        }
        break;
    }
    return selection_name;
}

long game_engine_get_multiplayer_equipment_definition_index(long absolute_index)
{
    long equipment_definition_index = NONE;
    if (absolute_index == _multiplayer_object_selection_none)
    {
        equipment_definition_index = NONE;
    }
    else if (absolute_index == _multiplayer_object_selection_default)
    {
        long const starting_profile_index = 0;
        struct scenario const * scenario = global_scenario_get();
        scenario_starting_profile const * starting_profile = VALID_INDEX(starting_profile_index, scenario->starting_profiles.count) ?
            static_cast<scenario_starting_profile const *>(tag_block_get_element_with_size(&scenario->starting_profiles, starting_profile_index, sizeof(scenario_starting_profile))) : NULL;
        if (starting_profile)
        {
            equipment_definition_index = starting_profile->starting_equipment.index;
        }
    }
    else if (absolute_index != _multiplayer_object_selection_unchanged)
    {
        s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
        if (type_list)
        {
            if (absolute_index == _multiplayer_object_selection_random)
            {
                c_weighted_randomizer<long, 2048> randomizer;
                for (long equipment_index = 0; equipment_index < type_list->get_multiplayer_equipment_count(); equipment_index++)
                {
                    s_multiplayer_object_collection_entry const * equipment_entry = type_list->get_multiplayer_equipment(equipment_index);
                    randomizer.set_entry(equipment_index, equipment_entry->weight);
                }
                long random_index = randomizer.get_random_entry("random-equipment-absolute-index");
                s_multiplayer_object_collection_entry const * entry = type_list->get_multiplayer_equipment(random_index);
                equipment_definition_index = game_engine_get_object_definition_index_from_global_object_type_index(entry->object_type_index);
            }
            else if (VALID_INDEX(absolute_index, type_list->get_multiplayer_equipment_count()))
            {
                s_multiplayer_object_collection_entry const * entry = type_list->get_multiplayer_equipment(absolute_index);
                equipment_definition_index = game_engine_get_object_definition_index_from_global_object_type_index(entry->object_type_index);
            }
        }
    }
    return equipment_definition_index;
}

long game_engine_get_multiplayer_vehicle_selection_absolute_index(long name)
{
    long result_index = _multiplayer_object_selection_none;
    switch (name)
    {
    case _multiplayer_object_selection_string_id_invalid:
    case _multiplayer_object_selection_string_id_default:
        result_index = _multiplayer_object_selection_default;
        break;
    case _multiplayer_object_selection_string_id_empty:
    case _multiplayer_object_selection_string_id_unchanged:
        result_index = _multiplayer_object_selection_unchanged;
        break;
    case _multiplayer_object_selection_string_id_random:
        result_index = _multiplayer_object_selection_random;
        break;
    case _multiplayer_object_selection_string_id_none:
        result_index = _multiplayer_object_selection_none;
        break;
    default:
        {
            s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
            if (type_list)
            {
                result_index = type_list->find_multiplayer_vehicle_index_by_name(name);
            }
        }
        break;
    }
    return result_index;
}

long game_engine_get_multiplayer_vehicle_selection_name(long absolute_index)
{
    long selection_name = _multiplayer_object_selection_string_id_none;
    switch (absolute_index)
    {
    case _multiplayer_object_selection_none:
        selection_name = _multiplayer_object_selection_string_id_none;
        break;
    case _multiplayer_object_selection_unchanged:
        selection_name = _multiplayer_object_selection_string_id_unchanged;
        break;
    case _multiplayer_object_selection_default:
        selection_name = _multiplayer_object_selection_string_id_default;
        break;
    case _multiplayer_object_selection_random:
        selection_name = _multiplayer_object_selection_string_id_random;
        break;
    default:
        {
            s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
            if (type_list && VALID_INDEX(absolute_index, type_list->get_multiplayer_vehicle_count()))
            {
                s_multiplayer_object_collection_entry const * entry = type_list->get_multiplayer_vehicle(absolute_index);
                selection_name = type_list->get_multiplayer_object_type(entry->object_type_index)->name;
            }
        }
        break;
    }
    return selection_name;
}

long game_engine_get_multiplayer_vehicle_definition_index(long absolute_index)
{
    long vehicle_definition_index = NONE;
    if (absolute_index == _multiplayer_object_selection_none)
    {
        vehicle_definition_index = NONE;
    }
    else if (absolute_index == _multiplayer_object_selection_default)
    {
        long const starting_profile_index = 0;
        struct scenario const * scenario = global_scenario_get();
        scenario_starting_profile const * starting_profile = VALID_INDEX(starting_profile_index, scenario->starting_profiles.count) ?
            static_cast<scenario_starting_profile const *>(tag_block_get_element_with_size(&scenario->starting_profiles, starting_profile_index, sizeof(scenario_starting_profile))) : NULL;
        if (starting_profile)
        {
            // starting profiles have no vehicle
            vehicle_definition_index = NONE;
        }
    }
    else if (absolute_index != _multiplayer_object_selection_unchanged)
    {
        s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
        if (type_list)
        {
            if (absolute_index == _multiplayer_object_selection_random)
            {
                // random vehicles are not supported
            }
            else if (VALID_INDEX(absolute_index, type_list->get_multiplayer_vehicle_count()))
            {
                s_multiplayer_object_collection_entry const * entry = type_list->get_multiplayer_vehicle(absolute_index);
                vehicle_definition_index = game_engine_get_object_definition_index_from_global_object_type_index(entry->object_type_index);
            }
        }
    }
    return vehicle_definition_index;
}

long game_engine_get_game_object_definition_index(long game_object_index)
{
    long definition_index = NONE;
    if (game_engine_running())
    {
        s_game_globals const * game_globals = scenario_try_and_get_game_globals();
        s_multiplayer_globals_definition const * multiplayer_globals = game_globals ?
            (game_globals->multiplayer_globals.index != NONE ?
                static_cast<s_multiplayer_globals_definition const *>(tag_get(MULTIPLAYER_GLOBALS_DEFINITION_TAG, game_globals->multiplayer_globals.index)) : NULL) : NULL;
        if (multiplayer_globals)
        {
            s_multiplayer_runtime_globals_definition const * runtime_data = static_cast<s_multiplayer_runtime_globals_definition const *>(
                tag_block_get_element_with_size(&multiplayer_globals->runtime, 0, sizeof(s_multiplayer_runtime_globals_definition)));
            switch (game_object_index)
            {
            case _game_engine_game_object_ball:
                definition_index = runtime_data->ball_reference.index;
                break;
            case _game_engine_game_object_flag:
                definition_index = runtime_data->flag_reference.index;
                break;
            case _game_engine_game_object_bomb:
                definition_index = runtime_data->bomb_reference.index;
                break;
            case _game_engine_game_object_influence_area:
                definition_index = runtime_data->influence_area_reference.index;
                break;
            case _game_engine_editor_biped_object:
                definition_index = runtime_data->editor_biped_reference.index;
                break;
            case _game_engine_editor_helper_object:
                definition_index = runtime_data->editor_helper_reference.index;
                break;
            }
            if (definition_index == NONE)
            {
                generate_event(_event_error, "game_engine: game_engine_get_game_object_definition_index() index for game object index #%ld not found!", game_object_index);
            }
        }
    }
    return definition_index;
}

void game_engine_handle_time_messages(long player_index, long new_score)
{
    long score_to_win_round = game_engine_get_score_to_win_round();
    long incident = k_string_id_invalid;
    if (score_to_win_round - new_score == 10)
    {
        incident = game_engine_has_teams() ? _string_id_incident_team_ten_seconds_to_win : _string_id_incident_ten_seconds_to_win;
    }
    if (score_to_win_round - new_score == 30)
    {
        incident = game_engine_has_teams() ? _string_id_incident_team_half_minute_to_win : _string_id_incident_half_minute_to_win;
    }
    if (score_to_win_round - new_score == 60)
    {
        incident = game_engine_has_teams() ? _string_id_incident_team_one_minute_to_win : _string_id_incident_one_minute_to_win;
    }
    if (incident != k_string_id_invalid)
    {
        s_incident_metadata metadata;
        incident_metadata_initialize(&metadata);
        incident_metadata_set_cause_data_from_player(player_index, &metadata);
        submit_incident(incident, metadata);
    }
}

void game_engine_get_scenario_string(long string_id, c_static_wchar_string<256> * text)
{
    long string_list_index = global_scenario_get()->game_engine_strings.index;
    text->clear();
    if (string_list_index != NONE)
    {
        string_list_get_normal_string(string_list_index, string_id, text, NULL);
    }
}

bool game_engine_point_within_disc(real_point3d const * point, real_point3d const * center, float radius, float lower_height, float upper_height)
{
    bool within_disc = false;
    if (distance_squared2d(reinterpret_cast<real_point2d const *>(center), reinterpret_cast<real_point2d const *>(point)) < radius * radius &&
        point->z - center->z < upper_height &&
        center->z - point->z < lower_height)
    {
        within_disc = true;
    }
    return within_disc;
}

long player_get_composite_score(long player_index)
{
    c_game_statborg * statborg = game_engine_get_statborg();
    long player_composite_score = 0;
    if (statborg)
    {
        player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
        if (game_engine_has_teams())
        {
            if (player->team.multiplayer_team_valid())
            {
                player_composite_score = statborg->get_team_stat(player->team.get_multiplayer_team(), _statborg_entry_round_score);
            }
        }
        else
        {
            player_composite_score = statborg->get_player_stat(player_index, _statborg_entry_round_score);
        }
    }
    return player_composite_score;
}

void get_living_or_connecting_team_count(long * out_living_player_index, long * out_living_or_connecting_team_count, long * out_total_team_count)
{
    long living_teams = 0;
    long present_teams = 0;
    long living_team_count = 0;
    long team_count = 0;
    c_data_iterator<player_datum> player_iterator;
    player_iterator.begin(player_data);
    while (player_iterator.next())
    {
        player_datum const * player = player_iterator.get_datum();
        e_multiplayer_team team_index = player->team.get_multiplayer_team();
        if (!player->flags.test(_player_left_game_bit) && VALID_INDEX(team_index, k_network_multiplayer_team_maximum))
        {
            if (!TEST_BIT(present_teams, team_index))
            {
                SET_FLAG(present_teams, team_index, true);
                team_count++;
            }
            if (game_engine_player_is_playing(player_iterator.get_index()) ||
                (!player->flags.test(_player_left_game_bit) && !player->flags.test(_player_active_in_game_bit)))
            {
                *out_living_player_index = player_iterator.get_index();
                if (!TEST_BIT(living_teams, team_index))
                {
                    SET_FLAG(living_teams, team_index, true);
                    living_team_count++;
                }
            }
        }
    }
    if (out_total_team_count)
    {
        *out_total_team_count = team_count;
    }
    if (out_living_or_connecting_team_count)
    {
        *out_living_or_connecting_team_count = living_team_count;
    }
}

/* ---------- private code */
