#pragma once
#ifndef __NETWORK_LSP_PRESENCE_H__
#define __NETWORK_LSP_PRESENCE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\game\player_configuration.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_gui_game_mode;

enum e_network_lsp_presence_flags
{
    _network_lsp_presence_flag_in_progress = 0,
    _network_lsp_presence_flag_has_desired_heartbeat = 1,
    _network_lsp_presence_flag_last_heartbeat_failed = 2,
    k_network_lsp_presence_flags_count = 3,
};

enum e_network_lsp_heartbeat_response_queued_join_result
{
    _network_lsp_heartbeat_response_queued_join_result_none = 0,
    k_network_lsp_heartbeat_response_queued_join_result_count = 5,
};

/* ---------- definitions */

struct s_network_lsp_heartbeat_player_data
{
    s_network_lsp_heartbeat_player_data(void);

    unsigned __int64 xuid; // 0x00
    c_flags_no_init<e_player_configuration_from_client_flags, unsigned short, k_player_configuration_from_client_flag_count> client_flags; // 0x08
    c_flags_no_init<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> bungienet_user_flags; // 0x0A
    c_enum<e_player_grade, char, -1, 21> player_grade; // 0x0C
    c_enum<e_player_sub_grade, char, -1, 5> player_sub_grade; // 0x0D
    short appearance_data_size; // 0x0E
    s_static_array<unsigned char, 40> appearance_data; // 0x10
}; // 0x38

#pragma pack(push, 1)
struct s_network_lsp_heartbeat_session_player_data
{
    unsigned __int64 xuid; // 0x00
    unsigned char team_index; // 0x08
}; // 0x09

struct s_network_lsp_heartbeat_session_data
{
    s_network_lsp_heartbeat_session_data(void);

    c_enum<e_gui_game_mode, char, -1, 7> ui_game_mode; // 0x00
    c_enum<e_session_game_mode, unsigned char, 0, 5> session_game_mode; // 0x01
    unsigned short hopper_identifier; // 0x02
    s_network_session_privacy_mode privacy_mode; // 0x04
    bool in_matchmaking; // 0x08
    unsigned char maximum_player_count; // 0x09
    unsigned char player_count; // 0x0A
    bool incoming_join_failed; // 0x0B
    unsigned char reserved_0C; // 0x0C
    s_static_array<s_network_lsp_heartbeat_session_player_data, 16> players; // 0x0D
    long session_status_value; // 0x9D
    unsigned char reserved_A1[24]; // 0xA1
    unsigned __int64 queued_join_xuid; // 0xB9
    s_transport_secure_identifier queued_join_session_id; // 0xC1
}; // 0xC9 (201)

struct s_network_lsp_heartbeat_data
{
    s_network_lsp_heartbeat_data(void);

    bool is_host; // 0x00
    unsigned char local_player_count; // 0x01
    s_static_array<s_network_lsp_heartbeat_player_data, 4> local_players; // 0x02
    unsigned __int64 host_machine_id; // 0xE2
    s_transport_secure_identifier session_id; // 0xEA
    s_network_lsp_heartbeat_session_data session_data; // 0xF2
}; // 0x1BB (443)

struct s_lsp_presence_heartbeat_blf_chunk
{
    enum
    {
        k_chunk_type = 'phbt',
        k_version_major = 5,
        k_version_minor = 1,
    };

    s_lsp_presence_heartbeat_blf_chunk(void);

    s_blf_header header; // 0x00
    s_network_lsp_heartbeat_data heartbeat_data; // 0x0C
}; // 0x1C7 (455)

struct s_lsp_presence_heartbeat_blffile
{
    s_lsp_presence_heartbeat_blffile(void);

    s_blf_chunk_start_of_file start_of_file; // 0x00
    s_lsp_presence_heartbeat_blf_chunk heartbeat_chunk; // 0x30
    s_blf_chunk_end_of_file end_of_file; // 0x1F7
}; // 0x208 (520)

struct s_network_lsp_heartbeat_response_data
{
    s_network_lsp_heartbeat_response_data(void);

    bool machine_file_requires_download; // 0x00
    c_flags<long, unsigned char, 4> user_file_requires_download; // 0x01
    long expected_player_count; // 0x02
    s_static_array<unsigned __int64, 16> expected_players; // 0x06
    unsigned __int64 queued_join_session_token; // 0x86
    long queued_join_response_value; // 0x8E
    c_enum<e_network_lsp_heartbeat_response_queued_join_result, unsigned char, 0, k_network_lsp_heartbeat_response_queued_join_result_count> queued_join_result; // 0x92
}; // 0x93 (147)

struct s_lsp_presence_heartbeat_response_blf_chunk
{
    enum
    {
        k_chunk_type = 'phbr',
        k_version_major = 2,
        k_version_minor = 1,
    };

    s_lsp_presence_heartbeat_response_blf_chunk(void);

    s_blf_header header; // 0x00
    s_network_lsp_heartbeat_response_data response_data; // 0x0C
}; // 0x9F (159)

struct s_lsp_presence_heartbeat_response_blffile
{
    s_lsp_presence_heartbeat_response_blffile(void);

    s_blf_chunk_start_of_file start_of_file; // 0x00
    s_lsp_presence_heartbeat_response_blf_chunk response_chunk; // 0x30
    s_blf_chunk_end_of_file end_of_file; // 0xCF
}; // 0xE0 (224)

struct s_lsp_presence_player_query_data
{
    long query_version; // 0x00
    long request_count; // 0x04
    s_static_array<unsigned __int64, 16> requests; // 0x08
}; // 0x88 (136)

struct s_lsp_presence_query_blf_chunk
{
    enum
    {
        k_chunk_type = 'preq',
        k_version_major = 3,
        k_version_minor = 1,
    };

    s_lsp_presence_query_blf_chunk(void);

    s_blf_header header; // 0x00
    s_lsp_presence_player_query_data query_data; // 0x0C
}; // 0x94 (148)
#pragma pack(pop)

struct s_lsp_presence_player_query_response_data
{
    enum
    {
        k_chunk_type = 'pplr',
        k_version_major = 5,
    };

    s_lsp_presence_player_query_response_data(void);

    long result_count; // 0x00
    unsigned char data[4240]; // 0x04
}; // 0x1094 (4244)

#pragma pack(push, 1)
struct s_lsp_presence_player_query_response_blf_chunk
{
    s_blf_header header; // 0x00
    s_lsp_presence_player_query_response_data response_data; // 0x0C
};
#pragma pack(pop)

class c_network_lsp_presence_query
{
public:
    enum e_query_type
    {
        _presence_query_type_none = 0,
        _presence_query_type_players = 1,
        _presence_query_type_2 = 2,
    };

    enum e_presence_query_flags
    {
        _presence_query_flag_busy = 0,
        k_presence_query_flags_count = 1,
    };

    c_network_lsp_presence_query(void);

    e_download_status update(void);
    bool query_players(long player_count, unsigned __int64 const * player_xuids);
    void reset_query(void);
    bool is_busy(void) const;
    bool get_results_players(s_lsp_presence_player_query_response_data * out_results);

private:
    c_http_stored_buffer_downloader<sizeof(s_lsp_presence_player_query_response_data)> m_downloader; // 0x0000
    s_lsp_presence_query_blf_chunk m_query; // 0x1724 (5924)
    e_query_type m_query_type; // 0x17B8 (6072)
    c_flags<e_presence_query_flags, unsigned char, k_presence_query_flags_count> m_flags; // 0x17BC (6076)
};

struct s_network_lsp_presence_globals
{
    c_flags<e_network_lsp_presence_flags, unsigned char, k_network_lsp_presence_flags_count> flags; // 0x0000
    c_http_stored_buffer_downloader<1024> downloader; // 0x0004
    s_lsp_presence_heartbeat_blf_chunk desired_heartbeat; // 0x0A94
    s_lsp_presence_heartbeat_blf_chunk pending_heartbeat; // 0x0C5B
    s_lsp_presence_heartbeat_blf_chunk active_heartbeat; // 0x0E22
    unsigned char reserved_FE9[3]; // 0x0FE9
    unsigned long last_heartbeat_change_time; // 0x0FEC
    unsigned long last_heartbeat_success_time; // 0x0FF0
    unsigned long last_heartbeat_failure_time; // 0x0FF4
    s_lsp_presence_heartbeat_response_blf_chunk last_response; // 0x0FF8
}; // 0x1098

/* ---------- prototypes */

extern bool network_lsp_presence_initialize(void);
extern void network_lsp_presence_dispose(void);
extern void network_lsp_presence_update(void);

extern bool network_lsp_presence_last_hearteat_failed(void);
extern bool network_lsp_presence_hearteat_in_progress(void);
extern void network_lsp_presence_write_blfs_to_file(bool write_to_file);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_LSP_PRESENCE_H__

