#ifndef __CUI_SCREEN_WIDGET_H__
#define __CUI_SCREEN_WIDGET_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

enum e_gui_location;
enum e_window_index;
struct s_tag_reference;
class c_cui_component;
class c_cui_container_widget;

class c_cui_screen_widget :
    public c_cui_widget
{
public:
    c_cui_screen_widget(long tag_index, long resolution, long theme);
    c_cui_container_widget * get_root_container(void) const;
    long get_screen_name(void) const;
    void set_screen_name(long name);
    bool on_load_complete();
    e_window_index get_window_index(void) const;
    c_cui_widget * get_focused_widget(void) const;
    bool transfer_focus(c_cui_widget * widget);
    void close(void);
    void close(long close_flags);
    bool is_opening(void) const;
    bool is_closing(void) const;
    bool evaluate_string(c_cui_component const * component, long string_id, wchar_t * buffer, unsigned int buffer_size);
    c_enum<e_controller_index, short, -1, 255> get_controller_index(void) const;
    void set_controller_index_input(e_controller_index controller_index, bool value);
    bool is_controller_index_input(e_controller_index controller_index) const;
    bool get_recognize_unsigned_in_input(void) const;
    void set_close_on_sign_out(bool close_on_sign_out);
    c_enum<e_cui_screen_category, long, _cui_screen_category_none, k_cui_screen_category_count> get_category(void) const;
    s_tag_reference const & get_music_override_reference(void) const;
    bool get_always_play_music(void) const;
    void transition_in(void);
    void transition_in(long animation_name);
    e_gui_location get_gui_location(void) const;
    void set_gui_location(e_gui_location location);
    bool get_close_on_location_change(void) const;
    s_tag_reference const * get_sound_override_reference(void) const;

private:
    unsigned char m_screen_data[0xE8 - sizeof(c_cui_widget)];
    long m_screen_name;

    struct s_screen_transition_state
    {
        unsigned char unknown_EC[0x12C - 0xEC];
        e_window_index window_index;
        unsigned char unknown_130[0x138 - 0x130];
        unsigned long open_time_limit;
        unsigned long open_time_offset;
        unsigned char unknown_140[0x160 - 0x140];
    };

    union
    {
        s_screen_transition_state m_transition;
        struct
        {
            unsigned char m_controller_flags_pad[0xF0 - 0xEC];
            c_flags_no_init<e_controller_index, unsigned char, k_number_of_controllers> m_controller_flags;
        };
    unsigned char m_screen_state[0x160 - 0xEC];
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline long c_cui_screen_widget::get_screen_name(void) const
{
    return m_screen_name;
}

inline bool c_cui_screen_widget::is_controller_index_input(e_controller_index controller_index) const
{
    return m_controller_flags.test(controller_index);
}

inline bool c_cui_screen_widget::get_recognize_unsigned_in_input(void) const
{
    return test_flag(24);
}

inline c_cui_container_widget * cui_screen_get_root_container(c_cui_screen_widget * screen)
{
    assert_decomp(
        screen,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_screen_widget.h",
        280);
    c_cui_container_widget * root_container = screen->get_root_container();
    return root_container ? root_container : reinterpret_cast<c_cui_container_widget *>(screen);
}

#endif // __CUI_SCREEN_WIDGET_H__
