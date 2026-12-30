#ifndef __SIMULATION_VIEW_H__
#define __SIMULATION_VIEW_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#ifndef __STATIC_STRING_H__
#include "omaha\cseries\cseries_strings.h"
#endif
#include "omaha\game\players.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\game\game_results.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\replication\replication_control_view.h"
#include "omaha\networking\replication\replication_entity_manager_view.h"
#include "omaha\networking\replication\replication_event_manager_view.h"
#include "omaha\networking\replication\replication_scheduler.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\simulation\simulation_view_telemetry.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_view.h"

/* ---------- constants */

enum e_simulation_view_establishment_mode
{
    _simulation_view_establishment_mode_none = 0,
    _simulation_view_establishment_mode_connected = 1,
    _simulation_view_establishment_mode_established = 2,
    _simulation_view_establishment_mode_ready = 3,
    _simulation_view_establishment_mode_joining = 4,
    _simulation_view_establishment_mode_active = 5,
    k_simulation_view_establishment_mode_count = 6
};

enum e_simulation_view_type
{
    _simulation_view_type_none = 0,
    _simulation_view_type_synchronous_to_remote_authority = 1,
    _simulation_view_type_synchronous_to_remote_client = 2,
    _simulation_view_type_distributed_to_remote_authority = 3,
    _simulation_view_type_distributed_to_remote_client = 4,
    k_simulation_view_type_count = 5
};

enum e_simulation_view_reason
{
    _simulation_view_reason_none = 0,
    _simulation_view_reason_channel_disconnect = 1,
    _simulation_view_reason_out_of_sync = 2,
    _simulation_view_reason_failed_to_join = 3,
    _simulation_view_reason_synchronous_block = 4,
    _simulation_view_reason_synchronous_catchup_fail = 5,
    _simulation_view_reason_remote_ended = 6,
    _simulation_view_reason_mode_error = 7,
    _simulation_view_reason_player_activation_error = 8,
    _simulation_view_reason_replication_entity_error = 9,
    _simulation_view_reason_replication_event_error = 10,
    _simulation_view_reason_replication_game_results_error = 11,
    _simulation_view_reason_no_longer_authority = 12,
    _simulation_view_reason_signature_invalid = 13,
    _simulation_view_reason_game_options_mismatch = 14,
    _simulation_view_reason_synchronous_join_catchup = 15,
    k_simulation_view_reason_count = 16
};

/* ---------- definitions */

class c_network_channel_manager;
class c_simulation_view;
class c_simulation_world;
struct s_player_action;
struct simulation_update;
struct s_simulation_update_metadata;
struct s_network_message_synchronous_join_catchup;
enum e_network_synchronous_playback_control;

struct s_simulation_update_range
{
    void initialize(void);
    bool valid(void) const;
    bool equal(s_simulation_update_range const * other) const;

    long lower_bound;
    long upper_bound;
};

struct s_simulation_view_statistics
{
    s_replication_entity_manager_view_statistics entity; // 0x0
    s_replication_event_manager_view_statistics event; // 0x18
}; // 0x24

class c_game_results_replicator
{
public:
    void initialize(c_simulation_view * view);
    void destroy(void);
    void handle_view_establishment(bool simulation_established);
    void update(void);
    bool handle_update(long update_number, s_game_results_incremental_update const * update);

    bool has_fatal_error(void) const
    {
        return m_fatal_error;
    }

private:
    void start_sending_updates(void);
    void stop_sending_updates(void);
    void start_receiving_updates(void);
    void stop_receiving_updates(void);
    void send_game_results_update(void);

    c_simulation_view * m_view; // 0x0
    bool m_fatal_error; // 0x4
    bool m_sending_updates; // 0x5
    bool m_receiving_updates; // 0x6
    long m_update_number; // 0x8
    s_game_results_incremental m_game_results_incremental; // 0x10
    unsigned long m_update_timestamp; // 0xA950
}; // 0xA958

class c_simulation_distributed_view
{
public:
    short identifier; // 0x0
    c_replication_scheduler m_replication_scheduler; // 0x8
    c_replication_entity_manager_view m_entity_view; // 0x3B8
    c_replication_event_manager_view m_event_view; // 0x6478
    c_replication_control_view m_control_view; // 0x64A0
    c_simulation_view_telemetry_provider m_telemetry_provider; // 0x70D8
    c_game_results_replicator m_game_results_replicator; // 0x7180
}; // 0x11AD8

class c_simulation_view_synchronous_catchup_manager
{
public:
    enum e_state
    {
        _idle = 0,
        _waiting_for_simulation_update_history_range = 1,
        _sending_simulation_updates = 2,
        _receiving_simulation_updates = 3,
        k_state_count = 4
    };

    enum e_flags
    {
        _received_simulation_update_history_range_bit = 0,
        _sent_simulation_update_history_range_bit = 1,
        _sent_requested_simulation_updates_bit = 2,
        _received_expected_simulation_updates_bit = 3,
        _simulation_updates_synchronized_bit = 4,
        _ready_bit = 5,
        k_flag_count = 6
    };

    void initialize(c_simulation_view * view);
    void destroy(void);
    bool update(void);
    bool handle_message(s_network_message_synchronous_join_catchup const * join_catchup);
    void request_simulation_update_history_range(void);
    void request_simulation_updates(s_simulation_update_range const * range);
    void send_simulation_updates(s_simulation_update_range const * range);
    void reset_local_and_remote(void);
    void set_ready(bool ready);
    void set_simulation_updates_synchronized(bool synchronized);
    e_state get_state(void) const;
    s_simulation_update_range const * get_remote_simulation_update_history_range(void) const;
    bool sent_requested_simulation_updates(void) const;
    bool received_expected_simulation_updates(void) const;
    bool is_ready(void) const;
    bool is_remote_simulation_update_history_range_available(void) const;
    bool is_simulation_updates_synchronized(void) const;

private:
    bool handle_message_from_host(s_network_message_synchronous_join_catchup const * join_catchup);
    bool handle_message_from_client(s_network_message_synchronous_join_catchup const * join_catchup);
    bool handle_simulation_update_message(s_network_message_synchronous_join_catchup const * join_catchup);
    void reset_member_state(void);
    void set_state(e_state state, s_simulation_update_range const * optional_range);
    void send_simulation_update_history_range(void);
    bool update_sending_simulation_updates(void);

    c_flags_no_init<e_flags, unsigned char, k_flag_count, s_default_enum_string_resolver> m_flags; // 0x0
    e_state m_state; // 0x4
    s_simulation_update_range m_remote_simulation_update_history_range; // 0x8
    s_simulation_update_range m_working_simulation_update_range; // 0x10
    long m_working_simulation_update_number; // 0x18
    c_simulation_view * m_view; // 0x1C
}; // 0x20

class c_simulation_view
{
    friend class c_simulation_view_synchronous_catchup_manager;
public:
    void initialize_view(long view_datum_index, e_simulation_view_type view_type, c_simulation_distributed_view * distributed_view, s_machine_identifier const * remote_machine_identifier, long remote_machine_index, char const * remote_machine_name);
    void destroy_view(void);
    void attach_to_world(c_simulation_world * world);
    void detach_from_world(void);
    void detach_channel(void);
    bool observer_channel_get_bandwidth_events(long bandwidth_event_type_count, long * bandwidth_event_counters) const;
    void send_message(e_network_message_type message_type, long message_size, void const * message_payload, bool check_for_backlog, bool low_priority) const;
    void go_out_of_sync(void);
    void failed_to_join(void);
    void update(void);
    void set_view_establishment(e_simulation_view_establishment_mode establishment_mode, long establishment_identifier);
    void send_establishment_message(void);
    bool establishment_add_cache_file_signature(long * signature_size_bytes, long signature_data_maximum_size, unsigned char * signature_data) const;
    bool establishment_verify_cache_file_signature(long foreign_signature_size, unsigned char const * foreign_signature_bytes) const;
    void notify_closed(void);
    void force_unacknowledge_player(long player_index);
    c_simulation_view_synchronous_catchup_manager * get_synchronous_catchup_manager(void);
    void dispatch_synchronous_actions(unsigned long valid_user_mask, s_static_array<s_player_action, 4> const & user_actions);
    void dispatch_synchronous_update(simulation_update const * update, s_simulation_update_metadata const * metadata);
    void dispatch_synchronous_playback_control(e_network_synchronous_playback_control type, long identifier, long update_number);
    long synchronous_client_get_acknowledged_update_number(void);
    bool synchronous_client_get_implied_queue_length(long update_number, long * queue_length);
    bool distributed_join_initiate(void);
    bool distributed_join_in_progress(void) const;
    static void distributed_join_complete(void);
    void distributed_join_abort(void);
    void get_statistics(s_simulation_view_statistics * statistics);
    static char const * get_type_string(long view_type);
    bool active(void) const;
    c_simulation_world * get_world(void) const;
    long get_world_view_index(void) const;
    void synchronous_halt_count_add(float count);
    float synchronous_halt_count_get(void);
    void synchronous_halt_count_set(float count);
    void synchronous_halt_countdown_add_ms(long milliseconds);
    long synchronous_halt_countdown_get(void);
    void synchronous_halt_countdown_set(long milliseconds);

    bool exists(void) const;
    bool ready_to_establish(void) const;
    bool client_in_game(void) const;
    c_flags_no_init<long, unsigned long, 16> get_acknowledged_player_mask(void) const;
    c_replication_control_view * get_control_view(void);

    long get_channel_index(void) const;
    c_network_channel * get_channel(void) const;
    char const * get_machine_name(void) const;
    c_simulation_distributed_view * get_distributed_view(void);
    char const * get_view_description(void) const;
    e_simulation_view_type view_type(void) const;
    void attach_channel(c_network_channel_manager * channel_manager, long channel_index, s_transport_secure_address const * secure_address);
    void no_longer_authority(void);
    bool observer_channel_backlogged(e_network_message_type message_type, bool a2) const;
    void observer_channel_set_waiting_on_backlog(e_network_message_type message_type, bool a2);
    bool is_client_view(void) const;
    bool client_join_is_finished(void) const;

    bool is_synchronous(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(546, exists());
        return m_view_type == _simulation_view_type_synchronous_to_remote_client || m_view_type == _simulation_view_type_synchronous_to_remote_authority;
    }

    e_simulation_view_establishment_mode get_view_establishment_mode(void) const;
    long get_view_establishment_identifier(void) const;
    bool handle_remote_establishment(e_simulation_view_establishment_mode mode, long a2, long a3, unsigned char const * a4, bool a5, unsigned long a6);
    bool handle_player_acknowledge(c_flags_no_init<long, unsigned long, 16> a1, c_flags_no_init<long, unsigned long, 16> a2, s_player_identifier const * id);
    bool handle_synchronous_update(simulation_update const * update, s_simulation_update_metadata const * metadata, unsigned long a3, bool * a4);
    bool handle_synchronous_playback_control(e_network_synchronous_playback_control control, long a2, long a3, unsigned long a4);
    bool handle_synchronous_actions(long a1, long a2, unsigned long a3, s_static_array<s_player_action, 4> const & actions, unsigned long a5);
    bool handle_synchronous_acknowledge(long a1);
    bool handle_synchronous_join_catchup(s_network_message_synchronous_join_catchup const * message);
    bool handle_distributed_game_results(long a1, long a2, s_game_results_incremental_update const * update);

    bool is_distributed(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(537, exists());
        return m_view_type == _simulation_view_type_distributed_to_remote_authority || m_view_type == _simulation_view_type_distributed_to_remote_client;
    }

    unsigned long get_connection_identifier(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(580, exists());
        return m_channel_connection_identifier;
    }

    long get_last_valid_view_establishment_identifier(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(615, exists());
        assert_tag_debug_untracked_jul_11_2011(617, m_last_valid_view_establishment_identifier==NONE || m_last_valid_view_establishment_identifier>=0);
        return m_last_valid_view_establishment_identifier;
    }

    void set_illegal_view_establishment_identifier(long identifier)
    {
        assert_tag_debug_untracked_jul_11_2011(625, exists());
        assert_tag_debug_untracked_jul_11_2011(626, identifier==NONE || identifier>=0);
        m_illegal_view_establishment_identifier = identifier;
    }

    bool is_dead(long * out_reason) const
    {
        assert_tag_debug_untracked_jul_11_2011(655, exists());
        assert_tag_debug_untracked_jul_11_2011(656, m_view_death_reason>=0 && m_view_death_reason<k_simulation_view_reason_count);
        if (out_reason != NULL)
        {
            *out_reason = m_view_death_reason;
        }
        return m_view_death_reason != 0;
    }

    bool established(void) const
    {
        bool result = false;
        assert_tag_debug_untracked_jul_11_2011(707, exists());
        if (m_channel != NULL)
        {
            result = m_channel_interface.established();
        }
        return result;
    }

    void get_machine_identifier(s_machine_identifier * identifier) const
    {
        assert_tag_debug_untracked_jul_11_2011(728, identifier);
        assert_tag_debug_untracked_jul_11_2011(729, exists());
        *identifier = m_machine_identifier;
    }

    long get_machine_index(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(739, exists());
        assert_tag_debug_untracked_jul_11_2011(740, m_remote_machine_index!=NONE);
        return m_remote_machine_index;
    }

    void set_machine_index(long new_machine_index)
    {
        assert_tag_debug_untracked_jul_11_2011(748, exists());
        assert_tag_debug_untracked_jul_11_2011(749, new_machine_index>=0 && new_machine_index<k_network_maximum_machines_per_session);
        m_remote_machine_index = new_machine_index;
    }

    void set_machine_name(char const * name)
    {
        assert_tag_debug_untracked_jul_11_2011(771, exists());
        csstrnzcpy(m_machine_name, name, sizeof(m_machine_name));
    }

    static char const * get_death_reason_string(long death_reason);

private:
    long get_channel_average_rtt(void) const;
    void update_view_activation_state(void);
    void kill_view(e_simulation_view_reason death_reason);

    short identifier; // 0x0
    e_simulation_view_type m_view_type; // 0x4
    long m_view_datum_index; // 0x8
    c_simulation_distributed_view * m_distributed_view; // 0xC
    c_simulation_world * m_world; // 0x10
    long m_world_view_index; // 0x14
    s_machine_identifier m_machine_identifier; // 0x18
    long m_remote_machine_index; // 0x20
    char m_machine_name[16]; // 0x24
    mutable char m_view_description[32]; // 0x34
    c_network_channel_manager * m_channel_manager; // 0x54
    long m_channel_index; // 0x58
    long m_view_death_reason; // 0x5C
    e_simulation_view_establishment_mode m_view_establishment_mode; // 0x60
    long m_view_establishment_identifier; // 0x64
    long m_last_valid_view_establishment_identifier; // 0x68
    long m_illegal_view_establishment_identifier; // 0x6C
    e_simulation_view_establishment_mode m_remote_establishment_mode; // 0x70
    long m_remote_establishment_identifier; // 0x74
    c_network_channel * m_channel; // 0x78
    unsigned long m_channel_connection_identifier; // 0x7C
    c_network_channel_simulation_interface m_channel_interface; // 0x80
    bool m_simulation_active; // 0xB4
    c_flags_no_init<long, unsigned long, 16> m_simulation_player_acknowledged_mask; // 0xB8
    long m_synchronous_received_action_number; // 0xBC
    long m_synchronous_acknowledged_update_number; // 0xC0
    long m_synchronous_next_action_number; // 0xC4
    c_simulation_view_synchronous_catchup_manager m_synchronous_catchup_manager; // 0xC8
    long m_synchronous_halt_countdown_ms; // 0xE8
    float m_synchronous_halt_count; // 0xEC
}; // 0xF0

/* ---------- prototypes */

extern c_simulation_view * simulation_get_remote_view_by_channel(c_network_channel const * channel);
extern void simulation_destroy_update(simulation_update * update);

/* ---------- globals */

extern char const * g_simulation_view_reason_strings[k_simulation_view_reason_count];
extern char const * k_simulation_view_synchronous_catchup_message_source_strings[2];
extern char const * k_simulation_view_synchronous_catchup_message_type_strings[6];
extern char const * k_simulation_view_synchronous_catchup_manager_state_strings[c_simulation_view_synchronous_catchup_manager::k_state_count];
extern bool g_dump_game_options_on_establish_fail;

/* ---------- public code */

inline bool c_simulation_view::ready_to_establish(void) const
{
    assert_tag_debug_untracked_jul_11_2011(667, exists());
    return m_view_establishment_mode == _simulation_view_establishment_mode_connected && m_remote_establishment_mode == _simulation_view_establishment_mode_connected;
}
inline bool c_simulation_view::client_in_game(void) const
{
    bool in_game = true;
    assert_tag_debug_untracked_jul_11_2011(677, exists());
    assert_tag_debug_untracked_jul_11_2011(678, is_client_view());
    if (m_view_type == _simulation_view_type_synchronous_to_remote_client)
    {
        in_game = m_view_establishment_mode >= _simulation_view_establishment_mode_active;
    }
    else if (m_view_type == _simulation_view_type_distributed_to_remote_client)
    {
        in_game = m_view_establishment_mode >= _simulation_view_establishment_mode_ready;
    }
    else
    {
        vassert_tag_debug_untracked_jul_11_2011(694, false, "unreachable");
    }
    return in_game;
}
inline bool c_simulation_view::is_client_view(void) const
{
    assert_tag_debug_untracked_jul_11_2011(529, exists());
    return ((1 << m_view_type) & ((1 << _simulation_view_type_synchronous_to_remote_client) | (1 << _simulation_view_type_distributed_to_remote_client))) != 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SIMULATION_VIEW_H__
