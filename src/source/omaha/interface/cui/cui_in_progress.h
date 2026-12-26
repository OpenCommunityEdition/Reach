#pragma once
#ifndef __CUI_IN_PROGRESS_H__
#define __CUI_IN_PROGRESS_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

/* ---------- definitions */

enum e_controller_index;
class c_cui_update_context;

class c_cui_in_progress_reference :
    public c_cui_screen_reference
{
public:
    c_cui_in_progress_reference(void);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern bool cui_in_progress_reference_create(c_cui_in_progress_reference * reference, c_cui_update_context * context, e_controller_index controller_index, long title, long message);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_IN_PROGRESS_H__

