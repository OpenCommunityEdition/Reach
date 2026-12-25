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

class c_cui_story_reference : public c_cui_screen_reference
{
public:
    c_cui_story_reference(void)
    {
    }

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);

public:
    bool create(c_cui_screen_manager * screen_manager, s_cui_screen_parameters const * screen_parameters, c_cui_story_parameters const & story_parameters);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_STORY_H__

