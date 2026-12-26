#pragma once
#ifndef __CHALLENGE_TOAST_SCREEN_H__
#define __CHALLENGE_TOAST_SCREEN_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

#include "omaha\interface\cui\cui_challenge_toast.h"
#include "omaha\interface\cui\cui_vector.h"

/* ---------- constants */

enum e_challenge_set;

enum e_window_index;

/* ---------- definitions */

class c_user_interface_challenge_toast_queue
{
public:
    void initialize(void);
    void update(void);
    void dispose(void);
    void suppress_challenge_toasts(bool suppress);
    void add_challenge_toast_to_queue(s_cui_challenge_toast_parameters const * parameters);

private:
    bool is_window_available(e_window_index window_index) const;
    long recover_challenge_name(long category_index, long challenge_index) const;

    static unsigned int const k_challenge_toast_queue_size = 8;
    c_cui_static_vector<s_cui_challenge_toast_parameters, k_challenge_toast_queue_size> m_queue;
    bool m_suppress_challenge_toasts;
};

/* ---------- prototypes */

extern void user_interface_handle_challenge_progress(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set, long current_progress, long required_progress);
extern void user_interface_handle_challenge_completion(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set, long required_progress, long cookie_reward);
extern void user_interface_handle_challenge_disqualification(e_controller_index controller_index, long category_index, long challenge_index, e_challenge_set challenge_set);
extern void user_interface_handle_new_challenges(e_challenge_set challenge_set, bool challenges_already_received);

extern void user_interface_challenge_toast_queue_initialize(void);
extern void user_interface_challenge_toast_queue_initialize_for_new_map(void);
extern void user_interface_challenge_toast_queue_dispose(void);
extern void user_interface_challenge_toast_queue_dispose_from_old_map(void);
extern void user_interface_challenge_toast_queue_update(void);
extern void user_interface_challenge_toast_queue_suppress_challenge_toasts(bool suppress);

/* ---------- globals */

/* ---------- public code */

#endif // __CHALLENGE_TOAST_SCREEN_H__

