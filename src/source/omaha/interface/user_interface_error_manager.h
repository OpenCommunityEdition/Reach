#ifndef __USER_INTERFACE_ERROR_MANAGER_H__
#define __USER_INTERFACE_ERROR_MANAGER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum
{
    _string_id_toast_matchmaking_bad_nat = 0x400A2
};

/* ---------- definitions */

class c_gui_error_manager
{
public:
    bool post_toast(long toast_name);
};

/* ---------- prototypes */

extern c_gui_error_manager * user_interface_error_manager_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_ERROR_MANAGER_H__

