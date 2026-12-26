#pragma once
#ifndef __CHUD_MESSAGING_H__
#define __CHUD_MESSAGING_H__

/* ---------- headers */

#include "omaha\game\player_rewards\player_commendation_definitions.h"

/* ---------- constants */

enum e_chud_message_context
{
    _chud_message_context_self = 0,
    _chud_message_context_friendly = 1,
    _chud_message_context_enemy = 2,
    _chud_message_context_neutral = 3,
    k_chud_message_context_count = 4
};

/* ---------- definitions */

/* ---------- prototypes */

extern void chud_messaging_post_commendation_callout(long player_index, long commendation_name, float display_time, e_commendation_progression_level level);
extern void chud_messaging_post_progression_toast(long player_index, long commendation_name, float display_time);
extern void chud_messaging_post_medal(long player_index, long medal_name);
extern void chud_messaging_post(long player_index, wchar_t const * message, e_chud_message_context context);
extern void chud_messaging_post_primary(long player_index, wchar_t const * message, long duration_in_ticks, e_chud_message_context context);

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_MESSAGING_H__

