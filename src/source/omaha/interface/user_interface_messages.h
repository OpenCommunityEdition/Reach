#pragma once
#ifndef __USER_INTERFACE_MESSAGES_H__
#define __USER_INTERFACE_MESSAGES_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface_window_manager.h"

/* ---------- constants */

enum e_ui_message_type
{
    _ui_message_type_controller_input = 1,
    _ui_message_type_load_screen = 3,
    _ui_message_type_dialog_result = 6
};

enum e_event_type
{
    _event_type_button_down = 1,
    _event_type_button_up = 3,
    _event_type_controller_button = 13
};

enum e_controller_component
{
    _controller_component_start = 0,
    _controller_component_a = 1,
    _controller_component_x = 12
};

/* ---------- definitions */

struct s_event_record
{
    e_event_type type;
    e_controller_index controller;
    e_controller_component component;
    short value;
};

class c_message
{
public:
    e_ui_message_type get_type(void) const;
    long get_game_time_at_creation(void) const
    {
        return m_game_time_at_creation;
    }
    long get_screen_name(void) const;
    e_window_index get_window(void) const;
    e_controller_index get_controller(void) const;

protected:
    unsigned long m_vtable_slot;
    long m_game_time_at_creation;
};

class c_controller_input_message : public c_message
{
public:
    c_controller_input_message(long screen_name, e_controller_index controller, e_window_index window, e_event_type event_type, e_controller_component component, long event_value);
    e_event_type get_event_type(void) const;
    e_controller_component get_component(void) const;
    long get_event_value(void) const
    {
        return m_event_value;
    }

private:
    unsigned char m_base_data[0x18];
    long m_event_value;
    unsigned long m_extra;
};

class c_load_screen_message : public c_message
{
public:
    bool get_try_load_cui_screen(void) const
    {
        return m_try_load_cui_screen;
    }

private:
    unsigned char m_load_data[0x30];
    bool m_try_load_cui_screen;
};

class c_dialog_result_message : public c_message
{
};

/* ---------- prototypes */

extern bool user_interface_message_queue_is_empty(void);
extern bool user_interface_messaging_get_next_message(long screen_name, e_controller_index controller_index, e_window_index window_index, c_message const ** out_message);
extern void user_interface_messaging_post(c_message const * message);
extern void user_interface_messaging_pop(c_message const * message);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_MESSAGES_H__
