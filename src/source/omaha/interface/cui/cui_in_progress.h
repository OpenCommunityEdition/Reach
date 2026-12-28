#pragma once
#ifndef __CUI_IN_PROGRESS_H__
#define __CUI_IN_PROGRESS_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

enum
{
    k_cui_in_progress_string_length = 256,
    k_cui_in_progress_screen_name = 0x000200C6,
    k_cui_in_progress_pipe_name = 0x00100099
};

/* ---------- definitions */

enum e_controller_index;
class c_cui_update_context;
struct s_cui_screen_parameters;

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
    c_cui_in_progress_parameters(void);
    c_cui_in_progress_parameters(long title, long message);
    c_cui_in_progress_parameters(s_cui_in_progress_parameters const & parameters)
        : s_cui_in_progress_parameters(parameters)
    {
    }
};

class c_cui_in_progress_pipe :
    public c_cui_screen_pipe
{
    friend class c_in_progress_data_component;

public:
    c_cui_in_progress_pipe(void);
    c_cui_in_progress_pipe(s_cui_in_progress_parameters const & parameters)
        : c_cui_screen_pipe()
        , m_parameters(parameters)
    {
    }

private:
    c_cui_in_progress_parameters m_parameters;
};

class c_cui_in_progress_reference :
    public c_cui_screen_reference
{
public:
    c_cui_in_progress_reference(void);
    c_cui_in_progress_reference(c_cui_in_progress_reference const & other);
    bool create_by_tag_index(
        c_cui_screen_manager * screen_manager,
        long tag_index,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_in_progress_parameters const * in_progress_parameters);
    bool create_by_name(
        c_cui_screen_manager * screen_manager,
        long screen_name,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_in_progress_parameters const * in_progress_parameters);
    bool create(
        c_cui_screen_manager * screen_manager,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_in_progress_parameters const * in_progress_parameters);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern void cui_in_progress_parameters_set_defaults(s_cui_in_progress_parameters * parameters);
extern bool cui_in_progress_reference_create(c_cui_in_progress_reference * reference, c_cui_screen_manager * screen_manager, e_window_index window_index, e_controller_index controller_index, s_cui_in_progress_parameters const * parameters);
extern bool cui_in_progress_reference_create(c_cui_in_progress_reference * reference, c_cui_screen_manager * screen_manager, e_window_index window_index, e_controller_index controller_index, long screen_name, s_cui_in_progress_parameters const * parameters);
extern bool cui_in_progress_reference_create(c_cui_in_progress_reference * reference, c_cui_update_context * context, e_controller_index controller_index, long title, long message);
extern bool cui_in_progress_reference_create(c_cui_in_progress_reference * reference, c_cui_update_context * context, e_controller_index controller_index, s_cui_in_progress_parameters const * parameters);

/* ---------- globals */

/* ---------- public code */

inline c_cui_in_progress_reference::c_cui_in_progress_reference(c_cui_in_progress_reference const & other)
    : c_cui_screen_reference(other)
{
}

#endif // __CUI_IN_PROGRESS_H__

