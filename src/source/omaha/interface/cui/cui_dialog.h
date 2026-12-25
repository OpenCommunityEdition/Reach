#ifndef __CUI_DIALOG_H__
#define __CUI_DIALOG_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_screen_parameters.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_manager;

struct s_cui_dialog_parameters
{
    unsigned char m_data[0x30];
};

class c_cui_dialog_parameters : public s_cui_dialog_parameters
{
public:
    c_cui_dialog_parameters(void);
};

class c_cui_dialog_reference
{
public:
    c_cui_dialog_reference(void);
    ~c_cui_dialog_reference(void);
    bool create(c_cui_screen_manager * screen_manager, s_cui_screen_parameters const * screen_parameters, s_cui_dialog_parameters const * dialog_parameters);

private:
    unsigned long m_data[4];
};

/* ---------- prototypes */

extern bool cui_dialog_parameters_load(long tag_index, s_cui_dialog_parameters * out_parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_DIALOG_H__
