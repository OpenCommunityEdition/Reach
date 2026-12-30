/* ---------- headers */

#include <string.h>

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "interfacelib\engine_game_options_reader_component.h"
#include "omaha\game\aim_assist.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_statborg.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\objects.h"
#include "omaha\profiler\profiler.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\network_statistics.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\messages\network_messages_simulation.h"
#include "omaha\networking\messages\network_messages_simulation_synchronous.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\simulation\simulation_queue_entities.h"
#include "omaha\simulation\simulation_queue_events.h"
#include "omaha\simulation\simulation_queue_global_events.h"
#include "omaha\simulation\simulation_watcher.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_world.cpp"

#ifndef VALID_BITS
#define VALID_BITS(flags, max_bit) (((flags) & ~((1UL << (max_bit)) - 1)) == 0)
#endif

/* ---------- prototypes */

extern unsigned long system_milliseconds(void);
extern bool simulation_update_encode_into_new_allocated_buffer(
    simulation_update const * update,
    unsigned char ** out_buffer,
    long * out_size,
    enum e_network_game_memory_block_type block_type,
    bool allow_failure);
extern void simulation_update_free_allocated_buffer(
    unsigned char * buffer,
    enum e_network_game_memory_block_type block_type);
extern bool simulation_update_decode_and_free_allocated_buffer(
    unsigned char * buffer,
    long size,
    simulation_update * update,
    enum e_network_game_memory_block_type block_type,
    bool allow_failure);
extern void saved_film_manager_notify_out_of_sync(void);
extern void saved_film_manager_notify_remote_end_film(void);
extern void simulation_fatal_error(void);
extern bool game_is_cooperative(void);
extern bool players_joined_in_progress_and_waiting_to_respawn(void);
extern void game_tick(void);
extern void simulation_reset(void);
extern void simulation_invalidate(void);
extern void game_results_stop_recording(void);
extern s_game_results_game_engine_snapshot const * game_results_get_game_engine_snapshot(void);
extern void simulation_object_glue_build_clear_flags(s_simulation_queue_object_glue_clear_data * clear_data);
extern bool simulation_reset_in_progress(void);
extern void simulation_free_debug_update(simulation_update * update);
extern void simulation_remove_view_from_world(c_simulation_view * view);
extern bool main_game_reset_in_progress(void);
extern void simulation_object_glue_notify_simulation_world_reset(void);
extern long simulation_update_encoding_get_maximum_encoded_size_of_bookkeeping_queue(void);
extern long simulation_update_encoding_get_maximum_encoded_size_of_game_simulation_queue(void);
extern void simulation_queue_game_global_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_game_global_bookkeeping_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_player_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_player_update_apply(c_simulation_queue_element const * element);
extern void simulation_queue_object_glue_delete_apply(c_simulation_queue_element const * element);
extern void simulation_queue_sandbox_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_script_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_coop_spawn_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_player_loadout_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_synchronous_migration_event_apply(c_simulation_queue_element const * element);
extern void simulation_saved_film_revert(long event_time, long event_position);
extern long game_seconds_to_ticks_round(float seconds);
extern void simulation_game_prepare_player_prediction_for_gameworld(s_player_prediction * prediction);
extern void simulation_game_patch_player_action_with_player_prediction(s_player_action * action, s_player_prediction const * prediction, long player_index);
extern void director_reset_user_game_camera(e_output_user_index user_index);
extern void simulation_build_debug_update(simulation_update * update, bool running);
extern void simulation_build_machine_update(bool * out_exists, simulation_machine_update * out_machine_update);
extern void simulation_build_player_updates(void);
extern bool simulation_update_compare_strict(simulation_update const * update1, simulation_update * update2);
extern unsigned long get_random_seed(void);
extern void determinism_debug_manager_notify_out_of_sync(void);
extern void determinism_debug_manager_force_full_update(void);
extern bool simulation_aborted(void);
extern void determinism_debug_manager_enable_logging(bool enable);
extern void network_life_cycle_notify_out_of_sync(bool determinism_failure);
extern float real_max(float a, float b);
extern long players_get_machine_index(s_machine_identifier const * machine_identifier);
extern void game_state_call_before_save_procs(long flags);
extern void game_state_call_after_save_procs(long flags);
extern bool game_is_distributed(void);
extern void main_loop_pregame_disable_push(void);
extern void main_loop_pregame_disable_pop(void);
extern bool game_engine_running(void);
extern void hs_runtime_reset(void);
extern void game_create_missing_objects(e_game_create_mode mode);
extern void object_placement_create_active_zone_set_objects(e_object_placement_zone_set_create_mode mode);
extern void game_engine_candy_monitor_prepare_for_promotion_to_simulation_authority(void);
extern c_map_variant * game_engine_get_runtime_map_variant(void);
extern void game_engine_promote_to_simulation_authority(unsigned char * data, long size, e_game_engine_restoration_type restoration_type, s_game_statborg_game_results_snapshot const * statborg_snapshot);
extern void game_delete_dead_bipeds(void);
extern void game_kill_bipeds_not_under_player_control(void);
extern void incident_promote_to_authority(void);
extern void game_results_start_recording(void);
extern void simulation_debug_globals_promote_to_simulation_authority(void);
extern void players_claim_authority(void);

/* ---------- public code */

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

long int_min(long a, int b)
{
    long b_long = b;
    return int_min<long>(a, b_long);
}

long int_max(long a, int b)
{
    long b_long = b;
    return int_max<long>(a, b_long);
}

void saved_film_manager_notify_out_of_sync(void)
{
}

void saved_film_manager_notify_remote_end_film(void)
{
}

void c_simulation_world::add_update_to_history(simulation_update const * update)
{
    if (is_synchronous())
    {
        m_update_history.add_update(update);
    }
}

void c_simulation_world::notify_gamestate_flush(void)
{
    assert_tag_debug_untracked_jul_11_2011(1159, exists());
    if (is_authority())
    {
        m_gamestate_flushed = true;
    }
}

void c_simulation_world::notify_gamestate_flush_outside_game_tick(void)
{
    assert_tag_debug_untracked_jul_11_2011(1177, exists());
    m_gamestate_flushed_outside_game_tick = true;
}

void c_simulation_world::notify_initial_gamestate_load(long update_number)
{
    assert_tag_debug_untracked_jul_11_2011(1189, exists());
    assert_tag_debug_untracked_jul_11_2011(1190, !time_running());
    m_gamestate_modified_initial_state = true;
    time_start(update_number, true);
}

void c_simulation_world::attach_to_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(1228, !m_attached_to_map);
    assert_tag_debug_untracked_jul_11_2011(1229, m_view_count==0);
    m_attached_to_map = true;
}

void c_simulation_world::detach_from_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(1239, m_attached_to_map);
    remove_all_views();
    m_attached_to_map = false;
}

void c_simulation_world::time_stop(void)
{
    assert_tag_debug_untracked_jul_11_2011(1286, exists());
    assert_tag_debug_untracked_jul_11_2011(1287, m_time_running);
    m_time_running = false;
    if (!runs_simulation())
    {
        update_queue_stop();
    }
}

void c_simulation_world::time_set_immediate_update(bool immediate_update)
{
    assert_tag_debug_untracked_jul_11_2011(1391, exists());
    m_time_immediate_update = immediate_update;
    if (m_time_immediate_update)
    {
        assert_tag_debug_untracked_jul_11_2011(1399, m_world_type==_simulation_world_type_synchronous_game_client);
        while (time_get_available(NULL, NULL) > 0)
        {
            game_tick();
        }
    }
}

void c_simulation_world::time_set_next_update_number(long next_update_number, bool flush_update_queue)
{
    assert_tag_debug_untracked_jul_11_2011(1417, exists());
    assert_tag_debug_untracked_jul_11_2011(1418, next_update_number>=0);
    if (m_time_running)
    {
        time_stop();
        time_start(next_update_number, flush_update_queue);
    }
    else
    {
        m_next_update_number = next_update_number;
    }
}

long c_simulation_world::get_machine_index(void) const
{
    return m_local_machine_index;
}

long c_simulation_world::get_view_count(void) const
{
    return m_view_count;
}

long c_simulation_world::update_queue_get_length(void) const
{
    return m_update_queue_length;
}

bool c_simulation_world::wants_all_updates_consumed(void)
{
    return m_wants_all_updates_consumed;
}

void c_simulation_world::notify_loading_in_progress(void)
{
    if (is_authority())
    {
        return;
    }
    m_last_active_timestamp = network_time_get();
}

c_network_time_statistics * c_simulation_world::get_local_input_processing_statistics(void)
{
    return &m_local_input_processing_statistics;
}

c_network_time_statistics * c_simulation_world::get_update_queue_length_statistics(long machine_index)
{
    return &m_update_queue_length_statistics[machine_index];
}

long c_simulation_world::get_local_update_queue_length(void)
{
    return update_queue_get_length();
}

c_network_time_variance_statistics * c_simulation_world::get_synchronous_client_input_delay_statistics(void)
{
    return &m_synchronous_client_input_delay_statistics;
}

c_network_time_statistics * c_simulation_world::get_synchronous_action_send_delay_statistics(void)
{
    return &m_synchronous_action_send_delay_statistics;
}

void c_simulation_world::notify_synchronous_action_send_delay(long delay_msec)
{
    m_synchronous_action_send_delay_statistics.add_event(delay_msec);
}

c_network_time_statistics * c_simulation_world::get_host_input_use_delay_statistics(void)
{
    return &m_host_input_use_delay_statistics;
}

c_network_time_statistics * c_simulation_world::get_host_update_send_delay_statistics(void)
{
    return &m_host_update_send_delay_statistics;
}

c_network_time_variance_statistics * c_simulation_world::get_update_queue_delays_statistics(void)
{
    return &m_update_queue_delays_statistics;
}

bool c_simulation_world::simulation_queues_empty(void) const
{
    bool empty = false;
    empty = (m_bookkeeping_simulation_queue.queued_count() == 0 && m_game_simulation_queue.queued_count() == 0);
    return empty;
}

void c_simulation_view::synchronous_halt_count_add(float count)
{
    m_synchronous_halt_count += count;
}

float c_simulation_view::synchronous_halt_count_get(void)
{
    return m_synchronous_halt_count;
}

void c_simulation_view::synchronous_halt_count_set(float count)
{
    m_synchronous_halt_count = count;
}

void c_simulation_view::synchronous_halt_countdown_add_ms(long milliseconds)
{
    m_synchronous_halt_countdown_ms += milliseconds;
}

long c_simulation_view::synchronous_halt_countdown_get(void)
{
    return m_synchronous_halt_countdown_ms;
}

void c_simulation_view::synchronous_halt_countdown_set(long milliseconds)
{
    m_synchronous_halt_countdown_ms = milliseconds;
}

c_network_session * c_simulation_watcher::get_session(void) const
{
    return m_session;
}

void s_simulation_update_range::initialize(void)
{
    lower_bound = NONE;
    upper_bound = NONE;
}

bool s_simulation_update_range::valid(void) const
{
    return lower_bound >= 0 && upper_bound >= 0 && lower_bound <= upper_bound;
}

void c_simulation_world::get_machine_identifier(s_machine_identifier * identifier) const
{
    assert_tag_debug_untracked_jul_11_2011(1469, identifier);
    assert_tag_debug_untracked_jul_11_2011(1470, m_local_machine_identifier_valid);
    *identifier = m_local_machine_identifier;
}

void c_simulation_world::set_machine_identifier(s_machine_identifier const * identifier)
{
    assert_tag_debug_untracked_jul_11_2011(1480, identifier);
    m_local_machine_identifier = *identifier;
    m_local_machine_identifier_valid = true;
}

void c_simulation_world::set_machine_index(long machine_index)
{
    assert_tag_debug_untracked_jul_11_2011(1498, m_local_machine_identifier_valid);
    assert_tag_debug_untracked_jul_11_2011(1499, machine_index>=0 && machine_index<k_network_maximum_machines_per_session);
    m_local_machine_index = machine_index;
}

void c_simulation_world::iterator_begin(s_simulation_world_view_iterator * iterator, unsigned long view_type_mask)
{
    assert_tag_debug_untracked_jul_11_2011(1599, iterator);
    assert_tag_debug_untracked_jul_11_2011(1600, view_type_mask==NONE || (view_type_mask!=0 && VALID_BITS(view_type_mask, k_simulation_view_type_count)));
    iterator->flags = view_type_mask;
    iterator->view_index = 0;
}

c_simulation_view * c_simulation_world::get_view_by_index(long view_index)
{
    assert_tag_debug_untracked_jul_11_2011(5911, m_views[view_index]!=NULL);
    return m_views[view_index];
}

c_simulation_view * c_simulation_world::get_authority_view(void) const
{
    c_simulation_view * view = NULL;
    assert_tag_debug_untracked_jul_11_2011(5923, exists());
    s_simulation_world_view_iterator iterator;
    iterator_begin(&iterator, (1 << _simulation_view_type_synchronous_to_remote_authority) | (1 << _simulation_view_type_distributed_to_remote_authority));
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(5929, view!=NULL);
        break;
    }
    return view;
}

c_simulation_view * c_simulation_world::get_client_view_by_machine_index(long remote_machine_index)
{
    c_simulation_view * view = NULL;
    assert_tag_debug_untracked_jul_11_2011(5947, exists());
    s_simulation_world_view_iterator iterator;
    c_simulation_view * test_view;
    iterator_begin(&iterator, (1 << _simulation_view_type_synchronous_to_remote_client) | (1 << _simulation_view_type_distributed_to_remote_client));
    while (iterator_next(&iterator, &test_view))
    {
        assert_tag_debug_untracked_jul_11_2011(5953, test_view!=NULL);
        if (test_view->get_machine_index() == remote_machine_index)
        {
            view = test_view;
            break;
        }
    }
    return view;
}

c_simulation_view * c_simulation_world::get_client_view_by_machine_identifier(s_machine_identifier const * remote_machine_identifier)
{
    c_simulation_view * view = NULL;
    assert_tag_debug_untracked_jul_11_2011(5972, exists());
    assert_tag_debug_untracked_jul_11_2011(5973, remote_machine_identifier);
    s_simulation_world_view_iterator iterator;
    c_simulation_view * test_view;
    iterator_begin(&iterator, (1 << _simulation_view_type_synchronous_to_remote_client) | (1 << _simulation_view_type_distributed_to_remote_client));
    while (iterator_next(&iterator, &test_view))
    {
        assert_tag_debug_untracked_jul_11_2011(5981, test_view!=NULL);
        s_machine_identifier test_view_identifier;
        test_view->get_machine_identifier(&test_view_identifier);
        if (memcmp(&test_view_identifier, remote_machine_identifier, sizeof(test_view_identifier)) == 0)
        {
            view = test_view;
            break;
        }
    }
    return view;
}

c_simulation_view * c_simulation_world::get_view_by_channel(c_network_channel const * channel)
{
    c_simulation_view * view = NULL;
    assert_tag_debug_untracked_jul_11_2011(6002, exists());
    s_simulation_world_view_iterator iterator;
    c_simulation_view * test_view;
    iterator_begin(&iterator, NONE);
    while (iterator_next(&iterator, &test_view))
    {
        assert_tag_debug_untracked_jul_11_2011(6007, test_view!=NULL);
        if (test_view->get_channel() == channel)
        {
            view = test_view;
            break;
        }
    }
    return view;
}

c_simulation_view * c_simulation_world::get_view_by_observer(long observer_channel_index)
{
    c_simulation_view * view = NULL;
    assert_tag_debug_untracked_jul_11_2011(6026, exists());
    s_simulation_world_view_iterator iterator;
    c_simulation_view * test_view;
    iterator_begin(&iterator, NONE);
    while (iterator_next(&iterator, &test_view))
    {
        assert_tag_debug_untracked_jul_11_2011(6031, test_view!=NULL);
        if (test_view->get_channel_index() == observer_channel_index)
        {
            view = test_view;
            break;
        }
    }
    return view;
}

void c_simulation_world::delete_player(long player_index)
{
    long player_absolute_index = player_index & 0xFFFF;
    assert_tag_debug_untracked_jul_11_2011(1747, player_absolute_index>=0 && player_absolute_index<NUMBEROF(m_players));
    c_simulation_player * player = &m_players[player_absolute_index];
    assert_tag_debug_untracked_jul_11_2011(1750, player->exists());
    player->destroy();
    s_simulation_world_view_iterator iterator;
    c_simulation_view * view;
    iterator_begin(&iterator, (1 << _simulation_view_type_synchronous_to_remote_client) | (1 << _simulation_view_type_distributed_to_remote_client));
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(1761, view);
        if (view->established())
        {
            view->force_unacknowledge_player(player_absolute_index);
        }
    }
}

void c_simulation_world::mark_player_pending_deletion(long player_index)
{
    assert_tag_debug_untracked_jul_11_2011(1780, exists());
    assert_tag_debug_untracked_jul_11_2011(1781, is_authority());
    assert_tag_debug_untracked_jul_11_2011(1783, player_index>=0 && player_index<NUMBEROF(m_players));
    c_simulation_player * player = &m_players[player_index];
    assert_tag_debug_untracked_jul_11_2011(1786, player->exists());
    if (player->active())
    {
        player->set_active(false);
    }
    player->set_pending_deletion(true);
}

void c_simulation_world::deactivate_all_players(void)
{
    assert_tag_debug_untracked_jul_11_2011(1803, exists());
    assert_tag_debug_untracked_jul_11_2011(1804, is_authority());
    for (long player_index = 0; player_index < 16; player_index++)
    {
        if (m_players[player_index].exists() && m_players[player_index].active())
        {
            m_players[player_index].set_active(false);
        }
    }
}

bool c_simulation_world::player_exists(long player_index, s_player_identifier * out_identifier) const
{
    long player_absolute_index = player_index & 0xFFFF;
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1827, exists());
    if (player_absolute_index >= 0 && static_cast<unsigned long>(player_absolute_index) < 16)
    {
        c_simulation_player const * player = &m_players[player_absolute_index];
        if (player->exists())
        {
            if (out_identifier != NULL)
            {
                player->get_identifier(out_identifier);
            }
            result = true;
        }
    }
    return result;
}

bool c_simulation_world::player_is_in_game(long player_index, s_player_identifier const * player_identifier) const
{
    long player_absolute_index = player_index & 0xFFFF;
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1851, exists());
    if (player_absolute_index >= 0 && static_cast<unsigned long>(player_absolute_index) < 16)
    {
        c_simulation_player const * player = &m_players[player_absolute_index];
        if (player->exists())
        {
            s_player_identifier identifier;
            player->get_identifier(&identifier);
            if (memcmp(player_identifier, &identifier, sizeof(identifier)) == 0)
            {
                if (m_watcher->get_player_is_in_game(player_absolute_index, player_identifier))
                {
                    result = true;
                }
            }
        }
    }
    return result;
}

bool c_simulation_world::player_is_active(long player_index) const
{
    long player_absolute_index = player_index & 0xFFFF;
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1887, exists());
    assert_tag_debug_untracked_jul_11_2011(1888, player_absolute_index>=0 && player_absolute_index<NUMBEROF(m_players));
    c_simulation_player const * player = &m_players[player_absolute_index];
    if (player->exists())
    {
        result = player->active();
    }
    return result;
}

void c_simulation_world::handle_synchronous_client_actions(s_machine_identifier const * remote_machine_identifier, unsigned long valid_user_mask, s_static_array<s_player_action, 4> const & user_actions, unsigned long action_test_flags)
{
    assert_tag_debug_untracked_jul_11_2011(4989, remote_machine_identifier);
    assert_tag_debug_untracked_jul_11_2011(4990, memcmp(remote_machine_identifier, &m_local_machine_identifier, sizeof(m_local_machine_identifier))!=0);
    for (e_input_user_index user_index = first_input_user();
        user_index != _input_user_none;
        user_index = next_input_user(user_index))
    {
        if (TEST_BIT(valid_user_mask, user_index))
        {
            c_simulation_player * player = find_player_by_machine(remote_machine_identifier, user_index);
            if (player != NULL)
            {
                player->handle_remote_synchronous_input(&user_actions[user_index], action_test_flags);
            }
        }
    }
}

void c_simulation_world::get_player_machine(long player_index, s_machine_identifier * machine_identifier) const
{
    assert_tag_debug_untracked_jul_11_2011(4498, player_index>=0 && player_index<k_maximum_players);
    assert_tag_debug_untracked_jul_11_2011(4499, machine_identifier);
    assert_tag_debug_untracked_jul_11_2011(4501, m_players[player_index].exists());
    m_players[player_index].get_machine_identifier(machine_identifier);
}

void simulation_update_free_allocated_buffer(unsigned char * buffer, e_network_game_memory_block_type block_type)
{
    network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 7873, block_type, buffer);
    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 7874, block_type, buffer);
}

c_flags_no_init<long, unsigned long, 16> c_simulation_world::get_player_active_mask(void) const
{
    long i;
    c_flags_no_init<long, unsigned long, 16> mask;
    mask.clear();
    assert_tag_debug_untracked_jul_11_2011(1944, exists());
    assert_tag_debug_untracked_jul_11_2011(1945, is_authority());
    for (i = 0; i < 16; i++)
    {
        c_simulation_player const * player = &m_players[i];
        if (player->exists() && player->active())
        {
            mask.set(i, true);
        }
    }
    return mask;
}

c_flags_no_init<long, unsigned long, 16> c_simulation_world::get_acknowledged_player_mask(void) const
{
    long index;
    c_flags_no_init<long, unsigned long, 16> flags;
    flags.clear();
    for (index = 0; index < 16; index++)
    {
        if (m_players[index].exists())
        {
            flags.set(index, true);
        }
    }
    s_simulation_world_view_iterator world_view_iterator;
    c_simulation_view * view;
    iterator_begin(&world_view_iterator, (1 << _simulation_view_type_synchronous_to_remote_client) | (1 << _simulation_view_type_distributed_to_remote_client));
    while (iterator_next(&world_view_iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(4587, view);
        if (view->client_in_game())
        {
            flags &= view->get_acknowledged_player_mask();
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(4595, !view->active());
        }
    }
    return flags;
}

void c_simulation_world::delete_actor(long simulation_actor_index)
{
    assert_tag_debug_untracked_jul_11_2011(4919, is_distributed() || is_playback());
    assert_tag_debug_untracked_jul_11_2011(4920, simulation_actor_index>=0 && simulation_actor_index<k_network_maximum_actors_per_simulation);
    assert_tag_debug_untracked_jul_11_2011(4921, m_actors[simulation_actor_index].exists());
    m_actors[simulation_actor_index].destroy();
}

bool c_simulation_world::actor_exists(long simulation_actor_index) const
{
    assert_tag_debug_untracked_jul_11_2011(4932, is_distributed() || is_playback());
    assert_tag_debug_untracked_jul_11_2011(4933, simulation_actor_index>=0 && simulation_actor_index<k_network_maximum_actors_per_simulation);
    return m_actors[simulation_actor_index].exists();
}

void c_simulation_world::destroy_update(simulation_update * update)
{
    assert_tag_debug_untracked_jul_11_2011(1018, update);
    simulation_free_debug_update(update);
    update->bookkeeping_simulation_queue.dispose();
    update->game_simulation_queue.dispose();
}

void c_simulation_world::process_pending_updates(void)
{
    assert_tag_debug_untracked_jul_11_2011(1031, exists());
    if (is_distributed() && is_authority())
    {
        assert_tag_debug_untracked_jul_11_2011(1037, m_distributed_world);
        m_distributed_world->m_entity_database.process_pending_updates();
    }
}

void c_simulation_world::advance_update(simulation_update const * update)
{
    assert_tag_debug_untracked_jul_11_2011(1093, update);
    m_next_update_number = update->update_number + 1;
}

bool c_simulation_world::iterator_next(s_simulation_world_view_iterator * iterator, c_simulation_view ** view) const
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(1615, iterator);
    assert_tag_debug_untracked_jul_11_2011(1616, view);
    while (iterator->view_index >= 0 && iterator->view_index < 15)
    {
        c_simulation_view * next_view = m_views[iterator->view_index];
        iterator->view_index++;
        if (next_view != NULL && (iterator->flags & (1 << next_view->view_type())) != 0)
        {
            *view = next_view;
            result = true;
            break;
        }
    }
    return result;
}

void c_simulation_world::remove_all_views(void)
{
    assert_tag_debug_untracked_jul_11_2011(1563, exists());
    s_simulation_world_view_iterator iterator;
    c_simulation_view * view;
    iterator_begin(&iterator, NONE);
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(1568, view);
        assert_tag_debug_untracked_jul_11_2011(1569, view->exists());
        assert_tag_debug_untracked_jul_11_2011(1570, view->get_world()==this);
        simulation_remove_view_from_world(view);
    }
    assert_tag_debug_untracked_jul_11_2011(1578, m_view_count==0);
    for (long view_index = 0; view_index < 15; view_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(1581, m_views[view_index]==NULL);
    }
}

bool c_simulation_world::update_queue_operation_allowed(void) const
{
    bool allowed = false;
    if (!runs_simulation())
    {
        allowed = true;
    }
    else if (is_synchronous_authority_joining_receiving_updates())
    {
        allowed = true;
    }
    return allowed;
}

void c_simulation_world::update_queue_initialize(void)
{
    m_update_queue_length = 0;
    m_update_queue_number_of_updates = 0;
    m_update_queue_head = NULL;
    m_update_queue_tail = NULL;
    update_queue_reset();
}

void c_simulation_world::update_queue_stop(void)
{
    assert_tag_debug_untracked_jul_11_2011(5187, exists());
    assert_tag_debug_untracked_jul_11_2011(5188, !m_time_running);
    assert_tag_debug_untracked_jul_11_2011(5189, update_queue_operation_allowed());
}

void c_simulation_world::disconnect(void)
{
    if (is_connected() || is_joining() || m_view_count > 0)
    {
        generate_event(_event_message, "networking:simulation:world: disconnected (state %s, %d views)", get_state_string(m_world_state), m_view_count);
    }
    remove_all_views();
    if (is_connected() || is_joining())
    {
        change_state_disconnected();
    }
}

void c_simulation_world::handle_view_establishment(c_simulation_view const * view, bool established)
{
    if (established && view == get_authority_view())
    {
        assert_tag_debug_untracked_jul_11_2011(6512, !is_authority());
        if (!is_synchronous())
        {
            simulation_reset();
        }
        if (!simulation_reset_in_progress())
        {
            send_player_acknowledgements(true);
        }
    }
}

void c_simulation_world::apply_simulation_queue_array(c_simulation_queue_array const * simulation_queue_array)
{
    apply_simulation_queue_array_internal(simulation_queue_array, true);
}

void c_simulation_world::apply_simulation_queue_array_remaining(c_simulation_queue_array const * simulation_queue_array)
{
    apply_simulation_queue_array_internal(simulation_queue_array, false);
}

bool c_simulation_world::simulation_queue_array_has_been_fully_applied(c_simulation_queue_array const * simulation_queue_array)
{
    bool fully_applied = true;
    c_simulation_queue_element const * const * iterator = simulation_queue_array->get_first_element();
    while (iterator != NULL)
    {
        c_simulation_queue_element const * element = simulation_queue_array->get_element(iterator);
        if (!element->m_flags.test(_simulation_queue_element_applied_bit))
        {
            fully_applied = false;
            break;
        }
        iterator = simulation_queue_array->get_next_element(iterator);
    }
    return fully_applied;
}

void c_simulation_world::simulation_queue_free(c_simulation_queue_element * element)
{
    assert_tag_debug_untracked_jul_11_2011(7504, element->m_type != _simulation_queue_element_type_none);
    assert_tag_debug_untracked_jul_11_2011(7505, element->m_data_size > 0);
    if (runs_simulation())
    {
        if (k_simulation_queue_bookkeeping_element_mask.test(element->m_type))
        {
            m_bookkeeping_simulation_queue.deallocate(element);
        }
        else
        {
            m_game_simulation_queue.deallocate(element);
        }
    }
}

void c_simulation_world::simulation_queue_enqueue(c_simulation_queue_element * element)
{
    assert_tag_debug_untracked_jul_11_2011(7525, element);
    assert_tag_debug_untracked_jul_11_2011(7526, element->m_type != _simulation_queue_element_type_none);
    assert_tag_debug_untracked_jul_11_2011(7527, element->m_data_size > 0);
    if (runs_simulation())
    {
        if (k_simulation_queue_bookkeeping_element_mask.test(element->m_type))
        {
            m_bookkeeping_simulation_queue.enqueue(element);
        }
        else
        {
            m_game_simulation_queue.enqueue(element);
        }
    }
}

void c_simulation_world::handle_view_activation(c_simulation_view const * view, bool active)
{
    if (active && view == get_authority_view() && is_joining())
    {
        update_client_join_progress();
    }
    if (view == get_authority_view() && is_active() && !active && view->get_view_establishment_mode() == _simulation_view_establishment_mode_joining)
    {
        generate_event(_event_message, "networking:simulation:world: view of authority has become inactive, moving world back to joining");
        change_state_joining(c_flags<long, unsigned long, 16>(0));
    }
}

long c_simulation_world::get_machine_index_by_identifier(s_machine_identifier const * remote_machine_identifier) const
{
    assert_tag_debug_untracked_jul_11_2011(6046, exists());
    assert_tag_debug_untracked_jul_11_2011(6047, m_watcher);
    return m_watcher->get_machine_index_by_identifier(remote_machine_identifier);
}

bool c_simulation_world::all_client_views_active(void) const
{
    bool result = true;
    if (is_authority() && m_world_state == _simulation_world_state_active && !is_local())
    {
        s_simulation_world_view_iterator iterator;
        c_simulation_view * view;
        iterator_begin(&iterator, (1 << _simulation_view_type_synchronous_to_remote_client) | (1 << _simulation_view_type_distributed_to_remote_client));
        while (iterator_next(&iterator, &view))
        {
            assert_tag_debug_untracked_jul_11_2011(6069, view);
            if (!view->active())
            {
                result = false;
                break;
            }
        }
    }
    return result;
}

void c_simulation_world::delete_all_players(void)
{
    for (long player_index = 0; player_index < 16; player_index++)
    {
        if (m_players[player_index].exists())
        {
            m_players[player_index].destroy();
        }
    }
}

void c_simulation_world::delete_all_actors(void)
{
    for (long actor_index = 0; actor_index < 16; actor_index++)
    {
        if (m_actors[actor_index].exists())
        {
            m_actors[actor_index].destroy();
        }
    }
}

void c_simulation_world::change_state_disconnected(void)
{
    assert_tag_debug_untracked_jul_11_2011(6722, exists());
    assert_tag_debug_untracked_jul_11_2011(6723, m_world_state!=_simulation_world_state_dead);
    if (m_world_state != _simulation_world_state_disconnected)
    {
        change_state_internal(_simulation_world_state_disconnected);
        m_state_timestamp = network_time_get();
    }
}

void c_simulation_world::change_state_dead(void)
{
    assert_tag_debug_untracked_jul_11_2011(6738, exists());
    if (!is_dead())
    {
        disconnect();
        change_state_internal(_simulation_world_state_dead);
    }
}

void c_simulation_world::change_state_handoff(void)
{
    assert_tag_debug_untracked_jul_11_2011(6756, exists());
    assert_tag_debug_untracked_jul_11_2011(6757, is_authority());
    if (is_active())
    {
        change_state_internal(_simulation_world_state_handoff);
    }
    else
    {
        change_state_leaving();
    }
}

void c_simulation_world::change_state_leaving(void)
{
    assert_tag_debug_untracked_jul_11_2011(6777, exists());
    if ((is_connected() || is_joining()) && m_world_state != _simulation_world_state_leaving)
    {
        change_state_internal(_simulation_world_state_leaving);
    }
}

char const * c_simulation_world::get_type_string(long world_type)
{
    char const * result = "<unknown>";
    switch (world_type)
    {
        case _simulation_world_type_none:
            result = "none";
            break;
        case _simulation_world_type_local:
            result = "local";
            break;
        case _simulation_world_type_local_playback:
            result = "local-playback";
            break;
        case _simulation_world_type_synchronous_authority:
            result = "sync-game-server";
            break;
        case _simulation_world_type_synchronous_client:
            result = "sync-game-client";
            break;
        case _simulation_world_type_synchronous_playback_authority:
            result = "sync-film-server";
            break;
        case _simulation_world_type_synchronous_playback_client:
            result = "sync-film-client";
            break;
        case _simulation_world_type_distributed_authority:
            result = "dist-server";
            break;
        case _simulation_world_type_distributed_client:
            result = "dist-client";
            break;
        default:
            break;
    }
    return result;
}

char const * c_simulation_world::get_state_string(long state)
{
    char const * result = "<unknown>";
    switch (state)
    {
        case _simulation_world_state_none:
            result = "none";
            break;
        case _simulation_world_state_dead:
            result = "dead";
            break;
        case _simulation_world_state_disconnected:
            result = "disconnected";
            break;
        case _simulation_world_state_joining:
            result = "joining";
            break;
        case _simulation_world_state_active:
            result = "active";
            break;
        case _simulation_world_state_handoff:
            result = "handoff";
            break;
        case _simulation_world_state_leaving:
            result = "leaving";
            break;
        default:
            break;
    }
    return result;
}

bool c_simulation_world::get_failure_status(long * failure_count, long * failure_timeout) const
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(6884, failure_count);
    assert_tag_debug_untracked_jul_11_2011(6885, failure_timeout);
    assert_tag_debug_untracked_jul_11_2011(6886, exists());
    if (!is_active() && !is_dead())
    {
        *failure_count = m_unsuccessful_join_attempts;
        *failure_timeout = network_time_since(m_last_active_timestamp);
        result = true;
    }
    return result;
}

void c_simulation_world::get_disconnected_status(long * disconnected_time_elapsed, long * disconnected_time_to_failure) const
{
    long time_since_state_change = network_time_since(m_last_active_timestamp);
    assert_tag_debug_untracked_jul_11_2011(6997, disconnected_time_elapsed);
    assert_tag_debug_untracked_jul_11_2011(6998, disconnected_time_to_failure);
    assert_tag_debug_untracked_jul_11_2011(6999, exists());
    assert_tag_debug_untracked_jul_11_2011(7000, m_world_state==_simulation_world_state_disconnected);
    *disconnected_time_elapsed = network_time_since(m_state_timestamp);
    *disconnected_time_to_failure = get_network_configuration().simulation.sub_0754.m_u32_077C - time_since_state_change;
}

void c_simulation_world::get_update_queue_status(long * next_update_dequeue, long * next_update_expected) const
{
    assert_tag_debug_untracked_jul_11_2011(7012, next_update_dequeue);
    assert_tag_debug_untracked_jul_11_2011(7013, next_update_expected);
    assert_tag_debug_untracked_jul_11_2011(7014, exists());
    assert_tag_debug_untracked_jul_11_2011(7015, !runs_simulation());
    *next_update_dequeue = m_update_queue_next_update_number_to_dequeue;
    *next_update_expected = update_queue_get_next_expected_update_number();
}

void c_simulation_update_history::initialize(void)
{
    m_flags.clear();
    m_flags.set(_initialized_bit, true);
}

void s_simulation_update_history_element::initialize(void)
{
    update_number = NONE;
    encoded_size = 0;
    encoded_update = NULL;
}

bool s_simulation_update_history_element::valid(void) const
{
    return update_number >= 0 && encoded_size > 0 && encoded_update != NULL;
}

void c_simulation_update_history::destroy(void)
{
    assert_tag_debug_untracked_jul_11_2011(7655, m_flags.test(_initialized_bit));
    for (long element_index = m_elements.first_element();
        element_index != NONE;
        element_index = m_elements.next_element(element_index))
    {
        s_simulation_update_history_element * element = &m_elements.get_element(element_index);
        free_history_element(element);
    }
    m_elements.clear();
    m_flags.clear();
}

void c_simulation_update_history::free_history_element(s_simulation_update_history_element * element)
{
    assert_tag_debug_untracked_jul_11_2011(7801, m_flags.test(_initialized_bit));
    assert_tag_debug_untracked_jul_11_2011(7802, element);
    assert_tag_debug_untracked_jul_11_2011(7803, element->valid());
    network_heap_free_block(
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        7805,
        13,
        element->encoded_update);
    element->initialize();
}

void c_simulation_update_history::get_range(s_simulation_update_range * range_out) const
{
    assert_tag_debug_untracked_jul_11_2011(7740, m_flags.test(_initialized_bit));
    range_out->initialize();
    if (m_elements.empty())
    {
        range_out->lower_bound = 0;
        range_out->upper_bound = 0;
    }
    else
    {
        range_out->lower_bound = m_elements.get_element(m_elements.first_element()).update_number;
        range_out->upper_bound = m_elements.get_element(m_elements.last_element()).update_number;
    }
    assert_tag_debug_untracked_jul_11_2011(7754, range_out->valid());
}

s_simulation_update_history_element const * c_simulation_update_history::get_element(long update_number) const
{
    s_simulation_update_history_element const * found_element = NULL;
    assert_tag_debug_untracked_jul_11_2011(7764, update_number >= 0);
    s_simulation_update_range history_range;
    get_range(&history_range);
    if (update_number >= history_range.lower_bound && update_number <= history_range.upper_bound)
    {
        bool found = false;
        for (long element_index = m_elements.first_element();
            element_index != NONE;
            element_index = m_elements.next_element(element_index))
        {
            s_simulation_update_history_element const * element = &m_elements.get_element(element_index);
            assert_tag_debug_untracked_jul_11_2011(7781, element->valid());
            if (element->update_number == update_number)
            {
                found_element = element;
                found = true;
                break;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(7791, found);
    }
    return found_element;
}

s_simulation_update_history_element const * c_simulation_world::get_simulation_update_history_element(long update_number) const
{
    s_simulation_update_history_element const * element = NULL;
    if (is_synchronous())
    {
        element = m_update_history.get_element(update_number);
    }
    return element;
}

bool c_simulation_world::get_simulation_update_history_range(s_simulation_update_range * range) const
{
    bool result = false;
    if (is_synchronous())
    {
        m_update_history.get_range(range);
        result = true;
    }
    return result;
}

void c_simulation_world::initialize_world(e_game_simulation_type simulation_type, e_game_playback_type playback_type, bool reset_next_update_number, bool allow_update_history, c_simulation_type_collection * type_collection, c_simulation_watcher * watcher, c_simulation_distributed_world * distributed_world)
{
    assert_tag_debug_untracked_jul_11_2011(160, type_collection);
    assert_tag_debug_untracked_jul_11_2011(161, watcher);
    assert_tag_debug_untracked_jul_11_2011(162, m_world_type==_simulation_world_type_none);
    m_watcher = watcher;
    if (playback_type != _game_playback_none)
    {
        switch (playback_type)
        {
            case _game_playback_local:
                m_world_type = _simulation_world_type_local_playback;
                break;
            case _game_playback_network_server:
                m_world_type = _simulation_world_type_synchronous_playback_authority;
                break;
            case _game_playback_network_client:
                m_world_type = _simulation_world_type_synchronous_playback_client;
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(188, false, "unreachable");
                break;
        }
    }
    else
    {
        switch (simulation_type)
        {
            case _game_simulation_local:
                m_world_type = _simulation_world_type_local;
                break;
            case _game_simulation_synchronous_server:
                m_world_type = _simulation_world_type_synchronous_authority;
                break;
            case _game_simulation_synchronous_client:
                m_world_type = _simulation_world_type_synchronous_client;
                break;
            case _game_simulation_distributed_server:
                m_world_type = _simulation_world_type_distributed_authority;
                break;
            case _game_simulation_distributed_client:
                m_world_type = _simulation_world_type_distributed_client;
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(217, false, "unreachable");
                break;
        }
    }
    assert_tag_debug_untracked_jul_11_2011(221, m_world_type>_simulation_world_type_none && m_world_type<k_simulation_world_type_count);
    m_world_state = _simulation_world_state_none;
    m_time_running = false;
    m_time_immediate_update = false;
    m_attached_to_map = false;
    m_out_of_sync = false;
    if (reset_next_update_number)
    {
        m_next_update_number = 0;
        m_acknowledged_update_number = NONE;
    }
    m_gamestate_flushed = false;
    m_gamestate_flushed_outside_game_tick = false;
    m_gamestate_flush_client_skip = false;
    m_gamestate_modified_initial_state = false;
    m_unsuccessful_join_attempts = 0;
    m_loading_in_progress = false;
    m_last_active_timestamp = network_time_get();
    m_next_view_establishment_identifier = 0;
    m_joining_total_wait_msec = 0;
    m_map_reset_since_last_active = true;
    m_maximum_queued_updates = 128;
    m_update_queue_state = 0;
    m_update_queue_state_timestamp = NONE;
    if (is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(254, distributed_world);
        m_distributed_world = distributed_world;
        m_distributed_world->m_entity_manager.initialize();
        m_distributed_world->m_event_manager.initialize(&m_distributed_world->m_entity_manager);
        m_distributed_world->m_entity_database.initialize(this, &m_distributed_world->m_entity_manager, type_collection);
        m_distributed_world->m_event_handler.initialize(this, &m_distributed_world->m_event_manager, type_collection, &m_distributed_world->m_entity_database);
    }
    if (runs_simulation())
    {
        m_bookkeeping_simulation_queue.initialize(simulation_update_encoding_get_maximum_encoded_size_of_bookkeeping_queue());
        m_game_simulation_queue.initialize(simulation_update_encoding_get_maximum_encoded_size_of_game_simulation_queue());
    }
    if (!runs_simulation())
    {
        update_queue_initialize();
    }
    m_view_count = 0;
    memset(m_views, 0, sizeof(m_views));
    m_local_machine_identifier_valid = false;
    m_local_machine_index = NONE;
    if (allow_update_history && is_synchronous())
    {
        m_update_history.initialize();
    }
    m_unknown_1D24 = NONE;
    m_unknown_1D28 = NONE;
    m_wants_all_updates_consumed = false;
    m_local_input_processing_statistics.initialize(2000);
    m_synchronous_client_input_delay_statistics.initialize(2000);
    m_synchronous_action_send_delay_statistics.initialize(2000);
    m_host_input_use_delay_statistics.initialize(2000);
    m_host_update_send_delay_statistics.initialize(2000);
    for (long machine_index = 0; machine_index < m_update_queue_length_statistics.get_count(); machine_index++)
    {
        m_update_queue_length_statistics[machine_index].initialize(2000);
    }
    m_update_queue_delays_statistics.initialize(2000);
    change_state_disconnected();
    generate_event(_event_message, "networking:simulation:world: initialize_world called.");
}

void c_simulation_world::reset_world(void)
{
    if (!main_game_reset_in_progress())
    {
        assert_tag_debug_untracked_jul_11_2011(326, !is_authority());
    }
    m_time_immediate_update = false;
    m_out_of_sync = false;
    m_gamestate_flushed = false;
    m_gamestate_flushed_outside_game_tick = false;
    m_gamestate_modified_initial_state = false;
    m_map_reset_since_last_active = true;
    if (is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(343, m_distributed_world);
        m_distributed_world->m_entity_manager.reset();
        m_distributed_world->m_event_manager.reset();
        m_distributed_world->m_entity_database.reset();
        c_simulation_event_handler::reset();
        simulation_object_glue_notify_simulation_world_reset();
        delete_all_actors();
    }
    if (runs_simulation())
    {
        m_game_simulation_queue.clear();
    }
    if (time_running())
    {
        time_stop();
    }
    if (!runs_simulation())
    {
        update_queue_reset();
    }
    generate_event(_event_message, "networking:simulation:world: reset_world called.");
}

void c_simulation_world::destroy_world(bool destroy_update_history)
{
    assert_tag_debug_untracked_jul_11_2011(383, m_world_type!=_simulation_world_type_none);
    disconnect();
    assert_tag_debug_untracked_jul_11_2011(389, !time_running());
    assert_tag_debug_untracked_jul_11_2011(392, m_view_count>=0 && m_view_count<=k_simulation_world_maximum_views);
    while (m_view_count > 0)
    {
        simulation_remove_view_from_world(m_views[m_view_count - 1]);
    }
    delete_all_players();
    delete_all_actors();
    if (is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(405, m_distributed_world);
        m_distributed_world->m_event_handler.destroy();
        m_distributed_world->m_entity_database.destroy();
        m_distributed_world->m_entity_manager.destroy();
        m_distributed_world->m_event_manager.destroy();
        simulation_object_glue_notify_simulation_world_reset();
    }
    if (runs_simulation())
    {
        m_bookkeeping_simulation_queue.dispose();
        m_game_simulation_queue.dispose();
    }
    else
    {
        update_queue_reset();
    }
    assert_tag_debug_untracked_jul_11_2011(426, m_update_queue_head==NULL);
    assert_tag_debug_untracked_jul_11_2011(427, m_update_queue_tail==NULL);
    m_watcher = NULL;
    m_distributed_world = NULL;
    if (destroy_update_history && is_synchronous())
    {
        m_update_history.destroy();
    }
    m_world_type = _simulation_world_type_none;
}

long c_simulation_world::attach_view(c_simulation_view * view)
{
    assert_tag_debug_untracked_jul_11_2011(1511, exists());
    assert_tag_debug_untracked_jul_11_2011(1513, view);
    assert_tag_debug_untracked_jul_11_2011(1514, view->exists());
    assert_tag_debug_untracked_jul_11_2011(1515, view->get_world()==NULL);
    assert_tag_debug_untracked_jul_11_2011(1516, view->get_world_view_index()==NONE);
    assert_tag_debug_untracked_jul_11_2011(1518, m_view_count<k_simulation_world_maximum_views);
    long view_index;
    for (view_index = 0; view_index < 15; view_index++)
    {
        if (m_views[view_index] == NULL)
        {
            m_views[view_index] = view;
            m_view_count++;
            break;
        }
    }
    assert_tag_debug_untracked_jul_11_2011(1530, view_index>=0 && view_index<k_simulation_world_maximum_views);
    return view_index;
}

c_flags_no_init<long, unsigned long, 16> c_simulation_world::get_player_exists_mask(void) const
{
    long i;
    c_flags_no_init<long, unsigned long, 16> mask;
    mask.clear();
    assert_tag_debug_untracked_jul_11_2011(1908, exists());
    assert_tag_debug_untracked_jul_11_2011(1909, is_authority());
    for (i = 0; i < 16; i++)
    {
        c_simulation_player const * player = &m_players[i];
        if (player->exists())
        {
            mask.set(i, true);
        }
    }
    return mask;
}

c_flags_no_init<long, unsigned long, 16> c_simulation_world::get_player_in_game_mask(void) const
{
    assert_tag_debug_untracked_jul_11_2011(1928, exists());
    assert_tag_debug_untracked_jul_11_2011(1929, is_authority());
    assert_tag_debug_untracked_jul_11_2011(1930, m_watcher);
    return m_watcher->get_player_in_game_mask();
}

long c_simulation_world::control_stream_get_unit_index(long control_index) const
{
    long unit_index = NONE;
    if (control_index < 16)
    {
        long player_absolute_index = control_index;
        player_datum const * player = static_cast<player_datum const *>(player_try_and_get_absolute(player_absolute_index));
        if (player != NULL)
        {
            unit_index = player->unit_index;
        }
    }
    else if (control_index < 32)
    {
        long simulation_actor_index = control_index - 16;
        assert_tag_debug_untracked_jul_11_2011(2550, simulation_actor_index>=0 && simulation_actor_index<k_network_maximum_actors_per_simulation);
        if (m_actors[simulation_actor_index].exists())
        {
            unit_index = m_actors[simulation_actor_index].get_unit_index();
        }
    }
    return unit_index;
}

void c_simulation_world::verify_player_activation(void) const
{
    if (is_authority() && is_distributed())
    {
        long player_index;
        c_flags_no_init<long, unsigned long, 16> player_acknowledged_mask = get_acknowledged_player_mask();
        for (player_index = 0; player_index < 16; player_index++)
        {
            c_simulation_player const * player = &m_players[player_index];
            if (player->exists() && player->active())
            {
                assert_tag_debug_untracked_jul_11_2011(4394, player_acknowledged_mask.test(player_index));
                s_player_identifier player_identifier;
                player->get_identifier(&player_identifier);
                assert_tag_debug_untracked_jul_11_2011(4398, m_watcher->get_player_is_in_game(player_index, &player_identifier));
            }
        }
    }
}

void c_simulation_world::update_player_activation(void)
{
    long i;
    c_flags_no_init<long, unsigned long, 16> acknowledged_mask = get_acknowledged_player_mask();
    for (i = 0; i < 16; i++)
    {
        c_simulation_player * player = &m_players[i];
        if (player->exists() && !player->active())
        {
            s_player_identifier player_identifier;
            player->get_identifier(&player_identifier);
            if (m_watcher->get_player_is_in_game(i, &player_identifier) && acknowledged_mask.test(i) && !player->pending_deletion())
            {
                generate_event(_event_message, "networking:simulation:world: player %d going active", i);
                player->set_active(true);
            }
        }
    }
    verify_player_activation();
}

bool c_simulation_world::authority_join_timeout_expired(void) const
{
    bool expired = false;
    assert_tag_debug_untracked_jul_11_2011(4453, is_authority());
    long total_wait_time_msec = m_joining_total_wait_msec;
    if (m_world_state == _simulation_world_state_joining)
    {
        total_wait_time_msec += network_time_since(m_state_timestamp);
    }
    expired = (total_wait_time_msec >= get_network_configuration().simulation.sub_0754.m_u32_0764);
    if (network_globals.m_channel_idle_timeout_seconds != 0)
    {
        expired = false;
    }
    return expired;
}

bool c_simulation_world::view_has_acknowledged_active_players(c_simulation_view const * view) const
{
    c_flags_no_init<long, unsigned long, 16> acknowledged_player_mask = view->get_acknowledged_player_mask();
    c_flags_no_init<long, unsigned long, 16> player_active_mask = get_player_active_mask();
    assert_tag_debug_untracked_jul_11_2011(4487, view);
    bool acknowledged = ((acknowledged_player_mask & player_active_mask) == player_active_mask);
    return acknowledged;
}

void c_simulation_world::recreate_players(e_game_simulation_type simulation_type)
{
    delete_all_players();
    c_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next())
    {
        player_datum * player = iterator.get_datum();
        if (!player->flags.test(_player_left_game_bit))
        {
            create_player(iterator.get_index(), simulation_type);
        }
    }
}

long c_simulation_world::create_actor(long simulation_actor_index, long unit_index)
{
    long new_actor_index = simulation_actor_index;
    assert_tag_debug_untracked_jul_11_2011(4886, is_distributed() || is_playback());
    if (new_actor_index == NONE)
    {
        for (long actor_index = 0; actor_index < 16; actor_index++)
        {
            if (!m_actors[actor_index].exists())
            {
                new_actor_index = actor_index;
                break;
            }
        }
    }
    if (new_actor_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(4905, new_actor_index>=0 && new_actor_index<k_network_maximum_actors_per_simulation);
        assert_tag_debug_untracked_jul_11_2011(4906, !m_actors[new_actor_index].exists());
        m_actors[new_actor_index].initialize(this, new_actor_index, unit_index);
    }
    return new_actor_index;
}

void c_simulation_world::distribute_update(simulation_update const * update, s_simulation_update_metadata const * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(1061, update);
    assert_tag_debug_untracked_jul_11_2011(1062, is_authority());
    if (is_synchronous())
    {
        synchronous_authority_dispatch_update(update, metadata);
    }
    if (is_distributed())
    {
        c_flags_no_init<long, unsigned long, 16> player_flags;
        player_flags.set_unsafe(update->player_flags);
        distributed_authority_dispatch_player_actions(player_flags, update->player_actions);
        distributed_authority_dispatch_actor_control(
            *reinterpret_cast<unsigned long const *>(update->m_data_0B90),
            reinterpret_cast<unit_control_data const *>(update->m_data_0B90 + 0x48));
    }
}

bool c_simulation_world::apply_simulation_queue_element(c_simulation_queue_element const * element)
{
    bool applied = false;
    if (!element->m_flags.test(_simulation_queue_element_applied_bit))
    {
        switch (static_cast<e_simulation_queue_element_type>(element->m_type))
        {
            case _simulation_queue_element_type_1:
                simulation_queue_event_apply(element);
                break;
            case _simulation_queue_element_type_entity_creation:
                simulation_queue_entity_creation_apply(element);
                break;
            case _simulation_queue_element_type_entity_update:
                simulation_queue_entity_update_apply(element);
                break;
            case _simulation_queue_element_type_entity_deletion:
                simulation_queue_entity_deletion_apply(element);
                break;
            case _simulation_queue_element_type_entity_promotion:
                simulation_queue_entity_promotion_apply(element);
                break;
            case _simulation_queue_element_type_game_global_event:
                simulation_queue_game_global_event_apply(element);
                break;
            case _simulation_queue_element_type_game_global_bookkeeping_event:
                simulation_queue_game_global_bookkeeping_event_apply(element);
                break;
            case _simulation_queue_element_type_player_event:
                simulation_queue_player_event_apply(element);
                break;
            case _simulation_queue_element_type_player_update:
                simulation_queue_player_update_apply(element);
                break;
            case _simulation_queue_element_type_object_glue_delete:
                simulation_queue_object_glue_delete_apply(element);
                break;
            case _simulation_queue_element_type_sandbox_event:
                simulation_queue_sandbox_event_apply(element);
                break;
            case _simulation_queue_element_type_script:
                simulation_queue_script_event_apply(element);
                break;
            case _simulation_queue_element_type_coop_spawn_request:
                simulation_queue_coop_spawn_event_apply(element);
                break;
            case _simulation_queue_element_type_player_loadout_request:
                simulation_queue_player_loadout_event_apply(element);
                break;
            case _simulation_queue_element_type_synchronous_migration:
                simulation_queue_synchronous_migration_event_apply(element);
                break;
            default:
                generate_event(_event_error, "networking:simulation:world: apply_simulation_queue() unknown/invalid element type %d", element->m_type);
                break;
        }
        element->flag_as_applied();
        applied = true;
    }
    return applied;
}

void c_simulation_world::apply_simulation_queue(c_simulation_queue const * simulation_queue)
{
    assert_tag_debug_untracked_jul_11_2011(7170, simulation_queue);
    if (simulation_queue->queued_count() > 0)
    {
        c_simulation_queue_element const * element = simulation_queue->get_first_element();
        long total_count = 0;
        long queued_bytes = 0;
        while (element != NULL)
        {
            if (apply_simulation_queue_element(element))
            {
                total_count++;
                queued_bytes += element->get_size_in_bytes();
            }
            else
            {
                vassert_tag_debug_untracked_jul_11_2011(7189, false, "unreachable");
            }
            element = simulation_queue->get_next_element(const_cast<c_simulation_queue_element *>(element));
        }
        if (total_count != simulation_queue->queued_count())
        {
            generate_event(_event_error, "networking:simulation:world: simulation queue from simulation update count mismatch [%d != %d]", total_count, simulation_queue->queued_count());
        }
        if (queued_bytes != simulation_queue->queued_size_in_bytes())
        {
            generate_event(_event_error, "networking:simulation:world: simulation queue from simulation update size mismatch [%d != %d]", queued_bytes, simulation_queue->queued_size_in_bytes());
        }
    }
}

void c_simulation_world::simulation_queue_dispatch_queue_element_message(e_simulation_queue_element_type element_type, unsigned char const * data, long data_size)
{
    c_simulation_view * authority_view = get_authority_view();
    if (authority_view != NULL)
    {
        unsigned char message_buffer[sizeof(s_network_message_update_queue_element) + k_simulation_queue_size_max];
        s_network_message_update_queue_element * message = reinterpret_cast<s_network_message_update_queue_element *>(message_buffer);
        void * payload = message_buffer + sizeof(s_network_message_update_queue_element);
        message->element_type = element_type;
        memcpy(payload, data, data_size);
        authority_view->send_message(static_cast<e_network_message_type>(45), data_size + sizeof(s_network_message_update_queue_element), message_buffer, false, false);
    }
}

bool simulation_update_decode_and_free_allocated_buffer(unsigned char * buffer, long size, simulation_update * update, e_network_game_memory_block_type block_type, bool allow_failure)
{
    bool success = false;
    c_bitstream bitstream(buffer, size);
    bitstream.begin_reading();
    success = simulation_update_decode(&bitstream, update, allow_failure);
    bitstream.finish_reading();
    network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 7891, block_type, buffer);
    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 7892, block_type, buffer);
    return success;
}

void c_simulation_world::process_input(unsigned long valid_user_mask, s_static_array<s_player_action, 4> const & user_actions)
{
    assert_tag_debug_untracked_jul_11_2011(579, exists());
    m_local_input_processing_statistics.add_event(1);
    if (runs_simulation())
    {
        for (e_input_user_index user_index = first_input_user();
            user_index != _input_user_none;
            user_index = next_input_user(user_index))
        {
            if (TEST_BIT(valid_user_mask, user_index))
            {
                c_simulation_player * player = find_player_by_machine(&m_local_machine_identifier, user_index);
                if (player != NULL)
                {
                    player->handle_local_input(&user_actions[user_index]);
                }
            }
        }
    }
    else if (m_world_type == _simulation_world_type_synchronous_client)
    {
        c_simulation_view * view = get_authority_view();
        assert_tag_debug_untracked_jul_11_2011(610, view);
        view->dispatch_synchronous_actions(valid_user_mask, user_actions);
    }
    else
    {
        is_playback();
    }
}

void c_simulation_world::process_actor_control(long simulation_actor_index, unit_control_data const * control_data)
{
    assert_tag_debug_untracked_jul_11_2011(626, exists());
    assert_tag_debug_untracked_jul_11_2011(627, simulation_actor_index>=0 && simulation_actor_index<k_network_maximum_actors_per_simulation);
    if (is_authority() && m_actors[simulation_actor_index].exists())
    {
        m_actors[simulation_actor_index].handle_authority_control(control_data);
    }
}

void c_simulation_world::generate_player_motion_and_prediction(void)
{
    if (runs_simulation())
    {
        for (e_input_user_index user_index = first_input_user();
            user_index != _input_user_none;
            user_index = next_input_user(user_index))
        {
            c_simulation_player * player = find_player_by_machine(&m_local_machine_identifier, user_index);
            if (player != NULL)
            {
                player->update_motion_and_prediction();
            }
        }
    }
}

void c_simulation_world::process_playback_events(void)
{
    bool should_stop = false;
    assert_tag_debug_untracked_jul_11_2011(669, exists());
    assert_tag_debug_untracked_jul_11_2011(670, m_time_running);
    long event_position;
    e_simulation_playback_event event;
    long event_time;
    while (!should_stop && update_queue_retrieve_event(&event, &event_time, &event_position))
    {
        switch (static_cast<long>(event))
        {
            case 0:
                generate_event(_event_message, "networking:simulation:world: executing playback-revert #%d/%d", event_time, event_position);
                simulation_saved_film_revert(event_time, event_position);
                should_stop = true;
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(687, false, "unreachable");
                break;
        }
    }
}

void c_simulation_world::build_machine_properties(simulation_update * update)
{
    for (long machine_index = 0; machine_index < 16; machine_index++)
    {
        long rtt_ms = m_watcher->get_machine_RTT_latency_ms(machine_index);
        if (rtt_ms != NONE)
        {
            float rtt_seconds = static_cast<float>(rtt_ms) / 1000.0f;
            (*reinterpret_cast<s_static_array<long, 16> *>(update->m_data_0B90 + (0x1C88 - 0x0B90)))[machine_index] = game_seconds_to_ticks_round(rtt_seconds);
            (*reinterpret_cast<s_static_array<long, 16> *>(update->m_data_0B90 + (0x1C88 - 0x0B90)))[machine_index] =
                (((*reinterpret_cast<s_static_array<long, 16> *>(update->m_data_0B90 + (0x1C88 - 0x0B90)))[machine_index] > 0 ? (*reinterpret_cast<s_static_array<long, 16> *>(update->m_data_0B90 + (0x1C88 - 0x0B90)))[machine_index] : 0) < 10)
                ? ((*reinterpret_cast<s_static_array<long, 16> *>(update->m_data_0B90 + (0x1C88 - 0x0B90)))[machine_index] > 0 ? (*reinterpret_cast<s_static_array<long, 16> *>(update->m_data_0B90 + (0x1C88 - 0x0B90)))[machine_index] : 0)
                : 10;
            reinterpret_cast<c_flags_no_init<long, unsigned long, 16> *>(update->m_data_0B90 + (0x1C84 - 0x0B90))->set(machine_index, true);
        }
    }
}

void c_simulation_world::go_out_of_sync(bool determinism_failure)
{
    bool ignore_out_of_sync = false;
    assert_tag_debug_untracked_jul_11_2011(1105, exists());
    assert_tag_debug_untracked_jul_11_2011(1106, !runs_simulation() || is_synchronous_authority_joining_receiving_updates());
    ignore_out_of_sync = network_globals.m_ignore_out_of_sync;
    if (!m_out_of_sync && !ignore_out_of_sync)
    {
        generate_event(_event_warning, "networking:simulation:world: going out of sync at next-update #%d [determinism-failure %s]",
            m_next_update_number, determinism_failure ? "YES" : "NO");
        if (determinism_failure)
        {
            if (game_is_authoritative_playback())
            {
                determinism_debug_manager_notify_out_of_sync();
            }
            else
            {
                determinism_debug_manager_enable_logging(false);
                network_globals.m_security_challenges_never_timeout = true;
            }
        }
        network_life_cycle_notify_out_of_sync(determinism_failure);
        saved_film_manager_notify_out_of_sync();
        m_out_of_sync = true;
        m_out_of_sync_determinism_failure = determinism_failure;
    }
}

void c_simulation_world::notify_playback_control(e_network_synchronous_playback_control control, long identifier, long update_number)
{
    assert_tag_debug_untracked_jul_11_2011(1204, exists());
    assert_tag_debug_untracked_jul_11_2011(1205, is_playback());
    if (is_authority())
    {
        s_simulation_world_view_iterator iterator;
        c_simulation_view * view;
        iterator_begin(&iterator, 4);
        while (iterator_next(&iterator, &view))
        {
            assert_tag_debug_untracked_jul_11_2011(1216, view);
            view->dispatch_synchronous_playback_control(control, identifier, update_number);
        }
    }
}

void c_simulation_world::time_start(long next_update_number, bool flush_update_queue)
{
    assert_tag_debug_untracked_jul_11_2011(1252, exists());
    assert_tag_debug_untracked_jul_11_2011(1253, !m_time_running);
    if (is_playback())
    {
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1263, m_local_machine_index!=NONE);
    }
    assert_tag_debug_untracked_jul_11_2011(1267, next_update_number>=0);
    m_next_update_number = next_update_number;
    if (!runs_simulation())
    {
        update_queue_start(next_update_number, flush_update_queue);
    }
    m_time_running = true;
}

long c_simulation_world::time_get_available(bool * out_match_remote_time, long * out_updates_available)
{
    long updates_available = 0;
    long time_available = 0;
    bool match_remote_time = false;
    assert_tag_debug_untracked_jul_11_2011(1313, exists());
    if (m_time_running)
    {
        updates_available = 0x7FFFFFFF;
        time_available = 0x7FFFFFFF;
        switch (m_world_type)
        {
            case _simulation_world_type_local:
                break;
            case _simulation_world_type_local_playback:
                updates_available = update_queue_get_available_updates();
                time_available = updates_available;
                break;
            case _simulation_world_type_synchronous_authority:
                time_available = synchronous_authority_get_maximum_updates(NULL);
                break;
            case _simulation_world_type_synchronous_playback_authority:
            {
                long max_updates = synchronous_authority_get_maximum_updates(NULL);
                updates_available = update_queue_get_available_updates();
                time_available = updates_available > max_updates ? max_updates : updates_available;
                break;
            }
            case _simulation_world_type_distributed_authority:
                break;
            case _simulation_world_type_synchronous_client:
            case _simulation_world_type_synchronous_playback_client:
                updates_available = update_queue_get_available_updates();
                time_available = updates_available;
                match_remote_time = true;
                break;
            case _simulation_world_type_distributed_client:
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(1374, false, "unreachable");
                break;
        }
    }
    assert_tag_debug_untracked_jul_11_2011(1378, time_available>=0 && time_available<=updates_available);
    if (out_updates_available != NULL)
    {
        *out_updates_available = updates_available;
    }
    if (out_match_remote_time != NULL)
    {
        *out_match_remote_time = match_remote_time;
    }
    return time_available;
}

float c_simulation_world::time_get_network_induced_update_rate_varinace_ms(void)
{
    float variance_ms = 0.0f;
    {
        s_simulation_world_view_iterator iterator;
        c_simulation_view * view;
        iterator_begin(&iterator, 2);
        while (iterator_next(&iterator, &view))
        {
            c_network_channel_manager * observer = m_watcher->get_observer();
            s_network_managed_channel_status status;
            {
                long channel_index = view->get_channel_index();
                observer->get_channel_status(channel_index, &status);
                float slow_rtt_scale = get_network_configuration().simulation.sub_0754.m_f32_084C;
                float fast_rtt_scale = get_network_configuration().simulation.sub_0754.m_f32_0850;
                variance_ms = real_max(
                    status.slow_rtt_variance_ms * slow_rtt_scale,
                    *reinterpret_cast<float const *>(&status.m_pad_2C) * fast_rtt_scale);
            }
        }
    }
    return variance_ms;
}

void c_simulation_world::detach_view(c_simulation_view const * view, long view_index)
{
    assert_tag_debug_untracked_jul_11_2011(1540, exists());
    assert_tag_debug_untracked_jul_11_2011(1542, view);
    assert_tag_debug_untracked_jul_11_2011(1543, view->exists());
    assert_tag_debug_untracked_jul_11_2011(1544, view->get_world()==this);
    assert_tag_debug_untracked_jul_11_2011(1546, m_view_count>0);
    assert_tag_debug_untracked_jul_11_2011(1547, view_index>=0 && view_index<k_simulation_world_maximum_views);
    assert_tag_debug_untracked_jul_11_2011(1548, m_views[view_index]==view);
    m_views[view_index] = NULL;
    m_view_count--;
}

long c_simulation_world::synchronous_authority_get_maximum_update_queue_size(long threshold_queue_length, c_flags<long, unsigned long, 15> * out_limiting_view_mask)
{
    long maximum_queue_length = 0;
    if (out_limiting_view_mask != NULL)
    {
        out_limiting_view_mask->clear();
    }
    s_simulation_world_view_iterator iterator;
    c_simulation_view * view;
    iterator_begin(&iterator, 4);
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(1979, view);
        if (!view->active())
        {
        }
        else
        {
            long queue_length;
            bool valid = view->synchronous_client_get_implied_queue_length(m_next_update_number, &queue_length);
            if (valid)
            {
                if (queue_length > maximum_queue_length)
                {
                    maximum_queue_length = queue_length;
                }
                if (out_limiting_view_mask != NULL && queue_length >= threshold_queue_length)
                {
                    out_limiting_view_mask->set(view->get_world_view_index(), true);
                }
            }
        }
    }
    return maximum_queue_length;
}

long c_simulation_world::synchronous_authority_get_maximum_updates(c_flags<long, unsigned long, 15> * out_limiting_view_mask)
{
    long available_updates = 0x7FFFFFFF;
    if (out_limiting_view_mask != NULL)
    {
        out_limiting_view_mask->clear();
    }
    c_flags<long, unsigned long, 15> limiting_views(0);
    long maximum_queued_updates = m_maximum_queued_updates;
    long queue_size = synchronous_authority_get_maximum_update_queue_size(1, &limiting_views);
    available_updates = (maximum_queued_updates - queue_size < 0) ? 0 : (maximum_queued_updates - queue_size);
    if (out_limiting_view_mask != NULL && available_updates == 0)
    {
        *out_limiting_view_mask |= limiting_views;
    }
    if (available_updates != 0)
    {
        s_simulation_world_view_iterator iterator;
        c_simulation_view * view;
        iterator_begin(&iterator, 4);
        while (iterator_next(&iterator, &view))
        {
            if (view->observer_channel_backlogged(static_cast<e_network_message_type>(39), false))
            {
                available_updates = 0;
                view->observer_channel_set_waiting_on_backlog(static_cast<e_network_message_type>(39), false);
                if (out_limiting_view_mask != NULL)
                {
                    out_limiting_view_mask->set(view->get_world_view_index(), true);
                }
            }
        }
    }
    return available_updates;
}

void c_simulation_world::synchronous_authority_dispatch_update(simulation_update const * update, s_simulation_update_metadata const * metadata)
{
    s_simulation_update_metadata dispatch_metadata;
    assert_tag_debug_untracked_jul_11_2011(2076, is_authority());
    assert_tag_debug_untracked_jul_11_2011(2077, is_synchronous());
    if (metadata->flags.test(_simulation_update_from_saved_film_bit))
    {
        memcpy(&dispatch_metadata, metadata, sizeof(dispatch_metadata));
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(2087, metadata->flags.test(_simulation_update_from_local_simulation_bit));
        memset(&dispatch_metadata, 0, sizeof(dispatch_metadata));
        dispatch_metadata.flags.set(_simulation_update_from_synchronous_update_bit, true);
    }
    s_simulation_world_view_iterator iterator;
    c_simulation_view * view;
    iterator_begin(&iterator, 4);
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(2102, view);
        view->dispatch_synchronous_update(update, &dispatch_metadata);
    }
}

void c_simulation_world::distributed_authority_dispatch_player_actions(c_flags_no_init<long, unsigned long, 16> valid_mask, s_player_action const * player_actions)
{
    assert_tag_debug_untracked_jul_11_2011(2567, player_actions);
    assert_tag_debug_untracked_jul_11_2011(2568, is_authority());
    assert_tag_debug_untracked_jul_11_2011(2569, is_distributed());
    for (long player_index = 0; player_index < 16; player_index++)
    {
        if (m_players[player_index].exists() && valid_mask.test(player_index))
        {
            s_player_motion motion;
            if (m_players[player_index].build_motion_data(&player_actions[player_index], false, &motion))
            {
                long control_index = m_players[player_index].get_control_index();
                s_machine_identifier player_machine_identifier;
                m_players[player_index].get_machine_identifier(&player_machine_identifier);
                s_simulation_world_view_iterator iterator;
                c_simulation_view * view;
                iterator_begin(&iterator, 16);
                while (iterator_next(&iterator, &view))
                {
                    assert_tag_debug_untracked_jul_11_2011(2599, view);
                    if (view->get_control_view() != NULL)
                    {
                        view->get_control_view()->prefetch_motion_memory(control_index);
                    }
                    s_machine_identifier view_machine_identifier;
                    view->get_machine_identifier(&view_machine_identifier);
                    if (memcmp(&view_machine_identifier, &player_machine_identifier, sizeof(s_machine_identifier)) != 0)
                    {
                        c_replication_control_view * control_view = view->get_control_view();
                        if (control_view != NULL)
                        {
                            control_view->send_motion(control_index, &motion);
                        }
                    }
                }
            }
        }
    }
}

void c_simulation_world::distributed_authority_dispatch_actor_control(unsigned long valid_mask, unit_control_data const * actor_control)
{
    assert_tag_debug_untracked_jul_11_2011(2636, actor_control);
    assert_tag_debug_untracked_jul_11_2011(2637, is_authority());
    assert_tag_debug_untracked_jul_11_2011(2638, is_distributed());
    for (long actor_index = 0; actor_index < 16; actor_index++)
    {
        if (m_actors[actor_index].exists() && TEST_BIT(valid_mask, actor_index))
        {
            s_player_motion motion;
            if (m_actors[actor_index].build_motion_data(&actor_control[actor_index], &motion))
            {
                long control_index = m_actors[actor_index].get_control_index();
                s_simulation_world_view_iterator iterator;
                c_simulation_view * view;
                iterator_begin(&iterator, 16);
                while (iterator_next(&iterator, &view))
                {
                    c_replication_control_view * control_view = view->get_control_view();
                    if (control_view != NULL)
                    {
                        control_view->send_motion(control_index, &motion);
                    }
                }
            }
        }
    }
}

c_simulation_player * c_simulation_world::find_player_by_machine(s_machine_identifier const * machine_identifier, e_input_user_index input_user_index)
{
    c_simulation_player * player = NULL;
    assert_tag_debug_untracked_jul_11_2011(4519, machine_identifier);
    assert_tag_debug_untracked_jul_11_2011(4520, VALID_INDEX(input_user_index, k_number_of_input_users));
    long machine_index = players_get_machine_index(machine_identifier);
    if (machine_index != NONE)
    {
        for (long player_index = 0; player_index < 16; player_index++)
        {
            if (m_players[player_index].exists())
            {
                long player_datum_index = m_players[player_index].get_player_index();
                ::player_datum const * player_datum = DATUM_GET(player_data, ::player_datum, player_datum_index);
                if (player_datum->machine_index == machine_index && player_datum->machine_input_user_index == input_user_index)
                {
                    assert_tag_debug_untracked_jul_11_2011(4542, !player_datum->flags.test(_player_left_game_bit));
                    player = &m_players[player_index];
                    assert_tag_debug_untracked_jul_11_2011(4548, player->exists());
                    break;
                }
            }
        }
    }
    return player;
}

void c_simulation_world::send_player_acknowledgements(bool force_acknowledgement)
{
    assert_tag_debug_untracked_jul_11_2011(4610, exists());
    assert_tag_debug_untracked_jul_11_2011(4611, !is_authority());
    assert_tag_debug_untracked_jul_11_2011(4612, m_watcher);
    c_simulation_view * authority_view = get_authority_view();
    if (authority_view != NULL && authority_view->established())
    {
        c_flags<long, unsigned long, 16> machine_valid_mask;
        s_machine_identifier machine_identifiers[16];
        s_network_message_player_acknowledge message;
        if (m_watcher->get_pending_acknowledgement(
            force_acknowledgement,
            &machine_valid_mask,
            machine_identifiers,
            &message.player_valid_mask,
            &message.player_in_game_mask,
            message.player_identifiers))
        {
            m_watcher->log_acknowledgement_status(
                force_acknowledgement,
                machine_valid_mask,
                message.player_valid_mask,
                message.player_in_game_mask);
            authority_view->send_message(static_cast<e_network_message_type>(38), sizeof(message), &message, false, false);
        }
    }
}

void c_simulation_world::send_synchronous_acknowledgements(bool force_acknowledgement)
{
    assert_tag_debug_untracked_jul_11_2011(4647, exists());
    assert_tag_debug_untracked_jul_11_2011(4648, !is_authority());
    assert_tag_debug_untracked_jul_11_2011(4649, is_synchronous());
    if (m_world_type == _simulation_world_type_synchronous_game_client)
    {
        return;
    }
    c_simulation_view * authority_view = get_authority_view();
    if (authority_view != NULL && authority_view->established())
    {
        long acknowledged_update_number = m_next_update_number - 1;
        if (force_acknowledgement || acknowledged_update_number != m_acknowledged_update_number)
        {
            s_network_message_synchronous_acknowledge message;
            memset(&message, 0, sizeof(message));
            message.current_update_number = acknowledged_update_number;
            authority_view->send_message(static_cast<e_network_message_type>(42), sizeof(message), &message, true, false);
            m_acknowledged_update_number = acknowledged_update_number;
        }
    }
}

void c_simulation_world::gamestate_flush(void)
{
    assert_tag_debug_untracked_jul_11_2011(5016, exists());
    if (m_gamestate_flush_client_skip)
    {
        assert_tag_debug_untracked_jul_11_2011(5020, m_world_type==_simulation_world_type_synchronous_game_client);
        assert_tag_debug_untracked_jul_11_2011(5021, get_authority_view());
    }
    else
    {
        game_state_call_before_save_procs(0x800);
        game_state_call_after_save_procs(0x800);
    }
    m_gamestate_flush_client_skip = false;
}

void c_simulation_world::update_queue_reset(void)
{
    assert_tag_debug_untracked_jul_11_2011(5072, exists());
    assert_tag_debug_untracked_jul_11_2011(5073, !m_time_running);
    assert_tag_debug_untracked_jul_11_2011(5074, update_queue_operation_allowed());
    update_queue_validate();
    generate_event(_event_message, "networking:simulation:world: update queue reset");
    {
        s_simulation_queued_update * next_node;
        s_simulation_queued_update * update_node = m_update_queue_head;
        while (update_node != NULL)
        {
            network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5087, 12, update_node);
            next_node = update_node->next;
            if (update_node->node_type == _update_queue_node_update)
            {
                simulation_update_free_allocated_buffer(update_node->encoded_update, static_cast<e_network_game_memory_block_type>(12));
            }
            network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5097, 12, update_node);
            update_node = next_node;
        }
    }
    m_update_queue_head = NULL;
    m_update_queue_tail = NULL;
    m_update_queue_length = 0;
    m_update_queue_number_of_updates = 0;
    update_queue_validate();
    m_update_queue_latest_entry_received_type = NONE;
    m_update_queue_latest_entry_received_update_number = NONE;
    m_update_queue_next_update_number_to_dequeue = 0;
}

void c_simulation_world::claim_authority_gameworld(s_game_results_game_engine_snapshot * game_engine_snapshot, s_game_statborg_game_results_snapshot const * statborg_snapshot, bool game_won)
{
    if (game_is_distributed())
    {
        main_loop_pregame_disable_push();
        assert_tag_debug_untracked_jul_11_2011(6410, game_is_server());
        bool recover_map_variant = game_is_multiplayer() && game_engine_running();
        hs_runtime_reset();
        game_create_missing_objects(static_cast<e_game_create_mode>(1));
        object_placement_create_active_zone_set_objects(static_cast<e_object_placement_zone_set_create_mode>(0));
        if (recover_map_variant)
        {
            game_engine_candy_monitor_prepare_for_promotion_to_simulation_authority();
            game_engine_get_runtime_map_variant()->recover_from_promotion_to_simulation_authority();
        }
        if (game_engine_running())
        {
            game_engine_promote_to_simulation_authority(
                reinterpret_cast<unsigned char *>(game_engine_snapshot),
                *reinterpret_cast<long const *>(reinterpret_cast<unsigned char const *>(game_engine_snapshot) + 0x1000),
                static_cast<e_game_engine_restoration_type>(game_won ? 1 : 0),
                statborg_snapshot);
        }
        game_delete_dead_bipeds();
        game_kill_bipeds_not_under_player_control();
        incident_promote_to_authority();
        if (game_engine_running())
        {
            game_results_start_recording();
        }
        simulation_debug_globals_promote_to_simulation_authority();
        players_claim_authority();
        if (!game_is_playback())
        {
            m_distributed_world->m_entity_database.process_pending_updates();
        }
        main_loop_pregame_disable_pop();
    }
}

void c_simulation_world::update_authority_join_initiate(void)
{
    assert_tag_debug_untracked_jul_11_2011(2678, exists());
    assert_tag_debug_untracked_jul_11_2011(2679, is_authority());
    assert_tag_debug_untracked_jul_11_2011(2680, !is_connected() && !is_joining() && !is_dead());
    if (simulation_reset_in_progress())
    {
        return;
    }
    if (is_local())
    {
        change_state_joining(c_flags<long, unsigned long, 16>(0));
        change_state_active();
    }
    else
    {
        c_flags<long, unsigned long, 16> valid_machine_mask = m_watcher->get_machine_valid_mask();
        change_state_joining(valid_machine_mask);
    }
}

void c_simulation_world::update_authority_active_synchronous(void)
{
    assert_tag_debug_untracked_jul_11_2011(3301, exists());
    assert_tag_debug_untracked_jul_11_2011(3302, is_authority());
    assert_tag_debug_untracked_jul_11_2011(3303, m_world_state==_simulation_world_state_active);
    assert_tag_debug_untracked_jul_11_2011(3304, is_synchronous());
    update_authority_active_synchronous_queue();
    update_authority_active_synchronous_halt_management();
}

void c_simulation_world::update_client_disconnection(void)
{
    bool should_disconnect = false;
    assert_tag_debug_untracked_jul_11_2011(3993, exists());
    assert_tag_debug_untracked_jul_11_2011(3994, !is_authority());
    assert_tag_debug_untracked_jul_11_2011(3995, is_connected() || is_joining());
    c_simulation_view * view = get_authority_view();
    if (view == NULL)
    {
        should_disconnect = true;
    }
    else
    {
        if (!view->established())
        {
            if (is_joining())
            {
            }
            else
            {
                should_disconnect = true;
            }
        }
    }
    if (should_disconnect)
    {
        disconnect();
    }
}

void c_simulation_world::update_queue_validate(void) const
{
    assert_tag_debug_untracked_jul_11_2011(5208, m_update_queue_length >= 0);
    if (m_update_queue_length > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(5212, m_update_queue_head);
        assert_tag_debug_untracked_jul_11_2011(5213, m_update_queue_tail);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(5217, !m_update_queue_head);
        assert_tag_debug_untracked_jul_11_2011(5218, !m_update_queue_tail);
    }
    if (m_update_queue_length > 0)
    {
        s_simulation_queued_update const * element = m_update_queue_head;
        long counted_length = 0;
        while (element != NULL)
        {
            counted_length++;
            element = element->next;
        }
        assert_tag_debug_untracked_jul_11_2011(5233, counted_length == m_update_queue_length);
    }
}

void c_simulation_world::debug_render(void)
{
    if (exists() && is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(7085, m_distributed_world);
        c_simulation_entity_database::debug_render();
    }
}

void c_simulation_world::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(448, exists());
    if (is_authority())
    {
        if (!is_connected() && !is_joining() && !is_dead() && !is_out_of_sync())
        {
            update_authority_join_initiate();
        }
        if (m_world_state == _simulation_world_state_joining)
        {
            update_authority_join_progress();
        }
        if (m_world_state == _simulation_world_state_active)
        {
            update_authority_active();
        }
        if (m_world_state == _simulation_world_state_handoff)
        {
            update_authority_handoff();
        }
        update_player_activation();
    }
    else
    {
        if (!is_connected() && !is_joining() && !is_dead() && !is_out_of_sync())
        {
            update_client_join_initiate();
        }
        if (is_joining())
        {
            update_client_join_progress();
        }
        if (!is_active() && !is_dead())
        {
            update_client_failure();
        }
        if (is_connected() || is_joining())
        {
            update_client_disconnection();
        }
        if (is_active() && is_synchronous())
        {
            update_client_active_synchronous_halt_management();
        }
        if (!simulation_reset_in_progress())
        {
            send_player_acknowledgements(false);
            if (is_synchronous())
            {
                send_synchronous_acknowledgements(false);
            }
        }
    }
    if (time_running() == is_active())
    {
    }
    else
    {
        if (!is_playback())
        {
            assert_tag_debug_untracked_jul_11_2011(545, is_synchronous() && !is_authority());
        }
        if (is_playback() && !is_authority())
        {
            assert_tag_debug_untracked_jul_11_2011(550, m_world_state==_simulation_world_state_joining);
            assert_tag_debug_untracked_jul_11_2011(554, m_time_immediate_update==(m_world_type==_simulation_world_type_synchronous_game_client));
        }
    }
    s_simulation_world_view_iterator iterator;
    c_simulation_view * view;
    iterator_begin(&iterator, 0xFFFFFFFFUL);
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(566, view);
        view->update();
    }
}

void c_simulation_world::update_authority_handoff(void)
{
    assert_tag_debug_untracked_jul_11_2011(3815, exists());
    assert_tag_debug_untracked_jul_11_2011(3816, is_authority());
    assert_tag_debug_untracked_jul_11_2011(3817, m_world_state==_simulation_world_state_handoff);
    s_simulation_world_view_iterator iterator;
    c_simulation_view * view;
    iterator_begin(&iterator, 0xFFFFFFFFUL);
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(3823, view);
        if (!view->is_dead(NULL) && view->get_view_establishment_mode() > _simulation_view_establishment_mode_established)
        {
            generate_event(_event_message,
                "networking:simulation:world: update_authority_handoff: view %s being paused for handoff (mode %d -> %d)",
                view->get_view_description(),
                view->get_view_establishment_mode(),
                _simulation_view_establishment_mode_established);
            view->set_view_establishment(_simulation_view_establishment_mode_established, view->get_view_establishment_identifier());
        }
    }
}

void c_simulation_world::update_client_join_initiate(void)
{
    c_simulation_view * view = get_authority_view();
    assert_tag_debug_untracked_jul_11_2011(3850, exists());
    assert_tag_debug_untracked_jul_11_2011(3851, !is_authority());
    assert_tag_debug_untracked_jul_11_2011(3852, !is_connected() && !is_joining() && !is_dead());
    if (view != NULL && view->get_channel() != NULL && !view->is_dead(NULL) && !simulation_reset_in_progress() && m_watcher->get_session() != NULL && m_watcher->get_session()->current_local_state() == static_cast<e_network_session_state>(4))
    {
        generate_event(_event_message,
            "networking:simulation:world: client join initiated over remote authority view %s (mode %d -> %d)",
            view->get_view_description(),
            view->get_view_establishment_mode(),
            _simulation_view_establishment_mode_connected);
        if (is_synchronous())
        {
            update_queue_consume_immediatly();
        }
        view->set_view_establishment(_simulation_view_establishment_mode_connected, NONE);
        {
            s_machine_identifier authority_machine_identifier;
            get_authority_view()->get_machine_identifier(&authority_machine_identifier);
            if (m_authority_machine_identifier_valid && memcmp(&authority_machine_identifier, &m_authority_machine_identifier, sizeof(authority_machine_identifier)) != 0)
            {
                m_unsuccessful_join_attempts = 0;
            }
            m_authority_machine_identifier_valid = true;
            m_authority_machine_identifier = authority_machine_identifier;
        }
        change_state_joining(c_flags<long, unsigned long, 16>(0));
    }
}

void c_simulation_world::update_client_join_progress(void)
{
    c_simulation_view * authority_view = get_authority_view();
    bool should_disconnect = false;
    assert_tag_debug_untracked_jul_11_2011(3912, exists());
    assert_tag_debug_untracked_jul_11_2011(3913, !is_authority());
    assert_tag_debug_untracked_jul_11_2011(3914, is_joining());
    if (authority_view == NULL)
    {
        generate_event(_event_message, "networking:simulation:world: client join aborted, remote authority view has been deleted");
        should_disconnect = true;
    }
    else if (authority_view->active())
    {
        generate_event(_event_message, "networking:simulation:world: client join complete, going active");
        change_state_active();
    }
    else
    {
        long wait_msec = network_time_since(m_state_timestamp);
        if (wait_msec >= get_network_configuration().simulation.sub_0754.m_u32_0758)
        {
            generate_event(_event_warning,
                "networking:simulation:world: client join timeout, aborting after %d>%dmsec",
                wait_msec,
                get_network_configuration().simulation.sub_0754.m_u32_0758);
            should_disconnect = true;
        }
    }
    if (should_disconnect)
    {
        disconnect();
    }
}

void c_simulation_world::update_client_failure(void)
{
    long time_elapsed = network_time_since(m_last_active_timestamp);
    bool should_die = false;
    assert_tag_debug_untracked_jul_11_2011(3957, exists());
    assert_tag_debug_untracked_jul_11_2011(3958, !is_authority());
    assert_tag_debug_untracked_jul_11_2011(3959, !is_active());
    if (m_unsuccessful_join_attempts >= get_network_configuration().simulation.sub_0754.m_u32_0778)
    {
        generate_event(_event_warning,
            "networking:simulation:world: client activation failed %d times after %d msec, simulation has failed, world is dying",
            m_unsuccessful_join_attempts,
            time_elapsed);
        should_die = true;
    }
    else if (time_elapsed >= get_network_configuration().simulation.sub_0754.m_u32_077C)
    {
        generate_event(_event_warning,
            "networking:simulation:world: client not yet active after %d > %d msec (%d join failures), simulation has failed, world is dying",
            time_elapsed,
            get_network_configuration().simulation.sub_0754.m_u32_077C,
            m_unsuccessful_join_attempts);
        should_die = true;
    }
    if (should_die)
    {
        change_state_dead();
    }
}

void c_simulation_world::update_establishing_view(c_simulation_view * view)
{
    assert_tag_debug_untracked_jul_11_2011(4336, exists());
    assert_tag_debug_untracked_jul_11_2011(4337, is_authority());
    assert_tag_debug_untracked_jul_11_2011(4338, view);
    assert_tag_debug_untracked_jul_11_2011(4339, !view->established());
    if (view->get_view_establishment_mode() == _simulation_view_establishment_mode_established)
    {
        return;
    }
    if (view->ready_to_establish())
    {
        long new_identifier = m_next_view_establishment_identifier;
        m_next_view_establishment_identifier++;
        generate_event(_event_message,
            "networking:simulation:world: simulation connected, go established - advancing remote client view %s (mode %d -> %d, new identifier %d)",
            view->get_view_description(),
            view->get_view_establishment_mode(),
            _simulation_view_establishment_mode_established,
            new_identifier);
        view->set_view_establishment(_simulation_view_establishment_mode_established, new_identifier);
    }
    else
    {
        if (view->get_view_establishment_mode() == _simulation_view_establishment_mode_connected)
        {
            return;
        }
        generate_event(_event_message,
            "networking:simulation:world: view ready to connect, advancing remote client view %s (mode %d -> %d)",
            view->get_view_description(),
            view->get_view_establishment_mode(),
            _simulation_view_establishment_mode_connected);
        view->set_view_establishment(_simulation_view_establishment_mode_connected, NONE);
    }
}

void c_simulation_world::drop_simulation_from_active_to_joining(void)
{
    assert_tag_debug_untracked_jul_11_2011(4690, is_authority());
    assert_tag_debug_untracked_jul_11_2011(4691, !is_synchronous());
    if (m_world_state != _simulation_world_state_active)
    {
        generate_event(_event_warning,
            "networking:simulation:world: world state is not active, can't drop simulation to joining [%d]",
            m_world_state);
    }
    else
    {
        c_simulation_view * view = NULL;
        generate_event(_event_message, "networking:simulation:world: moving from active to joining");
        s_simulation_world_view_iterator iterator;
        iterator_begin(&iterator, 20);
        while (iterator_next(&iterator, &view))
        {
            assert_tag_debug_untracked_jul_11_2011(4710, view);
            if (!view->is_dead(NULL))
            {
                if (view->get_view_establishment_mode() == _simulation_view_establishment_mode_active)
                {
                    e_simulation_view_establishment_mode new_mode = _simulation_view_establishment_mode_joining;
                    generate_event(_event_message,
                        "networking:simulation:world: pausing active client view %s (mode %d -> %d)",
                        view->get_view_description(),
                        view->get_view_establishment_mode(),
                        new_mode);
                    view->set_view_establishment(new_mode, view->get_view_establishment_identifier());
                }
                verify_player_activation();
            }
        }
        change_state_joining(m_watcher->get_machine_valid_mask());
    }
}

void c_simulation_world::change_state_joining(c_flags<long, unsigned long, 16> joining_client_machine_mask)
{
    assert_tag_debug_untracked_jul_11_2011(6644, exists());
    assert_tag_debug_untracked_jul_11_2011(6648, (!is_connected() && !is_dead()) || is_active());
    assert_tag_debug_untracked_jul_11_2011(6654, !simulation_reset_in_progress());
    change_state_internal(_simulation_world_state_joining);
    m_state_timestamp = network_time_get();
    m_joining_client_machine_mask |= joining_client_machine_mask;
    if (is_synchronous() && is_authority())
    {
        synchronous_authority_set_joining_state(_synchronous_join_none);
    }
    else
    {
        m_synchronous_join_state = 0;
        memset(&m_world_state_data.joining.synchronous_join_state_data, 0, sizeof(m_world_state_data.joining.synchronous_join_state_data));
    }
}

void c_simulation_world::change_state_active(void)
{
    assert_tag_debug_untracked_jul_11_2011(6678, exists());
    assert_tag_debug_untracked_jul_11_2011(6681, is_joining());
    m_unsuccessful_join_attempts = 0;
    if (time_running())
    {
        assert_tag_debug_untracked_jul_11_2011(6691, is_synchronous() && !is_authority());
        assert_tag_debug_untracked_jul_11_2011(6695, !m_time_immediate_update || m_world_type==_simulation_world_type_synchronous_game_client);
        time_set_immediate_update(false);
    }
    else
    {
        time_start(m_next_update_number, true);
    }
    m_map_reset_since_last_active = false;
    change_state_internal(_simulation_world_state_active);
    m_active_client_flags.clear();
    generate_event(_event_message, "networking:simulation:world: change_state_active() called.");
}

void c_simulation_world::simulation_queue_handle_queue_element_message(s_network_message_update_queue_element const * message, unsigned char * data, long size)
{
    c_simulation_queue_element * element = NULL;
    simulation_queue_allocate(*reinterpret_cast<e_simulation_queue_element_type const *>(message), size, &element);
    if (element == NULL)
    {
        if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
        {
            generate_event(_event_warning,
                "networking:simulation:queue: failed to allocate element for element type %d, size %d",
                *reinterpret_cast<long const *>(message),
                size);
        }
        else
        {
            generate_event(_event_critical,
                "networking:simulation:queue: failed to allocate element for element type %d, size %d",
                *reinterpret_cast<long const *>(message),
                size);
        }
    }
    else
    {
        memcpy(element->m_data, data, size);
        simulation_queue_enqueue(element);
    }
}

void c_simulation_world::change_state_internal(e_simulation_world_state new_state)
{
    assert_tag_debug_untracked_jul_11_2011(6576, exists());
    assert_tag_debug_untracked_jul_11_2011(6577, new_state>_simulation_world_type_none && new_state<k_simulation_world_state_count);
    assert_tag_debug_untracked_jul_11_2011(6578, new_state!=m_world_state);
    if (!is_local())
    {
        generate_event(_event_message,
            "networking:simulation:world: state %s -> %s",
            get_state_string(m_world_state),
            get_state_string(new_state));
    }
    if (new_state == _simulation_world_state_active)
    {
        assert_tag_debug_untracked_jul_11_2011(6588, time_running());
    }
    else
    {
        time_set_immediate_update(false);
        if (time_running())
        {
            time_stop();
        }
    }
    switch (m_world_state)
    {
        case _simulation_world_state_joining:
            if (is_authority())
            {
                m_joining_total_wait_msec += network_time_since(m_state_timestamp);
            }
            if (new_state == _simulation_world_state_active)
            {
                m_unknown_1D28 = NONE;
            }
            else
            {
                m_unsuccessful_join_attempts++;
                generate_event(_event_message,
                    "networking:simulation:world: recording an unsuccessful join (now %d failures)",
                    m_unsuccessful_join_attempts);
            }
            break;
        case _simulation_world_state_active:
            m_last_active_timestamp = network_time_get();
            break;
        default:
            break;
    }
    determinism_debug_manager_force_full_update();
    m_world_state = new_state;
}

void c_simulation_world::apply_simulation_queue_array_internal(c_simulation_queue_array const * simulation_queue_array, bool initial_apply)
{
    assert_tag_debug_untracked_jul_11_2011(7216, simulation_queue_array);
    if (simulation_queue_array->queued_count() > 0)
    {
        c_simulation_queue_element const * const * iterator = simulation_queue_array->get_first_element();
        long total_count = 0;
        long applied_size = 0;
        while (iterator != NULL)
        {
            c_simulation_queue_element const * element = simulation_queue_array->get_element(iterator);
            if (apply_simulation_queue_element(element))
            {
                total_count++;
                applied_size += element->get_size_in_bytes();
            }
            iterator = simulation_queue_array->get_next_element(iterator);
        }
        if (initial_apply)
        {
            if (total_count != simulation_queue_array->queued_count())
            {
                generate_event(_event_error,
                    "networking:simulation:world: simulation queue from simulation update count mismatch [%d != %d]",
                    total_count,
                    simulation_queue_array->queued_count());
            }
            if (applied_size != simulation_queue_array->queued_size_in_bytes())
            {
                generate_event(_event_error,
                    "networking:simulation:world: simulation queue from simulation update size mismatch [%d != %d]",
                    applied_size,
                    simulation_queue_array->queued_size_in_bytes());
            }
        }
    }
    assert_tag_debug_untracked_jul_11_2011(7254, simulation_queue_array_has_been_fully_applied(simulation_queue_array));
}

void c_simulation_world::apply_simulation_queue_array_by_type(c_simulation_queue_array const * simulation_queue_array, c_enum<e_simulation_queue_element_type, char, 0, k_simulation_queue_element_type_count, s_default_enum_string_resolver> type)
{
    assert_tag_debug_untracked_jul_11_2011(7279, simulation_queue_array);
    if (simulation_queue_array->queued_count() > 0)
    {
        c_simulation_queue_element const * const * iterator = simulation_queue_array->get_first_element_of_type(type);
        long total_count = 0;
        long applied_size = 0;
        while (iterator != NULL)
        {
            c_simulation_queue_element const * element = simulation_queue_array->get_element(iterator);
            if (apply_simulation_queue_element(element))
            {
                assert_tag_debug_untracked_jul_11_2011(7293, !simulation_queue_array->must_be_applied_in_order());
                total_count++;
                applied_size += element->get_size_in_bytes();
            }
            iterator = simulation_queue_array->get_next_element_of_type(iterator, type);
        }
    }
}

void c_simulation_world::apply_simulation_queue_array_by_type_exempting_sort_key0_mask(c_simulation_queue_array const * simulation_queue_array, c_enum<e_simulation_queue_element_type, char, 0, k_simulation_queue_element_type_count, s_default_enum_string_resolver> type, c_big_flags<256> const * exempt_sort_key0_mask)
{
    assert_tag_debug_untracked_jul_11_2011(7309, simulation_queue_array);
    if (simulation_queue_array->queued_count() > 0)
    {
        c_simulation_queue_element const * const * iterator = simulation_queue_array->get_first_element_of_type(type);
        long total_count = 0;
        long applied_size = 0;
        while (iterator != NULL)
        {
            c_simulation_queue_element const * element = simulation_queue_array->get_element(iterator);
            if (!exempt_sort_key0_mask->test(element->m_user_sort_key0))
            {
                if (apply_simulation_queue_element(element))
                {
                    assert_tag_debug_untracked_jul_11_2011(7325, !simulation_queue_array->must_be_applied_in_order());
                    total_count++;
                    applied_size += element->get_size_in_bytes();
                }
            }
            iterator = simulation_queue_array->get_next_element_of_type(iterator, type);
        }
    }
}

void c_simulation_world::apply_simulation_queue_array_by_type_and_sort_key0_mask(c_simulation_queue_array const * simulation_queue_array, c_enum<e_simulation_queue_element_type, char, 0, k_simulation_queue_element_type_count, s_default_enum_string_resolver> type, c_big_flags<256> const * sort_key0_mask)
{
    assert_tag_debug_untracked_jul_11_2011(7342, simulation_queue_array);
    if (simulation_queue_array->queued_count() > 0)
    {
        c_simulation_queue_element const * const * iterator = simulation_queue_array->get_first_element_of_type(type);
        long total_count = 0;
        long applied_size = 0;
        while (iterator != NULL)
        {
            c_simulation_queue_element const * element = simulation_queue_array->get_element(iterator);
            if (sort_key0_mask->test(element->m_user_sort_key0))
            {
                if (apply_simulation_queue_element(element))
                {
                    assert_tag_debug_untracked_jul_11_2011(7358, !simulation_queue_array->must_be_applied_in_order());
                    total_count++;
                    applied_size += element->get_size_in_bytes();
                }
            }
            iterator = simulation_queue_array->get_next_element_of_type(iterator, type);
        }
    }
}

void c_simulation_world::attach_simulation_queues_to_update(simulation_update * update)
{
    assert_tag_debug_untracked_jul_11_2011(7604, update);
    if (m_bookkeeping_simulation_queue.queued_count() > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(7608, m_bookkeeping_simulation_queue.queued_size_in_bytes() > 0);
        update->bookkeeping_simulation_queue.transfer_elements(&m_bookkeeping_simulation_queue);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(7614, m_bookkeeping_simulation_queue.queued_size_in_bytes() == 0);
    }
    if (m_game_simulation_queue.queued_count() > 0)
    {
        update->high_level_flags.set(_simulation_update_high_level_game_simulation_queue_requires_application_bit, true);
    }
    if (update->high_level_flags.test(_simulation_update_high_level_0_bit) || update->high_level_flags.test(_simulation_update_high_level_game_simulation_queue_requires_application_bit))
    {
        if (m_game_simulation_queue.queued_count() > 0)
        {
            assert_tag_debug_untracked_jul_11_2011(7627, m_game_simulation_queue.queued_size_in_bytes() > 0);
            update->game_simulation_queue.transfer_elements(&m_game_simulation_queue);
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(7633, !update->high_level_flags.test(_simulation_update_high_level_game_simulation_queue_requires_application_bit));
            assert_tag_debug_untracked_jul_11_2011(7634, m_game_simulation_queue.queued_size_in_bytes() == 0);
        }
    }
}

bool c_simulation_update_history::add_update(simulation_update const * update)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(7677, m_flags.test(_initialized_bit));
    if (m_elements.full())
    {
        long element_index = m_elements.remove_element();
        s_simulation_update_history_element * element = &m_elements.get_element(element_index);
        free_history_element(element);
    }
    {
        unsigned char * encoded_update = NULL;
        long encoded_size = 0;
        bool encode_succeeded = simulation_update_encode_into_new_allocated_buffer(update, &encoded_update, &encoded_size, static_cast<e_network_game_memory_block_type>(13), false);
        if (encode_succeeded)
        {
            long new_element_index = m_elements.add_element();
            s_simulation_update_history_element * new_element = &m_elements.get_element(new_element_index);
            new_element->initialize();
            new_element->update_number = update->update_number;
            new_element->encoded_size = encoded_size;
            new_element->encoded_update = encoded_update;
            assert_tag_debug_untracked_jul_11_2011(7712, new_element->valid());
            success = true;
        }
        else
        {
            generate_event(_event_critical,
                "networking:simulation:view: failed to allocate storage for simulation update history %d",
                update->update_number);
        }
    }
    {
        s_simulation_update_range range;
        get_range(&range);
        range.valid();
    }
    return success;
}

bool simulation_update_encode_into_new_allocated_buffer(
    simulation_update const * update,
    unsigned char ** out_buffer,
    long * out_size,
    enum e_network_game_memory_block_type block_type,
    bool allow_failure)
{
    bool success = false;
    *out_buffer = NULL;
    *out_size = 0;
    unsigned char * temporary_buffer = static_cast<unsigned char *>(network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 7824, block_type, 0x20000));
    if (temporary_buffer != NULL)
    {
        c_bitstream bitstream(temporary_buffer, 0x20000);
        bitstream.begin_writing(1);
        simulation_update_encode(&bitstream, update, allow_failure);
        bitstream.finish_writing(NULL);
        long encoded_size = bitstream.get_space_used_in_bytes();
        unsigned char * final_buffer = static_cast<unsigned char *>(network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 7836, block_type, encoded_size));
        if (final_buffer == NULL)
        {
            generate_event(_event_critical,
                "networking:simulation:view: failed to allocate storage for simulation_update_encode_into_new_allocated_buffer UN:%d bytes:%d block_type:%d",
                update->update_number,
                encoded_size,
                block_type);
        }
        else
        {
            memcpy(final_buffer, temporary_buffer, encoded_size);
            *out_buffer = final_buffer;
            *out_size = encoded_size;
            success = true;
        }
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 7854, block_type, temporary_buffer);
    }
    else
    {
        char heap_status[1024];
        generate_event(_event_critical,
            "networking:simulation: Failed to allocate temporary storage for simulation_update_encode_into_new_allocated_buffer (block_type: %d). (heap status [%s])",
            block_type,
            network_heap_describe(heap_status, sizeof(heap_status)));
    }
    return success;
}

void c_simulation_world::update_authority_join_synchronous_sending_simulation_updates_to_clients(void)
{
    c_simulation_view * view = NULL;
    bool synced = true;
    assert_tag_debug_untracked_jul_11_2011(3073, m_world_state==_simulation_world_state_joining);
    assert_tag_debug_untracked_jul_11_2011(3074, m_world_state_data.joining.synchronous_join_state == _synchronous_join_sending_simulation_updates_to_clients);
    s_simulation_world_view_iterator iterator;
    iterator_begin(&iterator, 4);
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(3079, view);
        if (!view->is_dead(NULL))
        {
            assert_tag_debug_untracked_jul_11_2011(3083, view->established());
            c_simulation_view_synchronous_catchup_manager * catchup_manager = view->get_synchronous_catchup_manager();
            if (catchup_manager->is_simulation_updates_synchronized())
            {
            }
            else
            {
                if (catchup_manager->sent_requested_simulation_updates())
                {
                    catchup_manager->set_simulation_updates_synchronized(true);
                }
                else
                {
                    synced = false;
                }
            }
        }
    }
    if (synced)
    {
        synchronous_authority_set_joining_state(_synchronous_join_complete);
    }
}

void c_simulation_world::update_queue_consume_immediatly(void)
{
    assert_tag_debug_untracked_jul_11_2011(5743, is_synchronous());
    assert_tag_debug_untracked_jul_11_2011(5744, exists());
    assert_tag_debug_untracked_jul_11_2011(5745, !is_local());
    update_queue_validate();
    if (update_queue_get_available_updates() > 0)
    {
        bool was_time_running = time_running();
        generate_event(_event_message,
            "networking:simulation:world: we have %d updates in our queue we must eat RIGHT NOW...",
            update_queue_get_available_updates());
        if (!was_time_running)
        {
            time_start(m_next_update_number, false);
        }
        while (game_in_progress() && !simulation_aborted() && !is_out_of_sync() && update_queue_get_available_updates() > 0)
        {
            generate_event(_event_message, "networking:simulation:world: *munch*");
            game_tick();
        }
        if (!was_time_running)
        {
            time_stop();
        }
        generate_event(_event_message, "networking:simulation:world: wierd, they taste like honey in my mouth, but are bitter in my gut");
    }
    update_queue_validate();
}

long c_simulation_world::update_queue_get_available_updates(void) const
{
    assert_tag_debug_untracked_jul_11_2011(5814, exists());
    assert_tag_debug_untracked_jul_11_2011(5815, update_queue_operation_allowed());
    long available_updates;
    if (m_update_queue_length == 0)
    {
        assert_tag_debug_untracked_jul_11_2011(5820, m_update_queue_number_of_updates==0);
        available_updates = 0;
    }
    else if (m_update_queue_number_of_updates == m_update_queue_length)
    {
        assert_tag_debug_untracked_jul_11_2011(5826, m_update_queue_latest_entry_received_update_number!=NONE);
        assert_tag_debug_untracked_jul_11_2011(5829, m_update_queue_latest_entry_received_update_number== (m_update_queue_next_update_number_to_dequeue+m_update_queue_number_of_updates-1));
        available_updates = m_update_queue_length;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(5836, m_update_queue_number_of_updates<m_update_queue_length);
        available_updates = 0;
        for (s_simulation_queued_update const * update_node = m_update_queue_head; update_node != NULL; update_node = update_node->next)
        {
            if (update_node->node_type == _update_queue_node_update)
            {
                assert_tag_debug_untracked_jul_11_2011(5848, update_node->update.metadata.update_number == (m_update_queue_next_update_number_to_dequeue+available_updates));
                available_updates++;
            }
            else
            {
                break;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(5856, available_updates<=m_update_queue_number_of_updates);
    }
    return available_updates;
}

long c_simulation_world::update_queue_get_next_expected_update_number(void) const
{
    long expected_update_number;
    if (m_update_queue_latest_entry_received_type == 1)
    {
        if (m_update_queue_tail != NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(5875, m_update_queue_tail->node_type==_update_queue_node_playback_event);
            assert_tag_debug_untracked_jul_11_2011(5876, m_update_queue_tail->playback_event.event_update_number==m_update_queue_latest_entry_received_update_number);
        }
        expected_update_number = m_update_queue_latest_entry_received_update_number;
    }
    else if (m_update_queue_latest_entry_received_type == 0)
    {
        assert_tag_debug_untracked_jul_11_2011(5886, m_update_queue_latest_entry_received_update_number!=NONE);
        if (m_update_queue_tail != NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(5889, m_update_queue_tail->node_type==_update_queue_node_update);
            assert_tag_debug_untracked_jul_11_2011(5892, m_update_queue_tail->update.metadata.update_number== m_update_queue_latest_entry_received_update_number);
        }
        expected_update_number = m_update_queue_latest_entry_received_update_number + 1;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(5899, m_update_queue_latest_entry_received_type==k_update_queue_node_invalid);
        assert_tag_debug_untracked_jul_11_2011(5900, m_update_queue_latest_entry_received_update_number==NONE);
        assert_tag_debug_untracked_jul_11_2011(5901, m_update_queue_tail==NULL);
        expected_update_number = m_update_queue_next_update_number_to_dequeue;
    }
    return expected_update_number;
}

void c_simulation_world::update_queue_start(long next_update_number, bool flush_update_queue)
{
    assert_tag_debug_untracked_jul_11_2011(5122, exists());
    assert_tag_debug_untracked_jul_11_2011(5123, !m_time_running);
    assert_tag_debug_untracked_jul_11_2011(5124, update_queue_operation_allowed());
    if (!flush_update_queue)
    {
        if (m_update_queue_head == NULL)
        {
            flush_update_queue = true;
            generate_event(_event_message,
                "networking:simulation:world: update queue started, flush not requested but flushing since we are empty");
        }
        else if (m_update_queue_head->node_type == _update_queue_node_update)
        {
            if (m_update_queue_head->update.metadata.update_number == next_update_number)
            {
                generate_event(_event_message,
                    "networking:simulation:world: update queue started, flush not requested, queue contains next expected #%d",
                    next_update_number);
            }
            else
            {
                generate_event(_event_error,
                    "networking:simulation:world: OUT OF SYNC: update queue started, flush not requested, next expected: #%d but queue contains #%d",
                    next_update_number,
                    m_update_queue_head->update.metadata.update_number);
                go_out_of_sync(false);
                flush_update_queue = true;
            }
        }
        else if (m_update_queue_head->node_type == _update_queue_node_playback_event)
        {
            generate_event(_event_message,
                "networking:simulation:world: update queue started, flush not requested, queue contains a playback event");
        }
        else
        {
            vassert_tag_debug_untracked_jul_11_2011(5160, false, "unreachable");
        }
    }
    if (flush_update_queue)
    {
        update_queue_reset();
        assert_tag_debug_untracked_jul_11_2011(5168, m_update_queue_length==0);
        assert_tag_debug_untracked_jul_11_2011(5169, m_update_queue_number_of_updates==0);
        m_update_queue_latest_entry_received_type = NONE;
        m_update_queue_latest_entry_received_update_number = NONE;
    }
    m_update_queue_next_update_number_to_dequeue = next_update_number;
    generate_event(_event_message,
        "networking:simulation:world: update queue started (%s), next expected: #%d",
        flush_update_queue ? "flushed" : "not flushed",
        m_update_queue_next_update_number_to_dequeue);
}

void c_simulation_world::simulation_queue_allocate(e_simulation_queue_element_type type, long data_size, c_simulation_queue_element ** element_out)
{
    assert_tag_debug_untracked_jul_11_2011(7408, type != _simulation_queue_element_type_none);
    assert_tag_debug_untracked_jul_11_2011(7409, data_size > 0);
    assert_tag_debug_untracked_jul_11_2011(7410, element_out);
    long encoded_bytes;
    if (runs_simulation())
    {
        long allocated_count = 0;
        long allocated_size = 0;
        encoded_bytes = 0;
        *element_out = NULL;
        if (k_simulation_queue_bookkeeping_element_mask.test(type))
        {
            m_bookkeeping_simulation_queue.allocate(data_size, element_out);
            allocated_count = m_bookkeeping_simulation_queue.allocated_count();
            allocated_size = m_bookkeeping_simulation_queue.allocated_size_in_bytes();
            encoded_bytes = m_bookkeeping_simulation_queue.allocated_encoded_size_in_bytes();
        }
        else
        {
            bool allocation_restricted = false;
            unsigned long unrestricted_mask = 0x70;
            if ((unrestricted_mask & (1UL << type)) == 0)
            {
                float size_ratio = 0.0f;
                float count_percentage = 0.0f;
                m_game_simulation_queue.get_allocation_status(&size_ratio, &count_percentage);
                if (size_ratio > get_network_configuration().simulation.sub_0754.m_f32_0780 ||
                    count_percentage > get_network_configuration().simulation.sub_0754.m_f32_0784)
                {
                    if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
                    {
                        generate_event(_event_warning,
                            "networking:simulation:world: game simulation queue in danger, restricting allocations [%f/%f]",
                            size_ratio,
                            count_percentage);
                    }
                    else
                    {
                        generate_event(_event_critical,
                            "networking:simulation:world: game simulation queue in danger, restricting allocations [%f/%f]",
                            size_ratio,
                            count_percentage);
                    }
                    allocation_restricted = true;
                }
            }
            if (!allocation_restricted)
            {
                m_game_simulation_queue.allocate(data_size, element_out);
            }
            allocated_count = m_game_simulation_queue.allocated_count();
            allocated_size = m_game_simulation_queue.allocated_size_in_bytes();
            encoded_bytes = m_game_simulation_queue.allocated_encoded_size_in_bytes();
        }
        if (*element_out == NULL)
        {
            if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
            {
                generate_event(_event_warning,
                    "networking:simulation:world: allocations are failing for simulation event queue [req. size %d] [count %d size %d enc. size %d]",
                    data_size,
                    allocated_count,
                    allocated_size,
                    encoded_bytes);
            }
            else
            {
                generate_event(_event_critical,
                    "networking:simulation:world: allocations are failing for simulation event queue [req. size %d] [count %d size %d enc. size %d]",
                    data_size,
                    allocated_count,
                    allocated_size,
                    encoded_bytes);
            }
        }
        else
        {
            (*element_out)->m_type = type;
        }
    }
}

bool c_simulation_world::relinquish_authority(void)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(6090, exists());
    assert_tag_debug_untracked_jul_11_2011(6091, !is_local());
    assert_tag_debug_untracked_jul_11_2011(6092, is_authority());
    generate_event(_event_message, "networking:simulation:world: relinquishing authority");
    switch (m_world_type)
    {
        case _simulation_world_type_synchronous_authority:
        {
            generate_event(_event_message, "networking:simulation:world: sync authority relinquishing authority");
            c_simulation_watcher * watcher = m_watcher;
            c_simulation_distributed_world * distributed_world = m_distributed_world;
            long prev_machine_index = get_machine_index();
            s_machine_identifier local_machine_identifier;
            get_machine_identifier(&local_machine_identifier);
            bool attached_to_map = m_attached_to_map;
            destroy_world(false);
            initialize_world(_game_simulation_synchronous_client, static_cast<e_game_playback_type>(0), false, false, simulation_get_type_collection(), watcher, distributed_world);
            set_machine_identifier(&local_machine_identifier);
            set_machine_index(prev_machine_index);
            recreate_players(_game_simulation_synchronous_client);
            if (attached_to_map)
            {
                attach_to_map();
            }
            success = true;
            break;
        }
        case _simulation_world_type_synchronous_playback_authority:
            generate_event(_event_warning, "networking:simulation:world: playback authority is unable to relinquish authority");
            break;
        case _simulation_world_type_distributed_authority:
        {
            c_simulation_watcher * watcher = m_watcher;
            c_simulation_distributed_world * distributed_world = m_distributed_world;
            long prev_machine_index = get_machine_index();
            s_machine_identifier local_machine_identifier;
            get_machine_identifier(&local_machine_identifier);
            bool attached_to_map = m_attached_to_map;
            destroy_world(true);
            if (game_results_get_game_recording())
            {
                game_results_stop_recording();
            }
            assert_tag_debug_untracked_jul_11_2011(6181, !game_results_get_game_updating());
            assert_tag_debug_untracked_jul_11_2011(6182, !game_results_get_game_recording());
            simulation_invalidate();
            initialize_world(_game_simulation_distributed_client, static_cast<e_game_playback_type>(0), false, true, simulation_get_type_collection(), watcher, distributed_world);
            simulation_queue_game_global_bookkeeping_event_insert(static_cast<e_simulation_queue_game_global_bookkeeping_event_type>(1));
            simulation_queue_game_global_event_insert(static_cast<e_simulation_queue_game_global_event_type>(3));
            s_simulation_queue_object_glue_clear_data clear_data;
            simulation_object_glue_build_clear_flags(&clear_data);
            simulation_queue_object_glue_delete_insert(&clear_data);
            set_machine_identifier(&local_machine_identifier);
            set_machine_index(prev_machine_index);
            recreate_players(_game_simulation_distributed_client);
            if (attached_to_map)
            {
                attach_to_map();
            }
            success = true;
            break;
        }
        default:
            vassert_tag_debug_untracked_jul_11_2011(6232, false, "unreachable");
            break;
    }
    return success;
}

s_game_statborg_game_results_snapshot::s_game_statborg_game_results_snapshot(void)
{
}

bool c_simulation_world::claim_authority(void)
{
    bool success = false;
    generate_event(_event_message, "networking:simulation:world: claiming authority");
    assert_tag_debug_untracked_jul_11_2011(6247, exists());
    assert_tag_debug_untracked_jul_11_2011(6248, !is_local());
    assert_tag_debug_untracked_jul_11_2011(6249, !is_authority());
    switch (m_world_type)
    {
        case _simulation_world_type_synchronous_client:
        {
            generate_event(_event_message, "networking:simulation:world: synchronous client claiming authority");
            c_simulation_watcher * watcher = m_watcher;
            c_simulation_distributed_world * distributed_world = m_distributed_world;
            long machine_index = get_machine_index();
            s_machine_identifier machine_identifier;
            get_machine_identifier(&machine_identifier);
            bool attached_to_map = m_attached_to_map;
            update_queue_consume_immediatly();
            destroy_world(false);
            initialize_world(_game_simulation_synchronous_server, static_cast<e_game_playback_type>(0), false, false, simulation_get_type_collection(), watcher, distributed_world);
            assert_tag_debug_untracked_jul_11_2011(6295, game_options_get()->machines.local_machine_exists);
            {
                s_simulation_queue_synchronous_migration_event_data event_data;
                memset(&event_data, 0, sizeof(event_data));
                event_data.host_machine_id = game_options_get()->machines.local_machine_identifier;
                simulation_queue_synchronous_migration_event_insert(&event_data);
            }
            set_machine_identifier(&machine_identifier);
            set_machine_index(machine_index);
            recreate_players(_game_simulation_synchronous_server);
            if (attached_to_map)
            {
                attach_to_map();
            }
            change_state_joining(m_watcher->get_machine_valid_mask());
            success = true;
            break;
        }
        case _simulation_world_type_synchronous_playback_client:
            generate_event(_event_warning, "networking:simulation:world: synchronous playback client is unable to claim authority");
            break;
        case _simulation_world_type_distributed_client:
        {
            disconnect();
            assert_tag_debug_untracked_jul_11_2011(6330, !game_results_get_game_updating());
            assert_tag_debug_untracked_jul_11_2011(6331, !game_results_get_game_recording());
            m_game_simulation_queue.clear_for_claim_authority();
            m_bookkeeping_simulation_queue.clear_for_claim_authority();
            if (m_map_reset_since_last_active)
            {
                generate_event(_event_message,
                    "networking:simulation:world: claiming authority and map reset since last active, danger of a mid-double host migration, resetting simulation to a clean slate.");
                simulation_reset();
            }
            m_world_type = _simulation_world_type_distributed_authority;
            simulation_queue_game_global_bookkeeping_event_insert(static_cast<e_simulation_queue_game_global_bookkeeping_event_type>(0));
            assert_tag_debug_untracked_jul_11_2011(6359, m_distributed_world);
            m_distributed_world->m_entity_manager.make_all_local();
            {
                s_game_statborg_game_results_snapshot statborg_snapshot;
                c_game_statborg * statborg = game_engine_get_statborg();
                memset(&statborg_snapshot, 0, sizeof(statborg_snapshot));
                if (statborg != NULL)
                {
                    statborg->build_game_results_snapshot(&statborg_snapshot);
                }
                simulation_queue_claim_authority_gameworld_insert(
                    game_results_get_game_engine_snapshot(),
                    &statborg_snapshot,
                    m_map_reset_since_last_active);
            }
            recreate_players(_game_simulation_distributed_server);
            success = true;
            break;
        }
        default:
            vassert_tag_debug_untracked_jul_11_2011(6392, false, "unreachable");
            break;
    }
    return success;
}

void c_simulation_world::get_join_status(
    long * join_time_elapsed,
    long * join_time_to_abort,
    long * join_attempt_count,
    long * join_attempt_maximum,
    long * join_client_establishing_count,
    long * join_client_waiting_count,
    long * join_client_joining_count,
    long * join_client_complete_count,
    long * join_client_total_count,
    long * join_time_to_failure) const
{
    long time_since_active = network_time_since(m_last_active_timestamp);
    assert_tag_debug_untracked_jul_11_2011(6912, join_time_elapsed);
    assert_tag_debug_untracked_jul_11_2011(6913, join_time_to_abort);
    assert_tag_debug_untracked_jul_11_2011(6914, join_attempt_count);
    assert_tag_debug_untracked_jul_11_2011(6915, join_attempt_maximum);
    assert_tag_debug_untracked_jul_11_2011(6916, join_client_establishing_count);
    assert_tag_debug_untracked_jul_11_2011(6917, join_client_waiting_count);
    assert_tag_debug_untracked_jul_11_2011(6918, join_client_joining_count);
    assert_tag_debug_untracked_jul_11_2011(6919, join_client_complete_count);
    assert_tag_debug_untracked_jul_11_2011(6920, join_client_total_count);
    assert_tag_debug_untracked_jul_11_2011(6921, join_time_to_failure);
    assert_tag_debug_untracked_jul_11_2011(6922, exists());
    assert_tag_debug_untracked_jul_11_2011(6923, m_world_state==_simulation_world_state_joining);
    *join_time_elapsed = network_time_since(m_state_timestamp);
    *join_time_to_abort = get_network_configuration().simulation.sub_0754.m_u32_0758 - *join_time_elapsed;
    *join_time_to_failure = get_network_configuration().simulation.sub_0754.m_u32_077C - time_since_active;
    *join_attempt_count = 0;
    *join_attempt_maximum = 0;
    *join_client_establishing_count = 0;
    *join_client_waiting_count = 0;
    *join_client_joining_count = 0;
    *join_client_complete_count = 0;
    *join_client_total_count = 0;
    if (is_authority())
    {
        *join_client_total_count = m_view_count;
        s_simulation_world_view_iterator iterator;
        c_simulation_view * view;
        iterator_begin(&iterator, 20);
        while (iterator_next(&iterator, &view))
        {
            assert_tag_debug_untracked_jul_11_2011(6949, view);
            if (!view->is_dead(NULL))
            {
                if (view->established())
                {
                    if (view->get_view_establishment_mode() == _simulation_view_establishment_mode_joining)
                    {
                        if (view->client_join_is_finished())
                        {
                            (*join_client_complete_count)++;
                        }
                        else
                        {
                            (*join_client_joining_count)++;
                        }
                    }
                    else
                    {
                        (*join_client_waiting_count)++;
                    }
                }
                else
                {
                    (*join_client_establishing_count)++;
                }
            }
        }
    }
    else
    {
        *join_attempt_count = m_unsuccessful_join_attempts;
        *join_attempt_maximum = get_network_configuration().simulation.sub_0754.m_u32_0778;
    }
}

bool c_simulation_world::update_queue_remove_update_shallow(simulation_update const * update)
{
    bool success = false;
    update_queue_validate();
    if (m_update_queue_head != NULL)
    {
        s_simulation_queued_update * previous_node;
        s_simulation_queued_update * update_node = m_update_queue_head;
        previous_node = NULL;
        assert_tag_debug_untracked_jul_11_2011(5389, m_update_queue_tail);
        assert_tag_debug_untracked_jul_11_2011(5390, m_update_queue_length>0);
        while (update_node != NULL && update_node->update.metadata.update_number != update->update_number)
        {
            previous_node = update_node;
            update_node = update_node->next;
        }
        if (update_node != NULL)
        {
            bool is_update = update_node->node_type == _update_queue_node_update;
            bool is_tail = m_update_queue_tail == update_node;
            if (previous_node != NULL)
            {
                assert_tag_debug_untracked_jul_11_2011(5407, update_node!=m_update_queue_head);
                previous_node->next = update_node->next;
                if (m_update_queue_tail == update_node)
                {
                    m_update_queue_tail = previous_node;
                }
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(5421, update_node==m_update_queue_head);
                m_update_queue_head = m_update_queue_head->next;
                if (update_node == m_update_queue_tail)
                {
                    assert_tag_debug_untracked_jul_11_2011(5427, m_update_queue_length == 1);
                    m_update_queue_tail = NULL;
                }
            }
            network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5432, 12, update_node);
            network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5433, 12, update_node);
            m_update_queue_length--;
            if (is_update)
            {
                m_update_queue_number_of_updates--;
            }
            if (is_update && is_tail)
            {
                m_update_queue_latest_entry_received_update_number--;
                if (m_update_queue_tail != NULL)
                {
                    assert_tag_debug_untracked_jul_11_2011(5452, update_queue_get_next_expected_update_number()== m_update_queue_tail->update.metadata.update_number+1);
                }
            }
            success = true;
        }
        else
        {
            generate_event(_event_error, "networking:simulation:world: update_queue_remove_update_shallow failed because we were asked to remove update #%d which doesn't appear to exist.", update->update_number);
        }
    }
    else
    {
        generate_event(_event_error, "networking:simulation:world: update_queue_remove_update_shallow failed because update queue is empty.");
    }
    update_queue_validate();
    return success;
}

bool c_simulation_world::update_queue_retrieve_event(
    e_simulation_playback_event * out_event_type,
    long * out_event_data,
    long * out_event_update_number)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(5679, out_event_type);
    assert_tag_debug_untracked_jul_11_2011(5680, out_event_data);
    assert_tag_debug_untracked_jul_11_2011(5681, out_event_update_number);
    assert_tag_debug_untracked_jul_11_2011(5682, exists());
    assert_tag_debug_untracked_jul_11_2011(5683, m_time_running);
    assert_tag_debug_untracked_jul_11_2011(5684, !runs_simulation());
    update_queue_validate();
    if (m_update_queue_length > 0)
    {
        s_simulation_queued_update * update_node = m_update_queue_head;
        assert_tag_debug_untracked_jul_11_2011(5693, update_node!=NULL);
        network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5694, 12, update_node);
        if (update_node->node_type == _update_queue_node_playback_event)
        {
            *out_event_type = update_node->playback_event.event_type;
            *out_event_data = update_node->playback_event.event_data;
            *out_event_update_number = update_node->playback_event.event_update_number;
            success = true;
            m_update_queue_head = update_node->next;
            if (m_update_queue_tail == update_node)
            {
                m_update_queue_tail = NULL;
            }
            network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5711, 12, update_node);
            m_update_queue_length--;
            if (*out_event_update_number != NONE)
            {
                m_update_queue_next_update_number_to_dequeue = *out_event_update_number;
            }
            if (m_update_queue_length > 0)
            {
                assert_tag_debug_untracked_jul_11_2011(5722, m_update_queue_head!=NULL);
                network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5723, 12, m_update_queue_head);
                if (*out_event_update_number != NONE)
                {
                    assert_tag_debug_untracked_jul_11_2011(5729, m_update_queue_head->node_type!=_update_queue_node_update || m_update_queue_head->update.metadata.update_number==m_update_queue_next_update_number_to_dequeue);
                }
            }
        }
    }
    update_queue_validate();
    return success;
}

bool c_simulation_world::update_queue_handle_playback_event(
    e_simulation_playback_event event_type,
    long event_data,
    long event_update_number,
    unsigned long received_timestamp)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(5486, event_type>=0 && event_type<k_simulation_playback_event_count);
    assert_tag_debug_untracked_jul_11_2011(5488, exists());
    assert_tag_debug_untracked_jul_11_2011(5489, m_time_running);
    assert_tag_debug_untracked_jul_11_2011(5490, is_playback());
    assert_tag_debug_untracked_jul_11_2011(5491, !runs_simulation());
    s_simulation_queued_update * update_node = static_cast<s_simulation_queued_update *>(network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5494, 12, sizeof(s_simulation_queued_update)));
    if (update_node != NULL)
    {
        if (m_update_queue_tail == NULL)
        {
            m_update_queue_head = update_node;
        }
        else
        {
            network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5504, 12, m_update_queue_tail);
            m_update_queue_tail->next = update_node;
        }
        update_node->node_type = _update_queue_node_playback_event;
        update_node->received_timestamp = received_timestamp;
        update_node->playback_event.event_type = event_type;
        update_node->playback_event.event_data = event_data;
        update_node->playback_event.event_update_number = event_update_number;
        update_node->next = NULL;
        m_update_queue_tail = update_node;
        m_update_queue_length++;
        generate_event(_event_message,
            "networking:simulation:world: update queue stored playback event type #%d data #%d update-number #%d (previous: %d/#%d next to dequeue: #%d)",
            event_type,
            event_data,
            event_update_number,
            m_update_queue_latest_entry_received_type,
            m_update_queue_latest_entry_received_update_number,
            m_update_queue_next_update_number_to_dequeue);
        m_update_queue_latest_entry_received_type = _update_queue_node_playback_event;
        m_update_queue_latest_entry_received_update_number = event_update_number;
        success = true;
    }
    else
    {
        char buffer[1024];
        generate_event(_event_error,
            "networking:simulation:world: OUT OF MEMORY allocating playback event [#%d/#%d/#%d] (queue previous/next-dq [%d/#%d]/[#%d] length [%d]) [%s]",
            event_type,
            event_data,
            event_update_number,
            m_update_queue_latest_entry_received_type,
            m_update_queue_latest_entry_received_update_number,
            m_update_queue_next_update_number_to_dequeue,
            m_update_queue_length,
            network_heap_describe(buffer, sizeof(buffer)));
    }
    update_queue_validate();
    return success;
}

bool c_simulation_world::handle_playback_update(
    simulation_update const * update,
    s_simulation_update_metadata const * metadata,
    bool * out_queue_full)
{
    bool success = false;
    *out_queue_full = false;
    assert_tag_debug_untracked_jul_11_2011(2271, exists());
    assert_tag_debug_untracked_jul_11_2011(2273, m_world_type==_simulation_world_type_local_playback || m_world_type==_simulation_world_type_synchronous_playback_authority);
    assert_tag_debug_untracked_jul_11_2011(2274, m_time_running);
    assert_tag_debug_untracked_jul_11_2011(2276, update);
    assert_tag_debug_untracked_jul_11_2011(2277, metadata);
    long expected_update_number = update_queue_get_next_expected_update_number();
    if (expected_update_number != NONE && update->update_number != expected_update_number)
    {
        generate_event(_event_error,
            "networking:simulation:world: OUT OF SYNC: playback update mismatch (most recent %d/%d, expected #%ld, got #%ld)",
            m_update_queue_latest_entry_received_type,
            m_update_queue_latest_entry_received_update_number,
            expected_update_number,
            update->update_number);
        go_out_of_sync(false);
    }
    else if (update_queue_handle_server_update(update, metadata, network_time_get(), out_queue_full))
    {
        generate_event(_event_verbose,
            "networking:simulation:world: playback update #%ld inserted into update queue",
            update->update_number);
        success = true;
    }
    else
    {
        generate_event(_event_error,
            "networking:simulation:world: playback update #%ld couldn't be inserted into update queue",
            update->update_number);
        simulation_fatal_error();
    }
    return success;
}

bool c_simulation_world::handle_synchronous_playback_control(
    e_network_synchronous_playback_control type,
    long identifier,
    long update_number,
    unsigned long received_timestamp)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(2484, exists());
    assert_tag_debug_untracked_jul_11_2011(2485, m_world_type==_simulation_world_type_synchronous_playback_client);
    assert_tag_debug_untracked_jul_11_2011(2486, m_time_running);
    assert_tag_debug_untracked_jul_11_2011(2487, !m_time_immediate_update);
    switch (type)
    {
        case 0:
            if (is_active() && time_running())
            {
                if (update_queue_handle_playback_event(static_cast<e_simulation_playback_event>(0), identifier, update_number, received_timestamp))
                {
                    generate_event(_event_message,
                        "networking:simulation:world: inserted remote playback-revert #%d/%d into update queue",
                        identifier,
                        update_number);
                    success = true;
                }
                else
                {
                    generate_event(_event_error,
                        "networking:simulation:world: playback-revert #%d/%d couldn't be inserted into update queue",
                        identifier,
                        update_number);
                    simulation_fatal_error();
                }
            }
            else
            {
                generate_event(_event_error,
                    "networking:simulation:world: OUT OF SYNC: playback-revert #%d/%d arrived while world was unable to process it (state %s, time %srunning)",
                    identifier,
                    update_number,
                    get_state_string(get_state()),
                    time_running() ? "" : "not ");
                go_out_of_sync(false);
            }
            break;
        case 1:
            generate_event(_event_message,
                "networking:simulation:world: received end-playback control message, ending film");
            saved_film_manager_notify_remote_end_film();
            success = true;
            break;
        default:
            generate_event(_event_error,
                "networking:simulation:world: unknown playback-control type #%d identifier #%d update #%d",
                type,
                identifier,
                update_number);
            break;
    }
    return success;
}

void c_simulation_world::update_authority_join_synchronous_receiving_simulation_updates_from_most_future_client(void)
{
    c_simulation_view * view = NULL;
    assert_tag_debug_untracked_jul_11_2011(3025, is_synchronous_authority_joining_receiving_updates());
    assert_tag_debug_untracked_jul_11_2011(3026, m_world_state_data.joining.synchronous_join_state_data.synchronous_join_future_client_machine_index != NONE);
    s_simulation_world_view_iterator iterator;
    iterator_begin(&iterator, 4);
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(3031, view);
        if (!view->is_dead(NULL))
        {
            assert_tag_debug_untracked_jul_11_2011(3035, view->established());
            if (view->get_machine_index() == m_synchronous_join_future_client_machine_index)
            {
                c_simulation_view_synchronous_catchup_manager * catchup_manager = view->get_synchronous_catchup_manager();
                if (catchup_manager->received_expected_simulation_updates())
                {
                    s_simulation_update_range const * remote_range = catchup_manager->get_remote_simulation_update_history_range();
                    s_simulation_update_range local_range;
                    m_update_history.get_range(&local_range);
                    assert_tag_debug_untracked_jul_11_2011(3048, remote_range->valid());
                    assert_tag_debug_untracked_jul_11_2011(3049, local_range.valid());
                    assert_tag_debug_untracked_jul_11_2011(3052, local_range.upper_bound == remote_range->upper_bound);
                    generate_event(_event_message,
                        "networking:simulation:world: local state caught up to machine %d, moving on",
                        m_synchronous_join_future_client_machine_index);
                    synchronous_authority_set_joining_state(_synchronous_join_sending_simulation_updates_to_clients);
                }
            }
        }
    }
}

void c_simulation_world::update_authority_join_synchronous_receiving_client_update_histories(void)
{
    c_simulation_view * view = NULL;
    bool complete = true;
    long newest_machine_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(2957, m_world_state==_simulation_world_state_joining);
    assert_tag_debug_untracked_jul_11_2011(2958, m_world_state_data.joining.synchronous_join_state == _synchronous_join_receiving_client_update_histories);
    s_simulation_update_range current_range;
    current_range.initialize();
    m_update_history.get_range(&current_range);
    s_simulation_update_range most_future_range = current_range;
    assert_tag_debug_untracked_jul_11_2011(2964, most_future_range.valid());
    s_simulation_world_view_iterator iterator;
    iterator_begin(&iterator, 4);
    while (iterator_next(&iterator, &view))
    {
        assert_tag_debug_untracked_jul_11_2011(2969, view);
        if (!view->is_dead(NULL))
        {
            c_simulation_view_synchronous_catchup_manager * catchup_manager = view->get_synchronous_catchup_manager();
            assert_tag_debug_untracked_jul_11_2011(2975, view->established());
            if (catchup_manager->is_remote_simulation_update_history_range_available())
            {
                s_simulation_update_range const * remote_update_range = catchup_manager->get_remote_simulation_update_history_range();
                assert_tag_debug_untracked_jul_11_2011(2982, remote_update_range->valid());
                if (remote_update_range->upper_bound > most_future_range.upper_bound)
                {
                    most_future_range = *remote_update_range;
                    newest_machine_index = view->get_machine_index();
                }
            }
            else
            {
                complete = false;
            }
        }
    }
    if (complete)
    {
        if (newest_machine_index == NONE)
        {
            synchronous_authority_set_joining_state(_synchronous_join_sending_simulation_updates_to_clients);
        }
        else
        {
            m_synchronous_join_future_client_machine_index = newest_machine_index;
            m_synchronous_join_future_client_range_request.initialize();
            m_synchronous_join_future_client_range_request.lower_bound = current_range.upper_bound + 1;
            m_synchronous_join_future_client_range_request.upper_bound = most_future_range.upper_bound;
            assert_tag_debug_untracked_jul_11_2011(3011, m_world_state_data.joining.synchronous_join_state_data.synchronous_join_future_client_range_request.valid());
            synchronous_authority_set_joining_state(_synchronous_join_receiving_simulation_updates_from_most_future_client);
        }
    }
}

void c_simulation_world::update_authority_join_synchronous(void)
{
    c_flags<long, unsigned long, 16> valid_machine_mask = m_watcher->get_machine_valid_mask();
    if (valid_machine_mask.count_set() > 1)
    {
        bool not_backlogged = true;
        bool all_views_established = true;
        assert_tag_debug_untracked_jul_11_2011(2858, is_authority());
        assert_tag_debug_untracked_jul_11_2011(2859, is_synchronous());
        assert_tag_debug_untracked_jul_11_2011(2860, !is_local());
        assert_tag_debug_untracked_jul_11_2011(2861, m_world_state==_simulation_world_state_joining);
        c_simulation_view * view = NULL;
        s_simulation_world_view_iterator iterator;
        iterator_begin(&iterator, 4);
        while (iterator_next(&iterator, &view))
        {
            assert_tag_debug_untracked_jul_11_2011(2872, view);
            if (!view->is_dead(NULL))
            {
                if (!view->established() || view->get_view_establishment_mode() != _simulation_view_establishment_mode_joining)
                {
                    all_views_established = false;
                }
                else
                {
                    if (view->observer_channel_backlogged(static_cast<e_network_message_type>(43), false))
                    {
                        not_backlogged = false;
                    }
                }
            }
        }
        if (all_views_established)
        {
            if (!not_backlogged)
            {
            }
            else
            {
                if (m_synchronous_join_state == _synchronous_join_none)
                {
                    m_synchronous_join_client_machine_mask = valid_machine_mask;
                    synchronous_authority_set_joining_state(_synchronous_join_waiting_for_client_update_histories);
                }
                else if (m_synchronous_join_client_machine_mask != valid_machine_mask)
                {
                    generate_event(_event_message,
                        "networking:simulation:world: sync joining machine mask changed, starting over %d/%d",
                        m_synchronous_join_client_machine_mask,
                        valid_machine_mask);
                    synchronous_authority_set_joining_state(_synchronous_join_none);
                }
                else if (m_synchronous_join_state == _synchronous_join_waiting_for_client_update_histories)
                {
                    synchronous_authority_set_joining_state(_synchronous_join_receiving_client_update_histories);
                }
                else
                {
                    switch (m_synchronous_join_state)
                    {
                        case _synchronous_join_receiving_client_update_histories:
                            update_authority_join_synchronous_receiving_client_update_histories();
                            break;
                        case _synchronous_join_receiving_simulation_updates_from_most_future_client:
                            update_authority_join_synchronous_receiving_simulation_updates_from_most_future_client();
                            break;
                        case _synchronous_join_sending_simulation_updates_to_clients:
                            update_authority_join_synchronous_sending_simulation_updates_to_clients();
                            break;
                        case _synchronous_join_complete:
                            change_state_active();
                            break;
                        default:
                            break;
                    }
                }
            }
        }
        else
        {
            synchronous_authority_set_joining_state(_synchronous_join_none);
        }
    }
}

void c_simulation_world::update_authority_join_progress(void)
{
    c_flags<long, unsigned long, 16> session_machine_mask = m_watcher->get_machine_valid_mask();
    c_flags<long, unsigned long, 16> total_machine_mask;
    c_flags<long, unsigned long, 16> connected_client_machine_mask;
    c_flags<long, unsigned long, 16> established_machines_mask;
    c_flags<long, unsigned long, 16> waiting_client_mask;
    c_flags<long, unsigned long, 16> joining_machine_flags;
    c_flags<long, unsigned long, 16> complete_client_mask;
    c_flags<long, unsigned long, 16> blocking_client_mask;
    long elapsed_time_ms = network_time_since(m_state_timestamp);
    assert_tag_debug_untracked_jul_11_2011(2726, exists());
    assert_tag_debug_untracked_jul_11_2011(2727, is_authority());
    assert_tag_debug_untracked_jul_11_2011(2728, !is_local());
    assert_tag_debug_untracked_jul_11_2011(2729, m_world_state==_simulation_world_state_joining);
    if (is_synchronous())
    {
        update_authority_join_synchronous();
    }
    for (long machine_index = 0; machine_index < 16; machine_index++)
    {
        if (session_machine_mask.test(machine_index) && machine_index != get_machine_index())
        {
            c_simulation_view * view = get_client_view_by_machine_index(machine_index);
            total_machine_mask.set(machine_index, true);
            if (view != NULL && !view->is_dead(NULL))
            {
                connected_client_machine_mask.set(machine_index, true);
                assert_tag_debug_untracked_jul_11_2011(2752, !view->active());
                if (view->established())
                {
                    established_machines_mask.set(machine_index, true);
                    if (m_joining_client_machine_mask.test(machine_index))
                    {
                        if (update_joining_view(view) == _join_progress_joining)
                        {
                            joining_machine_flags.set(machine_index, true);
                        }
                        else
                        {
                            complete_client_mask.set(machine_index, true);
                        }
                    }
                    else
                    {
                        waiting_client_mask.set(machine_index, true);
                    }
                }
                else
                {
                    update_establishing_view(view);
                }
            }
        }
    }
    bool join_timed_out = elapsed_time_ms >= get_network_configuration().simulation.sub_0754.m_u32_0760;
    bool blocking_ratio_met = false;
    blocking_client_mask = (total_machine_mask & ~complete_client_mask) & m_joining_client_machine_mask;
    if (elapsed_time_ms >= get_network_configuration().simulation.sub_0754.m_u32_075C)
    {
        float blocking_ratio = static_cast<float>(blocking_client_mask.count_set()) / static_cast<float>(session_machine_mask.count_set());
        if ((blocking_ratio - get_network_configuration().simulation.sub_0754.m_f32_076C) < k_real_epsilon)
        {
            blocking_ratio_met = true;
        }
    }
    if (is_synchronous())
    {
        blocking_ratio_met = false;
        join_timed_out = elapsed_time_ms >= get_network_configuration().simulation.sub_0754.m_u32_0760;
    }
    if (blocking_client_mask.is_clear() || join_timed_out || blocking_ratio_met)
    {
        generate_event(_event_message,
            "networking:simulation:world: update_authority_join: JOIN-%s (block-pct-met?%s), clients total/conn/est/wait/join/complete 0x%04X/0x%04X/0x%04X/0x%04X/0x%04X/0x%04X join-client/block 0x%04X/0x%04X after %dms",
            !join_timed_out ? "COMPLETE" : "TIMEOUT",
            blocking_ratio_met ? "YES" : "NO",
            total_machine_mask,
            connected_client_machine_mask,
            established_machines_mask,
            waiting_client_mask,
            joining_machine_flags,
            complete_client_mask,
            m_joining_client_machine_mask,
            blocking_client_mask,
            elapsed_time_ms);
        if (is_synchronous())
        {
            simulation_queue_game_global_event_insert(static_cast<e_simulation_queue_game_global_event_type>(7));
        }
        change_state_active();
    }
}

s_halt_configuration const * c_simulation_world::get_halt_configuration(void) const
{
    s_halt_configuration const * halt_configuration = NULL;
    bool coop = false;
    bool is_survival_mode = false;
    long configuration_index = 2;
    if (network_squad_session_get_ui_game_mode() == 2)
    {
        coop = false;
    }
    else
    {
        coop = true;
    }
    if (network_globals.m_simulation_synchronous_halt_disabled)
    {
        coop = false;
    }
    if (coop)
    {
        if (game_is_campaign())
        {
            if (is_authority())
            {
                configuration_index = 7;
            }
            else
            {
                configuration_index = 5;
            }
        }
        else
        {
            if (is_authority())
            {
                configuration_index = 3;
            }
            else
            {
                configuration_index = 1;
            }
        }
    }
    else if (is_survival_mode)
    {
        if (is_authority())
        {
            configuration_index = 6;
        }
        else
        {
            configuration_index = 4;
        }
    }
    else
    {
        if (is_authority())
        {
            configuration_index = 2;
        }
        else
        {
            configuration_index = 0;
        }
    }
    halt_configuration = reinterpret_cast<s_halt_configuration const *>(
        reinterpret_cast<unsigned char const *>(&get_network_configuration().simulation.sub_0754) + 0x34) + configuration_index;
    return halt_configuration;
}

void c_simulation_world::get_synchronous_halt_screen_status(s_simulation_synchronous_halt_screen_status * status) const
{
    memset(status, 0, sizeof(s_simulation_synchronous_halt_screen_status));
    if (is_synchronous() && is_active())
    {
        s_halt_configuration const * halt_configuration = get_halt_configuration();
        bool client_timed_out = false;
        if (!is_authority() && m_synchronous_halt_timestamp != NONE)
        {
            long halt_elapsed_ms = network_time_since(m_synchronous_halt_timestamp);
            if (halt_elapsed_ms > halt_configuration->m_unknown_00)
            {
                client_timed_out = true;
            }
        }
        if (client_timed_out)
        {
            *reinterpret_cast<bool *>(&status->halt_flags) = true;
            status->halt_type = static_cast<e_synchronous_halt_type>(1);
        }
        else
        {
            c_network_session * session = NULL;
            if (network_session_interface_get_interactive_session(&session))
            {
                c_network_session_parameters * parameters = session->get_session_parameters();
                if (parameters != NULL)
                {
                    if (parameters->m_parameters.synchronous_halt_state.get_allowed())
                    {
                        s_network_session_parameter_synchronous_halt_state const * halt_state = parameters->m_parameters.synchronous_halt_state.get();
                        if (halt_state->showing_halt_screen)
                        {
                            *reinterpret_cast<bool *>(&status->halt_flags) = true;
                            status->halt_type = static_cast<e_synchronous_halt_type>(0);
                            status->halting_machine_flags = halt_state->halting_peer_mask;
                            long max_countdown = 0;
                            for (long peer_index = 0; peer_index < 16; peer_index++)
                            {
                                if (halt_state->halting_peer_mask.test(peer_index) && halt_state->peer_halt_countdowns_seconds[peer_index] > max_countdown)
                                {
                                    max_countdown = halt_state->peer_halt_countdowns_seconds[peer_index];
                                }
                            }
                            status->seconds_til_give_up = max_countdown;
                        }
                    }
                    else
                    {
                        generate_event(_event_status, "networking:simulation:world: get_synchronous_halt_screen_status can't get the parameter.");
                    }
                }
                else
                {
                    generate_event(_event_warning, "networking:simulation:world: get_synchronous_halt_screen_status session parameters are null.");
                }
            }
            else
            {
                generate_event(_event_warning, "networking:simulation:world: get_synchronous_halt_screen_status no interactive session.");
            }
        }
    }
}

void c_simulation_world::update_authority_active(void)
{
    m_maximum_queued_updates = 128;
    assert_tag_debug_untracked_jul_11_2011(3119, exists());
    assert_tag_debug_untracked_jul_11_2011(3120, is_authority());
    assert_tag_debug_untracked_jul_11_2011(3121, m_world_state==_simulation_world_state_active);
    c_simulation_view * view;
    s_simulation_world_view_iterator iterator;
    if (!is_local())
    {
        c_flags<long, unsigned long, 16> current_active_mask;
        bool view_establishing = false;
        long session_peer_count = 0;
        assert_tag_debug_untracked_jul_11_2011(3130, m_local_machine_index>=0 && m_local_machine_index<k_network_maximum_machines_per_session);
        current_active_mask.set(m_local_machine_index, true);
        iterator_begin(&iterator, 20);
        while (iterator_next(&iterator, &view))
        {
            assert_tag_debug_untracked_jul_11_2011(3137, view);
            if (!view->is_dead(NULL))
            {
                if (view->active())
                {
                    current_active_mask.set(view->get_machine_index(), true);
                }
                else if (view->get_view_establishment_mode() == _simulation_view_establishment_mode_active)
                {
                }
                else if (view->established())
                {
                    update_joining_view(view);
                }
                else
                {
                    update_establishing_view(view);
                    view_establishing = true;
                }
            }
        }
        if (m_watcher->in_online_networked_session(&session_peer_count) && !is_synchronous())
        {
            c_flags<long, unsigned long, 16> session_machines = m_watcher->get_machine_valid_mask();
            c_flags<long, unsigned long, 16> inactive_session_mask((~current_active_mask) & session_machines);
            c_flags<long, unsigned long, 16> blocking_machine_mask(inactive_session_mask & m_active_client_flags);
            bool need_pause = false;
            if (session_peer_count > 1)
            {
                if (!blocking_machine_mask.is_clear() && !session_machines.is_clear())
                {
                    c_flags<long, unsigned long, 16> quick_disconnect_mask;
                    for (long machine_index = 0; machine_index < 16; machine_index++)
                    {
                        if (blocking_machine_mask.test(machine_index))
                        {
                            c_flags<e_network_banhammer_ban_flags, unsigned short, 16> ban_flags = m_watcher->get_machine_ban_flags(machine_index);
                            if (ban_flags.test(static_cast<e_network_banhammer_ban_flags>(6)))
                            {
                                quick_disconnect_mask.set(machine_index, true);
                            }
                        }
                    }
                    if (!quick_disconnect_mask.is_clear())
                    {
                        generate_event(_event_message,
                            "networking:simulation:world: booting quick disconnect clients (0x%04X)",
                            quick_disconnect_mask);
                        m_watcher->boot_machines(quick_disconnect_mask, static_cast<e_network_session_boot_reason>(5));
                    }
                }
                if (!blocking_machine_mask.is_clear() && !session_machines.is_clear())
                {
                    long blocking_machine_count = 0;
                    long session_machine_count = 0;
                    float pause_percentage = get_network_configuration().simulation.sub_0754.m_f32_0768;
                    for (long machine_index = 0; machine_index < 16; machine_index++)
                    {
                        session_machine_count += session_machines.test(machine_index) ? 1 : 0;
                        blocking_machine_count += blocking_machine_mask.test(machine_index);
                    }
                    assert_tag_debug_untracked_jul_11_2011(3223, session_machine_count>0);
                    float blocking_machine_fraction = static_cast<float>(blocking_machine_count) / static_cast<float>(session_machine_count);
                    need_pause = (blocking_machine_fraction - pause_percentage) > -k_real_epsilon;
                }
            }
            if (need_pause)
            {
                if (authority_join_timeout_expired())
                {
                    generate_event(_event_message,
                        "networking:simulation:world: join timeout expired, booting blocking clients (currently 0x%04X, tracking 0x%04X, session 0x%04X, blocking 0x%04X)",
                        current_active_mask,
                        m_active_client_flags,
                        session_machines,
                        blocking_machine_mask);
                    m_watcher->boot_machines(blocking_machine_mask, static_cast<e_network_session_boot_reason>(1));
                }
                else
                {
                    generate_event(_event_message,
                        "networking:simulation:world: pausing active simulation to wait for clients (currently 0x%04X, tracking 0x%04X, session 0x%04X, blocking 0x%04X)",
                        current_active_mask,
                        m_active_client_flags,
                        session_machines,
                        blocking_machine_mask);
                    drop_simulation_from_active_to_joining();
                }
            }
            else if (m_world_state == _simulation_world_state_active)
            {
                m_active_client_flags |= current_active_mask;
                m_active_client_flags &= session_machines;
            }
        }
        if (is_synchronous() && !is_playback() && !view_establishing && m_world_state == _simulation_world_state_active && game_is_cooperative() && game_is_authoritative() && players_joined_in_progress_and_waiting_to_respawn())
        {
            simulation_queue_game_global_event_insert(static_cast<e_simulation_queue_game_global_event_type>(7));
        }
        if (is_synchronous())
        {
            update_authority_active_synchronous();
        }
    }
}

void c_simulation_world::update_authority_active_synchronous_queue(void)
{
    long max_queue_length;
    long maximum_queued_updates = 128;
    long safe_maximum = 8;
    assert_tag_debug_untracked_jul_11_2011(3322, exists());
    assert_tag_debug_untracked_jul_11_2011(3323, is_authority());
    assert_tag_debug_untracked_jul_11_2011(3324, is_active());
    assert_tag_debug_untracked_jul_11_2011(3325, is_synchronous());
    {
        s_sim_sub_0718 const * queue_config = &get_network_configuration().simulation.sub_0718;
        long clamped_view_count = int_pin(m_view_count, 0, 5U);
        safe_maximum = (&queue_config->m_u32_071C)[clamped_view_count];
    }
    long const k_normal_queue_length = 32;
    long const k_peak_timeout = 1000;
    long const k_cooling_timeout_ms = 1000;
    max_queue_length = synchronous_authority_get_maximum_update_queue_size(0, NULL);
    switch (m_update_queue_state)
    {
        case 0:
            maximum_queued_updates = k_normal_queue_length;
            if (max_queue_length > safe_maximum)
            {
                m_update_queue_state = 1;
                generate_event(_event_message,
                    "networking:simulation:queue: moving from normal to peak, queue length %d > safe maximum %d",
                    max_queue_length,
                    safe_maximum);
                m_update_queue_state_timestamp = network_time_get();
            }
            break;
        case 1:
            maximum_queued_updates = k_normal_queue_length;
            if (max_queue_length <= safe_maximum)
            {
                m_update_queue_state = 0;
                generate_event(_event_message,
                    "networking:simulation:queue: moving from peak to normal, the queue length %d < safe maximum %d, current max=%d",
                    max_queue_length,
                    safe_maximum,
                    maximum_queued_updates);
                m_update_queue_state_timestamp = NONE;
            }
            else if (network_time_since(m_update_queue_state_timestamp) > k_peak_timeout)
            {
                m_update_queue_state = 2;
                maximum_queued_updates = max_queue_length;
                generate_event(_event_message,
                    "networking:simulation:queue: peaked for %d msec, moving to throttle with queue length %d, current max=%d",
                    network_time_since(m_update_queue_state_timestamp),
                    max_queue_length,
                    maximum_queued_updates);
                m_update_queue_state_timestamp = network_time_get();
            }
            break;
        case 2:
            maximum_queued_updates = 0;
            if (max_queue_length == 0)
            {
                m_update_queue_state = 3;
                maximum_queued_updates = safe_maximum;
                generate_event(_event_message,
                    "networking:simulation:queue: throttled for %d msec, moving to cooling with queue length %d, current max=%d",
                    network_time_since(m_update_queue_state_timestamp),
                    max_queue_length,
                    maximum_queued_updates);
                m_update_queue_state_timestamp = NONE;
            }
            break;
        case 3:
            maximum_queued_updates = safe_maximum;
            if (max_queue_length < safe_maximum)
            {
                if (m_update_queue_state_timestamp == NONE)
                {
                    m_update_queue_state_timestamp = network_time_get();
                }
                else if (network_time_since(m_update_queue_state_timestamp) >= k_cooling_timeout_ms)
                {
                    m_update_queue_state = 0;
                    generate_event(_event_message,
                        "networking:simulation:queue: cooled with queue length < %d for %d msec, moving to normal, current max=%d",
                        safe_maximum,
                        network_time_since(m_update_queue_state_timestamp),
                        maximum_queued_updates);
                    m_update_queue_state_timestamp = NONE;
                }
            }
            else
            {
                m_update_queue_state_timestamp = NONE;
            }
            break;
        default:
            break;
    }
    {
        c_simulation_view * view;
        s_simulation_world_view_iterator iterator;
        iterator_begin(&iterator, 4);
        while (iterator_next(&iterator, &view))
        {
            assert_tag_debug_untracked_jul_11_2011(3459, view);
            if (!view->active())
            {
                // An inactive view has no client queue length to sample.
            }
            else
            {
                long implied_queue_length;
                bool valid = view->synchronous_client_get_implied_queue_length(m_next_update_number, &implied_queue_length);
                if (valid)
                {
                    m_update_queue_length_statistics[view->get_machine_index()].add_event(implied_queue_length);
                }
            }
        }
    }
    m_maximum_queued_updates = maximum_queued_updates;
}

bool c_simulation_world::handle_synchronous_update(
    simulation_update const * update,
    s_simulation_update_metadata const * metadata,
    unsigned long received_timestamp,
    bool * out_queue_full)
{
    bool success = false;
    *out_queue_full = false;
    assert_tag_debug_untracked_jul_11_2011(2315, exists());
    assert_tag_debug_untracked_jul_11_2011(2317, m_world_type==_simulation_world_type_synchronous_game_client || m_world_type==_simulation_world_type_synchronous_playback_client);
    assert_tag_debug_untracked_jul_11_2011(2318, m_time_running);
    assert_tag_debug_untracked_jul_11_2011(2320, update);
    assert_tag_debug_untracked_jul_11_2011(2321, metadata);
    long expected_update_number = update_queue_get_next_expected_update_number();
    if (expected_update_number != NONE && update->update_number != expected_update_number)
    {
        generate_event(_event_error,
            "networking:simulation:world: OUT OF SYNC: server update mismatch (most recent %d/%d, expected #%ld, got #%ld)",
            m_update_queue_latest_entry_received_type,
            m_update_queue_latest_entry_received_update_number,
            expected_update_number,
            update->update_number);
        go_out_of_sync(false);
    }
    else if (is_active() || m_time_immediate_update)
    {
        if (update_queue_handle_server_update(update, metadata, received_timestamp, out_queue_full))
        {
            if (m_update_history.add_update(update))
            {
                if (m_time_immediate_update)
                {
                    generate_event(_event_message,
                        "networking:simulation:world: processing immediate updates (%d at update #%d time #%d)",
                        time_get_available(NULL, NULL),
                        get_next_update_number(),
                        game_time_get());
                    while (game_in_progress() && !simulation_aborted() && !is_out_of_sync() && time_get_available(NULL, NULL) > 0)
                    {
                        game_tick();
                    }
                }
                if (update->high_level_flags.test(static_cast<e_simulation_update_high_level_flags>(4)))
                {
                    if (!m_wants_all_updates_consumed)
                    {
                        generate_event(_event_message,
                            "networking:simulation:world: we have been notified that the remote world's game is being finalized");
                    }
                    m_wants_all_updates_consumed = true;
                }
                success = true;
            }
            else
            {
                generate_event(_event_error,
                    "networking:simulation:world: synchronous-update #%ld couldn't be inserted into update history",
                    update->update_number);
                simulation_fatal_error();
                bool shallow_removal_success = update_queue_remove_update_shallow(update);
                assert_tag_debug_untracked_jul_11_2011(2385, shallow_removal_success);
            }
        }
        else
        {
            generate_event(_event_error,
                "networking:simulation:world: synchronous-update #%ld couldn't be inserted into update queue",
                update->update_number);
            simulation_fatal_error();
        }
    }
    else
    {
        generate_event(_event_error,
            "networking:simulation:world: OUT OF SYNC: server update arrived while world was unable to process it (state %d)",
            get_state());
        go_out_of_sync(false);
    }
    return success;
}

void c_simulation_world::update_client_active_synchronous_halt_management(void)
{
    long delta_ms = 0;
    bool halted = false;
    c_simulation_view * authority_view = NULL;
    s_halt_configuration const * halt_configuration = get_halt_configuration();
    long halt_timeout_ms = get_network_configuration().simulation.sub_0754.m_u32_0848;
    assert_tag_debug_untracked_jul_11_2011(4037, exists());
    assert_tag_debug_untracked_jul_11_2011(4038, !is_authority());
    assert_tag_debug_untracked_jul_11_2011(4039, is_active());
    assert_tag_debug_untracked_jul_11_2011(4040, is_synchronous());
    if (m_synchronous_halt_client_timestamp != NONE)
    {
        delta_ms = network_time_since(m_synchronous_halt_client_timestamp);
    }
    delta_ms = int_min(delta_ms, 1000);
    m_synchronous_halt_client_timestamp = network_time_get();
    {
        c_simulation_view * view = NULL;
        s_simulation_world_view_iterator iterator;
        iterator_begin(&iterator, 10);
        while (iterator_next(&iterator, &view))
        {
            authority_view = view;
            break;
        }
    }
    if (m_time_running)
    {
        c_network_channel * channel = authority_view->get_channel();
        if (channel != NULL)
        {
            unsigned long last_activity = channel->last_activity_time(static_cast<e_network_channel_activity>(3));
            if (network_time_since(last_activity) >= halt_timeout_ms)
            {
                halted = true;
            }
        }
        if (halted)
        {
            if (m_synchronous_halt_timestamp == NONE)
            {
                m_synchronous_halt_timestamp = network_time_get();
                generate_event(_event_warning,
                    "networking:simulation:world: Client entered synchronous halt at time %d",
                    m_synchronous_halt_timestamp);
            }
        }
    }
    if (!halted)
    {
        if (m_synchronous_halt_timestamp != NONE)
        {
            m_synchronous_halt_timestamp = NONE;
            generate_event(_event_warning,
                "networking:simulation:world: Client exited synchronous halt at time %d",
                network_time_get());
        }
    }
    if (halted)
    {
        long saved_countdown = authority_view->synchronous_halt_countdown_get();
        authority_view->synchronous_halt_countdown_add_ms(-delta_ms);
        authority_view->synchronous_halt_countdown_set(int_max(authority_view->synchronous_halt_countdown_get(), 0));
        if (saved_countdown > 0 && authority_view->synchronous_halt_countdown_get() <= 0)
        {
            generate_event(_event_warning,
                "networking:simulation:world: Authority view halt countdown is at zero.  Why haven't we migrated yet?");
        }
    }
    else
    {
        float delta_seconds = static_cast<float>(delta_ms) / 1000.0f;
        if (authority_view->synchronous_halt_countdown_get() < halt_configuration->maximum_countdown_ms)
        {
            authority_view->synchronous_halt_countdown_add_ms(
                static_cast<long>(delta_seconds * static_cast<float>(halt_configuration->countdown_recovery_rate)));
        }
        authority_view->synchronous_halt_countdown_set(int_min<long>(authority_view->synchronous_halt_countdown_get(), halt_configuration->maximum_countdown_ms));
    }
}

void c_simulation_world::build_player_actions(simulation_update * update)
{
    static long profile_definition_index = profiler_add_new_definition("build_player_actions", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 699);
    c_profile_instance profile_instance(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }
    assert_tag_debug_untracked_jul_11_2011(704, update);
    assert_tag_debug_untracked_jul_11_2011(705, runs_simulation());
    update->player_flags = 0;
    update->valid_actor_mask = 0;
    update->valid_player_prediction_mask = 0;
    long player_index;
    long actor_index;
    {
        c_simulation_player * player;
        s_player_prediction * prediction;
        for (player_index = 0; player_index < 16; player_index++)
        {
            if (m_players[player_index].exists())
            {
                if (m_players[player_index].generate_action(&update->player_actions[player_index]))
                {
                    assert_tag_debug_untracked_jul_11_2011(720, player_action_valid(&update->player_actions[player_index], _player_action_validity_test_everything));
                    {
                        // SET_FLAG produces a shared result and a separate temporary for each arm.
                        unsigned long set_word;
                        unsigned long updated_word;
                        if (true)
                        {
                            set_word = update->player_flags | FLAG(player_index);
                            update->player_flags = set_word;
                            updated_word = set_word;
                        }
                        else
                        {
                            unsigned long cleared_word = update->player_flags & ~FLAG(player_index);
                            update->player_flags = cleared_word;
                            updated_word = cleared_word;
                        }
                    }
                }
            }
        }
        for (player_index = 0; player_index < 16; player_index++)
        {
            player = &m_players[player_index];
            if (player->exists())
            {
                if (player->is_predictive() && player->generate_prediction(&update->player_prediction[player_index]))
                {
                    simulation_game_prepare_player_prediction_for_gameworld(&update->player_prediction[player_index]);
                    assert_tag_debug_untracked_jul_11_2011(741, player_prediction_valid(&update->player_prediction[player_index]));
                    {
                        unsigned long set_word;
                        unsigned long updated_word;
                        if (true)
                        {
                            set_word = update->valid_player_prediction_mask | FLAG(player_index);
                            update->valid_player_prediction_mask = set_word;
                            updated_word = set_word;
                        }
                        else
                        {
                            unsigned long cleared_word = update->valid_player_prediction_mask & ~FLAG(player_index);
                            update->valid_player_prediction_mask = cleared_word;
                            updated_word = cleared_word;
                        }
                    }
                }
                if (!player->is_local() && TEST_BIT(update->player_flags, player_index))
                {
                    prediction = NULL;
                    if (TEST_BIT(update->valid_player_prediction_mask, player_index))
                    {
                        prediction = &update->player_prediction[player_index];
                    }
                    simulation_game_patch_player_action_with_player_prediction(
                        &update->player_actions[player_index],
                        prediction,
                        player->get_player_index());
                }
            }
        }
        for (actor_index = 0; actor_index < 16; actor_index++)
        {
            if (m_actors[actor_index].exists())
            {
                if (m_actors[actor_index].generate_control(&update->actor_unit_indices[actor_index], &update->actor_controls[actor_index]))
                {
                    assert_tag_debug_untracked_jul_11_2011(780, unit_try_and_get(update->actor_unit_indices[actor_index])!=NULL);
                    unit_control_verify(&update->actor_controls[actor_index]);
                    {
                        unsigned long set_word;
                        unsigned long updated_word;
                        if (true)
                        {
                            set_word = update->valid_actor_mask | FLAG(actor_index);
                            update->valid_actor_mask = set_word;
                            updated_word = set_word;
                        }
                        else
                        {
                            unsigned long cleared_word = update->valid_actor_mask & ~FLAG(actor_index);
                            update->valid_actor_mask = cleared_word;
                            updated_word = cleared_word;
                        }
                    }
                }
            }
        }
    }
}

void c_simulation_world::create_player(long player_index, e_game_simulation_type simulation_type)
{
    long player_absolute_index = player_index & 0xFFFF;
    player_datum * player = player_get(player_index);
    bool local_player = player_is_local(player_index);
    long player_type = NONE;
    generate_event(_event_verbose, "networking:simulation:players: create player 0x%08X", player_index);
    assert_tag_debug_untracked_jul_11_2011(1645, player_absolute_index>=0 && player_absolute_index<NUMBEROF(m_players));
    assert_tag_debug_untracked_jul_11_2011(1648, !player->flags.test(_player_left_game_bit));
    assert_tag_debug_untracked_jul_11_2011(1649, VALID_INDEX(player->machine_index, k_maximum_machines));
    assert_tag_debug_untracked_jul_11_2011(1650, VALID_INDEX(player->machine_input_user_index, k_number_of_input_users));
    if (is_authority())
    {
        unsigned long gamestate_machine_valid_mask;
        s_machine_identifier gamestate_machine_identifiers[16];
        players_get_machines(&gamestate_machine_valid_mask, gamestate_machine_identifiers);
        assert_tag_debug_untracked_jul_11_2011(1660, TEST_BIT(gamestate_machine_valid_mask, player->machine_index));
        assert_tag_debug_untracked_jul_11_2011(1661, memcmp(&player->machine_identifier, &gamestate_machine_identifiers[player->machine_index], sizeof(player->machine_identifier))==0);
        if (game_is_playback())
        {
        }
        else
        {
            bool machines_match = memcmp(&m_local_machine_identifier, &player->machine_identifier, sizeof(m_local_machine_identifier)) == 0;
            assert_tag_debug_untracked_jul_11_2011(1674, machines_match==local_player);
        }
        if (game_is_playback())
        {
        }
        else
        {
            bool player_has_output_user = player_mapping_get_first_output_user(player_index) != NONE;
            assert_tag_debug_untracked_jul_11_2011(1686, player_has_output_user==local_player);
        }
    }
    switch (simulation_type)
    {
        case 1:
            player_type = 0;
            break;
        case 2:
        case 3:
            player_type = local_player ? 0 : 3;
            break;
        case 4:
            player_type = local_player ? 1 : 5;
            break;
        case 5:
            player_type = local_player ? 0 : 4;
            break;
        default:
            vassert_tag_debug_untracked_jul_11_2011(1712, false, "unreachable");
            break;
    }
    {
        c_player_output_user_iterator iterator;
        iterator.begin_player(player_index);
        while (iterator.next())
        {
            director_reset_user_game_camera(iterator.get_output_user_index());
        }
    }
    {
        c_simulation_player * simulation_player = &m_players[player_absolute_index];
        assert_tag_debug_untracked_jul_11_2011(1733, !simulation_player->exists());
        simulation_player->initialize(
            this,
            player_absolute_index,
            player_index,
            player_type,
            &player->player_identifier,
            &player->machine_identifier);
    }
}

bool c_simulation_world::handle_synchronous_join_catchup_synchronous_update(simulation_update const * update, bool * out_queue_full)
{
    bool handled = false;
    *out_queue_full = false;
    assert_tag_debug_untracked_jul_11_2011(2413, exists());
    assert_tag_debug_untracked_jul_11_2011(2414, is_synchronous());
    assert_tag_debug_untracked_jul_11_2011(2415, m_world_state == _simulation_world_state_joining);
    generate_event(_event_message, "networking:simulation:world: handling sync join simulation update %d", update->update_number);
    if (is_authority())
    {
        assert_tag_debug_untracked_jul_11_2011(2422, is_synchronous_authority_joining_receiving_updates());
    }
    else
    {
        c_simulation_view_synchronous_catchup_manager * catchup_manager = get_authority_view()->get_synchronous_catchup_manager();
        assert_tag_debug_untracked_jul_11_2011(2429, catchup_manager->get_state() == c_simulation_view_synchronous_catchup_manager::_receiving_simulation_updates);
    }
    long expected_update_number = update_queue_get_next_expected_update_number();
    if (expected_update_number != NONE && update->update_number != expected_update_number)
    {
        generate_event(_event_error, "networking:simulation:world: OUT OF SYNC: sync join server update mismatch (most recent %d/%d, expected #%ld, got #%ld)",
            m_update_queue_latest_entry_received_type,
            m_update_queue_latest_entry_received_update_number,
            expected_update_number,
            update->update_number);
        go_out_of_sync(false);
    }
    else
    {
        s_simulation_update_metadata metadata;
        unsigned long received_timestamp = network_time_get();
        memset(&metadata, 0, sizeof(metadata));
        metadata.flags.set(_simulation_update_from_synchronous_update_bit, true);
        if (!update_queue_handle_server_update(update, &metadata, received_timestamp, out_queue_full))
        {
            generate_event(_event_error, "networking:simulation:world: synchronous-update #%ld couldn't be inserted into queue", update->update_number);
            simulation_fatal_error();
        }
        else if (!m_update_history.add_update(update))
        {
            generate_event(_event_error, "networking:simulation:world: synchronous-update #%ld couldn't be inserted into update history", update->update_number);
            simulation_fatal_error();
        }
        else
        {
            update_queue_consume_immediatly();
            handled = true;
        }
    }
    return handled;
}

void c_simulation_world::build_update(bool run_actions, simulation_update * update, s_simulation_update_metadata * metadata)
{
    static long outer_profile_definition_index = profiler_add_new_definition("simulation_world_build_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 816);
    c_profile_instance outer_profile_instance(outer_profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        outer_profile_instance.begin();
    }
    if (runs_simulation())
    {
        if (is_synchronous_authority_joining_receiving_updates())
        {
            static long retrieve_profile_definition_index = profiler_add_new_definition("retrieve_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 827);
            c_profile_instance retrieve_profile_instance(retrieve_profile_definition_index);
            if (g_profiler_collection_enabled)
            {
                retrieve_profile_instance.begin();
            }
            update_queue_retrieve_update(update, metadata);
            if (!game_is_playback())
            {
                simulation_build_debug_update(update, true);
            }
        }
        else
        {
            static long run_profile_definition_index = profiler_add_new_definition("run_simulation", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 840);
            c_profile_instance run_profile_instance(run_profile_definition_index);
            if (g_profiler_collection_enabled)
            {
                run_profile_instance.begin();
            }
            metadata->flags.set(_simulation_update_from_local_simulation_bit, true);
            update->update_number = get_next_update_number();
            update->verify_game_time = get_time();
            random_seed_allow_use();
            update->verify_random = get_random_seed();
            random_seed_disallow_use();
            metadata->update_number = update->update_number;
            simulation_build_machine_update(&update->machine_update_exists, &update->machine_update);
            simulation_build_player_updates();
            update->high_level_flags.set(static_cast<e_simulation_update_high_level_flags>(4), game_in_progress() && game_is_campaign() && game_is_finished());
            update->high_level_flags.set(_simulation_update_high_level_0_bit, run_actions);
            if (update->high_level_flags.test(_simulation_update_high_level_0_bit))
            {
                build_player_actions(update);
                if (is_authority())
                {
                    if (m_gamestate_flushed)
                    {
                        update->high_level_flags.set(_simulation_update_high_level_1_bit, true);
                        m_gamestate_flushed = false;
                    }
                    if (is_distributed())
                    {
                        build_machine_properties(update);
                    }
                }
            }
            if (m_gamestate_flushed_outside_game_tick)
            {
                update->high_level_flags.set(_simulation_update_high_level_2_bit, true);
                m_gamestate_flushed_outside_game_tick = false;
            }
            update->bookkeeping_simulation_queue.initialize(simulation_update_encoding_get_maximum_encoded_size_of_bookkeeping_queue());
            update->game_simulation_queue.initialize();
            attach_simulation_queues_to_update(update);
            {
                static long encode_decode_profile_definition_index = profiler_add_new_definition("sim_encode_decode", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 919);
                c_profile_instance section_profile(encode_decode_profile_definition_index);
                if (g_profiler_collection_enabled)
                {
                    section_profile.begin();
                }
                unsigned char encode_buffer[0x20000];
                c_bitstream temporary_stream(encode_buffer, sizeof(encode_buffer));
                bool decode_success = false;
                temporary_stream.begin_writing(1);
                simulation_update_encode(&temporary_stream, update, false);
                temporary_stream.finish_writing(NULL);
                destroy_update(update);
                temporary_stream.begin_reading();
                decode_success = simulation_update_decode(&temporary_stream, update, false);
                assert_tag_debug_untracked_jul_11_2011(935, !temporary_stream.error_occurred());
                temporary_stream.finish_reading();
                assert_tag_debug_untracked_jul_11_2011(938, decode_success);
                simulation_update dup_update;
                temporary_stream.begin_writing(1);
                simulation_update_encode(&temporary_stream, update, false);
                temporary_stream.finish_writing(NULL);
                temporary_stream.begin_reading();
                decode_success = simulation_update_decode(&temporary_stream, &dup_update, false);
                assert_tag_debug_untracked_jul_11_2011(950, !temporary_stream.error_occurred());
                temporary_stream.finish_reading();
                if (!simulation_update_compare_strict(update, &dup_update))
                {
                    generate_event(_event_error, "networking:simulation: Updates not equal after 2nd encode/decode!");
                    dwarn("networking:simulation: Updates not equal after 2nd encode/decode!");
                }
                destroy_update(&dup_update);
            }
            simulation_build_debug_update(update, false);
        }
    }
    else
    {
        static long retrieve_profile_definition_index = profiler_add_new_definition("retrieve_update", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 973);
        c_profile_instance retrieve_profile_instance(retrieve_profile_definition_index);
        if (g_profiler_collection_enabled)
        {
            retrieve_profile_instance.begin();
        }
        update_queue_retrieve_update(update, metadata);
        if (update->high_level_flags.test(static_cast<e_simulation_update_high_level_flags>(4)))
        {
            generate_event(_event_message, "networking:simulation: running update that is marked for finalization");
        }
        if (!game_is_playback())
        {
            simulation_build_debug_update(update, true);
        }
        if (m_out_of_sync)
        {
            for (long player_index = 0; player_index < 16; player_index++)
            {
                c_simulation_player * player = &m_players[player_index];
                if (player->exists() && TEST_BIT(update->player_flags, player_index))
                {
                    aim_assist_targeting_clear(
                        reinterpret_cast<c_opaque_data<s_aim_assist_targeting_result, 0x28, 4> *>(
                            update->player_actions[player_index].m_targeting_data)->get());
                }
            }
        }
    }
}

static char const * const k_synchronous_join_state_strings[6] =
{
    "none",
    "resetting_clients",
    "receiving_client_update_histories",
    "receiving_simulation_updates_from_most_future_client",
    "sending_simulation_updates_to_clients",
    "ready_to_go_active",
};

void c_simulation_world::synchronous_authority_set_joining_state(e_synchronous_join_state new_state)
{
    assert_tag_debug_untracked_jul_11_2011(2113, is_authority());
    assert_tag_debug_untracked_jul_11_2011(2114, is_synchronous());
    assert_tag_debug_untracked_jul_11_2011(2115, !is_local());
    assert_tag_debug_untracked_jul_11_2011(2116, m_world_state==_simulation_world_state_joining);
    if (m_synchronous_join_state != new_state)
    {
        generate_event(_event_message,
            "networking:simulation:world: sync join state moving from %s to %s [mask 0x%08X %d/%d %d]",
            k_synchronous_join_state_strings[m_synchronous_join_state],
            k_synchronous_join_state_strings[new_state],
            m_synchronous_join_client_machine_mask,
            m_synchronous_join_future_client_range_request.lower_bound,
            m_synchronous_join_future_client_range_request.upper_bound,
            m_synchronous_join_future_client_machine_index);
        switch (m_synchronous_join_state)
        {
            case _synchronous_join_receiving_simulation_updates_from_most_future_client:
                generate_event(_event_message,
                    "networking:simulation:world: moving away from recv updates from future client, resetting update queue");
                update_queue_reset();
                break;
        }
        m_synchronous_join_state = new_state;
        if (new_state == _synchronous_join_none)
        {
            m_synchronous_join_future_client_machine_index = NONE;
            m_synchronous_join_client_machine_mask.clear();
            m_synchronous_join_future_client_range_request.initialize();
        }
        else
        {
            c_simulation_view * view = NULL;
            s_simulation_update_range local_simulation_update_history_range;
            m_update_history.get_range(&local_simulation_update_history_range);
            s_simulation_world_view_iterator iterator;
            iterator_begin(&iterator, 4);
            while (iterator_next(&iterator, &view))
            {
                assert_tag_debug_untracked_jul_11_2011(2156, view);
                if (!view->is_dead(NULL))
                {
                    c_simulation_view_synchronous_catchup_manager * synchronous_catchup_manager = view->get_synchronous_catchup_manager();
                    assert_tag_debug_untracked_jul_11_2011(2162, view->established());
                    switch (new_state)
                    {
                        case _synchronous_join_waiting_for_client_update_histories:
                            synchronous_catchup_manager->reset_local_and_remote();
                            break;
                        case _synchronous_join_receiving_client_update_histories:
                            synchronous_catchup_manager->request_simulation_update_history_range();
                            break;
                        case _synchronous_join_receiving_simulation_updates_from_most_future_client:
                            if (m_synchronous_join_future_client_machine_index == view->get_machine_index())
                            {
                                assert_tag_debug_untracked_jul_11_2011(2176, m_world_state_data.joining.synchronous_join_state_data.synchronous_join_future_client_machine_index != NONE);
                                assert_tag_debug_untracked_jul_11_2011(2177, m_world_state_data.joining.synchronous_join_state_data.synchronous_join_future_client_range_request.valid());
                                long next_update_number = m_synchronous_join_future_client_range_request.lower_bound;
                                update_queue_initialize();
                                time_set_next_update_number(next_update_number, true);
                                update_queue_start(next_update_number, true);
                                synchronous_catchup_manager->request_simulation_updates(&m_synchronous_join_future_client_range_request);
                            }
                            break;
                        case _synchronous_join_sending_simulation_updates_to_clients:
                        {
                            s_simulation_update_range const * remote_range = synchronous_catchup_manager->get_remote_simulation_update_history_range();
                            if (remote_range->upper_bound < local_simulation_update_history_range.lower_bound ||
                                remote_range->upper_bound > local_simulation_update_history_range.upper_bound)
                            {
                                generate_event(_event_error,
                                    "networking:simulation:world: booting view %s as they are too far behind our update window [%d %d/%d]",
                                    view->get_view_description(),
                                    remote_range->upper_bound,
                                    local_simulation_update_history_range.lower_bound,
                                    local_simulation_update_history_range.upper_bound);
                                s_machine_identifier machine_identifier;
                                view->get_machine_identifier(&machine_identifier);
                                m_watcher->boot_machine(&machine_identifier, static_cast<e_network_session_boot_reason>(12));
                            }
                            else if (local_simulation_update_history_range.upper_bound > remote_range->upper_bound)
                            {
                                s_simulation_update_range range_to_catchup;
                                range_to_catchup.initialize();
                                range_to_catchup.lower_bound = remote_range->upper_bound + 1;
                                range_to_catchup.upper_bound = local_simulation_update_history_range.upper_bound;
                                assert_tag_debug_untracked_jul_11_2011(2228, range_to_catchup.valid());
                                assert_tag_debug_untracked_jul_11_2011(2232, IN_RANGE_INCLUSIVE( range_to_catchup.lower_bound, local_simulation_update_history_range.lower_bound, local_simulation_update_history_range.upper_bound));
                                assert_tag_debug_untracked_jul_11_2011(2236, IN_RANGE_INCLUSIVE( range_to_catchup.upper_bound, local_simulation_update_history_range.lower_bound, local_simulation_update_history_range.upper_bound));
                                synchronous_catchup_manager->send_simulation_updates(&range_to_catchup);
                            }
                            else
                            {
                                synchronous_catchup_manager->set_simulation_updates_synchronized(true);
                            }
                            break;
                        }
                        case _synchronous_join_complete:
                            assert_tag_debug_untracked_jul_11_2011(2248, synchronous_catchup_manager->is_simulation_updates_synchronized());
                            synchronous_catchup_manager->set_ready(true);
                            break;
                    }
                }
            }
        }
    }
}

c_simulation_world::e_join_progress c_simulation_world::update_joining_view(c_simulation_view * view)
{
    e_join_progress progress = _join_progress_joining;
    assert_tag_debug_untracked_jul_11_2011(4155, exists());
    assert_tag_debug_untracked_jul_11_2011(4156, is_authority());
    assert_tag_debug_untracked_jul_11_2011(4157, view);
    assert_tag_debug_untracked_jul_11_2011(4158, view->established());
    assert_tag_debug_untracked_jul_11_2011(4159, view->is_client_view());
    assert_tag_debug_untracked_jul_11_2011(4160, !view->active());
    if (view->client_in_game())
    {
        assert_tag_debug_untracked_jul_11_2011(4166, view_has_acknowledged_active_players(view));
    }
    if (view->get_view_establishment_mode() < _simulation_view_establishment_mode_ready)
    {
        bool ready_to_join = false;
        switch (view->view_type())
        {
            case _simulation_view_type_synchronous_to_remote_client:
                ready_to_join = true;
                break;
            case _simulation_view_type_distributed_to_remote_client:
                ready_to_join = view_has_acknowledged_active_players(view);
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(4189, false, "unreachable");
                break;
        }
        if (ready_to_join)
        {
            generate_event(_event_message,
                "networking:simulation:world: ready to join, advancing remote client view %s (mode %d -> %d)",
                view->get_view_description(),
                view->get_view_establishment_mode(),
                _simulation_view_establishment_mode_ready);
            view->set_view_establishment(_simulation_view_establishment_mode_ready, view->get_view_establishment_identifier());
            verify_player_activation();
        }
    }
    if (progress != static_cast<e_join_progress>(3) && view->get_view_establishment_mode() == _simulation_view_establishment_mode_ready)
    {
        bool initiated = false;
        switch (view->view_type())
        {
            case _simulation_view_type_synchronous_to_remote_client:
                if (m_world_state != _simulation_world_state_joining)
                {
                    generate_event(_event_error,
                        "networking:simulation:world: view %s not possible to join, world is in state %s",
                        view->get_view_description(),
                        get_state_string(m_world_state));
                    progress = static_cast<e_join_progress>(3);
                }
                else
                {
                    initiated = true;
                }
                break;
            case _simulation_view_type_distributed_to_remote_client:
                initiated = view->distributed_join_initiate();
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(4242, false, "unreachable");
                break;
        }
        if (initiated)
        {
            generate_event(_event_message,
                "networking:simulation:world: initiated join process, advancing remote client view %s (mode %d -> %d)",
                view->get_view_description(),
                view->get_view_establishment_mode(),
                _simulation_view_establishment_mode_joining);
            view->set_view_establishment(_simulation_view_establishment_mode_joining, view->get_view_establishment_identifier());
        }
    }
    if (progress != static_cast<e_join_progress>(3) && view->get_view_establishment_mode() == _simulation_view_establishment_mode_joining)
    {
        if (!view->client_join_is_finished())
        {
            progress = _join_progress_joining;
        }
        else if (is_distributed() && !view_has_acknowledged_active_players(view))
        {
            progress = _join_progress_joining;
        }
        else
        {
            progress = _join_progress_complete;
        }
    }
    if (progress == _join_progress_complete && view->get_view_establishment_mode() == _simulation_view_establishment_mode_joining && is_active())
    {
        switch (view->view_type())
        {
            case _simulation_view_type_synchronous_to_remote_client:
                break;
            case _simulation_view_type_distributed_to_remote_client:
                if (view->distributed_join_in_progress())
                {
                    c_simulation_view::distributed_join_complete();
                }
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(4294, false, "unreachable");
                break;
        }
        generate_event(_event_message,
            "networking:simulation:world: go active, advancing remote client view %s (mode %d -> %d)",
            view->get_view_description(),
            view->get_view_establishment_mode(),
            _simulation_view_establishment_mode_active);
        view->set_view_establishment(_simulation_view_establishment_mode_active, view->get_view_establishment_identifier());
        if (is_distributed())
        {
            verify_player_activation();
        }
    }
    if (view->client_in_game() && is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(4320, view_has_acknowledged_active_players(view));
    }
    if (progress == static_cast<e_join_progress>(3))
    {
        view->failed_to_join();
    }
    return progress;
}

bool c_simulation_world::update_queue_handle_server_update(
    simulation_update const * update,
    s_simulation_update_metadata const * metadata,
    unsigned long received_timestamp,
    bool * out_queue_full)
{
    long expected_update_number = update_queue_get_next_expected_update_number();
    bool success = false;
    *out_queue_full = false;
    assert_tag_debug_untracked_jul_11_2011(5250, update);
    assert_tag_debug_untracked_jul_11_2011(5251, metadata);
    assert_tag_debug_untracked_jul_11_2011(5253, exists());
    assert_tag_debug_untracked_jul_11_2011(5254, m_time_running || (is_synchronous() && is_joining()));
    assert_tag_debug_untracked_jul_11_2011(5255, update_queue_operation_allowed());
    update_queue_validate();
    assert_tag_debug_untracked_jul_11_2011(5261, expected_update_number==NONE || update->update_number==expected_update_number);
    if (m_update_queue_tail != NULL)
    {
        switch (m_update_queue_tail->node_type)
        {
            case 0:
                assert_tag_debug_untracked_jul_11_2011(5268, update->update_number==m_update_queue_tail->update.metadata.update_number+1);
                break;
            case 1:
                if (m_update_queue_tail->playback_event.event_update_number != NONE)
                {
                    assert_tag_debug_untracked_jul_11_2011(5275, update->update_number==m_update_queue_tail->playback_event.event_update_number);
                }
                break;
            default:
                vassert_tag_debug_untracked_jul_11_2011(5280, false, "unreachable");
                break;
        }
    }
    s_simulation_queued_update * node = static_cast<s_simulation_queued_update *>(
        network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5291, 12, sizeof(s_simulation_queued_update)));
    if (node != NULL)
    {
        if (m_update_queue_tail == NULL)
        {
            m_update_queue_head = node;
        }
        else
        {
            network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5301, 12, m_update_queue_tail);
            m_update_queue_tail->next = node;
        }
        node->node_type = _update_queue_node_update;
        node->received_timestamp = received_timestamp;
        node->update.metadata = *metadata;
        node->update.metadata.update_number = update->update_number;
        node->next = NULL;
        m_update_queue_tail = node;
        m_update_queue_length++;
        m_update_queue_number_of_updates++;
        generate_event(_event_verbose,
            "networking:simulation:world: update queue received #%d (previous: %d/#%d next to dequeue: #%d)",
            update->update_number,
            m_update_queue_latest_entry_received_type,
            m_update_queue_latest_entry_received_update_number,
            m_update_queue_next_update_number_to_dequeue);
        if (simulation_update_encode_into_new_allocated_buffer(
                update,
                &node->encoded_update,
                &node->encoded_update_size,
                static_cast<e_network_game_memory_block_type>(12),
                false))
        {
            m_update_queue_latest_entry_received_type = 0;
            m_update_queue_latest_entry_received_update_number = update->update_number;
            *out_queue_full = true;
            success = true;
        }
        else
        {
            char heap_description[1024];
            generate_event(_event_error,
                "networking:simulation:world: Failed simulation_update_encode_into_new_allocated_buffer in update_queue_handle_server_update() [#%d] (queue previous/next-dq [%d/#%d]/[#%d] length [%d]) [%s]",
                update->update_number,
                m_update_queue_latest_entry_received_type,
                m_update_queue_latest_entry_received_update_number,
                m_update_queue_next_update_number_to_dequeue,
                m_update_queue_length,
                network_heap_describe(heap_description, sizeof(heap_description)));
        }
    }
    if (!success)
    {
        char heap_description[1024];
        generate_event(_event_error,
            "networking:simulation:world: OUT OF MEMORY allocating stored update [#%d] (queue previous/next-dq [%d/#%d]/[#%d] length [%d]) [%s]",
            update->update_number,
            m_update_queue_latest_entry_received_type,
            m_update_queue_latest_entry_received_update_number,
            m_update_queue_next_update_number_to_dequeue,
            m_update_queue_length,
            network_heap_describe(heap_description, sizeof(heap_description)));
    }
    update_queue_validate();
    return success;
}

void c_simulation_world::update_queue_retrieve_update(simulation_update * update, s_simulation_update_metadata * metadata)
{
    long update_queue_delay_msec = 0;
    assert_tag_debug_untracked_jul_11_2011(5553, update);
    assert_tag_debug_untracked_jul_11_2011(5554, metadata);
    assert_tag_debug_untracked_jul_11_2011(5555, exists());
    assert_tag_debug_untracked_jul_11_2011(5556, m_time_running);
    assert_tag_debug_untracked_jul_11_2011(5557, update_queue_operation_allowed());
    assert_tag_debug_untracked_jul_11_2011(5560, m_update_queue_length>0);
    assert_tag_debug_untracked_jul_11_2011(5561, m_update_queue_number_of_updates>0);
    assert_tag_debug_untracked_jul_11_2011(5562, m_update_queue_head!=NULL);
    update_queue_validate();
    s_simulation_queued_update * update_node = m_update_queue_head;
    network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5568, 12, update_node);
    assert_tag_debug_untracked_jul_11_2011(5569, update_node->node_type==_update_queue_node_update);
    assert_tag_debug_untracked_jul_11_2011(5570, update_node->update.metadata.update_number==m_update_queue_next_update_number_to_dequeue);
    simulation_update_decode_and_free_allocated_buffer(
        update_node->encoded_update,
        update_node->encoded_update_size,
        update,
        static_cast<e_network_game_memory_block_type>(12),
        false);
    *metadata = update_node->update.metadata;
    update_queue_delay_msec = network_time_since(update_node->received_timestamp);
    m_update_queue_head = update_node->next;
    if (m_update_queue_tail == update_node)
    {
        m_update_queue_tail = NULL;
    }
    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5591, 12, update_node);
    m_update_queue_length--;
    m_update_queue_number_of_updates--;
    m_update_queue_next_update_number_to_dequeue++;
    if (m_update_queue_length > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(5599, m_update_queue_head!=NULL);
        network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 5600, 12, m_update_queue_head);
        assert_tag_debug_untracked_jul_11_2011(5602, m_update_queue_head->node_type!=_update_queue_node_update || m_update_queue_head->update.metadata.update_number==m_update_queue_next_update_number_to_dequeue);
    }
    if (!game_is_playback())
    {
        m_update_queue_delays_statistics.add_event(update_queue_delay_msec);
        for (long player_index = 0; player_index < 16; player_index++)
        {
            c_simulation_player * player = &m_players[player_index];
            if (player->exists() && player->is_local())
            {
                if (TEST_BIT(update->player_flags, player_index))
                {
                    long input_delay_msec = system_milliseconds() - update->player_actions[player_index].creation_time_milliseconds;
                    if (update->player_actions[player_index].creation_time_milliseconds > 0)
                    {
                        m_synchronous_client_input_delay_statistics.add_event(input_delay_msec);
                    }
                    else
                    {
                        m_synchronous_client_input_delay_statistics.add_event(0);
                    }
                    m_host_input_use_delay_statistics.add_event(update->player_actions[player_index].age_msec);
                    if (update->player_actions[player_index].m_unknown_B4 > update->player_actions[player_index].age_msec)
                    {
                        m_host_update_send_delay_statistics.add_event(update->player_actions[player_index].m_unknown_B4 - update->player_actions[player_index].age_msec);
                    }
                }
                else
                {
                    generate_event(_event_warning, "networking:simulation:world: I'm retrieving an update that my local players don't have valid actions in.  This is odd.");
                }
                break;
            }
        }
    }
    update_queue_validate();
}

void c_simulation_world::update_authority_active_synchronous_halt_management(void)
{
    c_flags<long, unsigned long, 15> blocking_view_mask(0);
    bool halted = false;
    s_halt_configuration const * halt_configuration = get_halt_configuration();
    long delta_ms = 0;
    assert_tag_debug_untracked_jul_11_2011(3594, exists());
    assert_tag_debug_untracked_jul_11_2011(3595, is_authority());
    assert_tag_debug_untracked_jul_11_2011(3596, is_active());
    assert_tag_debug_untracked_jul_11_2011(3597, is_synchronous());
    s_network_session_parameter_synchronous_halt_state halt_state;
    memset(&halt_state, 0, sizeof(halt_state));
    if (m_synchronous_halt_client_timestamp != NONE)
    {
        delta_ms = network_time_since(m_synchronous_halt_client_timestamp);
    }
    m_synchronous_halt_client_timestamp = network_time_get();
    delta_ms = int_min(delta_ms, 1000);
    if (m_time_running)
    {
        if (synchronous_authority_get_maximum_updates(&blocking_view_mask) == 0)
        {
            halted = true;
            if (m_synchronous_halt_timestamp == NONE)
            {
                m_synchronous_halt_timestamp = network_time_get();
                generate_event(_event_warning,
                    "networking:simulation:world: Host entered synchronous halt at time %d, blocking view mask %s",
                    m_synchronous_halt_timestamp,
                    blocking_view_mask.to_string().get_string());
                for (long view_index = 0; view_index < 15; view_index++)
                {
                    if (blocking_view_mask.test(view_index))
                    {
                        assert_tag_debug_untracked_jul_11_2011(3636, m_views[view_index]->active());
                        assert_tag_debug_untracked_jul_11_2011(3637, m_views[view_index]->view_type()==_simulation_view_type_synchronous_to_remote_client);
                        m_views[view_index]->synchronous_halt_count_add(1.0f);
                    }
                }
            }
            {
                long halt_duration = network_time_since(m_synchronous_halt_timestamp);
                if (halt_duration > halt_configuration->m_unknown_00)
                {
                    halt_state.showing_halt_screen = true;
                }
            }
        }
        else
        {
            halted = false;
        }
    }
    else
    {
        halted = false;
    }
    if (!halted && m_synchronous_halt_timestamp != NONE)
    {
        m_synchronous_halt_timestamp = NONE;
        generate_event(_event_warning,
            "networking:simulation:world: Host exited synchronous halt at time %d",
            m_synchronous_halt_timestamp);
    }
    s_simulation_world_view_iterator iterator;
    c_simulation_view * view;
    iterator_begin(&iterator, 4);
    while (iterator_next(&iterator, &view))
    {
        long peer_index = NONE;
        s_machine_identifier machine_identifier;
        view->get_machine_identifier(&machine_identifier);
        {
            c_network_session * session = NULL;
            if (network_session_interface_get_interactive_session(&session))
            {
                peer_index = session->find_peer_index_by_machine_identifier(&machine_identifier);
            }
        }
        if (halted)
        {
            if (blocking_view_mask.test(view->get_world_view_index()))
            {
                view->synchronous_halt_countdown_add_ms(-delta_ms);
                view->synchronous_halt_countdown_set(int_max(view->synchronous_halt_countdown_get(), 0));
                if (view->synchronous_halt_countdown_get() <= 0 ||
                    view->synchronous_halt_count_get() >= static_cast<float>(halt_configuration->m_unknown_10))
                {
                    if (!network_globals.m_security_challenges_never_timeout &&
                        !network_globals.m_simulation_synchronous_halt_disable_boot)
                    {
                        generate_event(_event_warning,
                            "networking:simulation:world: Host booting machine (peer index %d in interactive session) due to synchronous halt timeout",
                            peer_index);
                        m_watcher->boot_machine(&machine_identifier, static_cast<e_network_session_boot_reason>(10));
                    }
                    else
                    {
                        static unsigned long last_warning_time = 0;
                        if (system_milliseconds() > last_warning_time + 1000)
                        {
                            generate_event(_event_warning,
                                "networking:simulation:world: host would have booted peer %d due to synchronous halts, but debug commands are stopping us.",
                                peer_index);
                            last_warning_time = system_milliseconds();
                        }
                    }
                }
                if (peer_index != NONE)
                {
                    halt_state.halting_peer_mask.set(peer_index, true);
                }
            }
        }
        else
        {
            float delta_seconds = static_cast<float>(delta_ms) / 1000.0f;
            if (view->synchronous_halt_countdown_get() < halt_configuration->maximum_countdown_ms)
            {
                view->synchronous_halt_countdown_add_ms(
                    static_cast<long>(delta_seconds * static_cast<float>(halt_configuration->countdown_recovery_rate)));
            }
            view->synchronous_halt_countdown_set(int_min<long>(view->synchronous_halt_countdown_get(), halt_configuration->maximum_countdown_ms));
            view->synchronous_halt_count_add(-delta_seconds * *reinterpret_cast<float const *>(&halt_configuration->m_unknown_14));
            view->synchronous_halt_count_set(real_max(view->synchronous_halt_count_get(), 0.0f));
        }
        if (peer_index != NONE)
        {
            halt_state.peer_halt_countdowns_seconds[peer_index] = view->synchronous_halt_countdown_get() / 1000;
        }
    }
    {
        c_network_session * session = NULL;
        if (network_session_interface_get_interactive_session(&session))
        {
            c_network_session_parameters * parameters = session->get_session_parameters();
            if (parameters != NULL && parameters->m_parameters.synchronous_halt_state.set_allowed())
            {
                {
                    unsigned char halt_buffer[1024];
                    c_bitstream packet_stream(halt_buffer, sizeof(halt_buffer));
                    packet_stream.begin_writing(1);
                    synchronous_halt_state_encode_function(&packet_stream, &halt_state, sizeof(halt_state));
                    packet_stream.finish_writing(NULL);
                    memset(&halt_state, 0, sizeof(halt_state));
                    packet_stream.begin_consistency_check();
                    synchronous_halt_state_decode_function(&packet_stream, &halt_state, sizeof(halt_state));
                    packet_stream.finish_consistency_check();
                }
                parameters->m_parameters.synchronous_halt_state.set(&halt_state);
            }
        }
    }
}

/* ---------- inline functions */

inline void prefetch_block(void const * pointer, long size)
{
    long const maximum_size = 7 * 128;
    size = int_min(maximum_size, size);
    for (long offset = 0; offset < size + 128; offset += 128)
    {
        prefetch_memory(pointer, offset);
    }
}

template<long k_maximum_count>
void s_static_string<k_maximum_count>::replace(char find, char replace_char)
{
    for (long index = 0; index < k_maximum_count; index++)
    {
        if (m_string[index] == find)
        {
            m_string[index] = replace_char;
        }
    }
}

inline void s_default_enum_string_resolver::to_string(long value, c_static_string<64> * buffer)
{
    buffer->print("%d", value);
}

inline e_input_user_index first_input_user(void)
{
    return _input_user_0;
}

inline e_input_user_index next_input_user(e_input_user_index input_user)
{
    e_input_user_index result = _input_user_none;
    if (VALID_INDEX(input_user + 1, k_number_of_input_users))
    {
        result = static_cast<e_input_user_index>(input_user + 1);
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
