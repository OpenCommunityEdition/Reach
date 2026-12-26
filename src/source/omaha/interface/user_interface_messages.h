#pragma once
#ifndef __USER_INTERFACE_MESSAGES_H__
#define __USER_INTERFACE_MESSAGES_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_gui_dialog_choice
{
    _gui_dialog_choice_first = 0
};

/* ---------- definitions */

class c_message
{
public:
    e_controller_index get_controller(void) const;
};

class c_dialog_result_message : public c_message
{
public:
    e_gui_dialog_choice get_dialog_result(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_MESSAGES_H__

