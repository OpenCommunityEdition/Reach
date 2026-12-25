#pragma once
#ifndef __CHALLENGE_TOAST_SCREEN_H__
#define __CHALLENGE_TOAST_SCREEN_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_challenge_set;

/* ---------- definitions */

/* ---------- prototypes */

extern void user_interface_handle_challenge_progress(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set, long current_progress, long required_progress);
extern void user_interface_handle_challenge_completion(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set, long required_progress, long cookie_reward);
extern void user_interface_handle_challenge_disqualification(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set);
extern void user_interface_handle_new_challenges(e_challenge_set challenge_set, bool challenges_already_received);

/* ---------- globals */

/* ---------- public code */

#endif // __CHALLENGE_TOAST_SCREEN_H__

