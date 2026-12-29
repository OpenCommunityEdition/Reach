#pragma once
#ifndef __USER_INTERFACE_MESSAGES_H__
#define __USER_INTERFACE_MESSAGES_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_ui_message_type;
enum e_ui_message_type
{
    _ui_message_type_controller_input = 1,
    _ui_message_type_xenon = 2,
    _ui_message_type_load_screen = 3,
    _ui_message_type_dialog_result = 6
};
enum e_window_index;
enum e_event_type;
enum e_controller_component;

enum e_gui_dialog_choice
{
    _gui_dialog_choice_first = 0
    , _gui_dialog_choice_second = 1
};

enum e_screen_transition_type
{
    _screen_transition_type_none = 0,
    _screen_transition_type_normal = 1,
};

/* ---------- definitions */

class c_gui_screen_widget;

class c_message
{
public:
    c_message(e_ui_message_type type, long screen_name, e_controller_index controller, e_window_index window);
    virtual ~c_message(void);
    virtual void initialize(void);
    virtual void update(void);
    e_ui_message_type get_type(void) const;
    e_controller_index get_controller(void) const;
    long get_game_time_at_creation(void) const;
    long get_screen_name(void) const;
    e_window_index get_window(void) const;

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
    c_dialog_result_message(long screen_name, e_controller_index controller_index, e_window_index window_index, long dialog_name, e_gui_dialog_choice dialog_result);
    long get_dialog_name(void) const;
    e_gui_dialog_choice get_dialog_result(void) const;

private:
    e_gui_dialog_choice m_dialog_result;
    long m_dialog_name;
    long m_dispose_on_success_screen_index;
};

class c_load_screen_message : public c_message
{
public:
    c_load_screen_message(long screen_name, e_controller_index controller_index, e_window_index window_index, long layer);
    virtual void apply_initial_state(c_gui_screen_widget * screen) const;
    bool get_try_load_cui_screen(void) const;
    void set_transition_type(e_screen_transition_type transition_type)
    {
        m_transition_type = transition_type;
    }

    void set_focus_on_load_by_name(long list_name, long item_name, long item_value)
    {
        *reinterpret_cast<long *>(m_reserved_1C + 4) = list_name;
        *reinterpret_cast<long *>(m_reserved_1C + 12) = item_name;
        *reinterpret_cast<long *>(m_reserved_1C + 16) = item_value;
    }

private:
    e_screen_transition_type m_transition_type;
    unsigned char m_reserved_1C[0x20];
};

enum e_gamepad_button;

class c_controller_input_message : public c_message
{
public:
    bool button_pressed(e_gamepad_button button) const;
    e_event_type get_event_type(void) const { return m_event_type; }
    e_controller_component get_component(void) const { return m_component; }
    c_controller_input_message(long screen_name, e_controller_index controller, e_window_index window, e_event_type event_type, e_controller_component component, long event_value);
    long get_event_value(void) const;

private:
    e_event_type m_event_type;
    e_controller_component m_component;
    long m_event_value;
    unsigned long m_extra;
};

class c_xenon_message : public c_message
{
public:
    enum e_xenon_message_type
    {
        _xenon_message_type_signin_changed = 3,
        _xenon_message_type_profile_setting_changed = 4,
        _xenon_message_type_input_devices_changed = 5,
    };

    c_xenon_message(e_controller_index controller, e_xenon_message_type type, long event_value);
    e_xenon_message_type get_xenon_message_type(void) const;
    long get_event_value(void) const;

private:
    e_xenon_message_type m_xenon_message_type;
    long m_event_value;
};

class c_message_globals
{
public:
    struct s_message_queue_node
    {
        s_message_queue_node * m_next;
        s_message_queue_node * m_previous;
        c_message const * m_message;
    };

    c_message_globals(void);
    ~c_message_globals(void);
    void initialize(void);
    void dispose(void);
    void initialize_for_new_map(void);
    void dispose_from_old_map(void);
    void empty_queue(void);
    c_message const * dequeue_node(s_message_queue_node * node, bool remove_from_queue);
    bool can_read(void) const;
    void queue(c_message const * message);
    bool can_write(void) const;
    void get_next_message(long screen_name, e_controller_index controller_index, e_window_index window_index, c_message const ** message_reference);
    static bool message_match(c_message const * message, long screen_name, e_controller_index controller_index, e_window_index window_index);
    bool is_memory_in_queue(void const * memory) const;
    void dequeue(c_message const * message);
    bool get_xbox_guide_is_active(void) const;
    void set_xbox_guide_is_active(bool active);
    void * get_system_message_notification_handle(void);

private:
    s_message_queue_node m_queue[32];
    s_message_queue_node * m_next_read;
    s_message_queue_node * m_next_write;
    void * m_system_message_notification_handle;
    bool m_xbox_guide_is_active;
};

/* ---------- prototypes */

extern void user_interface_messaging_initialize(void);
extern void user_interface_messaging_dispose(void);
extern void user_interface_messaging_initialize_for_new_map(void);
extern void user_interface_messaging_dispose_from_old_map(void);
extern void user_interface_messaging_update(void);
extern bool user_interface_messaging_is_memory_in_message_queue(void const * memory);
extern bool user_interface_xbox_guide_is_active(void);
extern bool user_interface_message_queue_is_empty(void);
extern bool user_interface_messaging_get_next_message(long screen_name, e_controller_index controller_index, e_window_index window_index, c_message const ** message);
extern void user_interface_messaging_post(c_message const * message);
extern void user_interface_messaging_pop(c_message const * message);

/* ---------- globals */

/* ---------- public code */

inline long c_dialog_result_message::get_dialog_name(void) const
{
    return m_dialog_name;
}

inline long c_message::get_game_time_at_creation(void) const
{
    return m_creation_time;
}

inline long c_controller_input_message::get_event_value(void) const
{
    return m_event_value;
}

inline e_ui_message_type c_message::get_type(void) const
{
    return m_type;
}

inline c_xenon_message::e_xenon_message_type c_xenon_message::get_xenon_message_type(void) const
{
    return m_xenon_message_type;
}

inline long c_xenon_message::get_event_value(void) const
{
    return m_event_value;
}

inline bool c_load_screen_message::get_try_load_cui_screen(void) const
{
    return *reinterpret_cast<bool const *>(&m_reserved_1C[0x1C]);
}

#endif // __USER_INTERFACE_MESSAGES_H__


