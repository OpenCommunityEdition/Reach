#pragma once
#ifndef __PLAYER_REWARD_PERSISTENCE_LSP_H__
#define __PLAYER_REWARD_PERSISTENCE_LSP_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

enum e_lsp_download_completed_result
{
    _lsp_download_completed_result_succeeded = 0,
    _lsp_download_completed_result_failed = 1,
    k_lsp_download_completed_result_count = 2
};

/* ---------- definitions */

#pragma pack(push, 1)

struct s_lsp_upload_reward_state
{
    s_persistent_reward_state rewards_all_time; // 0x0
    s_persistent_reward_state rewards_today_online; // 0x208
    s_persistent_offline_reward_state rewards_today_offline; // 0x410
    c_static_stack<short, k_maximum_persistent_purchase_orders> purchase_orders; // 0x518
    long today_day_index; // 0x71C
    long timezone_offset_seconds; // 0x720
    unsigned long commendation_definition_checksum; // 0x724
    unsigned long purchase_definition_checksum; // 0x728
    __int64 last_modification_timestamp; // 0x72C
    bool passed_through_insecure_storage; // 0x734
    c_static_string<16> player_name; // 0x735
    unsigned short last_game_hopper_identifier; // 0x745
    __int64 last_game_timestamp; // 0x747
    long last_game_set_entry_index; // 0x74F
    bool last_game_was_quit; // 0x753
    long jackpot_cookies_awarded; // 0x754
    long last_read_cookie_count; // 0x758
    __int64 last_read_canary_timestamp; // 0x75C
    __int64 last_read_canary1; // 0x764
    unsigned __int64 last_read_xuid; // 0x76C
    long last_read_canary2; // 0x774
}; // 0x778

struct s_lsp_download_reward_state
{
    s_persistent_reward_state rewards_all_time; // 0x0
    unsigned short jackpot_hopper_identifier; // 0x208
    long jackpot_cookies; // 0x20A
    __int64 jackpot_expiration_timestamp; // 0x20E
    long bonus_cookies; // 0x216
    bool bonus_is_generic; // 0x21A
}; // 0x21B

#pragma pack(pop)

typedef void (* reward_persistence_lsp_sync_completed_callback)(
    c_enum<e_lsp_download_completed_result, unsigned char, _lsp_download_completed_result_succeeded, k_lsp_download_completed_result_count> result,
    e_controller_index controller_index,
    s_lsp_upload_reward_state const * uploaded_state,
    s_lsp_download_reward_state const * downloaded_state);
typedef void (* reward_persistence_lsp_sync_failing_callback)(e_controller_index controller_index, long failing_duration_milliseconds);

/* ---------- prototypes */

extern void reward_persistence_lsp_initialize(void);
extern void reward_persistence_lsp_dispose(void);
extern void reward_persistence_lsp_update(void);
extern void reward_persistence_lsp_start_sync(e_controller_index controller_index, s_lsp_upload_reward_state const * upload_state);
extern void reward_persistence_lsp_set_callbacks(reward_persistence_lsp_sync_completed_callback sync_completed_callback, reward_persistence_lsp_sync_failing_callback sync_failing_callback);
extern void reward_persistence_lsp_reset_controller_state_for_sign_in_change(e_controller_index controller_index);

extern void lsp_sync_completed_callback(
    c_enum<e_lsp_download_completed_result, unsigned char, _lsp_download_completed_result_succeeded, k_lsp_download_completed_result_count> result,
    e_controller_index controller_index,
    s_lsp_upload_reward_state const * uploaded_state,
    s_lsp_download_reward_state const * downloaded_state);

/* ---------- globals */

enum e_reward_lsp_sync_stage
{
    _reward_lsp_sync_stage_none = 0,
    _reward_lsp_sync_stage_begin_transfer = 1,
    _reward_lsp_sync_stage_waiting_for_response = 2,
    _reward_lsp_sync_stage_waiting_to_retry = 3,
    k_reward_lsp_sync_stage_count = 4
};

enum
{
    k_upload_blf_buffer_size = 2137
};

#pragma pack(push, 1)

struct s_reward_persistence_upload_to_lsp_blf_chunk
{
    enum
    {
        k_chunk_type = 'rpul',
        k_version_major = 3,
        k_version_minor = 1
    };

    s_reward_persistence_upload_to_lsp_blf_chunk(void);

    s_blf_header header; // 0x0
    s_lsp_upload_reward_state upload_reward_state; // 0xC
}; // 0x784

struct s_blf_chunk_local_address
{
    enum
    {
        k_chunk_type = 'loca',
        k_version_major = 1,
        k_version_minor = 1
    };

    s_blf_chunk_local_address(void);

    s_blf_header header; // 0x0
    s_transport_secure_address address; // 0xC
}; // 0x30

#pragma pack(pop)

class c_controller_retry_state
{
public:
    void reset(void);
    void notify_start_attempt(void);
    void notify_success(void);
    void notify_failure(void);
    float get_current_timeout_seconds(void) const;
    float get_retry_wait_duration_seconds(void) const;
    long get_failure_duration_milliseconds(void) const;

private:
    static float const k_lsp_failure_retry_seconds_min;
    static float const k_lsp_failure_retry_seconds_max;
    static float const k_lsp_failure_retry_seconds_growth_multiplier_on_failure;

    float m_retry_wait_duration_seconds; // 0x0
    long m_failure_count; // 0x4
    unsigned long m_first_attempt_timestamp; // 0x8
}; // 0xC

struct s_reward_lsp_sync_state
{
    c_enum<e_reward_lsp_sync_stage, char, _reward_lsp_sync_stage_none, k_reward_lsp_sync_stage_count> stage; // 0x0000
    unsigned char m_reserved_0001[7];
    __int64 transfer_start_time; // 0x0008
    unsigned char upload_blf_buffer[k_upload_blf_buffer_size]; // 0x0010
    unsigned char m_reserved_0869[3];
    long upload_blf_size; // 0x086C
    unsigned char m_reserved_0870[1244];
    c_http_stored_buffer_downloader<k_upload_blf_buffer_size> downloader; // 0x0D4C
    __int64 retry_start_time; // 0x1C38
}; // 0x1C40

struct s_reward_persistence_lsp_globals
{
    bool initialized; // 0x0000
    c_flags<e_controller_index, unsigned char, k_number_of_controllers> reward_state_sync_in_progress_mask; // 0x0001
    unsigned char m_reserved_0002[6];
    s_static_array<s_reward_lsp_sync_state, k_number_of_controllers> controller_sync_states; // 0x0008
    s_static_array<c_controller_retry_state, k_number_of_controllers> controller_retry_states; // 0x7108
    reward_persistence_lsp_sync_completed_callback sync_completed_callback; // 0x7138
    reward_persistence_lsp_sync_failing_callback sync_failing_callback; // 0x713C
}; // 0x7140

/* ---------- public code */

#endif // __PLAYER_REWARD_PERSISTENCE_LSP_H__
