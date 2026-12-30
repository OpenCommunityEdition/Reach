#pragma once
#ifndef __WAYPOINT_PROFILE_MANAGER_H__
#define __WAYPOINT_PROFILE_MANAGER_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_waypoint_profile_unlock_flags
{
    k_waypoint_profile_unlock_flags_count = 16
};

/* ---------- definitions */

struct s_waypoint_controller_data
{
    c_flags<e_waypoint_profile_unlock_flags, unsigned short, k_waypoint_profile_unlock_flags_count> unlock_flags; // 0x0
}; // 0x2

/* ---------- prototypes */

extern bool waypoint_profile_manager_get_controller_data(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index, s_waypoint_controller_data * out_controller_data);

/* ---------- globals */

/* ---------- public code */

#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\interface\c_controller.h"

enum e_waypoint_manager_controller_flags
{
    _waypoint_manager_controller_data_pending_read_bit = 0,
    _waypoint_manager_controller_data_valid_bit = 1,
    k_waypoint_manager_controller_flags_count = 2
};

enum
{
    k_waypoint_profile_result_buffer_size = 2048
};

struct s_waypoint_manager_internal_controller_data
{
    c_flags<e_waypoint_manager_controller_flags, unsigned char, k_waypoint_manager_controller_flags_count> flags;
    s_waypoint_controller_data data;
};

class c_waypoint_profile_read_overlapped_task : public c_overlapped_task
{
public:
    c_waypoint_profile_read_overlapped_task(char const * file, long line);
    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);

    void initialize(e_controller_index controller_index, unsigned __int64 controller_xuid);
    e_controller_index get_controller_index(void) const;
    unsigned __int64 get_controller_xuid(void) const;
    unsigned char const * get_results(void) const;

private:
    e_controller_index m_controller_index; // 0x18
    unsigned __int64 m_controller_xuid; // 0x20
    unsigned char m_result_buffer[k_waypoint_profile_result_buffer_size]; // 0x28
    unsigned long m_result_buffer_size; // 0x828
};

class c_waypoint_profile_controller_monitor : public c_controller_monitor
{
public:
    virtual bool controller_should_be_monitored(
        e_controller_index controller_index,
        c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

struct s_waypoint_manager_globals
{
    s_static_array<s_waypoint_manager_internal_controller_data, k_number_of_controllers> controllers;
    c_waypoint_profile_controller_monitor controller_monitor;
    c_waypoint_profile_read_overlapped_task * read_task;
    bool initialized;
};

extern void waypoint_profile_manager_initialize(void);
extern void waypoint_profile_manager_update(void);
extern void waypoint_profile_manager_dispose(void);
extern void waypoint_profile_manager_set_unlock_flag(e_controller_index controller_index, long flag_index, bool value);
extern void waypoint_profile_manager_initialize_controller(
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
extern void waypoint_profile_manager_update_read_task(void);

#endif // __WAYPOINT_PROFILE_MANAGER_H__

