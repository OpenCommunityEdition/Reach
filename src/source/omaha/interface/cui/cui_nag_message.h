#pragma once
#ifndef __CUI_NAG_MESSAGE_H__
#define __CUI_NAG_MESSAGE_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_screen_pipe.h"
#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

enum
{
    k_cui_nag_message_pipe_type = 0x001000C8,
    k_cui_nag_message_screen_name = 0x00020649,
};

/* ---------- definitions */

class c_cui_screen_manager;
class c_cui_update_context;
struct s_cui_screen_parameters;

struct s_cui_nag_message_parameters
{
    wchar_t header[48];
    wchar_t subheader[48];
    wchar_t option_a[48];
    wchar_t option_b[48];
    wchar_t message[1024];
    long unknown_980;
    long unknown_984;
    __int64 unknown_988;
    bool unknown_990;
};

class c_cui_nag_message_parameters : public s_cui_nag_message_parameters
{
public:
    c_cui_nag_message_parameters(void);
    c_cui_nag_message_parameters(s_cui_nag_message_parameters const & parameters);
};

class c_cui_nag_message_pipe : public c_cui_screen_pipe
{
public:
    c_cui_nag_message_pipe(void);
    c_cui_nag_message_pipe(s_cui_nag_message_parameters const & parameters);

private:
    friend class c_nag_message_data_component;
    c_cui_nag_message_parameters m_parameters;
};

class c_cui_nag_message_screen_reference : public c_cui_screen_reference
{
public:
    bool create_by_tag_index(
        c_cui_screen_manager * screen_manager,
        long tag_index,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_nag_message_parameters const * nag_message_parameters);
    bool create_by_name(
        c_cui_screen_manager * screen_manager,
        long screen_name,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_nag_message_parameters const * nag_message_parameters);
    bool create(
        c_cui_screen_manager * screen_manager,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_nag_message_parameters const * nag_message_parameters);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * pipe_parameters);
};

/* ---------- prototypes */

void cui_nag_message_parameters_set_defaults(s_cui_nag_message_parameters * parameters);
bool cui_nag_message_reference_create(
    c_cui_nag_message_screen_reference * reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_cui_nag_message_parameters const * nag_message_parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_NAG_MESSAGE_H__

