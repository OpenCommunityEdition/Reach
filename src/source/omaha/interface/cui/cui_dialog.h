#ifndef __CUI_DIALOG_H__
#define __CUI_DIALOG_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

/* ---------- definitions */

class c_dialog_result_message;
class c_cui_screen_manager;
struct s_cui_screen_parameters;

struct s_cui_dialog_parameters
{
    unsigned char m_data_00[0x30];
    long user_data;
    bool (*dialog_result_callback)(c_dialog_result_message const *);
};

class c_cui_dialog_parameters : public s_cui_dialog_parameters
{
public:
    c_cui_dialog_parameters(void);
};

class c_cui_dialog_reference : public c_cui_screen_reference
{
public:
    c_cui_dialog_reference(void);
    bool create(c_cui_screen_manager * screen_manager, s_cui_screen_parameters const * screen_parameters, s_cui_dialog_parameters const * dialog_parameters);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern bool cui_dialog_parameters_load(long dialog_id, s_cui_dialog_parameters * out_parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_DIALOG_H__

