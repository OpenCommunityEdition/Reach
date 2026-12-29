#ifndef __SIMULATION_WORLD_H__
#define __SIMULATION_WORLD_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\replication\replication_entity_manager.h"
#include "omaha\networking\replication\replication_event_manager.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_view.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_world.h"

#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_event_handler.h"

/* ---------- constants */

enum e_simulation_world_type
{
    _simulation_world_type_none = 0,
    _simulation_world_type_local = 1,
    _simulation_world_type_local_playback = 2,
    _simulation_world_type_synchronous_authority = 3,
    _simulation_world_type_synchronous_client = 4,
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

struct s_simulation_update_history_element
{
    long update_number; // 0x0
    long encoded_size; // 0x4
    void * encoded_update; // 0x8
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

class c_simulation_world
{
public:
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
    unsigned char m_pad_00[0x04];
    c_simulation_distributed_world * m_distributed_world; // 0x04
    union
    {
    unsigned char m_pad_08[0x18 - 0x08];
        e_simulation_world_type m_world_type; // 0x08
    };
    e_simulation_world_state m_state;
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

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SIMULATION_WORLD_H__
