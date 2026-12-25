#pragma once
#ifndef __CHALLENGES_H__
#define __CHALLENGES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\game\challenges\challenge_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

enum e_challenge_set
{
    _challenge_set_daily = 0,
    _challenge_set_weekly = 1,
    k_challenge_set_count = 2
};

enum e_progression_failure_reason
{
    _failed_success = 0,
    _failed_already_complete = 1,
    _failed_wrong_game_type = 2,
    _failed_wrong_level = 3,
    _failed_wrong_skulls = 4,
    _failed_too_many_deaths = 5,
    _failed_too_long_to_beat_level = 6,
    _failed_score_cannot_be_achieved = 7,
    _failed_score_not_yet_achieved = 8,
    _failed_completed_sets_not_yet_achieved = 9,
    k_progression_failure_reason_count = 10
};

enum e_player_challenge_state_flags
{
    _player_challenge_state_valid_bit = 0,
    k_player_challenge_state_flags_count = 1
};

enum
{
    k_maximum_active_challenges_per_set = 10,
    k_maximum_player_state_daily_challenges = 5,
    k_maximum_player_state_weekly_challenges = 2,
    k_player_state_daily_count_bits = 3,
    k_player_state_weekly_count_bits = 1
};

/* ---------- definitions */

class c_bitstream;

inline e_challenge_set operator++(e_challenge_set & challenge_set, int)
{
    e_challenge_set previous_challenge_set = challenge_set;
    challenge_set = static_cast<e_challenge_set>(challenge_set + 1);
    return previous_challenge_set;
}

typedef c_enum<e_challenge_set, char, _challenge_set_daily, k_challenge_set_count> c_challenge_set;

struct s_player_challenge_state
{
    c_flags<e_player_challenge_state_flags, unsigned char, k_player_challenge_state_flags_count> flags; // 0x0
    long daily_completed_count; // 0x4
    long daily_count; // 0x8
    long weekly_completed_count; // 0xC
    long weekly_count; // 0x10
}; // 0x14

struct s_active_challenge
{
    c_challenge_set challenge_set; // 0x0
    s_challenge_category_definition const * category_definition; // 0x4
    s_challenge_definition const * definition; // 0x8
}; // 0xC

#pragma pack(push, 1)
struct s_challenge_state_definition
{
    unsigned char category_index; // 0x0
    unsigned char challenge_index; // 0x1
    short cookie_reward; // 0x2
    long required_progress_count; // 0x4
    long minimum_score; // 0x8
    long maximum_level_completion_seconds; // 0xC
    unsigned long skulls; // 0x10
    long maximum_player_death_count; // 0x14
    long progress_tracking_interval; // 0x18
}; // 0x1C

struct s_challenge_state_chunk
{
    enum
    {
        k_chunk_type = 'dcha',
        k_version_major = 3
    };

    s_blf_header header; // 0x0
    long daily_set_id; // 0xC
    long weekly_set_id; // 0x10
    __int64 next_daily_delivery_time; // 0x14
    __int64 next_weekly_delivery_time; // 0x1C
    unsigned char daily_challenge_count; // 0x24
    unsigned char weekly_challenge_count; // 0x25
    s_static_array<s_challenge_state_definition, k_maximum_active_challenges_per_set> daily_challenges; // 0x26
    s_static_array<s_challenge_state_definition, k_maximum_active_challenges_per_set> weekly_challenges; // 0x13E
}; // 0x256

struct s_challenge_progress
{
    long progress; // 0x0
}; // 0x4

struct s_challenge_progress_chunk
{
    enum
    {
        k_chunk_type = 'chpr',
        k_version_major = 2,
        k_version_minor = 1
    };

    s_challenge_progress_chunk(void)
    {
        header.setup(k_chunk_type, sizeof(s_challenge_progress_chunk), k_version_major, k_version_minor);
    }

    s_blf_header header; // 0x0
    long daily_set_id; // 0xC
    long weekly_set_id; // 0x10
    s_static_array<s_challenge_progress, k_maximum_active_challenges_per_set> daily_progress; // 0x14
    s_static_array<s_challenge_progress, k_maximum_active_challenges_per_set> weekly_progress; // 0x3C
}; // 0x64
#pragma pack(pop)

struct s_active_challenge_controller_state
{
    long progress; // 0x0
    bool can_be_progressed_this_game; // 0x4
}; // 0x8

class c_active_challenge
{
public:
    s_challenge_definition const * get_challenge_definition(void) const;
    void set_challenge_state_definition(s_challenge_state_definition const * state_definition);
    s_challenge_category_definition const * try_and_get_challenge_category_definition(void) const;
    bool can_be_progressed_this_game(e_controller_index controller_index, e_progression_failure_reason * out_failure_reason) const;
    bool can_be_progressed_now(e_controller_index controller_index, e_progression_failure_reason * out_failure_reason) const;
    bool is_complete(e_controller_index controller_index) const;
    long get_current_progress(e_controller_index controller_index) const;
    void handle_completion(e_controller_index controller_index) const;
    long get_lsp_challenge_progress(e_controller_index controller_index) const;
    void initialize_for_new_map(void);

    long m_category_index; // 0x0
    long m_challenge_index; // 0x4
    e_challenge_set m_challenge_set; // 0x8
    s_active_challenge_controller_state m_controller_states[k_number_of_controllers]; // 0xC

private:
    void refresh_challenge_definition(void);

    s_challenge_definition m_definition; // 0x2C
    bool m_has_state_definition; // 0x7C
    s_challenge_state_definition m_state_definition; // 0x7D
}; // 0x9C

struct s_active_challenge_set
{
    long set_id; // 0x0
    __int64 next_delivery_time; // 0x8
    c_static_stack<c_active_challenge, k_maximum_active_challenges_per_set> challenges; // 0x10
}; // 0x630

class c_active_challenge_set_iterator
{
public:
    c_active_challenge_set_iterator(c_challenge_set challenge_set);
    bool next(void);
    bool get(s_active_challenge * out_active_challenge) const;

    c_challenge_set m_challenge_set; // 0x0
    unsigned char m_challenge_index; // 0x1
}; // 0x2

class c_active_challenge_iterator
{
public:
    c_active_challenge_iterator(void);
    bool next(void);
    bool get(s_active_challenge * out_active_challenge) const;
    e_challenge_set get_challenge_set(void) const;

protected:
    c_active_challenge_set_iterator m_set_iterator; // 0x0
}; // 0x2

class c_active_challenge_iterator_internal :
    public c_active_challenge_iterator
{
public:
    c_active_challenge_iterator_internal(void);
    c_active_challenge * get_active_challenge(void) const;
    bool next_active_challenge_by_name(long challenge_name);
    c_challenge_set get_challenge_set(void) const;
}; // 0x2

class c_challenge_controller_monitor :
    public c_controller_monitor
{
public:
    c_challenge_controller_monitor(void);

    virtual bool controller_should_be_monitored(
        e_controller_index controller_index,
        c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);

    bool is_signed_in(e_controller_index controller_index);

private:
    s_static_array<bool, k_number_of_controllers> m_signed_in; // 0x68
}; // 0x70

struct s_challenge_globals
{
    c_flags<e_controller_index, unsigned char, k_number_of_controllers> user_files_received; // 0x0
    s_static_array<s_active_challenge_set, k_challenge_set_count> active_challenge_sets; // 0x8
    bool challenges_received; // 0xC68
    bool new_challenges_pending; // 0xC69
    c_challenge_controller_monitor controller_monitor; // 0xC70
    c_flags<e_controller_index, unsigned char, k_number_of_controllers> controller_progress_pending; // 0xCE0
    s_static_array<s_challenge_progress_chunk, k_number_of_controllers> controller_progress; // 0xCE1
    bool lsp_synchronization_disabled; // 0xE71
}; // 0xE78

/* ---------- prototypes */

extern void challenges_initialize(void);
extern void challenges_update(void);
extern void challenges_dispose(void);
extern void challenges_initialize_for_new_map(void);
extern void challenges_dispose_from_old_map(void);
extern void challenges_notify_user_file_received(e_controller_index controller_index);
extern bool challenge_progress(e_controller_index controller_index, long challenge_name);
extern bool challenge_can_be_progressed_this_game(e_controller_index controller_index, long challenge_name);
extern bool challenge_can_be_progressed_now(e_controller_index controller_index, long challenge_name);
extern long challenge_get_current_progress(e_controller_index controller_index, long challenge_name);
extern long challenge_get_required_progress(long challenge_name);
extern bool challenge_is_complete(e_controller_index controller_index, long challenge_name);
extern bool controller_has_valid_challenge_state(e_controller_index controller_index);
extern void challenge_handle_progress_flag(e_controller_index controller_index, e_challenge_progress_flag progress_flag);
extern void challenge_handle_progress_flag_warn_on_failure(e_controller_index controller_index, e_challenge_progress_flag progress_flag);
extern void challenges_notify_game_completed(void);
extern __int64 challenge_get_next_delivery_time(c_challenge_set challenge_set);
extern bool challenges_are_current(void);
extern void challenge_get_player_state(e_controller_index controller_index, s_player_challenge_state * out_state);
extern void challenge_player_state_encode(c_bitstream * packet, s_player_challenge_state const * state);
extern void challenge_player_state_decode(c_bitstream * packet, s_player_challenge_state * out_state);
extern void challenges_inject_challenge_state(e_controller_index controller_index, s_challenge_state_chunk const * challenge_state);
extern void challenges_inject_controller_progress(e_controller_index controller_index, s_challenge_progress_chunk const * challenge_progress);
extern bool challenges_get_controller_progress_chunk(e_controller_index controller_index, s_challenge_progress_chunk * out_challenge_progress);
extern long challenges_get_set_id(e_challenge_set challenge_set);
extern bool challenges_would_like_any_new_challenges(void);

extern void challenges_enable_lsp_synchronization_hs(bool enable);
extern void challenges_clear_hs(void);
extern void challenges_activate_challenge_hs(long challenge_set_index, long category_index, long challenge_index);
extern void challenges_list_active_challenges_for_controller_hs(e_controller_index controller_index);
extern void challenge_advance_for_controller_hs(e_controller_index controller_index, long challenge_name, bool force);
extern void challenge_complete_for_controller_hs(e_controller_index controller_index, long challenge_name, bool force);
extern void challenge_advance_for_controller_by_indices_hs(e_controller_index controller_index, long category_index, long challenge_index, bool force);
extern void challenge_complete_for_controller_by_indices_hs(e_controller_index controller_index, long category_index, long challenge_index, bool force);

extern s_challenge_globals * challenge_globals_get(void);
extern bool challenge_test_required_game_type(s_challenge_definition const * definition);
extern bool challenge_test_required_level(s_challenge_definition const * definition);
extern bool challenge_test_required_skulls(s_challenge_definition const * definition);
extern bool challenge_test_required_minimum_score(s_challenge_definition const * definition, e_controller_index controller_index);
extern bool challenge_test_required_minimum_score_possible(s_challenge_definition const * definition, e_controller_index controller_index);
extern bool challenge_test_required_maximum_player_deaths(s_challenge_definition const * definition, e_controller_index controller_index);
extern bool challenge_test_required_maximum_level_seconds(s_challenge_definition const * definition, e_controller_index controller_index);
extern bool challenge_test_minimum_sets_completed(s_challenge_definition const * definition);
extern void challenges_update_disqualification(void);
extern void challenges_reset_disqualification(void);
extern bool challenges_would_like_new_challenges(e_challenge_set challenge_set);
extern void challenge_clear_controller_state(e_controller_index controller_index);
extern bool challenge_controller_signed_in(e_controller_index controller_index);
extern void challenges_inject_controller_progress_internal(e_controller_index controller_index, s_challenge_progress_chunk const * challenge_progress);
extern c_active_challenge * find_first_active_challenge(long challenge_name);
extern void challenge_handle_progress_flag_internal(e_controller_index controller_index, e_challenge_progress_flag progress_flag, bool warn_on_failure);
extern bool challenge_progress_with_warn_option(e_controller_index controller_index, long challenge_name, bool warn_on_failure);
extern bool challenge_progress_internal(e_controller_index controller_index, long challenge_name, bool warn_on_failure, bool force);
extern char const * get_failure_reason_string(e_progression_failure_reason failure_reason);

/* ---------- globals */

extern char const * k_failure_reason_strings[k_progression_failure_reason_count];

/* ---------- public code */

#endif // __CHALLENGES_H__
