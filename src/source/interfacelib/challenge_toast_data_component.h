#pragma once
#ifndef __CHALLENGE_TOAST_DATA_COMPONENT_H__
#define __CHALLENGE_TOAST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\challenges\challenge_definition_iterator.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_challenge_toast_pipe;

class c_challenge_toast_data_component :
    public c_screen_pipe_client_component
{
public:
    c_challenge_toast_data_component(void);
    c_challenge_toast_data_component(c_challenge_toast_data_component const & other);

    c_cui_challenge_toast_pipe * get_pipe(void) const;
    bool get_is_daily_challenge(void) const;
    bool get_is_weekly_challenge(void) const;
    c_cui_string_id get_challenge_name(void) const;
    long get_current_progress(void) const;
    long get_required_progress(void) const;
    long get_cookie_reward(void) const;
    c_enum<e_challenge_category, char, _challenge_category_bounties, k_challenge_category_count> get_challenge_category(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHALLENGE_TOAST_DATA_COMPONENT_H__

