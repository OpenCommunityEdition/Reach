/* ---------- headers */

#include "omaha\networking\network_globals.h"

#include <stdio.h>
#include <string.h>

#include "baselib\system_time_xenon.h"
#include "baselib\thread_execution_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\upload_debug.h"
#include "omaha\data_mining\data_mine_management.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\main\console.h"
#include "omaha\main\main_block_detection.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\multithreading\threads.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\delivery\network_connection.h"
#include "omaha\networking\delivery\network_link.h"
#include "omaha\networking\logic\logic_qos_reply_manager.h"
#include "omaha\networking\logic\logic_session_tracker.h"
#include "omaha\networking\logic\network_active_roster.h"
#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "omaha\networking\logic\network_arbitration.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_broadcast_search.h"
#include "omaha\networking\logic\network_friends.h"
#include "omaha\networking\logic\network_friends_leaderboard.h"
#include "omaha\networking\logic\network_join.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\networking\logic\network_lsp_leaderboard.h"
#include "omaha\networking\logic\network_lsp_presence.h"
#include "omaha\networking\logic\network_party.h"
#include "omaha\networking\logic\network_presence.h"
#include "omaha\networking\logic\network_search.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\logic\network_session_parameter_interface.h"
#include "omaha\networking\logic\network_user_messaging.h"
#include "omaha\networking\logic\storage\network_http_request_queue.h"
#include "omaha\networking\logic\storage\network_storage_cache.h"
#include "omaha\networking\logic\storage\network_storage_files.h"
#include "omaha\networking\logic\storage\network_storage_manifest.h"
#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\messages\network_message_handler.h"
#include "omaha\networking\messages\network_message_queue.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\messages\network_messages_connect.h"
#include "omaha\networking\messages\network_messages_out_of_band.h"
#include "omaha\networking\messages\network_messages_session_membership.h"
#include "omaha\networking\messages\network_messages_session_parameters.h"
#include "omaha\networking\messages\network_messages_session_protocol.h"
#include "omaha\networking\messages\network_messages_simulation.h"
#include "omaha\networking\messages\network_messages_simulation_distributed.h"
#include "omaha\networking\messages\network_messages_simulation_synchronous.h"
#include "omaha\networking\messages\network_messages_test.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\network_statistics.h"
#include "omaha\networking\network_team_picker.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\network_utilities.h"
#include "omaha\networking\online\online_files.h"
#include "omaha\networking\online\online_guide_xenon.h"
#include "omaha\networking\online\online_lsp.h"
#include "omaha\networking\online\online_lsp_xenon.h"
#include "omaha\networking\online\online_rich_presence.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_managed_session.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_manager.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameter_type_collection.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\sound\game_sound.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\networking\tools\network_debug_dump.h"
#include "omaha\networking\tools\network_server_signing.h"
#include "omaha\networking\tools\network_webstats.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_address.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_placement.h"
#include "omaha\physics\collision_usage.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_debug.h"
#include "omaha\render\render_debug_auto_graph.h"
#include "omaha\scenario\scenario.h"
#include "omaha\shell\shell.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_view.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\text\unicode.h"
#include "networkinglib\network_whitelist.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_globals.cpp"

/* ---------- constants */

static bool const k_network_test_bitstream = false;
static bool const k_network_test_ping = false;

/* ---------- prototypes */

static void network_status_lines_update(void);
static void network_status_display_update(void);
static void network_status_log_waiting_observer_strings(long maximum_log_count);
static bool network_status_log_build_observer_string(void);
static void write_network_message_queue_contents(c_network_message_queue const * message_queue, c_static_string<256> * out_string);
static void network_verify(void);
static void network_test(void);
static void network_test_bitstream(void);
static void network_test_packet_write(c_bitstream * packet);
static bool network_test_packet_read(c_bitstream * packet);
static void network_test_delete_closed_channels(void);
static void network_test_peer_updates(void);
static void network_force_host_notify_other_machines(char const * machine_name, c_flags<e_life_cycle_session_type, unsigned char, k_life_cycle_session_type_count> session_types);
static void network_startup_transport(void * context);
static void network_shutdown_transport(void * context);

/* ---------- globals */

unsigned long g_network_status_leaderboard_mask = static_cast<unsigned long>(NONE);
long g_network_test_rate = 5;
long g_network_test_matchmaking_playlist_index = NONE;

s_network_globals network_globals;
bool g_network_status_memory;
bool g_network_status_link;
bool g_network_status_channels;
bool g_network_status_connections;
bool g_network_status_message_queues;
bool g_network_status_channel_manager;
bool g_network_status_sessions;
bool g_network_status_update_queues;
bool g_network_status_leaderboard;
bool g_network_status_idle_detection;
char g_network_status_filter_name[256];
bool g_network_test;
bool g_network_test_team_picker;
bool g_network_test_debug_spheres;
c_status_line g_network_memory_status_line;
c_status_line g_network_link_status_line;
c_status_line g_network_channel_status_lines[32];
c_status_line g_network_connection_status_lines[64];
c_status_line g_network_message_queue_status_lines[64];
c_status_line g_network_channel_manager_status_lines[65];
c_status_line g_network_session_status_lines[55];
c_status_line g_network_update_queue_status_lines[15];
c_status_line g_network_leaderboard_query_status_lines[4];
c_status_line g_network_leaderboard_write_status_lines[16];
c_status_line g_network_idle_detection_status_lines[4];
unsigned long g_network_test_last_timestamp;
unsigned long g_network_status_display_last_observer_timestamp;
s_static_array<s_network_channel_manager_record, k_network_maximum_managed_channels> g_channel_manager_status_records;

static c_network_link * g_network_link;
static c_network_message_type_collection * g_network_message_types;
static c_network_message_gateway * g_network_message_gateway;
static c_network_message_handler * g_network_message_handler;
static c_network_channel_manager * g_network_channel_manager;
static c_network_session * g_network_sessions;
static c_network_session_parameter_type_collection * g_network_session_parameter_types;
static c_network_session_manager * g_network_session_manager;
static s_network_globals_private network_globals_private;

/* ---------- public code */

void network_initialize(void)
{
    bool initialize_networking = !network_globals.initialized;

    network_configuration_initialize(false);

    if (shell_application_type() != _shell_application_type_game)
    {
        initialize_networking = false;
    }

    if (initialize_networking)
    {
        network_globals.thread_index = get_current_thread_index();
        network_globals.enable_bitstream_structure_capture = true;
        network_globals.experience_base_override = NONE;
        network_globals.ranked_games_played_override = NONE;
        network_globals.m_unknown_063 = true;

        for (long observer_index = 0; observer_index < g_channel_manager_status_records.get_count(); observer_index++)
        {
            g_channel_manager_status_records[observer_index].waiting_to_log = false;
        }

        g_network_status_display_last_observer_timestamp = network_time_get();
        c_bitstream::set_debug_parameters(&network_globals.display_bitstream_errors);
        network_globals.force_host_machine_name.clear();

        if (network_memory_base_initialize(
            &g_network_link,
            &g_network_message_types,
            &g_network_message_gateway,
            &g_network_message_handler,
            &g_network_channel_manager,
            &g_network_sessions,
            &g_network_session_manager,
            &g_network_session_parameter_types))
        {
            bool success = true;

            assert_tag_debug_untracked_jul_11_2011(255, g_network_link!=NULL);
            assert_tag_debug_untracked_jul_11_2011(256, g_network_message_types!=NULL);
            assert_tag_debug_untracked_jul_11_2011(257, g_network_message_gateway!=NULL);
            assert_tag_debug_untracked_jul_11_2011(258, g_network_message_handler!=NULL);
            assert_tag_debug_untracked_jul_11_2011(259, g_network_channel_manager!=NULL);
            assert_tag_debug_untracked_jul_11_2011(260, g_network_sessions!=NULL);
            assert_tag_debug_untracked_jul_11_2011(261, g_network_session_manager!=NULL);
            assert_tag_debug_untracked_jul_11_2011(262, g_network_session_parameter_types);

            success = success && g_network_link->initialize_link();

            g_network_message_types->clear_message_types();
            network_message_types_register_out_of_band(g_network_message_types);
            network_message_types_register_connect(g_network_message_types);
            network_message_types_register_session_protocol(g_network_message_types);
            network_message_types_register_session_membership(g_network_message_types);
            network_message_types_register_session_parameters(g_network_message_types);
            network_message_types_register_simulation(g_network_message_types);
            network_message_types_register_simulation_synchronous(g_network_message_types);
            network_message_types_register_simulation_distributed(g_network_message_types);
            network_message_types_register_test(g_network_message_types);

            success = success && g_network_message_gateway->initialize_gateway(g_network_link, g_network_message_types);
            success = success && g_network_message_handler->initialize_handler(g_network_link, g_network_message_types, g_network_message_gateway);

            if (success)
            {
                transport_register_transition_functions(network_startup_transport, network_shutdown_transport, NULL, NULL);
                online_initialize();
                online_url_initialize();
                network_storage_files_initialize();
                network_storage_manifest_initialize();
                network_storage_cache_initialize();
                voice_initialize();
                online_lsp_initialize();
                online_guide_initialize();
                online_rich_presence_initialize();
                online_files_initialize();
                network_http_request_queue_initialize();

                status_lines_initialize(&g_network_memory_status_line, &g_network_status_memory, 1);
                status_lines_initialize(&g_network_link_status_line, &g_network_status_link, 1);
                status_lines_initialize(g_network_channel_status_lines, &g_network_status_channels, NUMBEROF(g_network_channel_status_lines));
                status_lines_initialize(g_network_connection_status_lines, &g_network_status_connections, NUMBEROF(g_network_connection_status_lines));
                status_lines_initialize(g_network_message_queue_status_lines, &g_network_status_message_queues, NUMBEROF(g_network_message_queue_status_lines));
                status_lines_initialize(g_network_channel_manager_status_lines, &g_network_status_channel_manager, NUMBEROF(g_network_channel_manager_status_lines));
                status_lines_initialize(g_network_session_status_lines, &g_network_status_sessions, NUMBEROF(g_network_session_status_lines));
                status_lines_initialize(g_network_update_queue_status_lines, &g_network_status_update_queues, NUMBEROF(g_network_update_queue_status_lines));
                status_lines_initialize(g_network_leaderboard_query_status_lines, &g_network_status_leaderboard, NUMBEROF(g_network_leaderboard_query_status_lines));
                status_lines_initialize(g_network_leaderboard_write_status_lines, &g_network_status_leaderboard, NUMBEROF(g_network_leaderboard_write_status_lines));
                status_lines_initialize(g_network_idle_detection_status_lines, &g_network_status_idle_detection, NUMBEROF(g_network_idle_detection_status_lines));
            }

            success = success && g_network_channel_manager->initialize(
                g_network_link,
                g_network_message_types,
                g_network_message_gateway,
                g_network_message_handler,
                reinterpret_cast<s_channel_manager_configuration const *>(&get_network_configuration().channel_manager));

            g_network_message_handler->register_channel_manager(g_network_channel_manager);
            g_network_session_parameter_types->clear_session_parameter_types();
            network_session_parameter_types_register(g_network_session_parameter_types);
            g_network_session_parameter_types->check_session_parameter_types();
            network_session_parameters_register_parameter_type_collection(g_network_session_parameter_types);

            success = success && g_network_session_manager->initialize_session_manager();

            network_session_time_register_session_manager(g_network_session_manager);
            g_network_message_handler->register_session_manager(g_network_session_manager);

            success = success && g_network_sessions[0].initialize_session(0, _network_session_type_squad, g_network_message_gateway, g_network_channel_manager, g_network_session_manager);
            success = success && g_network_sessions[1].initialize_session(1, _network_session_type_2, g_network_message_gateway, g_network_channel_manager, g_network_session_manager);
            success = success && g_network_sessions[2].initialize_session(2, _network_session_type_2, g_network_message_gateway, g_network_channel_manager, g_network_session_manager);
            success = success && g_network_sessions[3].initialize_session(3, _network_session_type_squad, g_network_message_gateway, g_network_channel_manager, g_network_session_manager);

            online_session_manager_initialize();

            success = success && network_banhammer_initialize();
            success = success && network_broadcast_search_initialize(g_network_link, g_network_message_gateway);
            success = success && network_search_initialize();
            success = success && network_life_cycle_initialize(
                g_network_channel_manager,
                g_network_session_manager,
                &g_network_sessions[0],
                &g_network_sessions[1],
                &g_network_sessions[2],
                &g_network_sessions[3]);
            success = success && network_session_interface_initialize(g_network_session_manager);
            success = success && network_leaderboard_initialize();
            success = success && network_lsp_leaderboard_initialize();
            success = success && network_friends_leaderboard_initialize();
            success = success && network_friends_initialize();
            success = success && network_presence_initialize();
            success = success && network_lsp_presence_initialize();
            success = success && network_lsp_dlc_initialize();
            success = success && network_party_initialize();
            success = success && network_active_roster_initialize();
            success = success && network_active_roster_join_manager_initialize();
            success = success && network_arbitration_initialize();
            success = success && network_bandwidth_initialize(
                g_network_channel_manager,
                reinterpret_cast<s_bandwidth_configuration const *>(&get_network_configuration().host_selection));
            success = success && network_session_tracker_initialize();
            success = success && network_user_messaging_initialize();
            success = success && network_whitelist_initialize();
            success = success && network_server_signing_initalize();

            if (success)
            {
                network_set_online_environment(false);
                network_globals.initialized = true;
            }
            else
            {
                generate_event(_event_warning, "network_globals_initialize(): failed to initialize networking");
                network_dispose();
            }
        }
        else
        {
            generate_event(_event_warning, "network_globals_initialize(): failed to initialize base networking memory layer");
        }
    }
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

void voice_initialize(void)
{
}

void network_dispose(void)
{
    if (network_globals.initialized)
    {
        assert_tag_debug_untracked_jul_11_2011(423, g_network_link!=NULL);
        assert_tag_debug_untracked_jul_11_2011(424, g_network_message_types!=NULL);
        assert_tag_debug_untracked_jul_11_2011(425, g_network_message_gateway!=NULL);
        assert_tag_debug_untracked_jul_11_2011(426, g_network_message_handler!=NULL);
        assert_tag_debug_untracked_jul_11_2011(427, g_network_channel_manager!=NULL);
        assert_tag_debug_untracked_jul_11_2011(428, g_network_sessions!=NULL);

        network_bandwidth_dispose();
        network_leaderboard_dispose();
        network_lsp_leaderboard_dispose();
        network_friends_leaderboard_dispose();
        network_friends_dispose();
        network_presence_dispose();
        network_lsp_presence_dispose();
        network_lsp_dlc_dispose();
        network_party_dispose();
        network_active_roster_dispose();
        network_active_roster_join_manager_dispose();
        network_arbitration_destory();
        network_session_interface_dispose();
        network_life_cycle_dispose();
        network_search_dispose();
        network_broadcast_search_dispose();
        network_session_tracker_dispose();
        network_whitelist_dispose();
        network_server_signing_dispose();

        for (long session_index = 0; session_index < k_network_maximum_sessions; session_index++)
        {
            g_network_sessions[session_index].destroy_session();
        }

        g_network_channel_manager->destroy();
        g_network_session_manager->destroy_session_manager();
        g_network_session_parameter_types->clear_session_parameter_types();
        online_session_manager_dispose();
        network_storage_files_dispose();
        network_storage_cache_dispose();
        network_storage_manifest_dispose();
        network_http_request_queue_dispose();
        online_files_dispose();
        online_rich_presence_dispose();
        online_guide_dispose();
        online_lsp_dispose();
        online_url_dispose();
        online_dispose();
        network_memory_shared_dispose();
        g_network_message_handler->destroy_handler();
        g_network_message_gateway->destroy_gateway();
        g_network_message_types->clear_message_types();
        g_network_link->destroy_link();

        network_globals.initialized = false;
        g_network_link = NULL;
        g_network_message_types = NULL;
        g_network_message_gateway = NULL;
        g_network_message_handler = NULL;
        g_network_channel_manager = NULL;
        g_network_sessions = NULL;

        network_memory_base_dispose();
        network_configuration_dispose();
    }
}

bool network_initialized(void)
{
    return network_globals.initialized;
}

void network_update(void)
{
    c_game_tag_defense_push_scope game_tag_defense_scope(true);

    assert_tag_debug_untracked_jul_11_2011(531, is_main_thread());

    static long profile_index = profiler_add_new_definition("networking", 7, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 533);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    transport_global_update();
    long time_blocked = block_detection_notify_unblocked(_block_detection_type_0);

    if (network_initialized())
    {
        assert_tag_debug_untracked_jul_11_2011(555, network_globals.entered==false);
        assert_tag_debug_untracked_jul_11_2011(555, network_globals.thread_index==get_current_thread_index());
        network_globals.entered = true;

        network_time_lock(true);
        g_network_channel_manager->update_channel_connection_states();
        network_bandwidth_update();
        bandwidth_profiler_update();
        network_broadcast_search_update();
        network_session_tracker_update();
        network_session_interface_update();
        network_join_update();
        network_life_cycle_update();
        network_banhammer_update();
        online_session_manager_update();
        online_update();
        voice_update();
        network_friends_update();
        network_presence_update();
        network_lsp_presence_update();
        network_party_update();
        network_active_roster_update();
        network_active_roster_join_manager_update();
        network_leaderboard_update();
        network_lsp_leaderboard_update();
        network_friends_leaderboard_update();
        network_lsp_dlc_update();
        network_arbitration_update();
        network_storage_files_update();
        network_storage_manifest_update();
        network_storage_cache_update();
        network_whitelist_update();
        network_server_signing_update();
        data_mine_update();
        network_webstats_update();
        online_guide_update();
        online_rich_presence_update();
        online_files_update();
        network_http_request_queue_update();
        c_online_lsp_manager::get()->update();
        upload_debug_update();
        network_test();
        network_verify();
        network_time_lock(false);

        assert_tag_debug_untracked_jul_11_2011(616, network_globals.entered==true);
        assert_tag_debug_untracked_jul_11_2011(616, network_globals.thread_index==get_current_thread_index());
        network_globals.entered = false;
    }
}

void voice_update(void)
{
}

void network_receive(void)
{
    c_game_tag_defense_push_scope game_tag_defense_scope(true);

    assert_tag_debug_untracked_jul_11_2011(629, is_main_thread());

    static long profile_index = profiler_add_new_definition("networking_receive", 7, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 631);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    if (network_initialized())
    {
        assert_tag_debug_untracked_jul_11_2011(634, network_globals.entered==false);
        assert_tag_debug_untracked_jul_11_2011(634, network_globals.thread_index==get_current_thread_index());
        network_globals.entered = true;

        collision_log_begin_period(_collision_period_network_receive);
        network_time_lock(true);
        g_network_link->process_incoming_packets();
        network_verify();
        network_time_lock(false);
        collision_log_end_period();

        assert_tag_debug_untracked_jul_11_2011(643, network_globals.entered==true);
        assert_tag_debug_untracked_jul_11_2011(643, network_globals.thread_index==get_current_thread_index());
        network_globals.entered = false;
    }
}

void network_send(void)
{
    c_game_tag_defense_push_scope game_tag_defense_scope(true);

    assert_tag_debug_untracked_jul_11_2011(656, is_main_thread());

    network_globals_private.send_call_count++;

    static long profile_index = profiler_add_new_definition("network_send", 7, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 660);
    c_profile_instance profile_instance(profile_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    if (network_initialized())
    {
        assert_tag_debug_untracked_jul_11_2011(663, network_globals.entered==false);
        assert_tag_debug_untracked_jul_11_2011(663, network_globals.thread_index==get_current_thread_index());
        network_globals.entered = true;

        collision_log_begin_period(_collision_period_network_send);
        network_time_lock(true);

        static long idle_network_sessions_profile_index = profiler_add_new_definition("idle_network_sessions", 7, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 670);
        c_profile_instance idle_network_sessions_profile(idle_network_sessions_profile_index);
        if (g_profiler_collection_enabled)
        {
            idle_network_sessions_profile.begin();
        }
        for (long session_index = 0; session_index < k_network_maximum_sessions; session_index++)
        {
            g_network_sessions[session_index].idle();
        }
        idle_network_sessions_profile.end();

        static long channel_manager_profile_index = profiler_add_new_definition("network_channel_manager_monitor", 7, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 677);
        c_profile_instance channel_manager_profile(channel_manager_profile_index);
        if (g_profiler_collection_enabled)
        {
            channel_manager_profile.begin();
        }
        g_network_channel_manager->update();
        channel_manager_profile.end();

        static long prepare_to_send_profile_index = profiler_add_new_definition("sim_prepare_to_send", 7, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 681);
        c_profile_instance prepare_to_send_profile(prepare_to_send_profile_index);
        if (g_profiler_collection_enabled)
        {
            prepare_to_send_profile.begin();
        }
        simulation_prepare_to_send();
        prepare_to_send_profile.end();

        static long process_and_send_profile_index = profiler_add_new_definition("process_and_send", 7, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 687);
        c_profile_instance process_and_send_scope(process_and_send_profile_index);
        if (g_profiler_collection_enabled)
        {
            process_and_send_scope.begin();
        }
        g_network_link->process_all_channels();
        g_network_message_gateway->send_all_pending_messages();
        process_and_send_scope.end();

        static long debug_profile_index = profiler_add_new_definition("network_debug", 7, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 693);
        c_profile_instance status_profile(debug_profile_index);
        if (g_profiler_collection_enabled)
        {
            status_profile.begin();
        }
        network_verify();
        network_status_lines_update();
        network_status_display_update();
        status_profile.end();

        network_time_lock(false);
        collision_log_end_period();

        assert_tag_debug_untracked_jul_11_2011(702, network_globals.entered==true);
        assert_tag_debug_untracked_jul_11_2011(702, network_globals.thread_index==get_current_thread_index());
        network_globals.entered = false;
    }
}

void network_receive_thread_update(void)
{
    transport_global_receive();
    thread_sleep(0);
}

void network_send_call_tracker_clear(void)
{
    network_globals_private.send_call_count = 0;
}

long network_send_call_tracker_poll(void)
{
    return network_globals_private.send_call_count;
}

void network_set_online_environment(bool online_environment)
{
    network_bandwidth_set_online_network_environment(online_environment);
    transport_reset();
}

c_network_session_manager * network_get_session_manager(void)
{
    return g_network_session_manager;
}

void net_simulation_set_stream_bandwidth_hs(long stream_bandwidth)
{
    c_network_channel_manager * channel_manager = NULL;
    network_life_cycle_get_channel_manager(&channel_manager);
    network_globals.simulation_stream_bandwidth = PIN(stream_bandwidth, 0, 1024);
    if (channel_manager != NULL)
    {
        channel_manager->force_immediate_stream_rebalancing();
    }
}

void network_status_filter(char const * filter_name)
{
    assert_tag_debug_untracked_jul_11_2011(773, filter_name);
    csstrnzcpy(g_network_status_filter_name, filter_name, sizeof(g_network_status_filter_name));
}

void net_log_channel_message_queue_state(long channel_index, bool a2)
{
    g_network_channel_manager->channel_log_message_queue_state(channel_index, a2);
}

static void network_status_lines_update(void)
{
    assert_tag_debug_untracked_jul_11_2011(807, network_initialized());

    if (g_network_status_memory)
    {
        c_status_line * line = &g_network_memory_status_line;
        long allocation_count;
        long allocated_bytes;
        long used_bytes;
        long used_percentage;
        float allocations_per_second;
        float bytes_per_second;

        status_line_set_flag(line, _status_line_inhibit_drawing_bit, false);
        status_line_set_flag(line, _status_line_left_justify_bit, true);
        network_heap_get_status(&allocation_count, &allocated_bytes, &used_bytes, &used_percentage, &allocations_per_second, &bytes_per_second);
        status_line_printf(
            line,
            "mem: alloc%4ld/%4.1fk used%4.1fk/%02d%% alloc/sec%4.0f/%4.1fk",
            allocation_count,
            static_cast<float>(allocated_bytes) / 1024.0f,
            static_cast<float>(used_bytes) / 1024.0f,
            used_percentage,
            allocations_per_second,
            bytes_per_second / 1024.0f);
    }

    if (g_network_status_link)
    {
        c_status_line * line = &g_network_link_status_line;
        unsigned __int64 packets_transmitted;
        float packets_transmitted_per_second;
        float bytes_transmitted_per_second;
        unsigned __int64 packets_received;
        float packets_received_per_second;
        float bytes_received_per_second;
        float current_upstream_bits_per_second;
        float current_downstream_bits_per_second;

        status_line_set_flag(line, _status_line_inhibit_drawing_bit, false);
        status_line_set_flag(line, _status_line_left_justify_bit, true);
        g_network_link->get_link_status(
            &packets_transmitted,
            &packets_transmitted_per_second,
            &bytes_transmitted_per_second,
            &packets_received,
            &packets_received_per_second,
            &bytes_received_per_second,
            &current_upstream_bits_per_second,
            &current_downstream_bits_per_second);

        long packets_tx = static_cast<long>(packets_transmitted);
        long packets_rx = static_cast<long>(packets_received);
        float packet_size_tx = packets_transmitted_per_second > 0.0f ? bytes_transmitted_per_second / packets_transmitted_per_second : 0.0f;
        float packet_size_rx = packets_received_per_second > 0.0f ? bytes_received_per_second / packets_received_per_second : 0.0f;
        status_line_printf(
            line,
            "link: tx%5ld/%4.1f/%4.1f rx%5ld/%4.1f/%4.1f up/dn %4.1fkbps/%4.1fkbps",
            packets_tx,
            packets_transmitted_per_second,
            packet_size_tx,
            packets_rx,
            packets_received_per_second,
            packet_size_rx,
            current_upstream_bits_per_second / 1024.0f,
            current_downstream_bits_per_second / 1024.0f);
    }

    if (g_network_status_channels)
    {
        c_network_channel const * channel = NULL;

        status_lines_set_flags(g_network_channel_status_lines, _status_line_inhibit_drawing_bit, true, NUMBEROF(g_network_channel_status_lines));
        while ((channel = network_channel_iterate(channel)) != NULL)
        {
            if (g_network_status_filter_name[0] == '\0' || csstristr(channel->get_name(), g_network_status_filter_name) != NULL)
            {
                long channel_index = g_network_channel_manager->find_channel_index_by_channel(channel);
                c_status_line * line = &g_network_channel_status_lines[channel_index];
                c_transport_address_list address_list;
                bool has_address = channel->get_remote_address_list(&address_list);
                long packets_sent;
                long packets_received;

                channel->get_channel_stats(&packets_sent, &packets_received);
                assert_tag_debug_untracked_jul_11_2011(894, channel->allocated());
                status_line_printf(
                    line,
                    "chan %s: %s %s tx/rx%4d/%4d",
                    channel->get_name(),
                    c_network_channel::get_state_string(channel->get_state()),
                    has_address ? address_list.get_description() : "",
                    packets_sent,
                    packets_received);
                status_line_set_flag(line, _status_line_inhibit_drawing_bit, false);
                status_line_set_flag(line, _status_line_left_justify_bit, true);
            }
        }
    }

    if (g_network_status_connections)
    {
        c_network_channel const * channel = NULL;
        long connection_index;

        for (connection_index = 0; connection_index < k_network_maximum_managed_channels; connection_index++)
        {
            status_line_set_flag(&g_network_connection_status_lines[connection_index * 2], _status_line_inhibit_drawing_bit, true);
            status_line_set_flag(&g_network_connection_status_lines[connection_index * 2 + 1], _status_line_inhibit_drawing_bit, true);
        }

        connection_index = 0;
        while ((channel = network_channel_iterate(channel)) != NULL)
        {
            c_network_connection const * connection = channel->network_connection_get();

            if (g_network_status_filter_name[0] == '\0' || csstristr(connection->get_name(), g_network_status_filter_name) != NULL)
            {
                c_status_line * status_line = &g_network_connection_status_lines[connection_index * 2];

                if (!connection->connection_lost(NULL))
                {
                    long out_window_size;
                    long acknowledged_packet_count;
                    long lost_then_acknowledged;
                    long safe_sequence_range_remaining;
                    long in_sequence_number;
                    long safe_sequence_range;
                    long in_window_size;
                    long packets_lost;
                    long in_trailing_edge;
                    long out_sequence_number;
                    long out_window_size_bytes;
                    long packets_generated;
                    long out_trailing_edge;
                    long out_unretired_size;
                    long packets_delivered;

                    connection->get_connection_status(
                        &in_sequence_number,
                        &in_trailing_edge,
                        &in_window_size,
                        &out_sequence_number,
                        &out_trailing_edge,
                        &out_unretired_size,
                        &out_window_size,
                        &out_window_size_bytes,
                        &safe_sequence_range,
                        &safe_sequence_range_remaining);
                    connection->get_connection_stats(
                        &packets_generated,
                        &packets_delivered,
                        &packets_lost,
                        &acknowledged_packet_count,
                        &lost_then_acknowledged);
                    status_line_printf(
                        status_line,
                        "conn %s: %5d/%4d(%3d)(%3d) I%03d/%03d/%2d O%03d/%03d/%3d/%2d S%3d/%3d",
                        connection->get_name(),
                        packets_delivered,
                        packets_lost,
                        acknowledged_packet_count,
                        lost_then_acknowledged,
                        in_sequence_number % 1000,
                        in_trailing_edge % 1000,
                        in_window_size,
                        out_sequence_number % 1000,
                        out_trailing_edge % 1000,
                        out_unretired_size,
                        out_window_size - out_unretired_size,
                        safe_sequence_range_remaining,
                        safe_sequence_range);
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);
                    status_line_set_flag(status_line, _status_line_left_justify_bit, true);
                }
                else
                {
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);
                    status_line_set_flag(status_line, _status_line_left_justify_bit, true);
                    status_line_printf(status_line, "conn %s: connection lost", connection->get_name());
                }
            }
            connection_index++;
        }
    }

    if (g_network_status_message_queues)
    {
        c_network_channel const * channel = NULL;

        status_lines_set_flags(g_network_message_queue_status_lines, _status_line_inhibit_drawing_bit, true, NUMBEROF(g_network_message_queue_status_lines));
        while ((channel = network_channel_iterate(channel)) != NULL)
        {
            for (e_network_channel_message_queue queue_type = _network_channel_message_queue_reliable; queue_type < k_network_channel_message_queue_count; queue_type++)
            {
                c_network_message_queue const * message_queue = channel->network_message_queue_get(queue_type);

                if (g_network_status_filter_name[0] == '\0' || csstristr(message_queue->get_name(), g_network_status_filter_name) != NULL)
                {
                    long message_queue_index = g_network_channel_manager->find_channel_index_by_channel(channel) + queue_type;
                    c_status_line * line = &g_network_message_queue_status_lines[message_queue_index];

                    if (!message_queue->connection_lost(NULL))
                    {
                        s_network_message_queue_status queue_status;

                        message_queue->get_connection_status(&queue_status);
                        status_line_set_flag(line, _status_line_inhibit_drawing_bit, false);
                        status_line_set_flag(line, _status_line_left_justify_bit, true);
                        status_line_printf(
                            line,
                            "msgq %s: in %3d/%3d/%3d %4.1fk out %3d/%3d/%3d %4.1fk",
                            message_queue->get_name(),
                            queue_status.incoming_newest_sequence_number % 1000,
                            queue_status.incoming_trailing_edge % 1000,
                            queue_status.incoming_window_size,
                            static_cast<float>(queue_status.incoming_payload_bytes) / 1024.0f,
                            queue_status.outgoing_newest_sequence_number % 1000,
                            queue_status.outgoing_trailing_edge % 1000,
                            queue_status.outgoing_window_size,
                            static_cast<float>(queue_status.outgoing_payload_bytes) / 1024.0f);
                    }
                    else
                    {
                        status_line_set_flag(line, _status_line_inhibit_drawing_bit, false);
                        status_line_set_flag(line, _status_line_left_justify_bit, true);
                        status_line_printf(line, "conn %s: message_queue lost", message_queue->get_name());
                    }
                }
            }
        }
    }

    if (g_network_status_channel_manager)
    {
        long channel_index;

        {
            c_status_line * global_status_line = g_network_channel_manager_status_lines;
            s_network_channel_manager_global_status global_status;

            status_line_set_flag(global_status_line, _status_line_left_justify_bit, true);
            if (g_network_channel_manager->get_global_status(&global_status))
            {
                status_line_printf(
                    global_status_line,
                    "est upstream%6.1f(r%.2f v%.2f) dst%6.1f bursty%5.1fkb upload%5.1fkb max tp%5.1f cgst%5.1fkb tx%4.1f/%5.1fkb %s/%s srt%d",
                    static_cast<float>(global_status.m_estimated_upstream_bps) / 1024.0f,
                    global_status.m_estimated_upstream_reliability,
                    global_status.m_estimated_upstream_variance,
                    static_cast<float>(global_status.m_distributed_bps) / 1024.0f,
                    static_cast<float>(global_status.m_bursty_bps) / 1024.0f,
                    static_cast<float>(global_status.m_upload_bps) / 1024.0f,
                    static_cast<float>(global_status.m_maximum_throughput_bps) / 1024.0f,
                    static_cast<float>(global_status.m_upstream_congestion_bps) / 1024.0f,
                    global_status.m_transmission_rate,
                    static_cast<float>(global_status.m_transmission_bps) / 1024.0f,
                    global_status.m_probe_state.get_string(),
                    global_status.m_expansion_state.get_string(),
                    global_status.m_sort_order);
                status_line_set_flag(global_status_line, _status_line_inhibit_drawing_bit, false);
            }
            else
            {
                status_line_set_flag(global_status_line, _status_line_inhibit_drawing_bit, true);
            }
        }

        for (channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
        {
            c_status_line * line1 = &g_network_channel_manager_status_lines[channel_index * 2 + 1];
            c_status_line * line2 = &g_network_channel_manager_status_lines[channel_index * 2 + 2];
            bool inhibit_drawing = true;
            s_network_managed_channel_status channel_status;

            status_line_set_flag(line1, _status_line_left_justify_bit, true);
            status_line_set_flag(line2, _status_line_left_justify_bit, true);
            if (g_network_channel_manager->get_channel_status(channel_index, &channel_status) &&
                (g_network_status_filter_name[0] == '\0' || csstristr(channel_status.state_description, g_network_status_filter_name) != NULL))
            {
                char probe_description[64];

                probe_description[0] = '\0';
                if (channel_status.probe_increment > 0)
                {
                    sprintf_s(
                        probe_description,
                        sizeof(probe_description),
                        "+%d +%d <%d",
                        channel_status.probe_increment - channel_status.overprobe,
                        channel_status.overprobe,
                        channel_status.probe_limit);
                }
                else if (channel_status.probe_increment < 0)
                {
                    assert_tag_debug_untracked_jul_11_2011(1110, channel_status.overprobe == 0);
                    sprintf_s(probe_description, sizeof(probe_description), "%d", channel_status.probe_increment);
                }
                else if (channel_status.reprobe_limit >= 0)
                {
                    sprintf_s(probe_description, sizeof(probe_description), "RP<%d", channel_status.reprobe_limit);
                }

                status_line_printf(
                    line1,
                    "%2d %-35s %12s cx%4.1f/%4.1fkb alloc%4.1fkb max%4.1fkb packet(gfv)%3d/%2d/%2d",
                    channel_index,
                    channel_status.state_description,
                    channel_status.controlled ? "controlled" : "uncontrolled",
                    channel_status.current_packet_rate,
                    static_cast<float>(channel_status.current_bandwidth_bps) / 1024.0f,
                    static_cast<float>(channel_status.allocated_bandwidth_bps) / 1024.0f,
                    static_cast<float>(channel_status.maximum_bandwidth_bps) / 1024.0f,
                    channel_status.packet_data_game_ratio,
                    channel_status.packet_data_fill_ratio,
                    channel_status.packet_data_voice_ratio);
                status_line_printf(
                    line2,
                    " -- rx%4.1fp/%4.1fkb | tx%4.1fp/%4.1fkb | lat %3da/%2dfv/%2dsv/%3dcg | to%4d | %c%c | loss%3.1f/%2.1f/%2d | %c%2d %s | ST:%s | SM:%s",
                    channel_status.packets_received_per_second,
                    static_cast<float>(channel_status.received_bandwidth_bps) / 1024.0f,
                    channel_status.packets_transmitted_per_second,
                    static_cast<float>(channel_status.transmitted_bandwidth_bps) / 1024.0f,
                    static_cast<long>(channel_status.average_rtt_ms + real_sgn(channel_status.average_rtt_ms) * 0.5f),
                    static_cast<long>(channel_status.fast_rtt_variance_ms + real_sgn(channel_status.fast_rtt_variance_ms) * 0.5f),
                    static_cast<long>(channel_status.slow_rtt_variance_ms + real_sgn(channel_status.slow_rtt_variance_ms) * 0.5f),
                    channel_status.congest_at_rtt_ms,
                    channel_status.current_timeout_ms,
                    channel_status.is_simulation ? 'S' : (channel_status.is_load_bearing ? 'L' : '-'),
                    channel_status.requires_more_bandwidth ? 'R' : '-',
                    channel_status.packet_loss_rate,
                    channel_status.packet_loss_rate_variance,
                    channel_status.congest_at_packet_loss_rate,
                    channel_status.probes_failed ? 'f' : 's',
                    channel_status.probes_failed == 0 ? channel_status.probes_succeeded : channel_status.probes_failed,
                    probe_description,
                    channel_status.turbo ? "TURBO" : "",
                    channel_status.banned ? "BANNED" : "");
                status_line_set_flag(line1, _status_line_inhibit_drawing_bit, false);
                status_line_set_flag(line2, _status_line_inhibit_drawing_bit, false);
                inhibit_drawing = false;
            }

            if (inhibit_drawing)
            {
                status_line_set_flag(line1, _status_line_inhibit_drawing_bit, true);
                status_line_set_flag(line2, _status_line_inhibit_drawing_bit, true);
            }
        }
    }

    if (g_network_status_sessions)
    {
        long status_line_index = 0;

        for (long line_index = 0; line_index < NUMBEROF(g_network_session_status_lines); line_index++)
        {
            status_line_set_flag(&g_network_session_status_lines[line_index], _status_line_inhibit_drawing_bit, true);
            status_line_set_flag(&g_network_session_status_lines[line_index], _status_line_left_justify_bit, true);
        }

        status_line_printf(&g_network_session_status_lines[status_line_index++], "%s", netdebug_get_sessionid());

        status_line_printf(
            &g_network_session_status_lines[status_line_index++],
            "%s %s",
            network_life_cycle_get_state_description(network_life_cycle_get_state()),
            network_life_cycle_get_status_string());

        {
            c_static_string<256> qos_status;
            logic_qos_reply_manager_get_status(&qos_status);
            status_line_printf(&g_network_session_status_lines[status_line_index++], "%s", qos_status.get_string());
        }

        status_line_printf(
            &g_network_session_status_lines[status_line_index++],
            "ACTIVE ROSTER [HB-%s LSP-%d SQ-%d QOS-%d]",
            network_lsp_presence_last_hearteat_failed() ? "F" : (network_lsp_presence_hearteat_in_progress() ? "$" : "-"),
            network_active_roster_lsp_presence_query_count(),
            network_active_roster_live_session_query_count(),
            network_active_roster_live_qos_active_count());

        {
            c_static_string<256> required_requests;
            network_http_request_queue_describe(_network_http_request_queue_type_required, &required_requests);
            status_line_printf(&g_network_session_status_lines[status_line_index++], "REQ LSP %s", required_requests.get_string());
        }

        {
            c_static_string<256> optional_requests;
            network_http_request_queue_describe(_network_http_request_queue_type_optional, &optional_requests);
            status_line_printf(&g_network_session_status_lines[status_line_index++], "OPT LSP %s", optional_requests.get_string());
        }

        status_line_printf(
            &g_network_session_status_lines[status_line_index++],
            "JOINS [OUT:%s] [IN:%s]",
            network_active_roster_join_manager_get_outgoing_status_string(),
            network_active_roster_join_manager_get_incoming_status_string());

        {
            s_static_array<c_network_session *, k_network_maximum_sessions> sessions;
            sessions.set_all(NULL);
            network_life_cycle_in_squad_session(&sessions[0]);
            network_life_cycle_in_posse_session(&sessions[1]);
            network_life_cycle_in_group_session(&sessions[2]);
            network_life_cycle_in_target_session(&sessions[3]);

            for (long session_index = 0; session_index < k_network_maximum_sessions; session_index++)
            {
                c_network_session const * session = sessions[session_index];

                if (session != NULL && !session->disconnected())
                {
                    char membership_description[256];

                    csstrnzcpy(membership_description, "", sizeof(membership_description));
                    if (!session->established())
                    {
                        csstrnzcpy(membership_description, "not-established", sizeof(membership_description));
                    }
                    else
                    {
                        c_network_session_membership const * membership = session->get_session_membership();

                        assert_tag_debug_untracked_jul_11_2011(1272, membership!=NULL);
                        csnzprintf(
                            membership_description,
                            sizeof(membership_description),
                            "mem #%3d: us/host/ldr #%2d/#%2d/#%2d peer/plyr %2d/%2d",
                            membership->update_number(),
                            membership->local_peer_index(),
                            membership->host_peer_index(),
                            membership->leader_peer_index(),
                            membership->get_peer_count(),
                            membership->get_player_count());
                    }

                    status_line_printf(
                        &g_network_session_status_lines[status_line_index++],
                        "%s: %s%s",
                        network_life_cycle_get_session_description(session),
                        session->get_state_string(),
                        session->leaving_session() ? "(leaving)" : "");
                    status_line_printf(
                        &g_network_session_status_lines[status_line_index++],
                        "%s: %s",
                        network_life_cycle_get_session_description(session),
                        membership_description);

                    if (session->established_or_electing())
                    {
                        c_network_session_membership const * membership = session->get_session_membership();

                        assert_tag_debug_untracked_jul_11_2011(1302, membership!=NULL);
                        if (!session->is_host())
                        {
                            c_static_string<256> contents;
                            long channel_index = membership->get_channel_index(membership->host_peer_index());

                            if (channel_index != NONE)
                            {
                                c_network_channel * channel = g_network_channel_manager->channel_get_network_channel(session->channel_manager_owner(), channel_index);

                                if (channel != NULL)
                                {
                                    c_network_message_queue const * reliable_queue = channel->network_message_queue_get(_network_channel_message_queue_reliable);
                                    c_network_message_queue const * low_priority_queue = channel->network_message_queue_get(_network_channel_message_queue_low_priority);

                                    contents.append_print("%s: ->HOST MSG Q: ", network_life_cycle_get_session_description(session));
                                    write_network_message_queue_contents(reliable_queue, &contents);
                                    status_line_printf(&g_network_session_status_lines[status_line_index++], contents.get_string());

                                    contents.clear();
                                    contents.append_print("%s: ->HOST MSG Q(low): ", network_life_cycle_get_session_description(session));
                                    write_network_message_queue_contents(low_priority_queue, &contents);
                                    status_line_printf(&g_network_session_status_lines[status_line_index++], contents.get_string());
                                }
                            }
                        }

                        if (session->get_session_parameters() != NULL)
                        {
                            c_network_session_parameters const * session_parameters = session->get_session_parameters();
                            c_static_string<256> parameter_string;

                            parameter_string.append_print("%s:PARAMS: ", network_life_cycle_get_session_description(session));
                            if (session_parameters->m_parameters.speculative_migration.get_allowed())
                            {
                                parameter_string.append_print(
                                    "SMC:%2d; SMRQI:%6.1f",
                                    session_parameters->m_parameters.speculative_migration.get()->m_field_00,
                                    session_parameters->m_parameters.speculative_migration.get()->m_required_quality_improvement);
                            }
                            status_line_printf(&g_network_session_status_lines[status_line_index++], parameter_string.get_string());
                        }

                        if (session->is_host())
                        {
                            c_static_string<256> quality_description;
                            long described_peer_count = 0;

                            for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
                            {
                                s_network_session_peer const * peer = membership->get_peer(peer_index);
                                s_network_session_find_host_per_peer_result const * peer_host_quality = session->get_last_peer_host_quality(peer_index);

                                if (peer != NULL && peer_host_quality != NULL)
                                {
                                    quality_description.append_print(
                                        "%16S:%1d:%5d; ",
                                        peer->name,
                                        peer_host_quality->requirements_met_count,
                                        static_cast<long>(peer_host_quality->quality));
                                    described_peer_count++;
                                }
                                if (described_peer_count >= 3)
                                {
                                    status_line_printf(
                                        &g_network_session_status_lines[status_line_index++],
                                        "%s:HOST_QUAL: %s",
                                        network_life_cycle_get_session_description(session),
                                        quality_description.get_string());
                                    quality_description.clear();
                                    described_peer_count = 0;
                                }
                            }
                            if (described_peer_count > 0)
                            {
                                status_line_printf(
                                    &g_network_session_status_lines[status_line_index++],
                                    "%s:HOST_QUAL: %s",
                                    network_life_cycle_get_session_description(session),
                                    quality_description.get_string());
                            }
                        }
                    }
                }
            }
        }

        {
            s_network_quality const * quality = network_bandwidth_get_quality();
            if (quality != NULL)
            {
                c_static_string<256> bandwidth_description;

                bandwidth_description.print(
                    "estimated: eu%4dkbps, eur %1.1f, eucv %1.1f, el%4dms, elv%3d, epl %3.1fpct, conbad %3.1fpct, hbad %3.1fpct, clbad %3.1fpct",
                    quality->m_estimated.m_estimated_upstream_bps / 1024,
                    quality->m_estimated.m_estimated_upstream_bps_reliability,
                    quality->m_estimated.m_estimated_upstream_congestion_variance,
                    quality->m_estimated.m_estimated_latency_ms,
                    quality->m_estimated.m_estimated_latency_variance_ms,
                    quality->m_estimated.m_estimated_packet_loss_pct,
                    quality->m_estimated.m_connectivity_badness_pct,
                    quality->m_estimated.m_host_badness_pct,
                    quality->m_estimated.m_client_badness_pct);
                status_line_printf(&g_network_session_status_lines[status_line_index++], bandwidth_description.get_string());

                bandwidth_description.print(
                    "current: cu %4dkbps, lat %4.1fms, lat var %4.1f, loss %3.1fpct",
                    quality->m_live.m_current_upstream_congestion_bps / 1024,
                    quality->m_live.m_current_average_latency_ms,
                    quality->m_live.m_current_average_latency_variance_ms,
                    quality->m_live.m_current_average_packet_loss_pct);
                status_line_printf(&g_network_session_status_lines[status_line_index++], bandwidth_description.get_string());
            }
        }

        assert_tag_debug_untracked_jul_11_2011(1463, status_line_index <= NUMBEROF(g_network_session_status_lines));
        for (long line_index = 0; line_index < status_line_index; line_index++)
        {
            status_line_set_flag(&g_network_session_status_lines[line_index], _status_line_inhibit_drawing_bit, false);
        }
    }

    if (g_network_status_update_queues)
    {
        long lines_used = 0;
        c_simulation_world * world = simulation_get_world_if_exists();

        for (long line_index = 0; line_index < NUMBEROF(g_network_update_queue_status_lines); line_index++)
        {
            c_status_line * status_line = &g_network_update_queue_status_lines[line_index];

            status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, true);
            status_line_set_flag(status_line, _status_line_left_justify_bit, true);
        }

        if (world != NULL)
        {
            c_status_line * status_line = &g_network_update_queue_status_lines[lines_used];
            lines_used++;
            status_line_printf(status_line, "Simulation World input & update queue state summary for %s", world->is_authority() ? "AUTHORITY" : "CLIENT");
            status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

            status_line = &g_network_update_queue_status_lines[lines_used];
            lines_used++;
            status_line_printf(status_line, "----------------------------------------------------------------------");
            status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

            if (world->is_authority())
            {
                for (long machine_index = 0; machine_index < k_network_maximum_machines_per_session; machine_index++)
                {
                    c_simulation_view * view = world->get_client_view_by_machine_index(machine_index);

                    if (view != NULL)
                    {
                        float average_queue_length = 0.0f;
                        long current_queue_length = 0;
                        long delayed_fragments = 0;
                        c_network_time_statistics * statistics = world->get_update_queue_length_statistics(machine_index);

                        average_queue_length = statistics->average_value();
                        current_queue_length = statistics->most_recent_value();

                        c_network_channel * network_channel = view->get_channel();
                        if (network_channel != NULL)
                        {
                            c_network_message_queue const * message_queue = network_channel->network_message_queue_get(_network_channel_message_queue_reliable);

                            if (message_queue != NULL)
                            {
                                s_network_message_queue_status queue_status;

                                message_queue->get_connection_status(&queue_status);
                                delayed_fragments = queue_status.outgoing_fragments_in_flight;
                            }
                        }

                        status_line = &g_network_update_queue_status_lines[lines_used];
                        lines_used++;
                        status_line_printf(
                            status_line,
                            "%12s: Average (5s) update queue length (adjusted for latency) %3.1f, current length %3d, delayed outgoing fragments %3d",
                            view->get_machine_name(),
                            average_queue_length,
                            current_queue_length,
                            delayed_fragments);
                        status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);
                    }
                }
            }
            else
            {
                c_simulation_view * authority_view = world->get_authority_view();

                if (authority_view != NULL && authority_view->get_channel() != NULL)
                {
                    c_network_channel * authority_channel = authority_view->get_channel();

                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(
                        status_line,
                        "%3.1f (%3d) Input Delay due to synchronous simulation (ms) (valid in <=PLAYTEST)",
                        world->get_synchronous_client_input_delay_statistics()->average_value(),
                        world->get_synchronous_client_input_delay_statistics()->most_recent_value());
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(
                        status_line,
                        "    %2.1f (%3d): Local input sampling -> input sending to host",
                        world->get_synchronous_action_send_delay_statistics()->average_value(),
                        world->get_synchronous_action_send_delay_statistics()->most_recent_value());
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    long channel_index = g_network_channel_manager->find_channel_index_by_channel(authority_channel);
                    s_network_managed_channel_status channel_status;
                    g_network_channel_manager->get_channel_status(channel_index, &channel_status);
                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(
                        status_line,
                        "    %3d: Network wire RTT",
                        static_cast<long>(channel_status.average_rtt_ms + real_sgn(channel_status.average_rtt_ms) * 0.5f));
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(
                        status_line,
                        "    %2.1f (%3d): Host input reception -> host input use in an update",
                        world->get_host_input_use_delay_statistics()->average_value(),
                        world->get_host_input_use_delay_statistics()->most_recent_value());
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(
                        status_line,
                        "    %2.1f (%3d): Host input use in an update -> update sent back to us",
                        world->get_host_update_send_delay_statistics()->average_value(),
                        world->get_host_update_send_delay_statistics()->most_recent_value());
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(
                        status_line,
                        "    %2.1f (%3d): Local update reception -> update execution start",
                        world->get_update_queue_delays_statistics()->average_value(),
                        world->get_update_queue_delays_statistics()->most_recent_value());
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(status_line, "Other misc data");
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(status_line, "    Local (client) update queue length: %3d", world->get_local_update_queue_length());
                    status_line_set_color(status_line, world->get_local_update_queue_length() > 3 ? *global_real_rgb_red : *global_real_rgb_green);
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    status_line = &g_network_update_queue_status_lines[lines_used];
                    lines_used++;
                    status_line_printf(
                        status_line,
                        "    Local inputs processed+sent per second (1s average): %2.1f",
                        world->get_local_input_processing_statistics()->average_events_per_second());
                    if (world->get_local_input_processing_statistics()->average_events_per_second() >= 25.0f &&
                        world->get_local_input_processing_statistics()->average_events_per_second() <= 61.0f)
                    {
                        status_line_set_color(status_line, *global_real_rgb_green);
                    }
                    else
                    {
                        status_line_set_color(status_line, *global_real_rgb_red);
                    }
                    status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);

                    c_network_message_queue const * queue = authority_channel->network_message_queue_get(_network_channel_message_queue_reliable);
                    if (queue != NULL)
                    {
                        s_network_message_queue_status queue_status;

                        queue->get_connection_status(&queue_status);
                        status_line = &g_network_update_queue_status_lines[lines_used];
                        lines_used++;
                        status_line_printf(status_line, "    Delayed outgoing network message fragments: %3d", queue_status.outgoing_fragments_in_flight);
                        status_line_set_color(status_line, queue_status.outgoing_fragments_in_flight > 0 ? *global_real_rgb_red : *global_real_rgb_green);
                        status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);
                    }
                }
            }
        }
        else
        {
            c_status_line * status_line = &g_network_update_queue_status_lines[lines_used];
            lines_used++;
            status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, true);
            status_line_set_flag(status_line, _status_line_left_justify_bit, true);
            status_line_printf(status_line, "Simulation World input & update queue state summary unavailable - no world exists");
            status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);
        }
    }

    if (g_network_status_leaderboard)
    {
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            c_status_line * status_line = &g_network_leaderboard_query_status_lines[controller_index];

            status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, true);
            status_line_set_flag(status_line, _status_line_left_justify_bit, true);
            if (network_leaderboard_get_user_query_status(controller_index, status_line))
            {
                status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);
            }
        }

        for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
        {
            c_status_line * status_line = &g_network_leaderboard_write_status_lines[player_index + k_network_maximum_players_per_session];

            status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, true);
            status_line_set_flag(status_line, _status_line_left_justify_bit, true);
            if (network_leaderboard_get_player_write_status(player_index, status_line))
            {
                status_line_set_flag(status_line, _status_line_inhibit_drawing_bit, false);
            }
        }
    }

    if (g_network_status_idle_detection)
    {
        for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
        {
            c_status_line * line = &g_network_idle_detection_status_lines[controller_index];
            long quadrants[2];
            long stick_time_msec;
            long quadrant_time;
            long button_time_msec;
            bool currently_idle;

            status_line_set_flag(line, _status_line_inhibit_drawing_bit, true);
            status_line_set_flag(line, _status_line_left_justify_bit, true);
            if (network_banhammer_get_controller_idle_status(controller_index, &currently_idle, NUMBEROF(quadrants), quadrants, &stick_time_msec, &quadrant_time, &button_time_msec))
            {
                bool idle_for_too_long = network_banhammer_controller_idle_for_too_long(controller_index);

                status_line_printf(
                    line,
                    "controller #%d %8s [stick %6dms / quadrants %d/%d %6dms / button %6dms]%s",
                    controller_index,
                    currently_idle ? "IDLE" : "NOT IDLE",
                    stick_time_msec,
                    quadrants[0],
                    quadrants[1],
                    quadrant_time,
                    button_time_msec,
                    idle_for_too_long ? " (WOULD BE BOOTED)" : "");
                status_line_set_flag(line, _status_line_inhibit_drawing_bit, false);
            }
        }
    }

    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_network_managed_channel_status channel_status;

        g_network_channel_manager->get_channel_status(channel_index, &channel_status);
    }
}

char const * c_network_connection::get_name(void) const
{
    return m_name;
}
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\input\\controllers.h"

e_controller_index next_controller(e_controller_index controller_index)
{
    e_controller_index result = k_no_controller;

    assert_tag_debug_untracked_jul_11_2011(54, controller_index==k_no_controller || (controller_index>=0 && controller_index<k_number_of_controllers));
    if (controller_index >= 0 && controller_index < k_number_of_controllers - 1)
    {
        result = static_cast<e_controller_index>(controller_index + 1);
    }

    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_membership.h"

long c_network_session_membership::update_number(void) const
{
    return m_update_number;
}

long c_network_session_membership::local_peer_index(void) const
{
    return m_local_peer_index;
}

long c_network_session_membership::host_peer_index(void) const
{
    return m_host_peer_index;
}

long c_network_session_membership::leader_peer_index(void) const
{
    return m_leader_peer_index;
}

long c_network_session_membership::get_peer_count(void) const
{
    return m_peer_count;
}

s_network_session_peer const * c_network_session_membership::get_peer(long peer_index) const
{
    assert_tag_debug_untracked_jul_11_2011(924, is_peer_valid(peer_index));
    return &m_peers[peer_index];
}

bool c_network_session_membership::is_peer_valid(long peer_index) const
{
    return m_peer_valid_flags.test(peer_index);
}

long c_network_session_membership::get_channel_index(long peer_index) const
{
    assert_tag_debug_untracked_jul_11_2011(1025, is_peer_valid(peer_index));
    return m_peer_channels[peer_index].channel_index;
}

long c_network_session_membership::get_player_count(void) const
{
    return m_player_count;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session.h"

e_network_channel_manager_owner c_network_session::channel_manager_owner(void) const
{
    assert_tag_debug_untracked_jul_11_2011(989, m_session_index>=0 && m_session_index<k_network_maximum_sessions);
    return static_cast<e_network_channel_manager_owner>(m_session_index);
}

bool c_network_session::is_host(void) const
{
    bool result = false;
    e_network_session_state state = current_local_state();

    if (state == _network_session_state_host_established ||
        state == _network_session_state_host_disband ||
        state == _network_session_state_host_handoff ||
        state == _network_session_state_host_reestablish)
    {
        result = true;
        assert_tag_debug_untracked_jul_11_2011(1112, m_session_membership.local_peer_index()==m_session_membership.host_peer_index());
    }
    else if (established())
    {
        assert_tag_debug_untracked_jul_11_2011(1117, m_session_membership.local_peer_index()!=m_session_membership.host_peer_index());
    }

    return result;
}

e_network_session_state c_network_session::current_local_state(void) const
{
    assert_tag_debug_untracked_jul_11_2011(1092, m_local_state>=0 && m_local_state<k_network_session_state_count);
    return m_local_state;
}

bool c_network_session::established(void) const
{
    bool result = false;

    switch (current_local_state())
    {
        case _network_session_state_none:
        case _network_session_state_peer_creating:
        case _network_session_state_peer_joining:
        case _network_session_state_peer_join_abort:
        case _network_session_state_election:
            result = false;
            break;

        case _network_session_state_peer_established:
        case _network_session_state_peer_leaving:
        case _network_session_state_host_established:
        case _network_session_state_host_disband:
        case _network_session_state_host_handoff:
        case _network_session_state_host_reestablish:
            result = true;
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(1174, "unreachable");
            break;
    }

    return result;
}

bool c_network_session::established_or_electing(void) const
{
    bool result = false;

    switch (current_local_state())
    {
        case _network_session_state_none:
        case _network_session_state_peer_creating:
        case _network_session_state_peer_joining:
        case _network_session_state_peer_join_abort:
            result = false;
            break;

        case _network_session_state_peer_established:
        case _network_session_state_peer_leaving:
        case _network_session_state_host_established:
        case _network_session_state_host_disband:
        case _network_session_state_host_handoff:
        case _network_session_state_host_reestablish:
        case _network_session_state_election:
            result = true;
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(1207, "unreachable");
            break;
    }

    return result;
}

bool c_network_session::leaving_session(void) const
{
    bool result = false;

    switch (m_local_state)
    {
        case _network_session_state_peer_join_abort:
        case _network_session_state_peer_leaving:
        case _network_session_state_host_disband:
            result = true;
            break;

        case _network_session_state_host_handoff:
            result = m_local_state_data.host_handoff.host_leaving;
            break;

        case _network_session_state_host_reestablish:
            result = m_local_state_data.host_reestablish.host_leaving;
            break;
    }

    return result;
}

bool c_network_session::disconnected(void) const
{
    return current_local_state() == _network_session_state_none;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

char const * c_network_message_queue::get_name(void) const
{
    return m_name;
}

e_network_channel_message_queue operator++(e_network_channel_message_queue & queue_type, int)
{
    e_network_channel_message_queue result = queue_type;
    queue_type = static_cast<e_network_channel_message_queue>(queue_type + 1);
    return result;
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\delivery\\network_channel.h"

e_network_channel_state c_network_channel::get_state(void) const
{
    return m_state;
}

bool c_network_channel::allocated(void) const
{
    return get_state() != _network_channel_state_none;
}

bool c_network_channel::get_remote_address_list(c_transport_address_list * address_list_out) const
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(527, address_list_out);
    if (get_state() != _network_channel_state_none && get_state() != _network_channel_state_empty)
    {
        *address_list_out = m_remote_address_list;
        result = true;
    }

    return result;
}

c_network_connection const * c_network_channel::network_connection_get(void) const
{
    return reinterpret_cast<c_network_connection const *>(m_connection_storage);
}

c_network_message_queue const * c_network_channel::network_message_queue_get(e_network_channel_message_queue queue_type) const
{
    return &(*reinterpret_cast<s_static_array<c_network_message_queue, 2> const *>(m_message_queues_storage))[queue_type];
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_view.h"

c_network_channel * c_simulation_view::get_channel(void) const
{
    assert_tag_debug_untracked_jul_11_2011(572, exists());
    return m_channel;
}

char const * c_simulation_view::get_machine_name(void) const
{
    assert_tag_debug_untracked_jul_11_2011(759, exists());
    return m_machine_name;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

static void write_network_message_queue_contents(c_network_message_queue const * message_queue, c_static_string<256> * out_string)
{
    for (long message_type = 0; message_type < k_network_message_type_count; message_type++)
    {
        long fragment_count = message_queue->get_outgoing_fragment_count(static_cast<e_network_message_type>(message_type), UCHAR_MAX);

        if (fragment_count > 0)
        {
            out_string->append_print("%s %d/", g_network_message_types->get_message_type_name(static_cast<e_network_message_type>(message_type)), fragment_count);
        }
    }
}

static void network_status_display_update(void)
{
    if (event_level_query(_event_message) || data_mine_enabled())
    {
        network_status_log_waiting_observer_strings(1);

        if (network_time_since(g_network_status_display_last_observer_timestamp) >= 15000)
        {
            network_status_log_waiting_observer_strings(LONG_MAX);
            network_status_log_build_observer_string();

            {
                c_simulation_world * synchronous_world = simulation_get_world_if_exists();
                if (synchronous_world != NULL && synchronous_world->is_synchronous() && !synchronous_world->is_authority())
                {
                    generate_event(
                        _event_message,
                        "networking:observer:status: %3.1f (%3d) Input Delay due to synchronous simulation (ms) (valid in <=PLAYTEST)",
                        synchronous_world->get_synchronous_client_input_delay_statistics()->average_value(),
                        synchronous_world->get_synchronous_client_input_delay_statistics()->most_recent_value());
                }
            }

            {
                c_simulation_world * authority_world = simulation_get_world_if_exists();
                if (authority_world != NULL && authority_world->is_authority())
                {
                    for (long machine_index = 0; machine_index < k_network_maximum_machines_per_session; machine_index++)
                    {
                        c_simulation_view * view = authority_world->get_client_view_by_machine_index(machine_index);

                        if (view != NULL)
                        {
                            c_simulation_distributed_view * distributed_view = view->get_distributed_view();

                            if (distributed_view != NULL && distributed_view->m_replication_scheduler.initialized())
                            {
                                generate_event(
                                    _event_message,
                                    "networking:replication: %.2f average wasted bits in replication scheduler for machine %s",
                                    distributed_view->m_replication_scheduler.get_average_wasted_bits(),
                                    view->get_machine_name());
                            }
                        }
                    }
                }
            }

            g_network_status_display_last_observer_timestamp = network_time_get();
        }
    }

    c_simulation_world * world = simulation_get_world_if_exists();
    if (world != NULL && world->is_synchronous() && !world->is_authority())
    {
        render_debug_auto_graph(
            "sync_client_input_lag",
            static_cast<float>(world->get_synchronous_client_input_delay_statistics()->most_recent_value()),
            _auto_graph_domain_1);
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

bool c_replication_scheduler::initialized(void)
{
    return m_initialized;
}

float const c_replication_scheduler::get_average_wasted_bits(void)
{
    return m_wasted_bits_statistics.average_value();
}

static void network_status_log_waiting_observer_strings(long maximum_log_count)
{
    long logged_count = 0;

    for (long observer_index = 0; logged_count < maximum_log_count && observer_index < g_channel_manager_status_records.get_count(); observer_index++)
    {
        if (g_channel_manager_status_records[observer_index].waiting_to_log == true)
        {
            g_network_channel_manager->log_channel_status_structure(observer_index, &g_channel_manager_status_records[observer_index].channel_status);
            g_channel_manager_status_records[observer_index].waiting_to_log = false;
            logged_count++;
        }
    }
}

static bool network_status_log_build_observer_string(void)
{
    long observer_count = 0;
    long observer_index;
    s_network_channel_manager_global_status global_status;

    g_network_channel_manager->get_global_status(&global_status);
    generate_event(
        _event_message,
        "networking:observer:status: est%.1fkb(r%.2f v%.2f) max-tp%.1fkb con%.1fkb tx%.1f/%.1fkb %s/%s",
        static_cast<float>(global_status.m_estimated_upstream_bps) / 1024.0f,
        global_status.m_estimated_upstream_reliability,
        global_status.m_estimated_upstream_variance,
        static_cast<float>(global_status.m_maximum_throughput_bps) / 1024.0f,
        static_cast<float>(global_status.m_upstream_congestion_bps) / 1024.0f,
        global_status.m_transmission_rate,
        static_cast<float>(global_status.m_transmission_bps) / 1024.0f,
        global_status.m_probe_state.get_string(),
        global_status.m_expansion_state.get_string());
    voice_log_status_string();

    assert_tag_debug_untracked_jul_11_2011(1941, k_network_maximum_managed_channels <= g_channel_manager_status_records.get_count());
    for (observer_index = 0; observer_index < k_network_maximum_managed_channels; observer_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(1950, g_channel_manager_status_records[observer_index].waiting_to_log== false);
        if (g_network_channel_manager->get_channel_status(observer_index, &g_channel_manager_status_records[observer_index].channel_status))
        {
            g_channel_manager_status_records[observer_index].waiting_to_log = true;
            observer_count++;
        }
    }

    return observer_count > 0;
}

bool voice_log_status_string(void)
{
    return false;
}

static void network_verify(void)
{
    network_memory_verify();
}

void network_test_ping(void)
{
    if (network_initialized())
    {
        static unsigned short ping_id;
        s_network_message_ping message;

        message.id = ping_id++;
        message.timestamp = network_time_get();
        message.request_qos = false;
        generate_event(_event_message, "networking:test:ping: ping #%d sent at local %dms", message.id, network_time_get_exact());
        g_network_message_gateway->send_message_broadcast(_network_message_type_ping, sizeof(message), &message);
    }
    else
    {
        generate_event(_event_error, "networking:test: networking is not initialized");
    }
}

void network_test_channels_delete(void)
{
}

void network_test_messages_handle_message(c_network_channel * channel, bool test_message_in_sequence, long test_message_identifier)
{
}

void network_test_delegate_leadership(long player_index)
{
    network_squad_session_delegate_leadership(player_index);
}

void network_test_delegate_host(long player_index)
{
    network_squad_session_delegate_host(player_index);
}

void network_test_set_player_color(long primary_color_index)
{
    for (e_output_user_index user_index = first_output_user(); user_index != k_output_user_none; user_index = next_output_user(user_index))
    {
        e_controller_index controller_index;
        s_player_configuration player_data;
        s_player_voice_settings player_voice_settings;

        if (network_session_interface_get_local_user_properties(user_index, &controller_index, &player_data, &player_voice_settings))
        {
            player_data.client.change_color_index[0].set_raw_value(static_cast<char>(primary_color_index));
            player_data.client.change_color_index[1].set_raw_value(static_cast<char>(primary_color_index));
            network_session_interface_set_local_user_properties(user_index, controller_index, &player_data, &player_voice_settings);
        }
    }
}

void network_test_set_map_name(char const * map_name)
{
    if (network_squad_session_set_map(k_campaign_id_none, _map_id_use_scenario_path, map_name))
    {
        output_message("set %s successfully", map_name);
    }
    else
    {
        generate_event(_event_warning, "unable to set map %s", map_name);
    }
}

void network_test_set_game_variant(long variant_name)
{
    e_game_mode game_mode;
    c_game_variant variant;

    if (game_engine_load_variant(variant_name, &game_mode, &variant))
    {
        if (network_squad_session_set_game_variant(&variant))
        {
            output_message("set variant %s successfully", string_id_get_string_const(variant_name));
        }
        else
        {
            generate_event(_event_warning, "network: failed to set session game variant traits, probably not in a session");
        }
    }
    else
    {
        generate_event(_event_warning, "network: can't find game variant traits block '%s'", string_id_get_string_const(variant_name));
    }
}

void network_test_set_campaign_difficulty(short campaign_difficulty)
{
    if (network_squad_session_set_campaign_difficulty(static_cast<e_campaign_difficulty_level>(campaign_difficulty)))
    {
        output_message("set campaign difficulty %d successfully", campaign_difficulty);
    }
    else
    {
        generate_event(_event_warning, "unable to set campaign difficulty %d", campaign_difficulty);
    }
}

void network_test_reset_objects(void)
{
    c_object_iterator<object_datum> iterator;

    iterator.begin(static_cast<unsigned long>(_object_mask_all), 0);
    while (iterator.next())
    {
        if (simulation_query_object_is_predicted(iterator.get_index()))
        {
            // predicted objects are owned by the simulation, so leave them alone
        }
        else
        {
            object_delete_immediately(iterator.get_index());
        }
    }

    object_placement_create_global_objects(game_mode_get(), false);
    object_placement_create_active_zone_set_objects(_object_placement_zone_set_create_always);
}

static void network_test(void)
{
    if (g_network_test)
    {
        unsigned long interval = g_network_test_rate == 0 ? 0 : 1000 / g_network_test_rate;

        if (network_time_since(g_network_test_last_timestamp) >= interval)
        {
            if (k_network_test_bitstream)
            {
                network_test_bitstream();
            }
            if (k_network_test_ping)
            {
                network_test_ping();
            }
            network_test_peer_updates();
            network_test_delete_closed_channels();
            g_network_test_last_timestamp = network_time_get();
        }
    }

    if (g_network_test_team_picker)
    {
        network_team_picker_unit_test();
    }
}

static void network_test_bitstream(void)
{
    unsigned char stream_data[8192];
    c_bitstream stream(stream_data, sizeof(stream_data));
    long size;
    bool read_success;
    transport_address address;

    stream.begin_writing(8);
    network_test_packet_write(&stream);
    stream.finish_writing(&size);
    if (stream.begin_consistency_check())
    {
        read_success = true;
        read_success = read_success && network_test_packet_read(&stream);
        assert_tag_debug_untracked_jul_11_2011(2344, read_success);
        stream.finish_consistency_check();
    }

    transport_get_broadcast_address(&address, 1001);
    g_network_link->send_out_of_band(&stream, &address, NULL);
}

static void network_test_packet_write(c_bitstream * packet)
{
    unsigned long val1 = 7;
    bool bool1 = false;
    unsigned long val2 = 29;
    long val3 = -3;
    unsigned long info_count = 10;

    packet->push_structure("test", NONE, 0);
    packet->write_integer("val1", val1, 3);
    packet->write_bool("bool1", bool1);
    packet->write_integer("val2", val2, 5);
    packet->write_signed_integer("val3", val3, 8);
    packet->pop_structure("test", NONE);

    packet->push_structure("subsystem", NONE, 0);
    packet->push_position();
    packet->write_bool("subsystem", true);
    packet->write_integer("info count", info_count, 16);
    for (long info_index = 0; info_index < info_count; info_index++)
    {
        packet->write_integer("info", 987, 16);
    }
    if (packet->overflowed())
    {
        packet->pop_position(true);
        packet->write_bool("subsystem", false);
    }
    else
    {
        packet->pop_position(false);
    }
    packet->pop_structure("subsystem", NONE);
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\bitstream.h"

void c_bitstream::push_structure(char const * name, long count, unsigned long flags)
{
    push_structure_internal(name, count, flags, static_cast<e_bitstream_value_type>(0));
}

void c_bitstream::pop_structure(char const * name, long count)
{
    pop_structure_internal(name, count, static_cast<e_bitstream_value_type>(0));
}

void c_bitstream::push_position(void)
{
    assert_tag_debug_untracked_jul_11_2011(1130, writing());
    assert_tag_debug_untracked_jul_11_2011(1133, m_position_stack_depth<k_bitstream_maximum_position_stack_size);
    m_position_stack[m_position_stack_depth] = m_position;
    m_position_stack[m_position_stack_depth].potential_bit_count = m_potential_bit_count;
    m_position_stack[m_position_stack_depth].value_count = m_value_count;
    m_position_stack_depth++;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

static bool network_test_packet_read(c_bitstream * packet)
{
    bool read_success = true;

    packet->push_structure("test", NONE, 0);
    unsigned long val1 = packet->read_integer("val1", 3);
    bool bool1 = packet->read_bool("bool1");
    unsigned long val2 = packet->read_integer("val2", 5);
    long val3 = packet->read_signed_integer("val3", 8);
    packet->pop_structure("test", NONE);

    packet->push_structure("subsystem", NONE, 0);
    if (packet->read_bool("subsystem"))
    {
        long info_count = packet->read_integer("info count", 16);
        long info_index;

        for (info_index = 0; info_index < info_count; info_index++)
        {
            long info = packet->read_integer("info", 16);

            assert_tag_debug_untracked_jul_11_2011(2151, info==987);
        }
    }
    packet->pop_structure("subsystem", NONE);

    read_success = read_success && val1 == 7;
    read_success = read_success && !bool1;
    read_success = read_success && val2 == 29;
    read_success = read_success && val3 == -3;

    return read_success;
}

static void network_test_delete_closed_channels(void)
{
}

static void network_test_peer_updates(void)
{
    wchar_t machine_name[32];
    wchar_t peer_name[32];
    wchar_t session_name[32];

    if (network_get_machine_name(machine_name, NUMBEROF(machine_name)))
    {
        // the machine has a name, so use it
    }
    else
    {
        ustrnzcpy(machine_name, L"unknown", NUMBEROF(machine_name));
    }

    usnzprintf(peer_name, NUMBEROF(peer_name), L"%s-%02d", machine_name, _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2383, 0, 100));
    usnzprintf(session_name, NUMBEROF(session_name), L"%s-%02d-session", machine_name, _random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2384, 0, 100));
    network_session_interface_set_local_name(peer_name, session_name);
}

void network_test_leaderboard_clear_hopper(long user_index)
{
    network_leaderboard_clear_user(_network_leaderboard_clear_hopper, user_index);
}

void network_test_leaderboard_clear_global_unarbitrated(long user_index)
{
    network_leaderboard_clear_user(_network_leaderboard_clear_global_unarbitrated, user_index);
}

void network_test_leaderboard_clear_hopper_all_users(char const * password)
{
    network_leaderboard_clear(_network_leaderboard_clear_hopper, password);
}

void network_test_leaderboard_clear_global_unarbitrated_all_users(char const * password)
{
    network_leaderboard_clear(_network_leaderboard_clear_global_unarbitrated, password);
}

void network_test_leaderboard_refresh(void)
{
    network_leaderboard_refresh();
}

void networking_session_disconnect_squad(void)
{
    c_network_session * session = NULL;

    if (network_life_cycle_in_squad_session(&session))
    {
        generate_event(_event_warning, "networking: LEAVING SQUAD");
        session->leave_session();
    }
    else
    {
        generate_event(_event_warning, "not in squad session, can't disconnect");
    }
}

void c_network_session::leave_session(void)
{
    initiate_leave_protocol(false);
}

void networking_session_disconnect_group(void)
{
    c_network_session * session = NULL;

    if (network_life_cycle_in_group_session(&session))
    {
        generate_event(_event_warning, "networking: LEAVING GROUP");
        session->leave_session();
    }
    else
    {
        generate_event(_event_warning, "not in group session, can't disconnect");
    }
}

void networking_session_clear_squad_session_parameter(long session_parameter_index)
{
    c_network_session * session = NULL;

    if (network_life_cycle_in_squad_session(&session))
    {
        if (session->is_host())
        {
            generate_event(_event_error, "FORCE CLEARING SQUAD SESSION PARAMETER %d", session_parameter_index);
            session->get_session_parameters()->clear_parameter(static_cast<e_network_session_parameter_type>(session_parameter_index));
        }
        else
        {
            generate_event(_event_warning, "not squad host, can't clear session parameters");
        }
    }
    else
    {
        generate_event(_event_warning, "not in squad session, can't clear session parameters");
    }
}

void networking_session_clear_group_session_parameter(long session_parameter_index)
{
    c_network_session * session = NULL;

    if (network_life_cycle_in_group_session(&session))
    {
        if (session->is_host())
        {
            generate_event(_event_error, "FORCE CLEARING GROUP SESSION PARAMETER %d", session_parameter_index);
            session->get_session_parameters()->clear_parameter(static_cast<e_network_session_parameter_type>(session_parameter_index));
        }
        else
        {
            generate_event(_event_warning, "not group host, can't clear session parameters");
        }
    }
    else
    {
        generate_event(_event_warning, "not in group session, can't clear session parameters");
    }
}

void network_force_host_by_machine_name_local_only(char const * machine_name)
{
    network_globals.force_host_machine_name.set(machine_name);
    generate_event(_event_warning, "networking: network_force_host_by_machine_name - setting machine_name to %s.", machine_name);
}

void network_force_host_by_machine_name(char const * machine_name)
{
    network_force_host_by_machine_name_local_only(machine_name);
    network_force_host_notify_other_machines(machine_name, c_flags<e_life_cycle_session_type, unsigned char, k_life_cycle_session_type_count>(0));
}

static void network_force_host_notify_other_machines(char const * machine_name, c_flags<e_life_cycle_session_type, unsigned char, k_life_cycle_session_type_count> session_types)
{
    s_static_array<c_network_session *, k_network_maximum_sessions> sessions;

    sessions.set_all(NULL);
    network_life_cycle_in_squad_session(&sessions[_life_cycle_session_type_squad]);
    network_life_cycle_in_posse_session(&sessions[_life_cycle_session_type_posse]);
    network_life_cycle_in_group_session(&sessions[_life_cycle_session_type_group]);
    network_life_cycle_in_target_session(&sessions[3]);

    for (long session_index = 0; session_index < k_network_maximum_sessions; session_index++)
    {
        c_network_session * session = sessions[session_index];

        if (session != NULL && session->established_or_electing() &&
            (!VALID_INDEX(session_index, k_life_cycle_session_type_count) ||
                session_types.is_clear() ||
                session_types.test(static_cast<e_life_cycle_session_type>(session_index))))
        {
            c_network_session_membership const * membership = session->get_session_membership();

            if (membership != NULL)
            {
                for (long peer_index = membership->get_first_peer(); peer_index != NONE; peer_index = membership->get_next_peer(peer_index))
                {
                    if (peer_index != membership->local_peer_index())
                    {
                        long channel_index = membership->get_channel_index(peer_index);
                        s_network_message_test_force_host_machine_name force_host_message;

                        force_host_message.m_flags = session_types;
                        force_host_message.m_machine_name.set(machine_name);
                        bool message_sent = g_network_channel_manager->channel_send_message(
                            session->channel_manager_owner(),
                            channel_index,
                            false,
                            false,
                            _network_message_type_test_force_host_machine_name,
                            sizeof(force_host_message),
                            &force_host_message);
                        if (!message_sent)
                        {
                            generate_event(
                                _event_warning,
                                "networking: network_force_host_by_machine_name - failed to send network message to peer %d in session %d (channel %d).",
                                peer_index,
                                session_index,
                                channel_index);
                        }
                    }
                }
            }
        }
    }
}

void network_force_squad_host_by_machine_name(char const * machine_name)
{
    network_force_squad_host_by_machine_name_local_only(machine_name);
    network_force_host_notify_other_machines(
        machine_name,
        c_flags_no_init<e_life_cycle_session_type, unsigned char, k_life_cycle_session_type_count>::make_flag(_life_cycle_session_type_squad));
}

void network_force_squad_host_by_machine_name_local_only(char const * machine_name)
{
    network_globals.force_squad_host_machine_name.set(machine_name);
    generate_event(_event_warning, "networking: network_force_squad_host_by_machine_name - setting machine_name to %s.", machine_name);
}

void network_force_posse_host_by_machine_name(char const * machine_name)
{
    network_force_posse_host_by_machine_name_local_only(machine_name);
    network_force_host_notify_other_machines(
        machine_name,
        c_flags_no_init<e_life_cycle_session_type, unsigned char, k_life_cycle_session_type_count>::make_flag(_life_cycle_session_type_posse));
}

void network_force_posse_host_by_machine_name_local_only(char const * machine_name)
{
    network_globals.force_posse_host_machine_name.set(machine_name);
    generate_event(_event_warning, "networking: network_force_posse_host_by_machine_name - setting machine_name to %s.", machine_name);
}

void network_force_group_host_by_machine_name(char const * machine_name)
{
    network_force_group_host_by_machine_name_local_only(machine_name);
    network_force_host_notify_other_machines(
        machine_name,
        c_flags_no_init<e_life_cycle_session_type, unsigned char, k_life_cycle_session_type_count>::make_flag(_life_cycle_session_type_group));
}

void network_force_group_host_by_machine_name_local_only(char const * machine_name)
{
    network_globals.force_group_host_machine_name.set(machine_name);
    generate_event(_event_warning, "networking: network_force_group_host_by_machine_name - setting machine_name to %s.", machine_name);
}

void network_set_block_detection_threshold(long threshold)
{
    if (threshold >= 0)
    {
        block_detection_configure(_block_detection_type_0, threshold > 0, false, threshold);
    }
}

static void network_startup_transport(void * context)
{
    if (network_globals.initialized)
    {
        generate_event(_event_warning, "networking:global: network starting up due to transport startup");
        if (g_network_link != NULL)
        {
            g_network_link->create_endpoints();
        }
    }
}

static void network_shutdown_transport(void * context)
{
    if (network_globals.initialized)
    {
        generate_event(_event_error, "networking:global: network terminating due to transport shutdown");
        if (g_network_link != NULL)
        {
            g_network_link->destroy_endpoints();
        }
        if (g_network_channel_manager != NULL)
        {
            g_network_channel_manager->set_online_network_environment(false);
        }
    }
}

char const * network_message_type_get_name(long message_type)
{
    char const * message_type_name = "unknown";
    message_type_name = g_network_message_types->get_message_type_name(static_cast<e_network_message_type>(message_type));
    return message_type_name;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
