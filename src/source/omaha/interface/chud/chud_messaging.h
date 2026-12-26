#pragma once
#ifndef __CHUD_MESSAGING_H__
#define __CHUD_MESSAGING_H__

/* ---------- headers */

#include "omaha\game\player_rewards\player_commendation_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void chud_messaging_post_commendation_callout(long player_index, long commendation_name, float display_time, e_commendation_progression_level level);
extern void chud_messaging_post_progression_toast(long player_index, long commendation_name, float display_time);

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_MESSAGING_H__

