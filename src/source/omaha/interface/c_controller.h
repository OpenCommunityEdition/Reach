#pragma once
#ifndef __C_CONTROLLER_H__
#define __C_CONTROLLER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_xinput.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_controller_state_flags
{
    _controller_state_flag_unsigned_in_user = 2,
    _controller_state_flag_user_nag_message_viewed = 5,
    _controller_state_flag_storage_device_selection_performed = 3,
    _controller_state_flag_always_show_device_selector_ui = 4,
    k_controller_state_flag_count = 21
};

enum e_controller_monitor_flags
{
    _controller_monitor_signed_in_to_live_bit = 0,
    _controller_monitor_flag_1_bit = 1,
    _controller_monitor_guest_bit = 2,
    k_controller_monitor_flags_count = 3,
};

/* ---------- definitions */

enum e_window_index;
struct s_player_identifier;
enum e_achievement;
class c_achievements_enumerate_overlapped_task;
class c_achievement_write_overlapped_task;

struct s_controller_tab_state
{
    unsigned long tab_timer;
    unsigned long initial_run_tab_timer;
    int16_point2d last_tab;
};

class c_controller_interface
{
    friend class c_achievements_enumerate_overlapped_task;
    friend class c_achievement_write_overlapped_task;

public:
    bool in_use(void) const;
    e_controller_index get_controller_index(void) const;
    bool is_zombie(void) const;
    unsigned __int64 get_hash_bits(long bit_count);
    e_output_user_index get_output_user_index(void) const;
    e_output_user_index get_or_create_output_user_index(void);
    void set_as_unsigned_in_user(bool unsigned_in);
    void set_output_user_index(e_output_user_index output_user_index, bool force);
    void reset_output_user_index(void);
    bool is_silver_or_gold_live(void) const;
    bool is_unsigned_in_user(void) const;
    bool is_attached(void) const;
    bool is_allowed_communications(bool * friends_only) const;
    void set_storage_device_selection_performed(bool performed);
    bool get_user_nag_message_viewed(void) const
    {
        return reinterpret_cast<c_flags<e_controller_state_flags, unsigned long, k_controller_state_flag_count> const *>(m_data)->test(_controller_state_flag_user_nag_message_viewed);
    }
    void set_user_nag_message_viewed(bool viewed)
    {
        reinterpret_cast<c_flags<e_controller_state_flags, unsigned long, k_controller_state_flag_count> *>(m_data)->set(_controller_state_flag_user_nag_message_viewed, viewed);
    }
    bool get_storage_device_selection_performed(void) const
    {
        return reinterpret_cast<c_flags<e_controller_state_flags, unsigned long, k_controller_state_flag_count> const *>(m_data)->test(_controller_state_flag_storage_device_selection_performed);
    }
    bool get_always_show_device_selector_ui(void) const
    {
        return reinterpret_cast<c_flags<e_controller_state_flags, unsigned long, k_controller_state_flag_count> const *>(m_data)->test(_controller_state_flag_always_show_device_selector_ui);
    }
    bool is_allowed_online_multiplayer_gaming(void) const;
    bool is_signed_in_to_live(void) const;
    bool is_signed_in_to_machine(void) const;
    bool is_gold_live(void) const;
    bool is_guest(void) const;
    unsigned __int64 const get_player_xuid(void) const;
    wchar_t const * get_display_name(void) const;
    s_player_identifier const * get_player_identifier(s_player_identifier * out_identifier) const;
    c_player_profile_interface * try_and_get_player_profile_interface_writable(void);
    c_player_profile_interface * get_player_profile_interface_writable(void);
    c_player_profile_interface const * get_player_profile_interface(void) const;
    bool player_profile_interface_has_valid_contents(void) const;
    bool storage_device_valid(void);
    bool controller_has_achievement(e_achievement achievement) const;

    unsigned long get_tab_timer(e_gamepad_stick stick);
    void set_tab_timer(e_gamepad_stick stick, unsigned long timer);
    unsigned long get_initial_run_tab_timer(e_gamepad_stick stick);
    void set_initial_run_tab_timer(e_gamepad_stick stick, unsigned long timer);
    int16_point2d get_last_tab(e_gamepad_stick stick);
    void set_last_tab(e_gamepad_stick stick, int16_point2d last_tab);

protected:
    void controller_reset_achievements(void);
    void controller_grant_achievement(e_achievement achievement);

private:
    unsigned char m_data[0xB68];
    s_controller_tab_state m_tab_states[NUMBER_OF_GAMEPAD_STICKS];
};

class c_controller_monitor
{
public:
    enum e_controller_change_notification_flags
    {
        _controller_being_monitored_bit = 0,
        k_controller_change_notification_flags_count = 1,
    };

    struct s_controller_monitor_controller
    {
        c_flags<e_controller_change_notification_flags, unsigned char, k_controller_change_notification_flags_count> flags;
        unsigned __int64 xuid;
        unsigned long monitor_start_time;
    };

    c_controller_monitor(void);

    virtual bool controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags) = 0;
    virtual void handle_controller_sign_in(e_controller_index controller_index) = 0;
    virtual void handle_controller_sign_out(e_controller_index controller_index) = 0;

    bool controller_being_monitored(e_controller_index controller_index) const;
    unsigned __int64 controller_get_xuid(e_controller_index controller_index) const;
    unsigned long controller_get_monitored_time_milliseconds(e_controller_index controller_index) const;
    void notify_controller_sign_in(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    void notify_controller_sign_out(e_controller_index controller_index);
    void notify_controller_state_changed(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);

private:
    void controller_start_monitor(e_controller_index controller_index);
    void controller_stop_monitor(e_controller_index controller_index);

    s_static_array<s_controller_monitor_controller, k_number_of_controllers> m_controllers;
};

/* ---------- prototypes */

extern void controllers_initialize(void);
extern void controllers_dispose(void);
extern void controllers_update(unsigned long now);
extern void controller_activate_as_unsigned_in_user(e_controller_index controller_index, bool activate);
extern void debug_set_look_sensitivity(e_controller_index controller_index, short look_sensitivity);
extern bool get_debug_temporary_user_controllers_always_attached(void);
extern e_controller_index controller_get_first_non_guest_signed_in_controller(void);
extern e_controller_index controller_get_first_signed_in_controller(void);
extern e_controller_index controller_get_first_signed_in_controller_with_real_profile(void);

extern c_controller_interface * controller_get(e_controller_index controller_index);
extern e_controller_index controller_index_from_output_user_index(e_output_user_index user_index);
extern e_window_index controller_get_game_render_window(e_controller_index controller_index);
extern e_controller_index get_controller_index_from_xuid(unsigned __int64 player_xuid);
extern bool controller_change_notification_register(c_controller_monitor * controller_monitor);
extern bool controller_change_notification_unregister(c_controller_monitor * controller_monitor);

/* ---------- globals */

/* ---------- public code */

#endif // __C_CONTROLLER_H__
