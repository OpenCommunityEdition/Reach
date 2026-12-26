#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_quality.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_quality.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\chud\chud_simple_messaging.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

static float const k_simulation_quality_message_scale = 1.0f;
static float const k_simulation_quality_message_y = 0.98f;
static float const k_simulation_quality_message_x = 0.0f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long g_simulation_quality_machine_index = NONE;
s_simulation_quality_globals g_simulation_quality_globals;
c_simulation_quality_debug_update_client simulation_quality_debug_update_client_instance;

/* ---------- public code */

void simulation_quality_initialize(void)
{
    simulation_register_debug_update_client(&simulation_quality_debug_update_client_instance, "Simulation Quality");
    memset(&g_simulation_quality_globals, 0, sizeof(g_simulation_quality_globals));
}

void simulation_quality_update(bool is_playback)
{
    if (game_options_valid() && game_is_multiplayer() && game_in_progress() && !game_is_synchronous_networking())
    {
        if (is_playback)
        {
            for (long machine_index = 0; machine_index < k_simulation_quality_machine_count; machine_index++)
            {
                s_replication_scheduler_quality * quality = simulation_quality_get(machine_index);
                if (quality != NULL && saved_film_manager_get_current_tick() > game_tick_rate() * 10)
                {
                    s_simulation_worst_case_quality * worst_quality = &g_simulation_quality_globals.worst_case_quality[machine_index];
                    bool worst_quality_changed = false;
                    if (worst_quality->valid)
                    {
                        if (quality->average_quality < worst_quality->average_quality)
                        {
                            worst_quality_changed = true;
                        }
                    }
                    else
                    {
                        worst_quality_changed = true;
                    }
                    if (worst_quality_changed)
                    {
                        worst_quality->average_quality = quality->average_quality;
                        worst_quality->film_tick = saved_film_manager_get_current_tick();
                    }
                    worst_quality->valid = true;
                }
            }
        }
        if (g_simulation_quality_machine_index != NONE)
        {
            c_static_string<256> message;
            c_chud_simple_messaging_message_parameters parameters;
            s_replication_scheduler_quality * quality = simulation_quality_get(g_simulation_quality_machine_index);
            parameters.x = k_simulation_quality_message_x;
            parameters.y = k_simulation_quality_message_y;
            parameters.scale = k_simulation_quality_message_scale;
            parameters.duration_seconds = 0.0f;
            if (quality != NULL)
            {
                message.print("Q: %0.2f %0.2f %0.2f", quality->last_second_quality, quality->recent_quality, quality->average_quality);
                if (quality->last_second_quality > 0.75f)
                {
                    parameters.color = 0xFF0A960A;
                }
                else if (quality->last_second_quality > 0.5f)
                {
                    parameters.color = 0xFF96960A;
                }
                else
                {
                    parameters.color = 0xFF960A0A;
                }
            }
            else
            {
                message.print("QUAL: UNKNOWN");
            }
            chud_simple_messaging_post(first_output_user(), &message, &parameters);
        }
    }
}

s_replication_scheduler_quality * simulation_quality_get(long machine_index)
{
    s_replication_scheduler_quality * quality = NULL;
    if (g_simulation_quality_globals.current_quality.valid[machine_index])
    {
        quality = &g_simulation_quality_globals.current_quality.quality[machine_index];
    }
    return quality;
}

void simulation_quality_write_worst_case_quality_markers_to_film(void)
{
    if (game_is_distributed() && game_is_authoritative() && saved_film_manager_is_writing())
    {
        for (long machine_index = 0; machine_index < k_simulation_quality_machine_count; machine_index++)
        {
            s_simulation_worst_case_quality * worst_quality = &g_simulation_quality_globals.worst_case_quality[machine_index];
            if (worst_quality->valid)
            {
                long tick_offset = worst_quality->film_tick - saved_film_manager_get_current_tick();
                c_static_string<256> marker_name;
                marker_name.print("rep qual min %.2f for mchn %d", worst_quality->average_quality, machine_index);
                saved_film_manager_insert_marker(tick_offset, &marker_name);
            }
        }
    }
}

void c_simulation_quality_debug_update_client::generate_blob_for_update(unsigned char ** out_blob, long * out_blob_size, bool a3)
{
    bool success = simulation_debug_update_client_allocate(&simulation_quality_debug_update_client_instance, reinterpret_cast<void **>(out_blob), sizeof(g_simulation_quality_globals.current_quality));
    s_simulation_current_quality * current_quality = reinterpret_cast<s_simulation_current_quality *>(*out_blob);
    assert_tag_debug_untracked_jul_11_2011(205, success);
    if (success)
    {
        *out_blob_size = sizeof(g_simulation_quality_globals.current_quality);
        memset(current_quality, 0, sizeof(g_simulation_quality_globals.current_quality));
        for (long machine_index = 0; machine_index < k_simulation_quality_machine_count; machine_index++)
        {
            c_simulation_view * view = simulation_get_remote_view_by_machine_index(machine_index);
            if (view != NULL)
            {
                c_simulation_distributed_view * distributed_view = view->get_distributed_view();
                if (distributed_view != NULL)
                {
                    s_replication_scheduler_quality const * quality = distributed_view->m_replication_scheduler.get_quality();
                    if (quality != NULL)
                    {
                        current_quality->quality[machine_index] = *quality;
                        current_quality->valid[machine_index] = true;
                    }
                    else
                    {
                        generate_event(_event_warning, "networking:simulation:quality: Failed to gather quality from a distributed view.");
                    }
                }
            }
        }
    }
}

void c_simulation_quality_debug_update_client::process_blob_from_update(unsigned char const * blob, long bytes)
{
    assert_tag_debug_untracked_jul_11_2011(248, bytes==sizeof(g_simulation_quality_globals.current_quality));
    memcpy(&g_simulation_quality_globals.current_quality, blob, bytes);
}

void c_simulation_quality_debug_update_client::encode_blob_into_bitstream(c_bitstream * bitstream, unsigned char const * blob, long bytes)
{
    for (long machine_index = 0; machine_index < k_simulation_quality_machine_count; machine_index++)
    {
        s_replication_scheduler_quality const * quality = &g_simulation_quality_globals.current_quality.quality[machine_index];
        bitstream->write_bool("machine-quality-valid", g_simulation_quality_globals.current_quality.valid[machine_index]);
        if (g_simulation_quality_globals.current_quality.valid)
        {
            bitstream->write_quantized_real("machine-current-quality", quality->last_second_quality, 0.0f, 1.0f, 7, false, true);
            bitstream->write_quantized_real("machine-recent-quality", quality->recent_quality, 0.0f, 1.0f, 7, false, true);
            bitstream->write_quantized_real("machine-average-quality", quality->average_quality, 0.0f, 1.0f, 7, false, true);
        }
    }
}

bool c_simulation_quality_debug_update_client::decode_blob_from_bitstream(c_bitstream * bitstream, unsigned char ** out_blob, long * out_blob_size)
{
    bool success = simulation_debug_update_client_allocate(&simulation_quality_debug_update_client_instance, reinterpret_cast<void **>(out_blob), sizeof(g_simulation_quality_globals.current_quality));
    s_simulation_current_quality * current_quality = reinterpret_cast<s_simulation_current_quality *>(*out_blob);
    assert_tag_debug_untracked_jul_11_2011(288, success);
    if (success)
    {
        *out_blob_size = sizeof(g_simulation_quality_globals.current_quality);
        for (long machine_index = 0; machine_index < k_simulation_quality_machine_count; machine_index++)
        {
            s_replication_scheduler_quality * quality = &current_quality->quality[machine_index];
            current_quality->valid[machine_index] = bitstream->read_bool("machine-quality-valid");
            if (g_simulation_quality_globals.current_quality.valid)
            {
                quality->last_second_quality = bitstream->read_quantized_real("machine-current-quality", 0.0f, 1.0f, 7, false, true);
                quality->recent_quality = bitstream->read_quantized_real("machine-recent-quality", 0.0f, 1.0f, 7, false, true);
                quality->average_quality = bitstream->read_quantized_real("machine-average-quality", 0.0f, 1.0f, 7, false, true);
            }
        }
    }
    return true;
}

void c_simulation_quality_debug_update_client::free_blob(unsigned char * blob)
{
    simulation_debug_update_client_free(&simulation_quality_debug_update_client_instance, blob);
}

void c_simulation_quality_debug_update_client::handle_time_discontinuity(void)
{
    memset(&g_simulation_quality_globals.current_quality, 0, sizeof(g_simulation_quality_globals.current_quality));
}

void c_simulation_quality_debug_update_client::initialize_for_new_map(void)
{
    memset(&g_simulation_quality_globals.current_quality, 0, sizeof(g_simulation_quality_globals.current_quality));
}

/* ---------- private code */
