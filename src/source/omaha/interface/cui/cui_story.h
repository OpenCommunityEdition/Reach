#pragma once
#ifndef __CUI_STORY_H__
#define __CUI_STORY_H__

/* ---------- headers */

#include "omaha\interface\components\story_components.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_manager;

class c_cui_story_pipe : public c_cui_screen_pipe
{
public:
    c_cui_story_pipe(void);
    c_cui_story_pipe(c_cui_story_parameters const & parameters);

    terminal_definition const * get_terminal_definition(void) const;

private:
    c_cui_story_parameters m_parameters;
};

class c_cui_story_reference : public c_cui_screen_reference
{
public:
    c_cui_story_reference(void)
    {
    }

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);

public:
    bool create_by_tag_index(c_cui_screen_manager * screen_manager, long screen_tag_index, s_cui_screen_parameters const * screen_parameters, c_cui_story_parameters const & story_parameters);
    bool create_by_name(c_cui_screen_manager * screen_manager, long screen_name, s_cui_screen_parameters const * screen_parameters, c_cui_story_parameters const & story_parameters);
    bool create(c_cui_screen_manager * screen_manager, s_cui_screen_parameters const * screen_parameters, c_cui_story_parameters const & story_parameters);
};

/* ---------- prototypes */

bool cui_story_reference_create(
    c_cui_story_reference * reference,
    c_cui_screen_manager * screen_manager,
    e_window_index window_index,
    e_controller_index controller_index,
    c_cui_story_parameters const & story_parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_STORY_H__

