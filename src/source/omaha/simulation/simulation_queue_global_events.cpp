#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_queue_global_events.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_queue_global_events.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_coop_spawning.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_loadout_utilities.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\hs\hs.h"
#include "omaha\main\main.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario_map_variant_action.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_players.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void simulation_queue_game_global_event_insert_or_send(e_simulation_queue_game_global_event_type game_global_event_type)
{
    if (game_is_playback())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_game_global_event_insert_or_send type %d", game_global_event_type);
    }
    else
    {
        unsigned char encoded_buffer[16384];
        long encoded_size = 0;
        if (!simulation_queue_game_global_event_encode(game_global_event_type, NULL, 0, encoded_buffer, sizeof(encoded_buffer), &encoded_size))
        {
            generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_game_global_event_insert_or_send type %d", game_global_event_type);
        }
        else
        {
            simulation_queue_insert_or_send_encoded_element(_simulation_queue_element_type_game_global_event, encoded_buffer, encoded_size);
        }
    }
}

bool simulation_queue_game_global_event_encode(
    e_simulation_queue_game_global_event_type game_global_event_type,
    unsigned char const * event_data,
    long event_data_bytes,
    unsigned char * encoded_data,
    long encoded_data_size,
    long * out_encoded_size)
{
    bool success = false;
    c_bitstream bitstream(encoded_data, encoded_data_size);
    bitstream.begin_writing(1);
    bitstream.write_integer("game-global-event-type", game_global_event_type, 4);
    bitstream.write_integer("event_data_bytes", event_data_bytes, 32);
    if (event_data_bytes > 0)
    {
        bitstream.write_raw_data("event_data", event_data, 8 * event_data_bytes);
    }
    bitstream.finish_writing(NULL);
    if (!bitstream.error_occurred())
    {
        *out_encoded_size = bitstream.get_space_used_in_bytes();
        success = true;
    }
    return success;
}

void simulation_queue_game_global_event_insert(e_simulation_queue_game_global_event_type game_global_event_type)
{
    assert_tag_debug_untracked_jul_11_2011(191, game_global_event_type != _simulation_queue_game_global_event_type_claim_authority_gameworld);
    simulation_queue_game_global_event_insert_internal(game_global_event_type, NULL, 0);
}

void simulation_queue_game_global_event_insert_internal(
    e_simulation_queue_game_global_event_type game_global_event_type,
    unsigned char const * event_data,
    long event_data_bytes)
{
    if (game_is_playback() || !simulation_get_world()->runs_simulation())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert global event type %d", game_global_event_type);
    }
    else
    {
        unsigned char encoded_buffer[16384];
        long encoded_size = 0;
        if (!simulation_queue_game_global_event_encode(game_global_event_type, event_data, event_data_bytes, encoded_buffer, sizeof(encoded_buffer), &encoded_size))
        {
            generate_event(_event_warning, "networking:simulation:queue: failed to encode global event %d", game_global_event_type);
        }
        else
        {
            c_simulation_queue_element * element = NULL;
            c_simulation_world * world = simulation_get_world();
            world->simulation_queue_allocate(_simulation_queue_element_type_game_global_event, encoded_size, &element);
            if (!element)
            {
                if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
                {
                    generate_event(_event_warning, "networking:simulation:queue: failed to allocate element for game global event %d insertion size %d", game_global_event_type, encoded_size);
                }
                else
                {
                    generate_event(_event_critical, "networking:simulation:queue: failed to allocate element for game global event %d insertion size %d", game_global_event_type, encoded_size);
                }
            }
            else
            {
                memcpy(element->m_data, encoded_buffer, encoded_size);
                assert_tag_debug_untracked_jul_11_2011(145, IN_RANGE_INCLUSIVE(game_global_event_type, 0, BYTE_MAX));
                element->m_user_sort_key0 = (unsigned char)game_global_event_type;
                world->simulation_queue_enqueue(element);
            }
        }
    }
}

void simulation_queue_claim_authority_gameworld_insert(
    s_game_results_game_engine_snapshot const * game_engine_snapshot,
    s_game_statborg_game_results_snapshot const * statborg_snapshot,
    bool game_won)
{
    s_simulation_queue_claim_authority_gameworld_event_data event_data;
    memset(&event_data, 0, sizeof(event_data));
    memcpy(&event_data.game_engine_snapshot, game_engine_snapshot, sizeof(event_data.game_engine_snapshot));
    event_data.statborg_snapshot = *statborg_snapshot;
    event_data.game_won = game_won;
    simulation_queue_game_global_event_insert_internal(
        _simulation_queue_game_global_event_type_claim_authority_gameworld,
        (unsigned char const *)&event_data,
        sizeof(event_data));
}

void simulation_queue_game_global_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(225, element);
    assert_tag_debug_untracked_jul_11_2011(226, element->m_type == _simulation_queue_element_type_game_global_event);

    e_simulation_queue_game_global_event_type game_global_event_type = _simulation_queue_game_global_event_type_none;
    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    unsigned char event_data_buffer[16384];
    void * event_data = event_data_buffer;
    long event_data_bytes = 0;

    bitstream.begin_reading();
    game_global_event_type = (e_simulation_queue_game_global_event_type)bitstream.read_integer("game-global-event-type", 4);
    event_data_bytes = bitstream.read_integer("event_data_bytes", 32);
    if (event_data_bytes > 0)
    {
        bitstream.read_raw_data("event_data", event_data, 8 * event_data_bytes);
    }

    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode game global event");
    }
    else
    {
        switch (game_global_event_type)
        {
        case _simulation_queue_game_global_event_type_claim_authority_gameworld:
        {
            generate_event(_event_message, "networking:simulation:queue:global: claim_authority_gameworld");
            {
                c_simulation_world * world = simulation_get_world();
                s_simulation_queue_claim_authority_gameworld_event_data gameworld_event_data;
                memset(&gameworld_event_data, 0, sizeof(gameworld_event_data));
                assert_tag_debug_untracked_jul_11_2011(259, event_data_bytes == sizeof(gameworld_event_data));
                memcpy(&gameworld_event_data, event_data_buffer, event_data_bytes);
                world->claim_authority_gameworld(&gameworld_event_data.game_engine_snapshot, &gameworld_event_data.statborg_snapshot, gameworld_event_data.game_won);
            }
            break;
        }
        case _simulation_queue_game_global_event_type_game_won:
        {
            generate_event(_event_verbose, "networking:simulation:queue:global: calling game won");
            game_finish();
            break;
        }
        case _simulation_queue_game_global_event_type_revert_map:
        {
            generate_event(_event_message, "networking:simulation:queue:global: calling revert map");
            main_revert_map_user();
            break;
        }
        case _simulation_queue_game_global_event_type_reset_map:
        {
            generate_event(_event_message, "networking:simulation:queue:global: calling reset map");
            main_reset_map();
            break;
        }
        case _simulation_queue_game_global_event_type_save_and_exit:
        {
            if (!simulation_performed_main_save_and_exit_campaign_immediately_this_map())
            {
                generate_event(_event_message, "networking:simulation:queue:global: calling save and exit");
                simulation_set_performed_main_save_and_exit_campaign_immediately_this_map(true);
                main_save_and_exit_campaign_immediately();
            }
            else
            {
                generate_event(_event_message, "networking:simulation:queue:global: redundant call to save and exit");
            }
            break;
        }
        case _simulation_queue_game_global_event_type_reset_complete:
        {
            generate_event(_event_message, "networking:simulation:queue:global: calling simulation_notify_reset_complete()");
            simulation_notify_reset_complete();
            break;
        }
        case _simulation_queue_game_global_event_type_reset_initiate:
        {
            generate_event(_event_message, "networking:simulation:queue:global: calling simulation_notify_reset_initiate()");
            simulation_notify_reset_initiate();
            break;
        }
        case _simulation_queue_game_global_event_type_going_active:
        {
            generate_event(_event_message, "networking:simulation:queue:global: calling simulation_notify_going_active()");
            simulation_notify_going_active();
            break;
        }
        default:
        {
            generate_event(_event_error, "networking:simulation:queue:global_events: unknown game global event type %d", game_global_event_type);
            break;
        }
        }
    }

    bitstream.finish_reading();
}

bool simulation_queue_game_global_event_requires_cutoff(c_simulation_queue_element const * element)
{
    bool requires_cutoff = false;
    assert_tag_debug_untracked_jul_11_2011(324, element);

    e_simulation_queue_game_global_event_type game_global_event_type = (e_simulation_queue_game_global_event_type)element->m_user_sort_key0;
    switch (game_global_event_type)
    {
    case _simulation_queue_game_global_event_type_revert_map:
    case _simulation_queue_game_global_event_type_reset_map:
    case _simulation_queue_game_global_event_type_save_and_exit:
        requires_cutoff = true;
        break;
    }

    return requires_cutoff;
}

bool simulation_queue_game_global_event_cannot_be_reordered(c_simulation_queue_element const * element)
{
    bool cannot_be_reordered = false;
    assert_tag_debug_untracked_jul_11_2011(346, element);

    e_simulation_queue_game_global_event_type game_global_event_type = (e_simulation_queue_game_global_event_type)element->m_user_sort_key0;
    switch (game_global_event_type)
    {
    case _simulation_queue_game_global_event_type_claim_authority_gameworld:
    case _simulation_queue_game_global_event_type_game_won:
    case _simulation_queue_game_global_event_type_reset_complete:
    case _simulation_queue_game_global_event_type_reset_initiate:
    case _simulation_queue_game_global_event_type_going_active:
        cannot_be_reordered = true;
        break;
    case _simulation_queue_game_global_event_type_revert_map:
    case _simulation_queue_game_global_event_type_reset_map:
    case _simulation_queue_game_global_event_type_save_and_exit:
        break;
    }

    if (simulation_queue_game_global_event_requires_cutoff(element))
    {
        cannot_be_reordered = true;
    }

    return cannot_be_reordered;
}

void simulation_queue_game_global_bookkeeping_event_insert(e_simulation_queue_game_global_bookkeeping_event_type bookkeeping_event_type)
{
    if (game_is_playback() || !simulation_get_world()->runs_simulation())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_game_global_bookkeeping_event_insert type %d", bookkeeping_event_type);
    }
    else
    {
        unsigned char encoded_buffer[16384];
        long encoded_data_size = 0;
        c_bitstream bitstream(encoded_buffer, sizeof(encoded_buffer));
        bitstream.begin_writing(1);
        bitstream.write_integer("game-global-bookkeeping-event-type", bookkeeping_event_type, 1);
        bitstream.finish_writing(NULL);
        encoded_data_size = bitstream.get_space_used_in_bytes();
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue failed to insert game global bookkeeping event type %d", bookkeeping_event_type);
        }
        else
        {
            c_simulation_queue_element * element = NULL;
            c_simulation_world * world = simulation_get_world();
            world->simulation_queue_allocate(_simulation_queue_element_type_game_global_bookkeeping_event, encoded_data_size, &element);
            if (!element)
            {
                if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
                {
                    generate_event(_event_warning, "networking:simulation:queue: failed to allocate element for game global bookkkeeping event %d insertion size %d", bookkeeping_event_type, encoded_data_size);
                }
                else
                {
                    generate_event(_event_critical, "networking:simulation:queue: failed to allocate element for game global bookkkeeping event %d insertion size %d", bookkeeping_event_type, encoded_data_size);
                }
            }
            else
            {
                memcpy(element->m_data, encoded_buffer, encoded_data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}

void simulation_queue_game_global_bookkeeping_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(432, element);
    assert_tag_debug_untracked_jul_11_2011(433, element->m_type == _simulation_queue_element_type_game_global_bookkeeping_event);

    e_simulation_queue_game_global_bookkeeping_event_type event_type = (e_simulation_queue_game_global_bookkeeping_event_type)NONE;
    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    bitstream.begin_reading();
    event_type = (e_simulation_queue_game_global_bookkeeping_event_type)bitstream.read_integer("game-global-bookkeeping-event-type", 1);
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode game global bookkeeping event");
    }
    else
    {
        switch (event_type)
        {
        case _simulation_queue_game_global_bookkeeping_event_type_distributed_server:
        {
            generate_event(_event_message, "networking:simulation:queue:bookkeeping: setting game simulation to dist. server");
            game_simulation_set(_game_simulation_distributed_server);
            break;
        }
        case _simulation_queue_game_global_bookkeeping_event_type_distributed_client:
        {
            generate_event(_event_message, "networking:simulation:queue:bookkeeping: setting game simulation to dist. client");
            game_simulation_set(_game_simulation_distributed_client);
            break;
        }
        default:
        {
            generate_event(_event_critical, "networking:simulation:queue:bookkeeping: unknown game global bookkeeping event type %d", event_type);
            break;
        }
        }
    }

    bitstream.finish_reading();
}

void simulation_queue_player_event_insert(s_simulation_queue_player_event_data const * event_data)
{
    assert_tag_debug_untracked_jul_11_2011(516, event_data);
    assert_tag_debug_untracked_jul_11_2011(517, event_data->absolute_player_index != NONE);

    if (game_is_playback() || !simulation_get_world()->runs_simulation())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_player_event_insert type %d/%d", event_data->event_type, event_data->absolute_player_index);
    }
    else
    {
        unsigned char buffer[128];
        long encoded_size = 0;
        if (encode_player_event(event_data, buffer, &encoded_size))
        {
            simulation_queue_insert_encoded_element(_simulation_queue_element_type_player_event, buffer, encoded_size);
        }
    }
}

bool encode_player_event(
    s_simulation_queue_player_event_data const * event_data,
    unsigned char * const encoded_data,
    long * out_encoded_size)
{
    bool success = false;
    c_bitstream bitstream(encoded_data, 4);
    bitstream.begin_writing(1);
    bitstream.write_integer("player-event-type", event_data->event_type, 2);
    bitstream.write_integer("player-index", event_data->absolute_player_index, 4);

    switch (event_data->event_type)
    {
    case _simulation_queue_player_event_type_set_activation:
        bitstream.write_bool("active", event_data->active);
        break;
    case _simulation_queue_player_event_type_betrayal_boot:
        bitstream.write_index<k_maximum_players>("boot_target_absolute_player_index", event_data->boot_target_absolute_player_index);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(491, "unreachable");
        break;
    }

    bitstream.finish_writing(NULL);
    *out_encoded_size = bitstream.get_space_used_in_bytes();
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to insert player event type %d", event_data->event_type);
    }
    else
    {
        success = true;
    }
    return success;
}

void simulation_queue_player_event_insert_or_send(s_simulation_queue_player_event_data const * event_data)
{
    assert_tag_debug_untracked_jul_11_2011(544, event_data);
    assert_tag_debug_untracked_jul_11_2011(545, event_data->absolute_player_index != NONE);

    if (game_is_playback())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_player_event_insert type %d/%d", event_data->event_type, event_data->absolute_player_index);
    }
    else
    {
        unsigned char buffer[128];
        long encoded_size = 0;
        if (encode_player_event(event_data, buffer, &encoded_size))
        {
            simulation_queue_insert_or_send_encoded_element(_simulation_queue_element_type_player_event, buffer, encoded_size);
        }
    }
}

void simulation_queue_player_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(569, element);
    assert_tag_debug_untracked_jul_11_2011(570, element->m_type == _simulation_queue_element_type_player_event);

    e_simulation_queue_player_event_type event_type = (e_simulation_queue_player_event_type)NONE;
    long player_index = NONE;
    c_bitstream stream(static_cast<unsigned char *>(element->m_data), element->m_data_size);

    stream.begin_reading();
    event_type = (e_simulation_queue_player_event_type)stream.read_integer("player-event-type", 2);
    player_index = stream.read_integer("player-index", 4);
    player_index = player_index_from_absolute_player_index(player_index);

    if (stream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode player event");
    }
    else
    {
        switch (event_type)
        {
        case _simulation_queue_player_event_type_set_activation:
        {
            bool active = stream.read_bool("active");
            simulation_queue_player_event_apply_set_activation(player_index, active);
            break;
        }
        case _simulation_queue_player_event_type_betrayal_boot:
        {
            long boot_target_absolute_player_index = stream.read_index<k_maximum_players>("boot_target_absolute_player_index");
            simulation_queue_player_event_apply_betrayal_boot(player_index, boot_target_absolute_player_index);
            break;
        }
        default:
            halt_tag_debug_untracked_jul_11_2011(605, "unreachable");
            break;
        }
    }

    stream.finish_reading();
}

void simulation_queue_player_update_insert(simulation_player_update const * player_update)
{
    assert_tag_debug_untracked_jul_11_2011(618, player_update);

    if (game_is_playback() || !simulation_get_world()->runs_simulation())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_player_update_insert");
    }
    else
    {
        unsigned char buffer[1024];
        long encoded_data_size = 0;
        c_bitstream bitstream(buffer, sizeof(buffer));
        bitstream.begin_writing(1);
        simulation_player_update_encode(&bitstream, player_update);
        bitstream.finish_writing(NULL);
        encoded_data_size = bitstream.get_space_used_in_bytes();
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue: failed to insert player update");
        }
        else
        {
            c_simulation_queue_element * element = NULL;
            c_simulation_world * world = simulation_get_world();
            world->simulation_queue_allocate(_simulation_queue_element_type_player_update, encoded_data_size, &element);
            if (!element)
            {
                if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
                {
                    generate_event(_event_warning, "networking:simulation:queue: failed to allocate element for player update insertion %d", encoded_data_size);
                }
                else
                {
                    generate_event(_event_critical, "networking:simulation:queue: failed to allocate element for player update insertion %d", encoded_data_size);
                }
            }
            else
            {
                memcpy(element->m_data, buffer, encoded_data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}

void simulation_queue_player_update_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(674, element);
    assert_tag_debug_untracked_jul_11_2011(675, element->m_type == _simulation_queue_element_type_player_update);

    simulation_player_update update_data = { 0 };
    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    bitstream.begin_reading();
    simulation_player_update_decode(&bitstream, &update_data);
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode player update");
    }
    else if (!simulation_players_apply_update(&update_data))
    {
        generate_event(_event_error, "networking:simulation:player_update_apply: failed to apply player update");
    }

    bitstream.finish_reading();
}

void simulation_queue_sandbox_event_insert(c_sandbox_action const * event_data)
{
    assert_tag_debug_untracked_jul_11_2011(702, event_data);

    if (game_is_playback() || !simulation_get_world()->runs_simulation())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_sandbox_event_insert");
    }
    else
    {
        unsigned char encoded_buffer[128];
        long encoded_data_size = 0;
        c_bitstream bitstream(encoded_buffer, sizeof(encoded_buffer));
        bitstream.begin_writing(1);
        long object_index = event_data->extract_object_index();
        bitstream.write_raw_data("object-index", &object_index, 32);
        event_data->encode(&bitstream);
        bitstream.finish_writing(NULL);
        encoded_data_size = bitstream.get_space_used_in_bytes();
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue: failed to insert sandbox event");
        }
        else
        {
            c_simulation_queue_element * element = NULL;
            c_simulation_world * world = simulation_get_world();
            world->simulation_queue_allocate(_simulation_queue_element_type_sandbox_event, encoded_data_size, &element);
            if (!element)
            {
                if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
                {
                    generate_event(_event_warning, "networking:simulation:queue: failed to allocate element for sandbox event insertion %d", encoded_data_size);
                }
                else
                {
                    generate_event(_event_critical, "networking:simulation:queue: failed to allocate element for sandbox event insertion %d", encoded_data_size);
                }
            }
            else
            {
                memcpy(element->m_data, encoded_buffer, encoded_data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}

void simulation_queue_sandbox_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(763, element);
    assert_tag_debug_untracked_jul_11_2011(764, element->m_type == _simulation_queue_element_type_sandbox_event);

    c_sandbox_action action;
    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    bitstream.begin_reading();

    long sandbox_object_index;
    memset(&action, 0, sizeof(action));
    bitstream.read_raw_data("object-index", &sandbox_object_index, 32);
    action.decode(&bitstream);

    if (object_try_and_get_and_verify_type(sandbox_object_index, 0xFFFFFFFF) != NULL || sandbox_object_index == NONE)
    {
        action.replace_object_index(sandbox_object_index);
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue: failed to decode sandbox event");
        }
        else
        {
            action.apply_to_world();
        }
    }
    else
    {
        generate_event(_event_warning, "networking:simulation:queue: forced to discard sandbox event due to object index no longer matching an object (0x%x)", sandbox_object_index);
    }

    bitstream.finish_reading();
}

void simulation_queue_object_glue_delete_insert(s_simulation_queue_object_glue_clear_data const * object_glue_clear_data)
{
    assert_tag_debug_untracked_jul_11_2011(806, object_glue_clear_data);

    if (game_is_playback() || !simulation_get_world()->runs_simulation())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_object_glue_delete_insert");
    }
    else
    {
        unsigned char buffer[1024];
        long encoded_data_size = 0;
        c_bitstream bitstream(buffer, sizeof(buffer));
        bitstream.begin_writing(1);
        bitstream.write_big_flags("clear-data", &object_glue_clear_data->clear_flags);
        bitstream.finish_writing(NULL);
        encoded_data_size = bitstream.get_space_used_in_bytes();
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue: failed to insert object_glue clear");
        }
        else
        {
            c_simulation_queue_element * element = NULL;
            c_simulation_world * world = simulation_get_world();
            world->simulation_queue_allocate(_simulation_queue_element_type_object_glue_delete, encoded_data_size, &element);
            if (!element)
            {
                if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
                {
                    generate_event(_event_warning, "networking:simulation:queue: failed to allocate element for object_glue clear insertion %d", encoded_data_size);
                }
                else
                {
                    generate_event(_event_critical, "networking:simulation:queue: failed to allocate element for object_glue clear insertion %d", encoded_data_size);
                }
            }
            else
            {
                memcpy(element->m_data, buffer, encoded_data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}

void simulation_queue_object_glue_delete_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(862, element);
    assert_tag_debug_untracked_jul_11_2011(863, element->m_type == _simulation_queue_element_type_object_glue_delete);

    s_simulation_queue_object_glue_clear_data clear_data;
    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    clear_data.clear_flags.clear();
    bitstream.begin_reading();
    bitstream.read_big_flags("clear-data", &clear_data.clear_flags);
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode object_glue clear");
    }
    else
    {
        simulation_object_glue_clear_by_flags(&clear_data);
    }

    bitstream.finish_reading();
}

void simulation_queue_script_event_insert_or_send(s_simulation_queue_script_event_data const * event_data)
{
    if (game_is_playback())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_script_event_insert");
    }
    else
    {
        unsigned char buffer[1024];
        long encoded_size = 0;
        c_bitstream bitstream(buffer, sizeof(buffer));
        bitstream.begin_writing(1);
        bitstream.write_raw_data("temp", event_data, 8 * sizeof(*event_data));
        bitstream.finish_writing(NULL);
        encoded_size = bitstream.get_space_used_in_bytes();
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue: failed to insert script event");
        }
        else
        {
            bool send = false;
            if (send)
            {
                c_simulation_world * world = simulation_get_world();
                world->simulation_queue_dispatch_queue_element_message(_simulation_queue_element_type_script, buffer, encoded_size);
            }
            else
            {
                simulation_queue_script_event_insert(buffer, encoded_size);
            }
        }
    }
}

void simulation_queue_script_event_insert(unsigned char * encoded_data, long encoded_size)
{
    c_simulation_queue_element * element = NULL;
    c_simulation_world * world = simulation_get_world();
    world->simulation_queue_allocate(_simulation_queue_element_type_script, encoded_size, &element);
    if (!element)
    {
        if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
        {
            generate_event(_event_warning, "networking:simulation:queue: failed to allocate element for script %d", encoded_size);
        }
        else
        {
            generate_event(_event_critical, "networking:simulation:queue: failed to allocate element for script %d", encoded_size);
        }
        return;
    }

    memcpy(element->m_data, encoded_data, encoded_size);
    world->simulation_queue_enqueue(element);
}

void simulation_queue_script_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(1083, element);
    assert_tag_debug_untracked_jul_11_2011(1084, element->m_type == _simulation_queue_element_type_script);

    s_simulation_queue_script_event_data decoded_event_data;
    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    bitstream.begin_reading();
    bitstream.read_raw_data("temp", &decoded_event_data, 8 * sizeof(decoded_event_data));
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode script event");
    }
    else
    {
        if (game_is_playback())
        {
            output_message("Running script call that was recorded during live game: \"%s\" from \"%s\"", decoded_event_data.expression.get_string(), decoded_event_data.file_name.get_string());
        }
        hs_set_executing_determinized_script(true);
        hs_compile_and_evaluate_no_networking(decoded_event_data.event_level, decoded_event_data.file_name, decoded_event_data.expression, true);
        hs_set_executing_determinized_script(false);
    }

    bitstream.finish_reading();
}

void simulation_queue_coop_spawn_event_insert_or_send(s_simulation_queue_coop_spawn_event_data const * event_data)
{
    if (game_is_playback())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_coop_spawn_event_insert");
    }
    else
    {
        unsigned char buffer[1024];
        long encoded_size = 0;
        c_bitstream bitstream(buffer, sizeof(buffer));
        bitstream.begin_writing(1);
        bitstream.write_raw_data("coop-spawn-event", event_data, 8 * sizeof(*event_data));
        bitstream.finish_writing(NULL);
        encoded_size = bitstream.get_space_used_in_bytes();
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue: failed to insert coop spawn event");
        }
        else
        {
            simulation_queue_insert_or_send_encoded_element(_simulation_queue_element_type_coop_spawn_request, buffer, encoded_size);
        }
    }
}

void simulation_queue_coop_spawn_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(1152, element);
    assert_tag_debug_untracked_jul_11_2011(1153, element->m_type == _simulation_queue_element_type_coop_spawn_request);

    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    s_simulation_queue_coop_spawn_event_data decoded_event_data;

    bitstream.begin_reading();
    bitstream.read_raw_data("coop-spawn-event", &decoded_event_data, 8 * sizeof(decoded_event_data));
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode coop spawn event");
    }
    else
    {
        player_datum * client_player = (player_datum *)datum_try_and_get_absolute(player_data, decoded_event_data.absolute_player_index);
        if (!client_player)
        {
            generate_event(_event_error, "networking:simulation:queue: got request for coop spawn for an invalid absolute player index.");
        }
        else
        {
            generate_event(_event_status, "networking:simulation:queue: injected desired co-op respawn transform for player from simulation queue.");
            client_player->desired_respawn_position = decoded_event_data.desired_respawn_position;
            client_player->desired_respawn_facing = decoded_event_data.desired_respawn_facing;
            client_player->respawn_target_player_index = (decoded_event_data.respawn_target_absolute_player_index == NONE) ? NONE : player_index_from_absolute_player_index(decoded_event_data.respawn_target_absolute_player_index);
            if (!decoded_event_data.force_respawn && !client_player->flags.test(_player_flag_3))
            {
                c_coop_spawning::player_changed_respawn_target(player_index_from_absolute_player_index(decoded_event_data.absolute_player_index));
            }
            else if (decoded_event_data.force_respawn && client_player->m_unknown_2A0 == 0 && client_player->m_unknown_28C == 0)
            {
                client_player->m_unknown_2A8 = false;
            }
            client_player->has_desired_respawn_transform = true;
        }
    }

    bitstream.finish_reading();
}

void simulation_queue_player_loadout_event_insert_or_send(s_simulation_queue_player_loadout_event_data const * event_data)
{
    if (game_is_playback())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_player_loadout_event_insert");
    }
    else
    {
        unsigned char buffer[1024];
        long encoded_size = 0;
        c_bitstream bitstream(buffer, sizeof(buffer));
        bitstream.begin_writing(1);
        bitstream.write_raw_data("player-loadout-event", event_data, 8 * sizeof(*event_data));
        bitstream.finish_writing(NULL);
        encoded_size = bitstream.get_space_used_in_bytes();
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue: failed to insert player loadout event");
        }
        else
        {
            simulation_queue_insert_or_send_encoded_element(_simulation_queue_element_type_player_loadout_request, buffer, encoded_size);
        }
    }
}

void simulation_queue_player_loadout_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(1234, element);
    assert_tag_debug_untracked_jul_11_2011(1235, element->m_type == _simulation_queue_element_type_player_loadout_request);

    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    s_simulation_queue_player_loadout_event_data decoded_event_data;

    bitstream.begin_reading();
    bitstream.read_raw_data("player-loadout-event", &decoded_event_data, 8 * sizeof(decoded_event_data));
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode player loadout event");
    }
    else
    {
        player_datum * client_player = (player_datum *)datum_try_and_get_absolute(player_data, decoded_event_data.absolute_player_index);
        if (!client_player)
        {
            generate_event(_event_error, "networking:simulation:queue: got player loadout request for an invalid absolute player index.");
        }
        else
        {
            generate_event(_event_status, "networking:simulation:queue: injected player loadout selection (%i) for player %i from simulation queue.", decoded_event_data.loadout_index, decoded_event_data.absolute_player_index);
            player_set_loadout_index(player_index_from_absolute_player_index(decoded_event_data.absolute_player_index), decoded_event_data.loadout_index);
        }
    }

    bitstream.finish_reading();
}

void simulation_queue_synchronous_migration_event_insert(s_simulation_queue_synchronous_migration_event_data const * event_data)
{
    assert_tag_debug_untracked_jul_11_2011(1274, event_data);

    if (game_is_playback() || !simulation_get_world()->runs_simulation())
    {
        generate_event(_event_warning, "networking:simulation:queue: not allowed to insert simulation_queue_synchronous_migration_event_insert");
    }
    else
    {
        unsigned char temp_buffer[1024];
        long size = 0;
        c_bitstream bitstream(temp_buffer, sizeof(temp_buffer));
        bitstream.begin_writing(1);
        bitstream.write_raw_data("host-machine-id", event_data, 8 * sizeof(*event_data));
        bitstream.finish_writing(NULL);
        size = bitstream.get_space_used_in_bytes();
        if (bitstream.error_occurred())
        {
            generate_event(_event_error, "networking:simulation:queue: failed to insert simulation_queue_synchronous_migration_event_insert");
        }
        else
        {
            c_simulation_queue_element * element = NULL;
            c_simulation_world * world = simulation_get_world();
            world->simulation_queue_allocate(_simulation_queue_element_type_synchronous_migration, size, &element);
            if (!element)
            {
                if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
                {
                    generate_event(_event_warning, "networking:simulation:queue: failed to allocate element for simulation_queue_synchronous_migration_event_insert %d", size);
                }
                else
                {
                    generate_event(_event_critical, "networking:simulation:queue: failed to allocate element for simulation_queue_synchronous_migration_event_insert %d", size);
                }
            }
            else
            {
                memcpy(element->m_data, temp_buffer, size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}

void simulation_queue_synchronous_migration_event_apply(c_simulation_queue_element const * element)
{
    assert_tag_debug_untracked_jul_11_2011(1330, element);
    assert_tag_debug_untracked_jul_11_2011(1331, element->m_type == _simulation_queue_element_type_synchronous_migration);

    c_bitstream bitstream(static_cast<unsigned char *>(element->m_data), element->m_data_size);
    s_simulation_queue_synchronous_migration_event_data decoded_event_data;

    bitstream.begin_reading();
    bitstream.read_raw_data("host-machine-id", &decoded_event_data, 8 * sizeof(decoded_event_data));
    if (bitstream.error_occurred())
    {
        generate_event(_event_error, "networking:simulation:queue: failed to decode simulation_queue_synchronous_migration_event_apply");
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1344, game_options_get()->machines.local_machine_exists);
        if (memcmp(&game_options_get()->machines.local_machine_identifier, &decoded_event_data.host_machine_id, sizeof(decoded_event_data.host_machine_id)) == 0)
        {
            generate_event(_event_message, "networking: setting game simulation to sync server");
            game_simulation_set(_game_simulation_synchronous_server);
        }
        else
        {
            generate_event(_event_message, "networking: setting game simulation to sync client");
            game_simulation_set(_game_simulation_synchronous_client);
        }
    }

    bitstream.finish_reading();
}

void simulation_queue_player_event_apply_set_activation(long player_index, bool active)
{
    player_datum * player = (player_datum *)datum_get(player_data, player_index);
    if (player->flags.test(_player_active_in_game_bit) != active)
    {
        player->flags.set(_player_active_in_game_bit, active);
        if (active)
        {
            game_engine_player_activated(player_index);
        }
        simulation_action_game_engine_player_update((short)player_index, c_flags<long, unsigned __int64, 64>::make_flag(22));
    }
}

void simulation_queue_player_event_apply_betrayal_boot(long player_index, long boot_target_player_index)
{
    game_engine_boot_player_safe(boot_target_player_index, DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index));
}

void simulation_queue_insert_encoded_element(e_simulation_queue_element_type element_type, unsigned char * encoded_data, long encoded_size)
{
    c_simulation_queue_element * element = NULL;
    c_simulation_world * world = simulation_get_world();
    world->simulation_queue_allocate(element_type, encoded_size, &element);
    if (!element)
    {
        if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
        {
            generate_event(_event_warning, "networking:simulation:queue: failed to allocate element for %d (%d)", element_type, encoded_size);
        }
        else
        {
            generate_event(_event_critical, "networking:simulation:queue: failed to allocate element for %d (%d)", element_type, encoded_size);
        }
        return;
    }

    memcpy(element->m_data, encoded_data, encoded_size);
    world->simulation_queue_enqueue(element);
}

void simulation_queue_insert_or_send_encoded_element(e_simulation_queue_element_type element_type, unsigned char * encoded_data, long encoded_size)
{
    bool send = false;
    assert_tag_debug_untracked_jul_11_2011(1452, !game_is_distributed());
    if (simulation_get_world()->runs_simulation())
    {
    }
    else
    {
        send = true;
    }
    if (send)
    {
        c_simulation_world * world = simulation_get_world();
        world->simulation_queue_dispatch_queue_element_message(element_type, encoded_data, encoded_size);
    }
    else
    {
        simulation_queue_insert_encoded_element(element_type, encoded_data, encoded_size);
    }
}
