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

class c_cui_screen_manager;
struct s_cui_screen_parameters;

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

class c_cui_challenge_toast_parameters : public s_cui_challenge_toast_parameters
{
public:
    c_cui_challenge_toast_parameters(void);
    c_cui_challenge_toast_parameters(s_cui_challenge_toast_parameters const & parameters);
};

class c_cui_challenge_toast_pipe : public c_cui_screen_pipe
{
    friend class c_challenge_toast_data_component;

public:
    c_cui_challenge_toast_pipe(void);
    c_cui_challenge_toast_pipe(s_cui_challenge_toast_parameters const & parameters);

private:
    c_cui_challenge_toast_parameters m_parameters;
};

class c_cui_challenge_toast_screen_reference :
    public c_cui_screen_reference
{
public:
    bool create_by_tag_index(
        c_cui_screen_manager * manager,
        long tag_index,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_challenge_toast_parameters const * challenge_toast_parameters);
    bool create_by_name(
        c_cui_screen_manager * manager,
        long name,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_challenge_toast_parameters const * challenge_toast_parameters);
    bool create(
        c_cui_screen_manager * manager,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_challenge_toast_parameters const * challenge_toast_parameters);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern void cui_challenge_toast_parameters_set_defaults(s_cui_challenge_toast_parameters * parameters);
extern bool cui_challenge_toast_reference_create(c_cui_challenge_toast_screen_reference * reference, e_controller_index controller_index, s_cui_challenge_toast_parameters const * parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_CHALLENGE_TOAST_H__
