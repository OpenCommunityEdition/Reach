#ifndef __USER_INTERFACE_ERROR_MANAGER_H__
#define __USER_INTERFACE_ERROR_MANAGER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum
{
    _string_id_matchmaking_search_timed_out = 0x40039,
    _string_id_matchmaking_aborted_networking_difficulties = 0x4003A,
    _string_id_party_leader_idle_controller = 0x40062,
    _string_id_toast_file_download_started = 0x40084,
    _string_id_toast_file_download_paused = 0x40085,
    _string_id_toast_file_upload_started = 0x4008E,
    _string_id_toast_file_upload_paused = 0x4008F,
    _string_id_toast_file_upload_resumed = 0x40090,
    _string_id_toast_matchmaking_problem_migration = 0x40099,
    _string_id_toast_restarting_search = 0x4009C,
    _string_id_toast_restarting_search_match_quality = 0x4009D,
    _string_id_toast_active_roster_incoming_queued_join = 0x400BB,
    _string_id_toast_active_roster_incoming_join_failed = 0x400BC,
    _string_id_toast_active_roster_incoming_join_cancelled = 0x400BD,
    _string_id_toast_active_roster_incoming_join_failed_privacy = 0x400BE,
    _string_id_toast_active_roster_queued_join_failed = 0x400BF,
    _string_id_toast_too_many_file_transfers = 0x400D0,
    _string_id_toast_matchmaking_bad_nat = 0x400A2
};

/* ---------- definitions */

enum e_controller_index;

class c_gui_queued_error;
struct s_cui_alert_parameters;

class c_gui_queued_error
{
public:
    bool get_resolved(void) const;
    long get_error_name(void) const;
    wchar_t const * get_custom_message(void) const;
    e_controller_index get_controller_index(void) const;
};

class c_gui_error_manager
{
public:
    void initialize(void);
    void dispose(void);
    void initialize_for_new_map(void);
    void dispose_from_old_map(void);
    void update(unsigned long current_milliseconds);
    bool post_toast(long toast_name);
    bool post_toast_with_custom_message(long toast_name, wchar_t const * title, wchar_t const * message);
    bool post_controller_toast(long alert_name, e_controller_index controller_index);
    bool post_controller_toast_with_custom_message(long toast_name, e_controller_index controller_index, wchar_t const * custom_message, wchar_t const * custom_title);
    c_gui_queued_error const * get_error(e_controller_index controller_index, long alert_name, wchar_t const * custom_message) const;
    void clear_error(long alert_name, e_controller_index controller_index);
    bool post_error(long error_name, e_controller_index controller_index, bool a3);
    bool post_error_with_custom_message(long error_name, wchar_t const * custom_message, e_controller_index controller_index, bool force);
    void clear_all_errors(void);
    c_gui_queued_error const * get_error(e_controller_index controller_index, s_cui_alert_parameters const * alert_parameters) const;
    void clear_error_with_custom_message(long alert_name, e_controller_index controller_index, wchar_t const * custom_message);
    bool any_error_active_for_controller(e_controller_index controller_index);
};

/* ---------- prototypes */

extern c_gui_error_manager * user_interface_error_manager_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_ERROR_MANAGER_H__

