/* ---------- headers */

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\storage\game\network_storage_machine_file_definitions.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\http_stream.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\tag_files\files.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence_lsp.h"

#include <float.h>
#include <string.h>
#include <time.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void reward_persistence_lsp_update_syncing_controller(e_controller_index controller_index);
void write_buffer_to_file(char const * filename, void const * buffer, long buffer_size);

/* ---------- globals */

float const c_controller_retry_state::k_lsp_failure_retry_seconds_min = 10.0f;
float const c_controller_retry_state::k_lsp_failure_retry_seconds_max = 300.0f;
float const c_controller_retry_state::k_lsp_failure_retry_seconds_growth_multiplier_on_failure = 2.0f;

bool g_player_reward_persistence_dump_lsp_upload_blf = false;
long g_player_reward_persistence_lsp_sync_minimum_duration_seconds = 0;
s_reward_persistence_lsp_globals g_reward_persistence_lsp_globals;

/* ---------- public code */

s_reward_persistence_upload_to_lsp_blf_chunk::s_reward_persistence_upload_to_lsp_blf_chunk(void)
{
    header.setup(k_chunk_type, sizeof(s_reward_persistence_upload_to_lsp_blf_chunk), k_version_major, k_version_minor);
}

void reward_persistence_lsp_initialize(void)
{
    s_reward_persistence_lsp_globals * globals = &g_reward_persistence_lsp_globals;
    assert_decomp(!globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 263);
    zero_and_reconstruct(globals);
    globals->initialized = true;
    for (e_controller_index controller_index = first_controller();
         controller_index != k_no_controller;
         controller_index = next_controller(controller_index))
    {
        globals->controller_sync_states[controller_index].downloader.reset();
        globals->controller_retry_states[controller_index].reset();
    }
}

void c_controller_retry_state::reset(void)
{
    m_retry_wait_duration_seconds = k_lsp_failure_retry_seconds_min;
    m_failure_count = 0;
    m_first_attempt_timestamp = network_time_get();
}

unsigned long network_time_get(void)
{
    unsigned long current_time;
    if (network_time_globals.clock_paused)
    {
        current_time = network_time_globals.time;
    }
    else
    {
        current_time = network_time_get_exact();
    }
    return current_time;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void reward_persistence_lsp_dispose(void)
{
    s_reward_persistence_lsp_globals * globals = &g_reward_persistence_lsp_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 283);
    globals->initialized = false;
}

void reward_persistence_lsp_update(void)
{
    s_reward_persistence_lsp_globals * globals = &g_reward_persistence_lsp_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 292);
    if (!globals->reward_state_sync_in_progress_mask.is_clear())
    {
        for (e_controller_index controller_index = first_controller();
             controller_index != k_no_controller;
             controller_index = next_controller(controller_index))
        {
            if (globals->reward_state_sync_in_progress_mask.test(controller_index))
            {
                reward_persistence_lsp_update_syncing_controller(controller_index);
            }
        }
    }
}

void reward_persistence_lsp_start_sync(e_controller_index controller_index, s_lsp_upload_reward_state const * upload_state)
{
    s_reward_persistence_lsp_globals * globals = &g_reward_persistence_lsp_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 315);
    assert_decomp(globals->sync_completed_callback, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 316);
    if (!globals->reward_state_sync_in_progress_mask.test(controller_index) && online_is_connected_to_live())
    {
        bool upload_succeeded = true;
        s_reward_lsp_sync_state & sync_state = globals->controller_sync_states[controller_index];
        zero_and_reconstruct(&sync_state);
        {
            c_network_blf_writer blf_writer(sync_state.upload_blf_buffer, sizeof(sync_state.upload_blf_buffer));
            blf_writer.start();

            {
                s_reward_persistence_upload_to_lsp_blf_chunk * upload_chunk = blf_writer.add_chunk<s_reward_persistence_upload_to_lsp_blf_chunk>();
                if (upload_chunk != NULL)
                {
                    upload_chunk->upload_reward_state = *upload_state;
                }
                else
                {
                    upload_succeeded = false;
                    generate_event(_event_error, "player_rewards:persistence:lsp: Failed to write reward persistence upload chunk to blf.");
                }
            }

            {
                s_challenge_progress_chunk progress_chunk;
                zero_and_reconstruct(&progress_chunk);
                if (challenges_get_controller_progress_chunk(controller_index, &progress_chunk))
                {
                    s_challenge_progress_chunk * blf_progress_chunk = blf_writer.add_chunk<s_challenge_progress_chunk>();
                    if (blf_progress_chunk != NULL)
                    {
                        *blf_progress_chunk = progress_chunk;
                    }
                    else
                    {
                        generate_event(_event_error, "player_rewards:persistence:lsp: Failed to write challenge progress chunk to blf.");
                    }
                }
                else
                {
                    generate_event(_event_message, "player_rewards:persistence:lsp: Challenges system didn't have a challenge progress chunk for us.");
                }
            }

            {
                s_blf_chunk_local_address local_address_chunk;
                zero_and_reconstruct(&local_address_chunk);
                if (transport_secure_address_get(&local_address_chunk.address))
                {
                    s_blf_chunk_local_address * blf_address_chunk = blf_writer.add_chunk<s_blf_chunk_local_address>();
                    if (blf_address_chunk != NULL)
                    {
                        *blf_address_chunk = local_address_chunk;
                    }
                    else
                    {
                        generate_event(_event_error, "player_rewards:persistence:lsp: Failed to write local address chunk to blf.");
                    }
                }
                else
                {
                    generate_event(_event_warning, "player_rewards:persistence:lsp: Failed to get local secure address.");
                }
            }

            sync_state.upload_blf_size = blf_writer.finish();
        }
        if (upload_succeeded)
        {
            sync_state.transfer_start_time = time(NULL);
            sync_state.stage = _reward_lsp_sync_stage_begin_transfer;
            globals->reward_state_sync_in_progress_mask.set(controller_index, true);
        }
    }
}

s_blf_chunk_local_address::s_blf_chunk_local_address(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_local_address), k_version_major, k_version_minor);
    memset(&address, 0, sizeof(address));
}

void reward_persistence_lsp_set_callbacks(
    reward_persistence_lsp_sync_completed_callback sync_completed_callback,
    reward_persistence_lsp_sync_failing_callback sync_failing_callback)
{
    s_reward_persistence_lsp_globals * globals = &g_reward_persistence_lsp_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 430);
    globals->sync_completed_callback = sync_completed_callback;
    globals->sync_failing_callback = sync_failing_callback;
}

void reward_persistence_lsp_reset_controller_state_for_sign_in_change(e_controller_index controller_index)
{
    s_reward_persistence_lsp_globals * globals = &g_reward_persistence_lsp_globals;
    assert_decomp(globals->initialized, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 440);
    if (globals->reward_state_sync_in_progress_mask.test(controller_index))
    {
        s_reward_lsp_sync_state & sync_state = globals->controller_sync_states[controller_index];
        globals->reward_state_sync_in_progress_mask.set(controller_index, false);
        sync_state.downloader.reset();
        zero_and_reconstruct(&globals->controller_retry_states[controller_index]);
        globals->controller_retry_states[controller_index].reset();
        generate_event(_event_warning, "player_rewards:persistence:lsp: Sync in progress cancelled for controller index %d", controller_index);
    }
}

void reward_persistence_lsp_update_syncing_controller(e_controller_index controller_index)
{
    s_reward_persistence_lsp_globals * globals = &g_reward_persistence_lsp_globals;
    s_reward_lsp_sync_state & sync_state = globals->controller_sync_states[controller_index];
    assert_decomp(globals->reward_state_sync_in_progress_mask.test(controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 470);

    switch (sync_state.stage)
    {
    case _reward_lsp_sync_stage_begin_transfer:
        {
            sync_state.downloader.reset();
            c_downloader_url saved;
            online_url_make_user_reward_sync(&saved, controller_get(controller_index)->get_player_xuid(), challenges_would_like_any_new_challenges());
            sync_state.downloader.set_url(&saved);

            c_http_post_source end;
            c_static_string<256> handle;
            handle.print("application/x-%s-reward-sync", version_get_project_name());
            end.set_content_type(handle.get_string());
            end.set_source_as_buffer(reinterpret_cast<char const *>(sync_state.upload_blf_buffer), sync_state.upload_blf_size);
            sync_state.downloader.set_http_post_source(&end);

            generate_event(_event_warning, "player_rewards:persistence:lsp: transfer begun (controller %d)", controller_index);
            if (g_player_reward_persistence_dump_lsp_upload_blf)
            {
                c_static_string<256> selection;
                selection.print("reward_lsp_upload_c%d.blf", controller_index);
                write_buffer_to_file(selection, sync_state.upload_blf_buffer, sync_state.upload_blf_size);
            }

            globals->controller_retry_states[controller_index].notify_start_attempt();
            sync_state.stage = _reward_lsp_sync_stage_waiting_for_response;
        }
        break;

    case _reward_lsp_sync_stage_waiting_for_response:
        {
            bool mask = false;
            bool region = false;
            s_lsp_download_reward_state const * reward_response = NULL;
            s_challenge_state_chunk const * response_data = NULL;
            char const * locality_ptr_data = NULL;
            char const * received_data = NULL;
            long received_size = 0;

            e_download_status pass = sync_state.downloader.get_data(&received_data, &received_size);
            bool entry = true;
            if (pass == _http_download_status_pending)
            {
                entry = false;
            }
            else if (pass == _http_download_status_succeeded)
            {
                if (time(NULL) - sync_state.transfer_start_time >= g_player_reward_persistence_lsp_sync_minimum_duration_seconds)
                {
                    mask = true;
                    if (received_data != NULL)
                    {
                        bool layer = false;
                        if (g_player_reward_persistence_dump_lsp_upload_blf)
                        {
                            c_static_string<256> selection;
                            selection.print("reward_lsp_response_c%d.blf", controller_index);
                            write_buffer_to_file(selection, received_data, received_size);
                        }
                        if (network_blf_verify_start_of_file(received_data, received_size, &layer, NULL))
                        {
                            long global = 0;
                            char const * extent = NULL;
                            if (network_blf_find_chunk(received_data, received_size, layer, 'rpdl', 2, &global, &extent, NULL, NULL, NULL))
                            {
                                if (global == sizeof(s_blf_header) + sizeof(s_lsp_download_reward_state))
                                {
                                    generate_event(_event_message, "player_rewards:persistence:lsp: transfer succeeded with response");
                                    char const * array = extent - sizeof(s_blf_header);
                                    reward_response = reinterpret_cast<s_lsp_download_reward_state const *>(array + sizeof(s_blf_header));
                                    region = true;
                                }
                                else
                                {
                                    generate_event(
                                        _event_error,
                                        "player_rewards:persistence:lsp: transfer succeeded with response, but chunk size was %d bytes and we expected %d bytes",
                                        global,
                                        sizeof(s_blf_header) + sizeof(s_lsp_download_reward_state));
                                }
                            }
                            else
                            {
                                generate_event(
                                    _event_warning,
                                    "player_rewards:persistence:lsp: transfer succeeded, but couldn't find current version rpdl chunk (expected version major %d, version minor %d).",
                                    2,
                                    1);
                            }

                            if (network_blf_find_chunk(received_data, received_size, layer, 'dcha', 3, &global, &extent, NULL, NULL, NULL))
                            {
                                response_data = reinterpret_cast<s_challenge_state_chunk const *>(extent - sizeof(s_blf_header));
                            }

                            if (network_blf_find_chunk(received_data, received_size, layer, 'fulc', 1, &global, &extent, NULL, NULL, NULL))
                            {
                                locality_ptr_data = extent - sizeof(s_blf_header);
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "player_rewards:persistence:lsp: transfer succeeded, but returned buffer isn't a blf file.");
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "player_rewards:persistence:lsp: transfer succeeded, but buffer is null");
                    }
                }
            }
            else
            {
                generate_event(_event_warning, "player_rewards:persistence:lsp: transfer failed [%d]", pass);
                network_banhammer_notify_controller_upload_failure(controller_index, static_cast<e_network_banhammer_upload_failure_type>(2));
                mask = true;
            }

            if (mask)
            {
                if (region)
                {
                    generate_event(_event_warning, "player_rewards:persistence:lsp: Sync completed successfully.");
                    assert_decomp(reward_response, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 707);
                    if (reward_response != NULL)
                    {
                        long global = 0;
                        char const * extent = NULL;
                        s_reward_persistence_upload_to_lsp_blf_chunk const * upload_blf_chunk = NULL;
                        if (network_blf_find_chunk(
                                reinterpret_cast<char const *>(sync_state.upload_blf_buffer),
                                sync_state.upload_blf_size,
                                false,
                                'rpul',
                                3,
                                &global,
                                &extent,
                                NULL,
                                NULL,
                                NULL))
                        {
                            upload_blf_chunk = reinterpret_cast<s_reward_persistence_upload_to_lsp_blf_chunk const *>(extent - sizeof(s_blf_header));
                        }
                        assert_decomp(upload_blf_chunk, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\internal\\player_reward_persistence_lsp.cpp", 734);
                        globals->sync_completed_callback(
                            _lsp_download_completed_result_succeeded,
                            controller_index,
                            &upload_blf_chunk->upload_reward_state,
                            reward_response);
                    }
                    if (response_data != NULL)
                    {
                        challenges_inject_challenge_state(controller_index, response_data);
                    }
                    if (locality_ptr_data != NULL)
                    {
                        network_banhammer_set_machine_locality(reinterpret_cast<s_machine_locality const *>(locality_ptr_data + sizeof(s_blf_header)));
                    }
                    globals->reward_state_sync_in_progress_mask.set(controller_index, false);
                    globals->controller_retry_states[controller_index].notify_success();
                }
                else
                {
                    sync_state.stage = _reward_lsp_sync_stage_waiting_to_retry;
                    sync_state.retry_start_time = time(NULL);
                    generate_event(
                        _event_warning,
                        "player_rewards:persistence:lsp: Sync failed internally, retrying (every %.2f seconds) until timeout (%.2f seconds).",
                        globals->controller_retry_states[controller_index].get_retry_wait_duration_seconds(),
                        globals->controller_retry_states[controller_index].get_current_timeout_seconds() - static_cast<float>(time(NULL) - sync_state.transfer_start_time));
                }
            }
        }
        break;

    case _reward_lsp_sync_stage_waiting_to_retry:
        {
            if (static_cast<float>(time(NULL) - sync_state.retry_start_time)
                > globals->controller_retry_states[controller_index].get_retry_wait_duration_seconds())
            {
                sync_state.stage = _reward_lsp_sync_stage_begin_transfer;
                globals->controller_retry_states[controller_index].notify_failure();
                if (globals->sync_failing_callback != NULL)
                {
                    globals->sync_failing_callback(
                        controller_index,
                        globals->controller_retry_states[controller_index].get_failure_duration_milliseconds());
                }
                generate_event(
                    _event_warning,
                    "player_rewards:persistence:lsp: Internal retry begun (new retry threshold %.2f seconds) (remaining time until timeout now %.2f seconds).",
                    globals->controller_retry_states[controller_index].get_retry_wait_duration_seconds(),
                    globals->controller_retry_states[controller_index].get_current_timeout_seconds() - static_cast<float>(time(NULL) - sync_state.transfer_start_time));
            }
        }
        break;

    default:
        break;
    }

    if (globals->reward_state_sync_in_progress_mask.test(controller_index))
    {
        if (static_cast<float>(time(NULL) - sync_state.transfer_start_time)
            > globals->controller_retry_states[controller_index].get_current_timeout_seconds())
        {
            globals->sync_completed_callback(_lsp_download_completed_result_failed, controller_index, NULL, NULL);
            globals->reward_state_sync_in_progress_mask.set(controller_index, false);
            sync_state.downloader.reset();
            generate_event(
                _event_warning,
                "player_rewards:persistence:lsp: Sync timed out after %d seconds.",
                globals->controller_retry_states[controller_index].get_current_timeout_seconds());
        }
    }
}

void c_controller_retry_state::notify_start_attempt(void)
{
    if (m_failure_count == 0)
    {
        m_first_attempt_timestamp = network_time_get();
    }
}

void c_controller_retry_state::notify_success(void)
{
    reset();
}

void c_controller_retry_state::notify_failure(void)
{
    m_retry_wait_duration_seconds *= k_lsp_failure_retry_seconds_growth_multiplier_on_failure;
    m_retry_wait_duration_seconds = real_pin(
        m_retry_wait_duration_seconds,
        k_lsp_failure_retry_seconds_min,
        k_lsp_failure_retry_seconds_max);
    m_failure_count++;
}

float c_controller_retry_state::get_current_timeout_seconds(void) const
{
    float timeout = FLT_MAX;
    return timeout;
}

float c_controller_retry_state::get_retry_wait_duration_seconds(void) const
{
    return m_retry_wait_duration_seconds;
}

long c_controller_retry_state::get_failure_duration_milliseconds(void) const
{
    long result = 0;
    if (m_failure_count > 0)
    {
        result = network_time_since(m_first_attempt_timestamp);
    }
    return result;
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void write_buffer_to_file(char const * filename, void const * buffer, long buffer_size)
{
    c_debug_output_path output_path;
    unsigned long error = 0;
    s_file_reference file_reference;
    file_reference_create_from_path(&file_reference, output_path.get_path(filename), false);
    if (file_exists(&file_reference))
    {
        file_delete(&file_reference);
    }
    if (file_create(&file_reference) && file_open(&file_reference, _permission_write_bit, &error))
    {
        file_write(&file_reference, buffer_size, buffer);
    }
    file_close(&file_reference);
}
