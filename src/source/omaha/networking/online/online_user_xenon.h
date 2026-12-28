#pragma once
#ifndef __ONLINE_USER_XENON_H__
#define __ONLINE_USER_XENON_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_controller_index;

enum e_online_user_flags
{
    _online_user_signed_in_to_live_bit = 0,
    k_online_user_flag_count = 18
};

/* ---------- definitions */

template<long k_maximum_count>
class c_static_wchar_string;

/* ---------- prototypes */

extern c_flags<e_online_user_flags, unsigned long, k_online_user_flag_count> online_user_get_flags(e_controller_index controller_index);
extern bool online_user_is_friend(e_controller_index controller_index, unsigned __int64 xuid);

extern void online_user_initialize(void);
extern void online_user_dispose(void);
extern void online_user_update(void);
extern bool online_user_is_signed_in_to_live(e_controller_index controller_index);
extern bool online_user_is_signed_in_to_live_immediate(e_controller_index controller_index);
extern bool online_user_get_content_created_by_xuid_allowed(e_controller_index controller_index, unsigned __int64 xuid);
extern bool online_user_get_gamertag(e_controller_index controller_index, c_static_wchar_string<16> * out_gamertag);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_USER_XENON_H__
