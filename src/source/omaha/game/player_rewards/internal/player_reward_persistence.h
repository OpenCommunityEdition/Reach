#pragma once
#ifndef __PLAYER_REWARD_PERSISTENCE_H__
#define __PLAYER_REWARD_PERSISTENCE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_maximum_persistent_commendations = 128,
    k_maximum_persistent_purchases = 256,
    k_maximum_persistent_purchase_orders = 256
};

enum e_purchase_property
{
    _purchase_owned = 0,
    _purchase_forced_visible_and_purchasable = 1,
    _purchase_bypassed = 2,
    _purchase_granted = 3,
    _purchase_banned = 4,
    k_purchase_property_count = 5
};

enum e_player_reward_flag
{
    _player_reward_flag_online_user = 0,
    _player_reward_flag_passed_through_insecure_storage = 1,
    k_player_reward_flag_count = 2
};

enum e_persistent_rewards_state_source
{
    _persistent_rewards_state_source_none = 0,
    _persistent_rewards_state_source_profile = 1,
    _persistent_rewards_state_source_LSP = 2,
    k_persistent_rewards_state_source_count = 3
};

/* ---------- definitions */

struct s_persistent_cookie_state
{
    long cookie_count; // 0x0
    long cookie_award_count; // 0x4
}; // 0x8

struct s_persistent_per_commendation_state
{
    short progress; // 0x0
}; // 0x2

struct s_persistent_commendation_state
{
    s_static_array<s_persistent_per_commendation_state, k_maximum_persistent_commendations> commendation_array; // 0x0
}; // 0x100

struct s_persistent_purchase_state
{
    s_static_array<c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count>, k_maximum_persistent_purchases> purchase_array; // 0x0
}; // 0x100

struct s_persistent_reward_state
{
    s_persistent_cookie_state cookies; // 0x0
    s_persistent_commendation_state commendations; // 0x8
    s_persistent_purchase_state purchases; // 0x108
}; // 0x208

struct s_persistent_reward_state_delta
{
    s_persistent_cookie_state cookies; // 0x0
    s_persistent_commendation_state commendations; // 0x8
    s_persistent_purchase_state purchases; // 0x108
}; // 0x208

struct s_persistent_offline_reward_state
{
    s_persistent_cookie_state cookies; // 0x0
    s_persistent_purchase_state purchases; // 0x8
}; // 0x108

struct s_user_reward_state
{
    s_persistent_reward_state rewards_all_time; // 0x0
    s_persistent_reward_state rewards_today_online; // 0x208
    s_persistent_offline_reward_state rewards_today_offline; // 0x410
    long today_day_index; // 0x518
    c_static_stack<short, k_maximum_persistent_purchase_orders> purchase_orders; // 0x51C
    __int64 last_modification_timestamp; // 0x720
    long timezone_offset_seconds; // 0x728
    c_flags<e_player_reward_flag, unsigned long, k_player_reward_flag_count> flags; // 0x72C
    unsigned short last_game_hopper_identifier; // 0x730
    __int64 last_game_timestamp; // 0x738
    long last_game_set_entry_index; // 0x740
    bool last_game_was_quit; // 0x744
    long jackpot_cookies_awarded; // 0x748
    unsigned long jackpot_hopper_identifier; // 0x74C
    long jackpot_cookies; // 0x750
    __int64 jackpot_expiration_timestamp; // 0x758
}; // 0x760

struct s_pending_lsp_authenticated_user_state
{
    s_user_reward_state user_reward_state; // 0x0
    long bonus_cookies; // 0x760
    bool bonus_is_generic; // 0x764
}; // 0x768

struct s_controller_reward_state
{
    bool controller_signed_in; // 0x0
    c_enum<e_persistent_rewards_state_source, unsigned char, _persistent_rewards_state_source_none, k_persistent_rewards_state_source_count> user_reward_state_source; // 0x1
    s_user_reward_state user_reward_state; // 0x8
    __int64 last_profile_sync_timestamp; // 0x768
    __int64 last_lsp_sync_completed_timestamp; // 0x770
    __int64 last_lsp_sync_modification_timestamp; // 0x778
    bool lsp_sync_completed; // 0x780
    bool notified_offline_cookie_cap_reached; // 0x781
    bool notified_online_cookie_cap_reached; // 0x782
    bool last_lsp_authenticated_reward_state_valid; // 0x783
    s_pending_lsp_authenticated_user_state last_lsp_authenticated_reward_state; // 0x788
    unsigned char cached_purchasable_items_percentage_owned; // 0xEF0
    bool local_box_quit; // 0xEF1
    long last_read_cookie_count; // 0xEF4
    __int64 last_read_canary_timestamp; // 0xEF8
    __int64 last_read_canary1; // 0xF00
    unsigned __int64 last_read_xuid; // 0xF08
    long last_read_canary2; // 0xF10
}; // 0xF18

struct s_profile_user_reward_state
{
    s_persistent_reward_state rewards_all_time; // 0x0
    s_persistent_reward_state rewards_today_online; // 0x208
    s_persistent_offline_reward_state rewards_today_offline; // 0x410
    long today_day_index; // 0x518
    long canary2; // 0x51C
    unsigned __int64 xuid; // 0x520
    unsigned long commendation_definition_checksum; // 0x528
    unsigned long purchase_definition_checksum; // 0x52C
    __int64 canary_timestamp; // 0x530
    __int64 canary1; // 0x538
    c_flags<e_player_reward_flag, unsigned long, k_player_reward_flag_count> flags; // 0x540
}; // 0x548

struct s_reward_persistence_canary_data
{
    unsigned long signature; // 0x0
    long cookie_count; // 0x4
    __int64 timestamp; // 0x8
}; // 0x10

class c_reward_persistence_controller_monitor :
    public c_controller_monitor
{
public:
    virtual bool controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

typedef void (* reward_persistence_jackpot_callback)(e_controller_index controller_index, long cookie_count);

struct s_reward_persistence_globals
{
    bool initialized; // 0x0
    s_static_array<s_controller_reward_state, k_number_of_controllers> controller_reward_states; // 0x8
    c_reward_persistence_controller_monitor controller_monitor; // 0x3C68
    bool sync_with_lsp_requested; // 0x3CD0
    unsigned long commendation_definition_checksum; // 0x3CD4
    unsigned long purchase_definition_checksum; // 0x3CD8
    reward_persistence_jackpot_callback jackpot_callback; // 0x3CDC
}; // 0x3CE0

/* ---------- prototypes */

extern void reward_persistence_initialize(reward_persistence_jackpot_callback jackpot_callback);
extern void reward_persistence_dispose(void);
extern void reward_persistence_update(void);
extern void reward_persistence_game_ended(void);
extern void reward_persistence_sync_with_lsp(void);
extern void reward_persistence_write_to_profile(void);
extern void reward_persistence_notify_network_configuration_changed(void);
extern void reward_persistence_notify_local_box_quit(void);
extern void reward_persistence_set_commendation_definition_checksum(unsigned long checksum);
extern void reward_persistence_set_purchase_definition_checksum(unsigned long checksum);
extern unsigned long reward_persistence_get_commendation_definition_checksum(void);
extern unsigned long reward_persistence_get_purchase_definition_checksum(void);
extern long reward_persistence_add_cookies(e_controller_index controller_index, long number_of_cookies, bool bypass_daily_caps);
extern long reward_persistence_get_cookie_total(e_controller_index controller_index);
extern bool reward_persistence_cookie_purchasable_item_buy(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_cookie_purchasable_item_owned(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_cookie_purchasable_item_force_owned(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_cookie_purchasable_item_forced_visible_and_purchasable(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_cookie_purchasable_item_bypassed(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_cookie_purchasable_item_granted_by_LSP_or_DLC(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_cookie_purchasable_item_granted_by_LSP(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_cookie_purchasable_item_granted_by_DLC(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_cookie_purchasable_item_banned(e_controller_index controller_index, long item_absolute_index);
extern bool reward_persistence_commendation_increment(e_controller_index controller_index, long commendation_absolute_index);
extern long reward_persistence_commendation_get_progress(e_controller_index controller_index, long commendation_absolute_index);
extern bool reward_persistence_controller_has_synced_with_lsp(e_controller_index controller_index);
extern bool reward_persistence_controller_is_online_user(e_controller_index controller_index);
extern void reward_persistence_notify_controller_wants_to_become_online_rewards_player(e_controller_index controller_index);
extern void reward_persistence_extract_current_reward_state(e_controller_index controller_index, s_persistent_reward_state * out_reward_state);
extern unsigned char reward_persistence_get_purchasable_items_percentage_owned(e_controller_index controller_index);
extern void reward_persistence_dump_current_reward_state_hs(void);
extern void reward_persistence_reinitialize_reward_state_from_storage_hs(e_controller_index controller_index);
extern void reward_persistence_commendation_set_progress(e_controller_index controller_index, long commendation_absolute_index, long progress);
extern void reward_persistence_reset_reward_state_hs(e_controller_index controller_index);
extern void reward_persistence_set_purchase_state_hs(e_controller_index controller_index, long item_absolute_index, long purchase_state);
extern void reward_persistence_update_controller(e_controller_index controller_index);
extern void reward_persistence_build_and_start_lsp_sync(e_controller_index controller_index);
extern bool compare_purchases_for_highest_rank_and_cost(void const * a, void const * b, void const * context);
extern long get_total_cost_of_items(e_controller_index controller_index, s_persistent_purchase_state const * purchase_state);
extern void lsp_sync_failing_callback(e_controller_index controller_index, long failing_duration_milliseconds);
extern s_controller_reward_state * controller_reward_state_get_if_ready(e_controller_index controller_index);
extern s_controller_reward_state * controller_reward_state_get(e_controller_index controller_index);
extern s_controller_reward_state * controller_reward_state_try_and_get(e_controller_index controller_index);
extern void persistent_reward_state_add_cookies(s_persistent_cookie_state * cookie_state, long number_of_cookies);
extern void persistent_reward_state_record_purchase(s_persistent_purchase_state * purchase_state, long item_absolute_index);
extern void persistent_reward_state_increment_commendation(s_persistent_reward_state * reward_state, long commendation_absolute_index);
extern void reward_persistence_reward_state_read_from_profile(unsigned __int64 player_xuid, s_controller_reward_state * controller_reward_state, c_player_profile_interface * player_profile);
extern void reward_persistence_record_last_read_canary_state(s_controller_reward_state * controller_reward_state, s_profile_user_reward_state const * profile_reward_state);
extern void reward_persistence_reward_state_write_to_profile(unsigned __int64 player_xuid, s_controller_reward_state * controller_reward_state, c_player_profile_interface * player_profile);
extern __int64 reward_persistence_compute_canary1(__int64 timestamp, long cookie_count);
extern long reward_persistence_compute_canary2(unsigned __int64 player_xuid, long cookie_count);
extern void reward_persistence_update_time_tracking(s_controller_reward_state * controller_reward_state);
extern bool reward_persistence_controller_can_earn_online_rewards(e_controller_index controller_index);
extern long get_days_since_january_1_2000_local_time(void);
extern void reward_persistence_apply_persistent_state_delta(s_persistent_reward_state * out_reward_state, s_persistent_reward_state const * input_reward_state_1, s_persistent_reward_state_delta const * delta);
extern void reward_persistence_subtract_persistent_states(s_persistent_reward_state_delta * out_delta, s_persistent_reward_state const * input_reward_state_1, s_persistent_reward_state const * input_reward_state_2);
extern c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> * get_purchase_property_flags(s_persistent_purchase_state * purchase_state, long item_absolute_index);
extern c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * get_purchase_property_flags_const(s_persistent_purchase_state const * purchase_state, long item_absolute_index);
extern c_flags_no_init<e_purchase_property, unsigned char, k_purchase_property_count> const * get_purchase_property_flags_for_controller_const(e_controller_index controller_index, long item_absolute_index);
extern void reward_persistence_verify_definition_checksums_are_valid(void);
extern void reward_persistence_set_reward_state_from_LSP(e_controller_index controller_index, s_pending_lsp_authenticated_user_state const * lsp_authenticated_user_state);
extern bool purchasable_item_owned_through_dlc(e_controller_index controller_index, long item_absolute_index);
extern bool purchasable_item_owned_through_waypoint(e_controller_index controller_index, long item_absolute_index);
extern void update_cached_purchasable_items_percentage_owned(e_controller_index controller_index);
extern void reward_persistence_controller_sanitize_owned_purchases(e_controller_index controller_index);

/* ---------- globals */

extern char const * persistent_reward_state_source_strings[];
extern bool g_player_reward_disable_cookie_daily_caps;
extern bool g_player_reward_disable_lsp_syncs;
extern bool g_rewards_disable_automatic_purchase_sanitization;
extern s_reward_persistence_globals g_reward_persistence_globals;

/* ---------- public code */

#endif // __PLAYER_REWARD_PERSISTENCE_H__
