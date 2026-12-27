#ifndef __CUI_UPDATE_CONTEXT_H__
#define __CUI_UPDATE_CONTEXT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_window_index;
enum e_user_interface_sound;
class c_cui_component;
class c_cui_input_event;
class c_cui_widget;
class c_cui_screen_manager;
class c_cui_screen_widget;

class c_cui_update_context
{
public:
    c_cui_update_context(unsigned long current_milliseconds, c_cui_screen_manager * screen_manager, c_cui_screen_widget * root_screen);

    unsigned long get_milliseconds(void) const;
    e_window_index get_window_index(void) const;
    c_cui_screen_manager * get_screen_manager(void) const
    {
        return m_screen_manager;
    }
    c_cui_screen_widget * get_screen(void) const
    {
        return m_root_screen;
    }
    c_cui_widget * get_focused_widget(void) const;
    bool transfer_focus(c_cui_widget * widget) const;
    c_cui_screen_widget * load_and_add_screen_by_name(e_window_index window_index, long screen_name, long theme_name) const;
    c_cui_screen_widget * load_and_add_screen_by_tag_index(e_window_index window_index, long tag_index, long theme_name) const;
    void close_screen(void) const;
    void close_screen(long close_flags) const;
    void close_root_screen(void) const;
    void close_root_screen(long close_flags) const;
    bool is_screen_opening(void);
    bool is_screen_closing(void);
    bool evaluate_string(c_cui_component const * component, long string_id, wchar_t * buffer, unsigned int buffer_size);
    void play_sound(e_user_interface_sound sound);
    void play_input_event_sound(c_cui_input_event const * input_event);

private:
    unsigned long m_current_milliseconds;
    c_cui_screen_manager * m_screen_manager;
    c_cui_screen_widget * m_root_screen;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_UPDATE_CONTEXT_H__
