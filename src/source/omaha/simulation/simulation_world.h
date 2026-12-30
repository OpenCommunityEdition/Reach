#ifndef __SIMULATION_WORLD_H__
#define __SIMULATION_WORLD_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\replication\replication_entity_manager.h"
#include "omaha\networking\replication\replication_event_manager.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\memory\ring_buffer.h"
#include "omaha\networking\network_statistics.h"
#include "omaha\simulation\simulation_actors.h"
#include "omaha\simulation\simulation_players.h"
#include "omaha\simulation\simulation_view.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_world.h"

#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_event_handler.h"

/* ---------- constants */

class c_simulation_watcher;

enum e_game_create_mode;
enum e_object_placement_zone_set_create_mode;
enum e_game_engine_restoration_type;

enum
{
    k_simulation_world_maximum_views = 15
};

enum e_simulation_world_type
{
    _simulation_world_type_none = 0,
    _simulation_world_type_local = 1,
    _simulation_world_type_local_playback = 2,
    _simulation_world_type_synchronous_authority = 3,
    _simulation_world_type_synchronous_client = 4,
    _simulation_world_type_synchronous_game_client = 4,
    _simulation_world_type_synchronous_playback_authority = 5,
    _simulation_world_type_synchronous_playback_client = 6,
    _simulation_world_type_distributed_authority = 7,
    _simulation_world_type_distributed_client = 8,
    k_simulation_world_type_count = 9
};

enum e_simulation_world_state
{
    _simulation_world_state_none = 0,
    _simulation_world_state_dead = 1,
    _simulation_world_state_disconnected = 2,
    _simulation_world_state_joining = 3,
    _simulation_world_state_active = 4,
    _simulation_world_state_handoff = 5,
    _simulation_world_state_leaving = 6,
    k_simulation_world_state_count = 7
};

/* ---------- definitions */

class c_simulation_entity_database;
class c_simulation_event_handler;
class c_network_time_statistics;
class c_network_time_variance_statistics;
struct s_game_results_game_engine_snapshot;
struct s_game_statborg_game_results_snapshot;
struct s_machine_identifier;
struct s_player_identifier;
struct s_network_message_update_queue_element;

struct simulation_update;
struct s_halt_configuration;
struct s_simulation_update_metadata;
class c_simulation_player;
class c_simulation_type_collection;
enum e_game_playback_type;

struct s_simulation_update_history_element
{
    long update_number; // 0x0
    long encoded_size; // 0x4
    void * encoded_update; // 0x8
    void initialize(void);
    bool valid(void) const;
};

class c_simulation_update_history
{
public:
    enum e_flags
    {
        _initialized_bit = 0,
        k_flag_count = 1
    };

    void initialize(void);
    void destroy(void);
    bool add_update(struct simulation_update const * update);
    void get_range(struct s_simulation_update_range * range_out) const;
    s_simulation_update_history_element const * get_element(long update_number) const;

private:
    void free_history_element(s_simulation_update_history_element * element);

    c_flags_no_init<e_flags, unsigned char, k_flag_count, s_default_enum_string_resolver> m_flags; // 0x0
    t_static_ring_buffer<s_simulation_update_history_element, 64> m_elements; // 0x4
};

class c_simulation_distributed_world
{
public:
    union
    {
        struct
        {
    c_replication_entity_manager m_entity_manager; // 0x0
    c_replication_event_manager m_event_manager; // 0x305C
        };
        struct
        {
            unsigned char m_pad_to_entity_database[0x50B0];
            c_simulation_entity_database m_entity_database; // 0x50B0
        };
        struct
        {
            unsigned char m_pad_to_event_handler[0x15140];
            c_simulation_event_handler m_event_handler; // 0x15140
        };
    };
};

struct s_simulation_world_view_iterator
{
    unsigned long flags;
    long view_index;
};

struct s_simulation_queued_update
{
    long node_type; // 0x00
    unsigned long received_timestamp; // 0x04
    unsigned char * encoded_update; // 0x08
    long encoded_update_size; // 0x0C
    struct
    {
        s_simulation_update_metadata metadata; // 0x10
    } update;
    struct
    {
        enum e_simulation_playback_event event_type; // 0x20
        long event_data; // 0x24
        long event_update_number; // 0x28
    } playback_event;
    s_simulation_queued_update * next; // 0x2C
};

enum
{
    _simulation_playback_event_revert = 0,
    k_simulation_playback_event_count = 1
};

enum
{
    _update_queue_node_update = 0,
    _update_queue_node_simulation_update = 0,
    _update_queue_node_playback_event = 1,
    k_update_queue_node_invalid = -1
};

class c_simulation_world
{
public:
    void initialize_world(enum e_game_simulation_type simulation_type, e_game_playback_type playback_type, bool reset_next_update_number, bool allow_update_history, c_simulation_type_collection * type_collection, c_simulation_watcher * watcher, c_simulation_distributed_world * distributed_world);
    void reset_world(void);
    void destroy_world(bool destroy_update_history);
    bool exists(void) const;
    bool runs_simulation(void) const;
    bool is_local(void) const;
    bool is_distributed(void) const;
    bool view_has_acknowledged_active_players(c_simulation_view const * view) const;
    bool is_authority(void) const;
    bool is_synchronous(void) const;
    bool is_playback(void) const;
    bool attached_to_map(void) const;
    e_simulation_world_state get_state(void) const;
    e_simulation_world_type get_world_type(void) const;
    long get_machine_index(void) const;
    long get_machine_index_by_identifier(s_machine_identifier const * machine_identifier) const;
    void get_machine_identifier(s_machine_identifier * out_identifier) const;
    void set_machine_index(long machine_index);
    void set_machine_identifier(s_machine_identifier const * identifier);
    bool player_is_in_game(long player_index, s_player_identifier const * player_identifier) const;
    bool player_exists(long player_index, s_player_identifier * out_identifier) const;
    bool player_is_active(long player_index) const;
    void mark_player_pending_deletion(long player_index);
    void deactivate_all_players(void);
    bool actor_exists(long simulation_actor_index) const;
    long create_actor(long simulation_actor_index, long unit_index);
    void delete_actor(long simulation_actor_index);
    void get_player_machine(long player_index, s_machine_identifier * out_identifier) const;
    c_simulation_view * get_authority_view(void) const;
    c_simulation_view * get_client_view_by_machine_identifier(s_machine_identifier const * machine_identifier);
    c_simulation_view * get_client_view_by_machine_index(long machine_index);
    c_simulation_view * get_view_by_observer(long observer_index);
    c_simulation_entity_database * get_entity_database(void);
    c_simulation_event_handler * get_event_handler(void);
    long get_view_count(void) const;
    c_simulation_view * get_view_by_index(long view_index);
    c_network_time_statistics * get_update_queue_length_statistics(long machine_index);
    c_network_time_variance_statistics * get_synchronous_client_input_delay_statistics(void);
    c_network_time_statistics * get_synchronous_action_send_delay_statistics(void);
    c_network_time_statistics * get_host_input_use_delay_statistics(void);
    c_network_time_statistics * get_host_update_send_delay_statistics(void);
    c_network_time_variance_statistics * get_update_queue_delays_statistics(void);
    c_network_time_statistics * get_local_input_processing_statistics(void);
    long get_local_update_queue_length(void);
    static void iterator_begin(s_simulation_world_view_iterator * iterator, unsigned long flags);
    bool iterator_next(s_simulation_world_view_iterator * iterator, c_simulation_view ** out_view) const;
    bool claim_authority(void);
    bool relinquish_authority(void);
    void change_state_handoff(void);
    void change_state_leaving(void);
    void disconnect(void);
    bool simulation_queues_empty(void) const;
    void get_join_status(long * a1, long * a2, long * a3, long * a4, long * a5, long * a6, long * a7, long * a8, long * a9, long * a10) const;
    void get_disconnected_status(long * out_reason, long * out_time_ms) const;
    static char const * get_state_string(long state);
    void simulation_queue_allocate(e_simulation_queue_element_type type, long data_size, c_simulation_queue_element ** out_element);
    void simulation_queue_enqueue(c_simulation_queue_element * element);
    void simulation_queue_free(c_simulation_queue_element * element);
    void simulation_queue_dispatch_queue_element_message(e_simulation_queue_element_type type, unsigned char const * data, long size);
    void simulation_queue_handle_queue_element_message(s_network_message_update_queue_element const * element, unsigned char * data, long size);
    long attach_view(c_simulation_view * view);
    void detach_view(c_simulation_view const * view, long view_index);
    s_halt_configuration const * get_halt_configuration(void) const;
    bool is_out_of_sync(void) const;
    long get_time_safe(void) const;
    long get_next_update_number(void) const;
    void verify_player_activation(void) const;
    c_flags_no_init<long, unsigned long, 16> get_player_exists_mask(void) const;
    c_flags_no_init<long, unsigned long, 16> get_player_in_game_mask(void) const;
    c_flags_no_init<long, unsigned long, 16> get_player_active_mask(void) const;
    bool handle_playback_update(simulation_update const * update, s_simulation_update_metadata const * metadata, bool * out_queue_full);
    bool handle_synchronous_update(simulation_update const * update, s_simulation_update_metadata const * metadata, unsigned long a3, bool * a4);
    bool handle_synchronous_join_catchup_synchronous_update(simulation_update const * update, bool * a2);
    bool handle_synchronous_playback_control(e_network_synchronous_playback_control type, long identifier, long update_number, unsigned long a4);
    void handle_synchronous_client_actions(s_machine_identifier const * machine_identifier, unsigned long valid_user_mask, s_static_array<s_player_action, 4> const & actions, unsigned long a4);
    void handle_view_establishment(c_simulation_view const * view, bool established);
    void handle_view_activation(c_simulation_view const * view, bool active);
    s_simulation_update_history_element const * get_simulation_update_history_element(long update_number) const;
    bool get_simulation_update_history_range(s_simulation_update_range * range) const;
    c_simulation_player * find_player_by_machine(s_machine_identifier const * machine_identifier, e_input_user_index input_user_index);
    long control_stream_get_unit_index(long control_index) const;
    void claim_authority_gameworld(s_game_results_game_engine_snapshot * game_engine_snapshot, s_game_statborg_game_results_snapshot const * statborg_snapshot, bool game_won);
    void notify_synchronous_action_send_delay(long delay_msec);
    void process_input(unsigned long valid_user_mask, s_static_array<s_player_action, 4> const & user_actions);
    void process_actor_control(long simulation_actor_index, struct unit_control_data const * control_data);
    void generate_player_motion_and_prediction(void);
    void process_playback_events(void);
    void build_machine_properties(simulation_update * update);
    void go_out_of_sync(bool determinism_failure);
    void notify_playback_control(e_network_synchronous_playback_control control, long identifier, long update_number);
    float time_get_network_induced_update_rate_varinace_ms(void);
    static char const * get_type_string(long world_type);
    void change_state_internal(e_simulation_world_state new_state);
    void change_state_disconnected(void);
    void get_synchronous_halt_screen_status(struct s_simulation_synchronous_halt_screen_status * status) const;
    void get_update_queue_status(long * next_update_dequeue, long * next_update_expected) const;
    bool wants_all_updates_consumed(void);
    void notify_loading_in_progress(void);
    void add_update_to_history(simulation_update const * update);
    void time_stop(void);
    bool time_running(void);
    bool is_connected(void) const;
    bool is_active(void) const;
    void notify_gamestate_flush(void);
    void notify_gamestate_flush_outside_game_tick(void);
    void notify_initial_gamestate_load(long update_number);
    void attach_to_map(void);
    void detach_from_map(void);
    void time_start(long next_update_number, bool flush_update_queue);
    long time_get_available(bool * out_match_remote_time, long * out_updates_available);
    void time_set_immediate_update(bool immediate_update);
    void time_set_next_update_number(long next_update_number, bool flush_update_queue);
    void change_state_dead(void);
    bool get_failure_status(long * failure_count, long * failure_timeout) const;
    void remove_all_views(void);
    c_simulation_view * get_view_by_channel(class c_network_channel const * channel);
    bool all_client_views_active(void) const;
    void delete_all_players(void);
    void delete_player(long player_index);
    void recreate_players(enum e_game_simulation_type simulation_type);
    void create_player(long player_index, enum e_game_simulation_type simulation_type);
    void change_state_joining(c_flags<long, unsigned long, 16> joining_client_machine_mask);
    void change_state_active(void);
    void drop_simulation_from_active_to_joining(void);
    void debug_render(void);
    void update(void);
    void update_queue_consume_immediatly(void);
    void build_player_actions(simulation_update * update);
    void build_update(bool run_actions, simulation_update * update, s_simulation_update_metadata * metadata);
    long get_time(void) const;
    bool is_joining(void) const;
    void send_player_acknowledgements(bool force_acknowledgement);
    void send_synchronous_acknowledgements(bool force_acknowledgement);
    void gamestate_flush(void);
    static void destroy_update(simulation_update * update);
    void process_pending_updates(void);
    void distribute_update(simulation_update const * update, s_simulation_update_metadata const * metadata);
    void advance_update(simulation_update const * update);
    bool is_synchronous_authority_joining_receiving_updates(void) const;
    static void apply_simulation_queue(class c_simulation_queue const * simulation_queue);
    static void apply_simulation_queue_array(class c_simulation_queue_array const * simulation_queue_array);
    static void apply_simulation_queue_array_remaining(class c_simulation_queue_array const * simulation_queue_array);
    static void apply_simulation_queue_array_by_type(class c_simulation_queue_array const * simulation_queue_array, c_enum<e_simulation_queue_element_type, char, 0, k_simulation_queue_element_type_count, s_default_enum_string_resolver> type);
    static void apply_simulation_queue_array_by_type_exempting_sort_key0_mask(class c_simulation_queue_array const * simulation_queue_array, c_enum<e_simulation_queue_element_type, char, 0, k_simulation_queue_element_type_count, s_default_enum_string_resolver> type, c_big_flags<256> const * exempt_sort_key0_mask);
    static void apply_simulation_queue_array_by_type_and_sort_key0_mask(class c_simulation_queue_array const * simulation_queue_array, c_enum<e_simulation_queue_element_type, char, 0, k_simulation_queue_element_type_count, s_default_enum_string_resolver> type, c_big_flags<256> const * sort_key0_mask);
    static bool simulation_queue_array_has_been_fully_applied(class c_simulation_queue_array const * simulation_queue_array);

    bool is_dead(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(762, exists());
        return m_state == _simulation_world_state_dead;
    }

    bool can_generate_updates(void) const
    {
        bool result = true;
        if (is_synchronous() && is_authority())
        {
            if (m_state != _simulation_world_state_active)
            {
                result = false;
            }
            if (result)
            {
                s_simulation_world_view_iterator iterator;
                c_simulation_view * view;
                iterator_begin(&iterator, 4);
                while (iterator_next(&iterator, &view))
                {
                    if (view->observer_channel_backlogged(static_cast<e_network_message_type>(39), false))
                    {
                        view->observer_channel_set_waiting_on_backlog(static_cast<e_network_message_type>(39), false);
                        result = false;
                        break;
                    }
                }
            }
        }
        return result;
    }

    c_replication_entity_manager * get_entity_manager(void)
    {
        assert_tag_debug_untracked_jul_11_2011(944, exists());
        assert_tag_debug_untracked_jul_11_2011(945, is_distributed());
        assert_tag_debug_untracked_jul_11_2011(946, m_distributed_world);
        return &m_distributed_world->m_entity_manager;
    }

    c_replication_event_manager * get_event_manager(void)
    {
        assert_tag_debug_untracked_jul_11_2011(953, exists());
        assert_tag_debug_untracked_jul_11_2011(954, is_distributed());
        assert_tag_debug_untracked_jul_11_2011(955, m_distributed_world);
        return &m_distributed_world->m_event_manager;
    }

private:
    void delete_all_actors(void);
    c_flags_no_init<long, unsigned long, 16> get_acknowledged_player_mask(void) const;
    bool authority_join_timeout_expired(void) const;
    void update_player_activation(void);
    long update_queue_get_length(void) const;
    long update_queue_get_next_expected_update_number(void) const;
    void update_queue_start(long next_update_number, bool flush_update_queue);
    long update_queue_get_available_updates(void) const;
    bool update_queue_handle_server_update(simulation_update const * update, s_simulation_update_metadata const * metadata, unsigned long received_timestamp, bool * out_queue_full);
    bool update_queue_remove_update_shallow(simulation_update const * update);
    bool update_queue_handle_playback_event(enum e_simulation_playback_event event_type, long event_data, long event_update_number, unsigned long received_timestamp);
    bool update_queue_retrieve_event(enum e_simulation_playback_event * out_event_type, long * out_event_position, long * out_event_time);
    void update_queue_stop(void);
    void update_queue_validate(void) const;
    void update_queue_reset(void);
    void update_queue_initialize(void);
    bool update_queue_operation_allowed(void) const;
    void update_client_join_progress(void);
    void update_authority_join_initiate(void);
    enum e_join_progress
    {
        _join_progress_joining = 0,
        _join_progress_complete = 1
    };

    enum e_synchronous_join_state
    {
        _synchronous_join_none = 0,
        _synchronous_join_waiting_for_client_update_histories = 1,
        _synchronous_join_receiving_client_update_histories = 2,
        _synchronous_join_receiving_simulation_updates_from_most_future_client = 3,
        _synchronous_join_sending_simulation_updates_to_clients = 4,
        _synchronous_join_complete = 5
    };

    void update_authority_join_progress(void);
    void update_authority_join_synchronous(void);
    void update_authority_join_synchronous_receiving_client_update_histories(void);
    void update_authority_join_synchronous_receiving_simulation_updates_from_most_future_client(void);
    void update_authority_join_synchronous_sending_simulation_updates_to_clients(void);
    e_join_progress update_joining_view(c_simulation_view * view);
    void attach_simulation_queues_to_update(simulation_update * update);
    void update_authority_active(void);
    void update_authority_active_synchronous(void);
    void update_authority_active_synchronous_queue(void);
    void update_authority_active_synchronous_halt_management(void);
    void update_authority_handoff(void);
    void update_client_join_initiate(void);
    void update_client_failure(void);
    void update_client_disconnection(void);
    void update_client_active_synchronous_halt_management(void);
    void update_establishing_view(c_simulation_view * view);
    void synchronous_authority_set_joining_state(e_synchronous_join_state new_state);
    void update_queue_retrieve_update(simulation_update * update, s_simulation_update_metadata * metadata);
    long synchronous_authority_get_maximum_update_queue_size(long threshold_queue_length, c_flags<long, unsigned long, 15> * out_limiting_view_mask);
    long synchronous_authority_get_maximum_updates(c_flags<long, unsigned long, 15> * out_limiting_view_mask);
    void synchronous_authority_dispatch_update(simulation_update const * update, s_simulation_update_metadata const * metadata);
    void distributed_authority_dispatch_player_actions(c_flags_no_init<long, unsigned long, 16> valid_mask, s_player_action const * actions);
    void distributed_authority_dispatch_actor_control(unsigned long valid_mask, struct unit_control_data const * actor_control);
    static bool apply_simulation_queue_element(c_simulation_queue_element const * element);
    static void apply_simulation_queue_array_internal(class c_simulation_queue_array const * simulation_queue_array, bool initial_apply);
    union
    {
        struct
        {
            c_simulation_watcher * m_watcher; // 0x0000
            unsigned char m_pad_0004_000C[0x000C - 0x0004];
            bool m_local_machine_identifier_valid; // 0x000C
            s_machine_identifier m_local_machine_identifier; // 0x000D
            unsigned char m_pad_0013[0x0014 - 0x0013];
            long m_local_machine_index; // 0x0014
            e_simulation_world_state m_world_state; // 0x0018
        };
        struct
        {
    unsigned char m_pad_00[0x04];
    c_simulation_distributed_world * m_distributed_world; // 0x04
    union
    {
    unsigned char m_pad_08[0x18 - 0x08];
        e_simulation_world_type m_world_type; // 0x08
    };
    e_simulation_world_state m_state;
        };
    };
    union
    {
        struct
        {
    unsigned long m_state_timestamp; // 0x001C
    unsigned char m_pad_0020_0024[0x0024 - 0x0020];
        };
        struct
        {
            c_flags_no_init<long, unsigned long, 16> m_active_client_flags; // 0x001C
            c_flags_no_init<long, unsigned long, 16> m_joining_client_machine_mask; // 0x0020
        };
    };
    union
    {
        struct
        {
    long m_synchronous_join_state; // 0x0024
    union
    {
        struct
        {
            c_flags_no_init<long, unsigned long, 16> m_synchronous_join_client_machine_mask; // 0x0028
            long m_synchronous_join_future_client_machine_index; // 0x002C
            s_simulation_update_range m_synchronous_join_future_client_range_request; // 0x0030
        };
    };
        };
        struct
        {
            struct
            {
                long synchronous_join_state; // 0x0024
                struct
                {
                    c_flags_no_init<long, unsigned long, 16> synchronous_join_client_machine_mask; // 0x0028
                    long synchronous_join_future_client_machine_index; // 0x002C
                    s_simulation_update_range synchronous_join_future_client_range_request; // 0x0030
                } synchronous_join_state_data;
            } joining;
        } m_world_state_data;
    };
    bool m_time_running; // 0x0038
    bool m_time_immediate_update; // 0x0039
    unsigned char m_pad_003A_003C[0x003C - 0x003A];
    long m_next_update_number; // 0x003C
    long m_acknowledged_update_number; // 0x0040
    bool m_out_of_sync; // 0x0044
    bool m_out_of_sync_determinism_failure; // 0x0045
    unsigned char m_pad_0046_0047[0x0047 - 0x0046];
    bool m_gamestate_flushed; // 0x0047
    bool m_gamestate_flushed_outside_game_tick; // 0x0048
    bool m_gamestate_modified_initial_state; // 0x0049
    bool m_attached_to_map; // 0x004A
    bool m_gamestate_flush_client_skip; // 0x004B
    long m_unsuccessful_join_attempts; // 0x004C
    union
    {
        struct
        {
    bool m_loading_in_progress; // 0x0050
    unsigned char m_pad_0051_0058[0x0058 - 0x0051];
        };
        struct
        {
            bool m_authority_machine_identifier_valid; // 0x0050
            s_machine_identifier m_authority_machine_identifier; // 0x0051
        };
    };
    unsigned long m_last_active_timestamp; // 0x0058
    long m_next_view_establishment_identifier; // 0x005C
    long m_joining_total_wait_msec; // 0x0060
    bool m_map_reset_since_last_active; // 0x0064
    bool m_wants_all_updates_consumed; // 0x0065
    unsigned char m_pad_0066_0068[0x0068 - 0x0066];
    long m_maximum_queued_updates; // 0x0068
    long m_update_queue_state; // 0x006C
    unsigned long m_update_queue_state_timestamp; // 0x0070
    long m_view_count; // 0x0074
    c_simulation_view * m_views[15]; // 0x0078
    unsigned char m_pad_00B4_00B8[0x00B8 - 0x00B4];
    c_simulation_player m_players[16]; // 0x00B8 (stride 0xE8)
    c_simulation_actor m_actors[16]; // 0x0F38 (stride 0xA8)
    long m_update_queue_next_update_number_to_dequeue; // 0x19B8
    long m_update_queue_latest_entry_received_type; // 0x19BC
    long m_update_queue_latest_entry_received_update_number; // 0x19C0
    long m_update_queue_length; // 0x19C4
    long m_update_queue_number_of_updates; // 0x19C8
    struct s_simulation_queued_update * m_update_queue_head; // 0x19CC
    struct s_simulation_queued_update * m_update_queue_tail; // 0x19D0
    c_simulation_queue m_bookkeeping_simulation_queue; // 0x19D4
    c_simulation_queue m_game_simulation_queue; // 0x19F4
    c_simulation_update_history m_update_history; // 0x1A14
    union
    {
    long m_unknown_1D24; // 0x1D24
        unsigned long m_synchronous_halt_timestamp; // 0x1D24
    };
    union
    {
    long m_unknown_1D28; // 0x1D28
        unsigned long m_synchronous_halt_client_timestamp; // 0x1D28
    };
    unsigned char m_pad_1D2C_1D30[0x1D30 - 0x1D2C];
    c_network_time_statistics m_local_input_processing_statistics; // 0x1D30
    s_static_array<c_network_time_statistics, 16> m_update_queue_length_statistics; // 0x1E10
    c_network_time_variance_statistics m_synchronous_client_input_delay_statistics; // 0x2C10
    c_network_time_statistics m_synchronous_action_send_delay_statistics; // 0x2CF0
    c_network_time_statistics m_host_input_use_delay_statistics; // 0x2DD0
    c_network_time_statistics m_host_update_send_delay_statistics; // 0x2EB0
    c_network_time_variance_statistics m_update_queue_delays_statistics; // 0x2F90
};

/* ---------- prototypes */

extern c_simulation_world * simulation_get_world_if_exists(void);

extern void simulation_add_view_to_world(e_simulation_view_type view_type, s_machine_identifier const * machine_identifier, long machine_index, char const * machine_name);
extern void simulation_remove_view_from_world(c_simulation_view * view);

inline bool c_simulation_world::exists(void) const
{
    return m_world_type != _simulation_world_type_none;
}

inline bool c_simulation_world::is_distributed(void) const
{
    assert_tag_debug_untracked_jul_11_2011(881, exists());
    return m_world_type == _simulation_world_type_distributed_authority || m_world_type == _simulation_world_type_distributed_client;
}

inline c_simulation_entity_database * c_simulation_world::get_entity_database(void)
{
    assert_tag_debug_untracked_jul_11_2011(962, exists());
    assert_tag_debug_untracked_jul_11_2011(963, is_distributed());
    assert_tag_debug_untracked_jul_11_2011(964, m_distributed_world);
    return &m_distributed_world->m_entity_database;
}

inline c_simulation_event_handler * c_simulation_world::get_event_handler(void)
{
    assert_tag_debug_untracked_jul_11_2011(971, exists());
    assert_tag_debug_untracked_jul_11_2011(972, is_distributed());
    assert_tag_debug_untracked_jul_11_2011(973, m_distributed_world);
    return &m_distributed_world->m_event_handler;
}

/* ---------- globals */

/* ---------- public code */

inline bool c_simulation_world::is_connected(void) const
{
    bool connected = false;
    assert_tag_debug_untracked_jul_11_2011(722, exists());
    switch (m_world_state)
    {
        case _simulation_world_state_active:
        case _simulation_world_state_handoff:
        case _simulation_world_state_leaving:
            connected = true;
            break;
        default:
            break;
    }
    return connected;
}

inline bool c_simulation_world::is_synchronous_authority_joining_receiving_updates(void) const
{
    assert_tag_debug_untracked_jul_11_2011(746, exists());
    return is_authority() && is_synchronous() && is_joining() && m_synchronous_join_state == 3;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SIMULATION_WORLD_H__
