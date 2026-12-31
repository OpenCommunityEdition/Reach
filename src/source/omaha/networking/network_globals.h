#pragma once
#ifndef __NETWORK_GLOBALS_H__
#define __NETWORK_GLOBALS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\networking\delivery\network_channel_manager.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_channel;
class c_network_session_manager;

struct s_network_globals
{
    s_network_globals(void)
    {
        memset(this, 0, sizeof(*this));
    }

    bool initialized; // 0x000
    bool entered; // 0x001
    long thread_index; // 0x004
    bool display_bitstream_errors; // 0x008
    unsigned char m_pad_009[0x010 - 0x009];
    bool enable_bitstream_structure_capture; // 0x010
    bool m_print_replication_requests; // 0x011
    union
    {
    unsigned char m_pad_012[0x013 - 0x012];
        bool m_dump_bitstream_structures;
    };
    bool m_use_experimental_packets; // 0x013
#pragma pack(push, 1)
    union
    {
    unsigned char m_pad_014[0x02D - 0x014];
        long m_channel_idle_timeout_seconds;
        struct
        {
            unsigned char m_pad_014_inner[0x02C - 0x014];
            bool m_streams_disable; // 0x02C
        };

    };
#pragma pack(pop)
    bool m_skip_countdown; // 0x02D
    union
    {
    unsigned char m_pad_02E[0x03A - 0x02E];
        bool ignore_version_checking;
    };
    bool m_matchmaking_force_no_joining; // 0x03A
    union
    {
    unsigned char m_pad_03B[0x03E - 0x03B];
        struct
        {
            unsigned char m_pad_03B_inner[0x03D - 0x03B];
            bool m_channel_manager_tear_down_secure_connection_early; // 0x03D
        };
    };
    bool m_matchmaking_allow_early_start; // 0x03E
    bool m_matchmaking_force_disband; // 0x03F
    unsigned char m_pad_040[0x044 - 0x040];
    long m_test_loop_count; // 0x044
    union
    {
    unsigned char m_pad_048[0x04C - 0x048];
        bool m_force_host_migration;
    };
    long m_online_nat_type_override; // 0x04C
    long experience_base_override; // 0x050
    long ranked_games_played_override; // 0x054
    union
    {
    unsigned char m_pad_058[0x05C - 0x058];
        long m_spam_reliable_queue_percentage;
    };
    long m_matchmaking_hopper_id_adjustment; // 0x05C
    bool m_security_challenges_never_timeout; // 0x060
    bool m_matchmaking_skip_host_migration; // 0x061
    bool m_skip_host_delegation; // 0x062
    bool m_unknown_063; // 0x063
    bool m_detached_controller_check_disabled; // 0x064
    union
    {
    unsigned char m_pad_065[0x068 - 0x065];
        bool m_ignore_out_of_sync; // 0x065
    };
    long simulation_stream_bandwidth; // 0x068
    bool m_distributed_simulation_forced; // 0x06C
    bool m_distributed_simulation_disabled; // 0x06D
    s_static_string<64> force_host_machine_name; // 0x06E
    s_static_string<64> force_squad_host_machine_name; // 0x0AE
    s_static_string<64> force_posse_host_machine_name; // 0x0EE
    s_static_string<64> force_group_host_machine_name; // 0x12E
    bool m_bandwidth_tracking_minimum_duration_disabled; // 0x16E
    unsigned char m_pad_16F[0x174 - 0x16F];
    long m_matchmaking_jackpot_override; // 0x174
    union
    {
    unsigned char m_pad_178[0x17B - 0x178];
        bool m_simulation_synchronous_halt_disabled; // 0x178
        struct
        {
            unsigned char m_pad_178_179;
            bool m_simulation_synchronous_halt_disable_boot; // 0x179
            bool net_disable_lsp_leaderboards; // 0x17A
        };
    };
    bool m_send_logging_enabled; // 0x17B
};

struct s_network_channel_manager_record
{
    bool waiting_to_log; // 0x00
    s_network_managed_channel_status channel_status; // 0x04
};

struct s_network_globals_private
{
    s_network_globals_private(void)
    {
        memset(this, 0, sizeof(*this));
    }

    long send_call_count;
};

/* ---------- prototypes */

extern void network_initialize(void);
extern void network_dispose(void);
extern bool network_initialized(void);
extern void network_update(void);
extern void network_receive(void);
extern void network_send(void);
extern void network_receive_thread_update(void);
extern void network_send_call_tracker_clear(void);
extern long network_send_call_tracker_poll(void);
extern void network_set_online_environment(bool online_environment);
extern c_network_session_manager * network_get_session_manager(void);
extern void net_simulation_set_stream_bandwidth_hs(long stream_bandwidth);
extern void network_status_filter(char const * filter_name);
extern void net_log_channel_message_queue_state(long channel_index, bool a2);
extern void network_test_ping(void);
extern void network_test_channels_delete(void);
extern void network_test_messages_handle_message(c_network_channel * channel, bool test_message_in_sequence, long test_message_identifier);
extern void network_test_delegate_leadership(long player_index);
extern void network_test_delegate_host(long player_index);
extern void network_test_set_player_color(long primary_color_index);
extern void network_test_set_map_name(char const * map_name);
extern void network_test_set_game_variant(long variant_name);
extern void network_test_set_campaign_difficulty(short campaign_difficulty);
extern void network_test_reset_objects(void);
extern void network_test_leaderboard_clear_hopper(long user_index);
extern void network_test_leaderboard_clear_global_unarbitrated(long user_index);
extern void network_test_leaderboard_clear_hopper_all_users(char const * password);
extern void network_test_leaderboard_clear_global_unarbitrated_all_users(char const * password);
extern void network_test_leaderboard_refresh(void);
extern void networking_session_disconnect_squad(void);
extern void networking_session_disconnect_group(void);
extern void networking_session_clear_squad_session_parameter(long session_parameter_index);
extern void networking_session_clear_group_session_parameter(long session_parameter_index);
extern void network_force_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_host_by_machine_name(char const * machine_name);
extern void network_force_squad_host_by_machine_name(char const * machine_name);
extern void network_force_squad_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_posse_host_by_machine_name(char const * machine_name);
extern void network_force_posse_host_by_machine_name_local_only(char const * machine_name);
extern void network_force_group_host_by_machine_name(char const * machine_name);
extern void network_force_group_host_by_machine_name_local_only(char const * machine_name);
extern void network_set_block_detection_threshold(long threshold);
extern char const * network_message_type_get_name(long message_type);
extern void voice_initialize(void);
extern void voice_update(void);
extern bool voice_log_status_string(void);

/* ---------- globals */

extern s_network_globals network_globals;
extern char g_network_status_filter_name[256];

/* ---------- public code */

#endif // __NETWORK_GLOBALS_H__
