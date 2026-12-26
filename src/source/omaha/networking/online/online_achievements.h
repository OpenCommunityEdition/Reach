#pragma once
#ifndef __ONLINE_ACHIEVEMENTS_H__
#define __ONLINE_ACHIEVEMENTS_H__

/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_controller_achievement_failure_reason
{
    k_controller_achievement_failure_none = -1,
    _controller_achievement_failure_achievements_disabled = 0,
    _controller_achievement_failure_profile_not_in_use = 1,
    _controller_achievement_failure_profile_temporary = 2,
    _controller_achievement_failure_controller_is_guest = 3,
    _controller_achievement_failure_disallowed_by_conditions = 4,
    _controller_achievement_failure_already_has_achievement = 5,
    k_controller_achievement_failure_count = 6
};

enum e_achievement
{
    k_achievement_none = -1,
    _first_achievement = 0,
    _achievement_complete_all_daily_challenges = 35,
    _achievement_commendation_silver = 38,
    _achievement_complete_weekly_challenge = 39,
    _achievement_dlc1 = 49,
    _achievement_dlc4 = 52,
    _achievement_dlc7 = 55,
    k_achievement_count = 79
};

/* ---------- definitions */

class c_achievements_enumerate_overlapped_task :
    public c_overlapped_task
{
public:
    c_achievements_enumerate_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);
    virtual void success(unsigned long return_result);
    virtual void failure(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    virtual void complete(void);

    void initialize(e_controller_index controller_index);

private:
    e_controller_index m_controller_index;
    HANDLE m_enumeration_handle;
    XACHIEVEMENT_DETAILS * m_achievements;
    long m_achievement_count;
};

class c_achievement_write_overlapped_task :
    public c_overlapped_task
{
public:
    c_achievement_write_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);
    virtual void complete(void);

    void initialize(e_controller_index controller_index, c_big_flags_typed_no_init<long, 256> const * achievement_flags);

private:
    e_controller_index m_controller_index;
    c_big_flags_typed_no_init<long, 256> m_achievement_flags;
    XUSER_ACHIEVEMENT * m_achievement_storage;
};

class c_achievement_controller_monitor :
    public c_controller_monitor
{
public:
    c_achievement_controller_monitor(void);
    virtual bool controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

struct s_achievement_controller
{
    bool needs_enumeration;
    c_big_flags_typed_no_init<long, 256> pending_achievement_writes;
};

struct s_achievement_globals
{
    c_achievements_enumerate_overlapped_task * enumeration_task;
    unsigned __int64 enumeration_xuid;
    c_achievement_write_overlapped_task * achievement_write_task;
    float achievement_wait_for_cinematics_finished_timer;
    c_achievement_controller_monitor controller_monitor;
    s_static_array<s_achievement_controller, k_number_of_controllers> controllers;
};

/* ---------- prototypes */

extern void achievements_initialize(void);
extern void achievements_dispose(void);
extern void achievements_update(float world_seconds_elapsed);
extern bool controller_has_achievement(e_controller_index controller_index, e_achievement achievement);
extern bool controller_has_achievement_by_name(e_controller_index controller_index, long achievement_name);
extern bool controller_has_achievement_by_name_no_warn(e_controller_index controller_index, long achievement_name);
extern char const * controller_failure_reason_get_string_const(e_controller_achievement_failure_reason reason);
extern void controller_grant_achievement(e_controller_index controller_index, e_achievement achievement);
extern e_controller_achievement_failure_reason controller_get_achievement_failure_reason(e_controller_index controller_index, e_achievement achievement, bool check_already_has, bool check_conditions);
extern void controller_grant_achievement_lsp_no_condition_check(e_controller_index controller_index, e_achievement achievement);
extern void controller_grant_achievement_by_name(e_controller_index controller_index, long achievement_name);
extern void scripting_grant_achievement_to_all_players_by_name(long achievement_name);
extern e_achievement get_e_achievement_from_online_achievement_id(unsigned long online_achievement_id);
extern unsigned long get_online_achievement_id_from_e_achievement(e_achievement achievement);
extern e_achievement operator++(e_achievement & value, int);

/* ---------- globals */

extern char const * k_controller_achievement_failure_text[k_controller_achievement_failure_count];

/* ---------- public code */

#endif // __ONLINE_ACHIEVEMENTS_H__

