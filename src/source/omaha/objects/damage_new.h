#pragma once
#ifndef __DAMAGE_NEW_H__
#define __DAMAGE_NEW_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

enum e_game_skulls;

/* ---------- prototypes */

extern void damage_notify_skull_change(c_flags<e_game_skulls, unsigned long, 17> const & active_skulls);

/* ---------- globals */

/* ---------- public code */

#endif // __DAMAGE_NEW_H__

