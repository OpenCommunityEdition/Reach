#pragma once
#ifndef __USER_INTERFACE_MESSAGES_H__
#define __USER_INTERFACE_MESSAGES_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_ui_message_type;
enum e_window_index;

enum e_gui_dialog_choice
{
    _gui_dialog_choice_first = 0
    , _gui_dialog_choice_second = 1
};

/* ---------- definitions */

class c_message
{
public:
    virtual ~c_message(void);
    virtual void initialize(void);
    virtual void update(void);
    e_ui_message_type get_type(void) const;
    e_controller_index get_controller(void) const;

private:
    long m_creation_time;
    e_ui_message_type m_type;
    long m_screen_name;
    e_controller_index m_controller;
    e_window_index m_window;
};

class c_dialog_result_message : public c_message
{
public:
    virtual ~c_dialog_result_message(void);
    long get_dialog_name(void) const;
    e_gui_dialog_choice get_dialog_result(void) const;

private:
    e_gui_dialog_choice m_dialog_result;
    long m_dialog_name;
};

/* ---------- prototypes */

extern bool user_interface_messaging_get_next_message(long screen_name, e_controller_index controller_index, e_window_index window_index, c_message const ** message);

/* ---------- globals */

/* ---------- public code */

inline long c_dialog_result_message::get_dialog_name(void) const
{
    return m_dialog_name;
}

#endif // __USER_INTERFACE_MESSAGES_H__

