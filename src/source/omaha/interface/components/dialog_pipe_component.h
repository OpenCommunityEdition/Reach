#pragma once
#ifndef __DIALOG_PIPE_COMPONENT_H__
#define __DIALOG_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"

/* ---------- constants */

/* ---------- definitions */

class c_dialog_result_message;

struct s_cui_dialog_parameters
{
    static unsigned long const k_max_option_count = 4;
    unsigned char m_data_00[0x30];
    long user_data;
    bool (*dialog_result_callback)(c_dialog_result_message const *);
};

class c_cui_dialog_parameters :
    public s_cui_dialog_parameters
{
public:
    c_cui_dialog_parameters(void);
};

struct s_cui_dialog_result
{
    s_cui_dialog_result(void);

    long dialog_name;
    c_cui_input_event selection_event;
    long selection_index;
    long selection_value;
};

class c_cui_dialog_result :
    public s_cui_dialog_result
{
public:
    c_cui_dialog_result(void);
};

class c_cui_dialog_pipe :
    public c_cui_screen_pipe
{
public:
    c_cui_dialog_pipe(void);
    virtual ~c_cui_dialog_pipe(void);
    friend class c_dialog_pipe_client_component;

private:
    c_cui_dialog_parameters m_parameters;
    c_cui_dialog_result m_result;
};

class c_dialog_pipe_component :
    public c_screen_pipe_component
{
public:
    c_dialog_pipe_component(void);
    c_dialog_pipe_component(c_dialog_pipe_component const & other);

    c_cui_dialog_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DIALOG_PIPE_COMPONENT_H__

