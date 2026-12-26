#pragma once
#ifndef __CUI_IN_PROGRESS_H__
#define __CUI_IN_PROGRESS_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

/* ---------- definitions */

enum e_controller_index;
class c_cui_update_context;

enum e_window_index;

struct s_cui_in_progress_parameters
{
    long title;
    long message;
    wchar_t title_text[256];
    wchar_t message_text[256];
};

class c_cui_in_progress_parameters :
    public s_cui_in_progress_parameters
{
public:
    c_cui_in_progress_parameters(long title, long message);
};

class c_cui_in_progress_reference :
    public c_cui_screen_reference
{
public:
    c_cui_in_progress_reference(void);
    c_cui_in_progress_reference(c_cui_in_progress_reference const & other);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern bool cui_in_progress_reference_create(c_cui_in_progress_reference * reference, c_cui_screen_manager * screen_manager, e_window_index window_index, e_controller_index controller_index, s_cui_in_progress_parameters const * parameters);
extern bool cui_in_progress_reference_create(c_cui_in_progress_reference * reference, c_cui_update_context * context, e_controller_index controller_index, long title, long message);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_IN_PROGRESS_H__

