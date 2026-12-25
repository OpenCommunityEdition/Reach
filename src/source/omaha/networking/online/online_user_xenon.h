#pragma once
#ifndef __ONLINE_USER_XENON_H__
#define __ONLINE_USER_XENON_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void online_user_initialize(void);
extern void online_user_dispose(void);
extern void online_user_update(void);
extern bool online_user_is_signed_in_to_live(e_controller_index controller_index);
extern bool online_user_is_signed_in_to_live_immediate(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_USER_XENON_H__

