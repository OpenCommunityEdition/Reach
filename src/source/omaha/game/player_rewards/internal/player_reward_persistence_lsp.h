#pragma once
#ifndef __PLAYER_REWARD_PERSISTENCE_LSP_H__
#define __PLAYER_REWARD_PERSISTENCE_LSP_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"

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

/* ---------- public code */

#endif // __PLAYER_REWARD_PERSISTENCE_LSP_H__
