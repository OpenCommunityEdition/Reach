/* ---------- headers */

#include "omaha\simulation\simulation_debug_globals.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\game.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\main\main_time.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_quality.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\simulation.h"
#include "omaha\units\units.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_debug_globals.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_network_debug_globals_basic_scoreboard_metrics_enabled;
bool g_network_debug_globals_detailed_metrics_enabled;
bool g_network_interface_show_latency_and_framerate_metrics_on_chud;
bool g_network_interface_fake_latency_and_framerate_metrics_on_chud;
bool g_network_debug_globals_latency_and_framerate_metrics_enabled = g_network_interface_show_latency_and_framerate_metrics_on_chud;
__declspec(thread) s_simulation_debug_globals * g_simulation_debug_globals;
t_restricted_allocation_manager<1, NULL, NULL, &__tls_set_g_simulation_debug_globals_allocator> g_simulation_debug_globals_allocator;

/* ---------- public code */

void __tls_set_g_simulation_debug_globals_allocator(void * new_address)
{
    g_simulation_debug_globals = static_cast<s_simulation_debug_globals *>(new_address);
}

void simulation_debug_globals_get_game_network_quality(s_network_game_quality * quality)
{
    memset(quality, 0, sizeof(*quality));
    quality->latency_quality = get_local_latency_quality(&quality->latency);

    c_network_session * session = NULL;
    if (network_life_cycle_in_squad_session(&session) && session->established() && !session->is_host())
    {
        quality->host_framerate = g_simulation_debug_globals->host_framerate_quality;
    }
    quality->local_framerate = get_local_framerate_quality();
}

e_network_rough_quality get_local_framerate_quality(void)
{
    e_network_rough_quality quality = _network_rough_quality_none;
    long framerate = static_cast<long>(main_time_compute_frame_rate_average());
    if (framerate >= 28)
    {
        quality = _network_rough_quality_good;
    }
    else if (framerate >= 24)
    {
        quality = _network_rough_quality_moderate;
    }
    else if (framerate != NONE)
    {
        quality = _network_rough_quality_bad;
    }
    return quality;
}

e_network_rough_quality get_local_latency_quality(long * out_latency)
{
    e_network_rough_quality latency_quality = _network_rough_quality_none;
    c_network_channel_manager * manager = NULL;
    network_life_cycle_get_channel_manager(&manager);
    if (manager != NULL)
    {
        long latency = manager->get_latency_to_simulation_authority();
        if (latency != NONE)
        {
            if (out_latency != NULL)
            {
                if (latency <= 50)
                {
                    *out_latency = 5;
                }
                else if (latency >= 500)
                {
                    *out_latency = 50;
                }
                else
                {
                    *out_latency = latency / 10;
                }
            }
            if (latency < 150)
            {
                latency_quality = _network_rough_quality_good;
            }
            else if (latency < 200)
            {
                latency_quality = _network_rough_quality_moderate;
            }
            else
            {
                latency_quality = _network_rough_quality_bad;
            }
        }
    }
    return latency_quality;
}

s_simulation_player_network_metrics const * simulation_debug_globals_get_player_network_metrics(long absolute_player_index)
{
    return &g_simulation_debug_globals->player_network_metrics[absolute_player_index];
}

s_simulation_player_basic_scoreboard_metrics const * simulation_debug_globals_get_player_basic_scoreboard_metrics(long absolute_player_index)
{
    return &g_simulation_debug_globals->player_basic_scoreboard_metrics[absolute_player_index];
}

void simulation_debug_globals_set_host_framerate_quality(e_network_rough_quality framerate_quality)
{
#line 176
    assert_tag_debug_untracked_jul_11_2011(176, !game_is_authoritative());
    g_simulation_debug_globals->host_framerate_quality = framerate_quality;
}

void simulation_debug_globals_set_player_network_metrics(long absolute_player_index, s_simulation_player_network_metrics const * network_metrics)
{
#line 185
    assert_tag_debug_untracked_jul_11_2011(185, !game_is_authoritative());
    g_simulation_debug_globals->player_network_metrics[absolute_player_index] = *network_metrics;
}

void simulation_debug_globals_set_player_basic_scoreboard_metrics(long absolute_player_index, s_simulation_player_basic_scoreboard_metrics const * scoreboard_metrics)
{
#line 194
    assert_tag_debug_untracked_jul_11_2011(194, !game_is_authoritative());
    g_simulation_debug_globals->player_basic_scoreboard_metrics[absolute_player_index] = *scoreboard_metrics;
}

void simulation_debug_globals_initialize(void)
{
    g_simulation_debug_globals = static_cast<s_simulation_debug_globals *>(
        g_simulation_debug_globals_allocator.reserve_memory("simulation_debug_globals", NULL, sizeof(s_simulation_debug_globals), 0));
#line 207
    assert_tag_debug_untracked_jul_11_2011(207, g_simulation_debug_globals);
}

void simulation_debug_globals_dispose(void)
{
#line 213
    assert_tag_debug_untracked_jul_11_2011(213, g_simulation_debug_globals);
    if (g_simulation_debug_globals != NULL)
    {
        g_simulation_debug_globals_allocator.free_memory();
    }
}

void simulation_debug_globals_initialize_for_new_map(void)
{
    memset(g_simulation_debug_globals, 0, sizeof(s_simulation_debug_globals));
    g_simulation_debug_globals->simulation_object_glue_index = NONE;
    g_simulation_debug_globals->host_framerate_quality = _network_rough_quality_none;
    g_simulation_debug_globals->last_network_metrics_update_time = NONE;
    for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
    {
        g_simulation_debug_globals->player_basic_scoreboard_metrics[absolute_player_index].network_quality = 1.0f;
    }
}

void simulation_debug_globals_dispose_from_old_map(void)
{
    simulation_action_debug_globals_delete();
}

void simulation_debug_globals_update(void)
{
    if (game_in_progress())
    {
        if (game_is_server())
        {
            simulation_debug_globals_update_host_framerate_quality();
            simulation_debug_globals_update_network_metrics();
        }
        else if (game_is_synchronous_networking())
        {
            c_network_session * session;
            if (network_session_interface_get_interactive_session(&session))
            {
                c_network_session_parameters * parameters = session->get_session_parameters();
                if (parameters != NULL && parameters->m_parameters.scoreboard_quality.get_allowed())
                {
                    s_network_session_parameter_scoreboard_quality const * scoreboard_quality = parameters->m_parameters.scoreboard_quality.get();
                    if (scoreboard_quality != NULL)
                    {
                        for (long absolute_player_index = 0; absolute_player_index < k_simulation_debug_globals_player_count; absolute_player_index++)
                        {
                            g_simulation_debug_globals->player_basic_scoreboard_metrics[absolute_player_index].network_quality =
                                scoreboard_quality->peer_quality[absolute_player_index];
                        }
                    }
                }
            }
        }
    }
}

void simulation_debug_globals_update_host_framerate_quality(void)
{
    g_simulation_debug_globals->host_framerate_quality = get_local_framerate_quality();
    if (g_network_debug_globals_latency_and_framerate_metrics_enabled)
    {
        simulation_action_debug_globals_update(
            c_flags<long, unsigned __int64, 64>::make_flag(_simulation_debug_globals_update_host_framerate_bit));
    }
}

void simulation_debug_globals_update_network_metrics(void)
{
    float elapsed = static_cast<float>(network_time_since(g_simulation_debug_globals->last_network_metrics_update_time)) / 1000.0f;
    float period = 1.0f;
    if (simulation_in_progress())
    {
        g_simulation_debug_globals->simulation_started = true;
    }
    if (g_simulation_debug_globals->simulation_started)
    {
        if (g_simulation_debug_globals->last_network_metrics_update_time == NONE || elapsed > period)
        {
            s_network_session_parameter_scoreboard_quality scoreboard_quality;
            scoreboard_quality.initialize();
            c_player_in_game_iterator iterator;
            iterator.begin();
            while (iterator.next())
            {
                long player_index = iterator.get_index();
                long absolute_player_index = player_index & 0xFFFF;
#line 291
                assert_tag_debug_untracked_jul_11_2011(291, VALID_INDEX(absolute_player_index, NUMBEROF(g_simulation_debug_globals->player_network_metrics)));
                simulation_update_player_network_metrics(player_index, &g_simulation_debug_globals->player_network_metrics[absolute_player_index]);
                if (g_network_debug_globals_detailed_metrics_enabled)
                {
                    simulation_action_debug_globals_update(
                        c_flags<long, unsigned __int64, 64>::make_flag(
                            _simulation_debug_globals_update_player_network_metrics_bit + absolute_player_index));
                }
                if (g_network_debug_globals_basic_scoreboard_metrics_enabled)
                {
                    g_simulation_debug_globals->player_basic_scoreboard_metrics[absolute_player_index].network_quality =
                        simulation_rate_player_network_metrics(&g_simulation_debug_globals->player_network_metrics[absolute_player_index]);
                    simulation_action_debug_globals_update(
                        c_flags<long, unsigned __int64, 64>::make_flag(
                            _simulation_debug_globals_update_player_basic_scoreboard_metrics_bit + absolute_player_index));
                    scoreboard_quality.peer_quality[absolute_player_index] =
                        g_simulation_debug_globals->player_basic_scoreboard_metrics[absolute_player_index].network_quality;
                }
            }
            if (game_is_synchronous_networking())
            {
                c_network_session * session;
                if (network_session_interface_get_interactive_session(&session))
                {
                    c_network_session_parameters * parameters = session->get_session_parameters();
                    if (parameters != NULL && parameters->m_parameters.scoreboard_quality.set_allowed())
                    {
                        unsigned char bitstream_buffer[1024];
                        c_bitstream bitstream(bitstream_buffer, sizeof(bitstream_buffer));
                        bitstream.begin_writing(1);
                        scoreboard_quality_encode_function(&bitstream, &scoreboard_quality, sizeof(scoreboard_quality));
                        bitstream.finish_writing(NULL);
#line 343
                        assert_tag_debug_untracked_jul_11_2011(343, !bitstream.error_occurred());
                        bitstream.begin_reading();
                        scoreboard_quality_decode_function(&bitstream, &scoreboard_quality, sizeof(scoreboard_quality));
                        bitstream.finish_reading();
                        parameters->m_parameters.scoreboard_quality.set(&scoreboard_quality);
                    }
                }
            }
            g_simulation_debug_globals->last_network_metrics_update_time = network_time_get();
        }
    }
}

unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

float simulation_rate_player_network_metrics(s_simulation_player_network_metrics const * network_metrics)
{
    float worst_rating = 1.0f;
    s_net_quality_visualization_mode_configuration const * configuration = get_quality_visualization_mode_configuration();
#line 365
    assert_tag_debug_untracked_jul_11_2011(365, network_metrics);
    for (long metric_index = 0; metric_index < k_net_quality_visualization_metric_count; metric_index++)
    {
        float value;
        switch (metric_index)
        {
        case _net_quality_visualization_metric_client_rtt:
            value = static_cast<float>(network_metrics->client_rtt_msec);
            break;
        case _net_quality_visualization_metric_client_packet_rate:
            value = static_cast<float>(network_metrics->client_packet_rate);
            break;
        case _net_quality_visualization_metric_client_bandwidth:
            value = static_cast<float>(network_metrics->client_bandwidth_kbps);
            break;
        case _net_quality_visualization_metric_client_packet_loss:
            value = static_cast<float>(network_metrics->client_packet_loss);
            break;
        case _net_quality_visualization_metric_client_rtt_deviation:
            value = static_cast<float>(network_metrics->client_rtt_deviation_msec);
            break;
        default:
#line 397
            halt_tag_debug_untracked_jul_11_2011(397, "unreachable");
            break;
        }
        s_net_quality_visualization_metric_range const * range = &configuration->metrics[metric_index];
        float rating = real_map_linear_intervals(
            static_cast<float>(range->best_value),
            static_cast<float>(range->worst_value),
            1.0f,
            0.0f,
            value);
        worst_rating = worst_rating > rating ? rating : worst_rating;
    }
    return worst_rating;
}

s_net_quality_visualization_mode_configuration const * get_quality_visualization_mode_configuration(void)
{
    s_sim_sub_06C0 const * config = &get_network_configuration().simulation.sub_06C0;
    s_net_quality_visualization_mode_configuration const * result = &config->distributed;
    if (simulation_is_synchronous())
    {
        result = &config->synchronous;
    }
    return result;
}

void simulation_debug_globals_set_simulation_object_glue_index(long simulation_object_glue_index)
{
    g_simulation_debug_globals->simulation_object_glue_index = simulation_object_glue_index;
}

long simulation_debug_globals_get_simulation_object_glue_index(void)
{
    long result = NONE;
    result = g_simulation_debug_globals->simulation_object_glue_index;
    return result;
}

void simulation_debug_globals_detach_from_simulation(void)
{
    g_simulation_debug_globals->simulation_object_glue_index = NONE;
}

void simulation_debug_globals_promote_to_simulation_authority(void)
{
    if (simulation_debug_globals_get_simulation_object_glue_index() == NONE)
    {
        generate_event(_event_warning, "networking:simulation: debug globals entity does not exist, creating");
        simulation_action_debug_globals_create();
    }
}

void simulation_debug_globals_create_simulation_entity(void)
{
    simulation_action_debug_globals_create();
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
