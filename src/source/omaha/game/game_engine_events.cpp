#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_events.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_events.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine_event_definitions.h"
#include "omaha\game\game_engine_multiplayer_sounds.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\interface\chud\chud_messaging.h"
#include "omaha\interface\user_interface_mapping.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\text_group.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool audience_member_generates_response(long player_index, s_game_engine_event const * event_data);
s_game_engine_event_response_definition * audience_member_find_response(long player_index, s_game_engine_event const * event_data);
void notify_audience_member_of_event(long player_index, s_game_engine_event const * event_data);
s_game_engine_event_response_definition * find_event_response(long player_index, s_game_engine_event const * event_data, long audience);
void player_submit_event_response(long player_index, s_game_engine_event const * event_data, s_game_engine_event_response_definition const * response_definition);
void player_submit_event_response_sounds(s_game_engine_event const * event_data, s_game_engine_event_response_definition const * response_definition);

/* ---------- globals */

bool g_debug_show_game_engine_events_even_with_unparsed_tokens = false;

/* ---------- public code */

void game_engine_event_play(long incident_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata)
{
    s_game_engine_event event_data = { incident_name, suppressed_flags, metadata };
    c_player_in_game_iterator player_iterator;

    player_iterator.begin();
    while (player_iterator.next())
    {
        notify_audience_member_of_event(player_iterator.get_index(), &event_data);
    }
}

bool game_engine_event_would_produce_response(long player_index, long incident_name, s_incident_metadata const & metadata)
{
    s_game_engine_event event_data = { incident_name, t_suppressed_incident_flags(), metadata };
    bool would_produce_response = false;

    if (audience_member_generates_response(player_index, &event_data))
    {
        would_produce_response = true;
    }

    return would_produce_response;
}

/* ---------- private code */

s_game_engine_event_response_definition * audience_member_find_response(long player_index, s_game_engine_event const * event_data)
{
    player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
    s_game_engine_event_response_definition * found_message = NULL;

    assert_tag_debug_untracked_jul_11_2011(163, player_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(164, event_data);

    if (player_index == event_data->metadata.cause_player_index)
    {
        if (!event_data->suppressed_flags.test(_suppressed_incident_cause_player_bit))
        {
            found_message = find_event_response(player_index, event_data, _game_engine_event_audience_cause_player);
        }
        else
        {
            incident_event_with_information(_event_message, "suppressing cause player game engine event", event_data->incident_name, event_data->metadata);
        }
    }

    if (found_message == NULL && player_index == event_data->metadata.effect_player_index)
    {
        if (!event_data->suppressed_flags.test(_suppressed_incident_effect_player_bit))
        {
            found_message = find_event_response(player_index, event_data, _game_engine_event_audience_effect_player);
        }
        else
        {
            incident_event_with_information(_event_message, "suppressing effect player game engine event", event_data->incident_name, event_data->metadata);
        }
    }

    if (found_message == NULL && player->team.get_multiplayer_team() == event_data->metadata.cause_team_index)
    {
        if (!event_data->suppressed_flags.test(_suppressed_incident_cause_team_bit))
        {
            found_message = find_event_response(player_index, event_data, _game_engine_event_audience_cause_team);
        }
        else
        {
            incident_event_with_information(_event_message, "suppressing cause team game engine event", event_data->incident_name, event_data->metadata);
        }
    }

    if (found_message == NULL && player->team.get_multiplayer_team() == event_data->metadata.effect_team_index)
    {
        if (!event_data->suppressed_flags.test(_suppressed_incident_effect_team_bit))
        {
            found_message = find_event_response(player_index, event_data, _game_engine_event_audience_effect_team);
        }
        else
        {
            incident_event_with_information(_event_message, "suppressing effect team game engine event", event_data->incident_name, event_data->metadata);
        }
    }

    if (found_message == NULL)
    {
        found_message = find_event_response(player_index, event_data, _game_engine_event_audience_all);
    }

    return found_message;
}

bool audience_member_generates_response(long player_index, s_game_engine_event const * event_data)
{
    bool generates_response = false;

    assert_tag_debug_untracked_jul_11_2011(226, player_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(227, event_data);

    generates_response = audience_member_find_response(player_index, event_data) != NULL;

    return generates_response;
}

void notify_audience_member_of_event(long player_index, s_game_engine_event const * event_data)
{
    s_game_engine_event_response_definition * found_message = audience_member_find_response(player_index, event_data);

    if (found_message != NULL)
    {
        player_submit_event_response(player_index, event_data, found_message);
    }
}

s_game_engine_event_response_definition * find_event_response(long player_index, s_game_engine_event const * event_data, long audience)
{
    s_game_engine_event_response_definition * found_message = NULL;
    s_game_globals * globals = scenario_get_game_globals();
    s_game_engine_globals_definition * globals_definition = globals->game_engine_globals.index != NONE
        ? static_cast<s_game_engine_globals_definition *>(tag_get(GAME_ENGINE_GLOBALS_DEFINITION_TAG, globals->game_engine_globals.index))
        : NULL;

    if (globals_definition != NULL)
    {
        for (long block_index = 0; block_index < globals_definition->event_responses.count; block_index++)
        {
            s_game_engine_event_response_definition * response = static_cast<s_game_engine_event_response_definition *>(tag_block_get_element_with_size(&globals_definition->event_responses, block_index, sizeof(s_game_engine_event_response_definition)));

            if (response->incident_name == event_data->incident_name && response->audience == audience)
            {
                bool valid = true;

                switch (response->required_input)
                {
                case _game_engine_event_input_cause_player:
                    valid = valid && event_data->metadata.cause_player_index != NONE;
                    break;
                case _game_engine_event_input_cause_team:
                    valid = valid && event_data->metadata.cause_team_index != _multiplayer_team_none;
                    break;
                case _game_engine_event_input_effect_player:
                    valid = valid && event_data->metadata.effect_player_index != NONE;
                    break;
                case _game_engine_event_input_effect_team:
                    valid = valid && event_data->metadata.effect_team_index != _multiplayer_team_none;
                    break;
                }

                if (response->excluded_inputs.test(_game_engine_event_input_cause_player))
                {
                    valid = valid && event_data->metadata.cause_player_index != player_index;
                }

                if (response->excluded_inputs.test(_game_engine_event_input_cause_team))
                {
                    valid = valid && event_data->metadata.cause_team_index != DATUM_GET(player_data, player_datum, player_index)->team.get_multiplayer_team();
                }

                if (response->excluded_inputs.test(_game_engine_event_input_effect_player))
                {
                    valid = valid && event_data->metadata.effect_player_index != player_index;
                }

                if (response->excluded_inputs.test(_game_engine_event_input_effect_team))
                {
                    valid = valid && event_data->metadata.effect_team_index != DATUM_GET(player_data, player_datum, player_index)->team.get_multiplayer_team();
                }

                if (valid)
                {
                    found_message = response;
                    break;
                }
            }
        }
    }

    return found_message;
}

void player_submit_event_response(long player_index, s_game_engine_event const * event_data, s_game_engine_event_response_definition const * response_definition)
{
    s_game_globals * globals = scenario_get_game_globals();
    s_game_engine_globals_definition * globals_definition = globals->game_engine_globals.index != NONE
        ? static_cast<s_game_engine_globals_definition *>(tag_get(GAME_ENGINE_GLOBALS_DEFINITION_TAG, globals->game_engine_globals.index))
        : NULL;
    bool suppress_text = user_interface_get_local_user_window_count() > 1
        && (response_definition->splitscreen_suppression == _game_engine_event_splitscreen_suppression_text
            || response_definition->splitscreen_suppression == _game_engine_event_splitscreen_suppression_text_and_audio);

    if (!suppress_text)
    {
        if (response_definition->display_string != k_string_id_invalid && response_definition->display_string != _string_id_empty_string)
        {
            long const k_buffer_size = 256;
            wchar_t buffer[k_buffer_size];
            c_static_wchar_string<k_buffer_size> list_string;
            bool all_tokens_parsed = false;

            string_list_get_normal_string(globals_definition->multiplayer_text.index, response_definition->display_string, &list_string);
            all_tokens_parsed = build_multiplayer_string(player_index, list_string, &event_data->metadata, k_buffer_size, buffer);

            if (all_tokens_parsed || g_debug_show_game_engine_events_even_with_unparsed_tokens)
            {
                chud_messaging_post(player_index, buffer, response_definition->display_context);
            }
        }

        if (response_definition->primary_string != k_string_id_invalid && response_definition->primary_string != _string_id_empty_string)
        {
            long const k_buffer_size = 256;
            wchar_t buffer[k_buffer_size];
            c_static_wchar_string<k_buffer_size> list_string;
            bool all_tokens_parsed = false;

            string_list_get_normal_string(globals_definition->multiplayer_text.index, response_definition->primary_string, &list_string);
            all_tokens_parsed = build_multiplayer_string(player_index, list_string, &event_data->metadata, k_buffer_size, buffer);

            if (all_tokens_parsed || g_debug_show_game_engine_events_even_with_unparsed_tokens)
            {
                long duration_in_seconds = response_definition->primary_string_duration_in_seconds;

                chud_messaging_post_primary(player_index, buffer, game_seconds_to_ticks_round(static_cast<float>(duration_in_seconds)), _chud_message_context_neutral);
            }
        }
    }

    if (player_mapping_get_first_output_user(player_index) != k_output_user_none)
    {
        player_submit_event_response_sounds(event_data, response_definition);
    }
}

void player_submit_event_response_sounds(s_game_engine_event const * event_data, s_game_engine_event_response_definition const * response_definition)
{
    bool sound_is_announcer = response_definition->default_sound.flags.test(_game_engine_sound_response_announcer_bit);
    long sound_tag_index = response_definition->default_sound.sound.index;
    short delay_in_ticks = 0;

    if (response_definition->announcer_sound_delay_in_seconds != 0.0f)
    {
        delay_in_ticks = static_cast<short>(game_seconds_to_ticks_round(response_definition->announcer_sound_delay_in_seconds));
    }

    if (response_definition->sound_permutations.count > 0)
    {
        float random_value = _real_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 488, 0.0f, 1.0f);
        float total = 0.0f;
        long sound_permutation_index;

        for (sound_permutation_index = 0; sound_permutation_index < response_definition->sound_permutations.count; sound_permutation_index++)
        {
            s_game_engine_event_sound_response_definition * sound_permutation = static_cast<s_game_engine_event_sound_response_definition *>(tag_block_get_element_with_size(&response_definition->sound_permutations, sound_permutation_index, sizeof(s_game_engine_event_sound_response_definition)));

            total += sound_permutation->probability;
            if (total < random_value)
            {
                sound_is_announcer = sound_permutation->flags.test(_game_engine_sound_response_announcer_bit);
                sound_tag_index = sound_permutation->sound.index;
                break;
            }
        }
    }

    bool should_suppress_sound = user_interface_get_local_user_window_count() > 1
        && (response_definition->splitscreen_suppression == _game_engine_event_splitscreen_suppression_audio
            || response_definition->splitscreen_suppression == _game_engine_event_splitscreen_suppression_text_and_audio);

    if (sound_tag_index != NONE && !should_suppress_sound)
    {
        bool interrupt_sounds = response_definition->flags.test(_game_engine_event_flag_0);

        if (game_is_multiplayer())
        {
            interrupt_sounds |= response_definition->flags.test(_game_engine_event_flag_1);
        }

        game_engine_play_multiplayer_sound(sound_tag_index, delay_in_ticks, &event_data->metadata, sound_is_announcer, interrupt_sounds, response_definition);
    }
}
