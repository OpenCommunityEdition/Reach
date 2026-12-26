#pragma once
#ifndef __CUI_CHALLENGE_TOAST_H__
#define __CUI_CHALLENGE_TOAST_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

enum e_challenge_set;

enum e_cui_challenge_toast_type
{
    _cui_challenge_toast_progress = 0,
    _cui_challenge_toast_completion,
    _cui_challenge_toast_disqualification
};

/* ---------- definitions */

struct s_cui_challenge_toast_parameters
{
    e_controller_index controller_index;
    e_cui_challenge_toast_type type;
    e_challenge_set challenge_set;
    long challenge_name;
    long current_progress;
    long required_progress;
    long cookie_reward;
    long category_index;
    long challenge_index;
};

class c_cui_challenge_toast_screen_reference :
    public c_cui_screen_reference
{
private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern bool cui_challenge_toast_reference_create(c_cui_challenge_toast_screen_reference * reference, e_controller_index controller_index, s_cui_challenge_toast_parameters const * parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_CHALLENGE_TOAST_H__

