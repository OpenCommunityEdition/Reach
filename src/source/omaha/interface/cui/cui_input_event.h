#ifndef __CUI_INPUT_EVENT_H__
#define __CUI_INPUT_EVENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface.h"
#include "omaha\tag_files\string_ids.h"

#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_input_event.h"

/* ---------- constants */

enum e_cui_input_event_id
{
    _cui_input_event_id_none = -1,
    _cui_input_event_id_tab_up = 0,
    _cui_input_event_id_tab_left,
    _cui_input_event_id_tab_right,
    _cui_input_event_id_tab_down,
    _cui_input_event_id_alt_stick_up,
    _cui_input_event_id_alt_stick_left,
    _cui_input_event_id_alt_stick_right,
    _cui_input_event_id_alt_stick_down,
    _cui_input_event_id_alt_tab_up,
    _cui_input_event_id_alt_tab_left,
    _cui_input_event_id_alt_tab_right,
    _cui_input_event_id_alt_tab_down,
    _cui_input_event_id_button_a_pressed,
    _cui_input_event_id_button_b_pressed,
    _cui_input_event_id_button_x_pressed,
    _cui_input_event_id_button_y_pressed,
    _cui_input_event_id_button_left_trigger_pressed,
    _cui_input_event_id_button_right_trigger_pressed,
    _cui_input_event_id_button_dpad_up_pressed,
    _cui_input_event_id_button_dpad_left_pressed,
    _cui_input_event_id_button_dpad_right_pressed,
    _cui_input_event_id_button_dpad_down_pressed,
    _cui_input_event_id_button_start_pressed,
    _cui_input_event_id_button_back_pressed,
    _cui_input_event_id_button_left_stick_pressed,
    _cui_input_event_id_button_right_stick_pressed,
    _cui_input_event_id_button_left_shoulder_pressed,
    _cui_input_event_id_button_right_shoulder_pressed,
    _cui_input_event_id_stick_left_thumb_pressed,
    _cui_input_event_id_stick_right_thumb_pressed,
    _cui_input_event_id_stick_left_stick_left_pressed,
    _cui_input_event_id_stick_left_stick_right_pressed,
    _cui_input_event_id_stick_left_stick_up_pressed,
    _cui_input_event_id_stick_left_stick_down_pressed,
    _cui_input_event_id_stick_right_stick_left_pressed,
    _cui_input_event_id_stick_right_stick_right_pressed,
    _cui_input_event_id_stick_right_stick_up_pressed,
    _cui_input_event_id_stick_right_stick_down_pressed,
    _cui_input_event_id_button_a_released,
    _cui_input_event_id_button_b_released,
    _cui_input_event_id_button_x_released,
    _cui_input_event_id_button_y_released,
    _cui_input_event_id_button_left_trigger_released,
    _cui_input_event_id_button_right_trigger_released,
    _cui_input_event_id_button_dpad_up_released,
    _cui_input_event_id_button_dpad_left_released,
    _cui_input_event_id_button_dpad_right_released,
    _cui_input_event_id_button_dpad_down_released,
    _cui_input_event_id_button_start_released,
    _cui_input_event_id_button_back_released,
    _cui_input_event_id_button_left_stick_released,
    _cui_input_event_id_button_right_stick_released,
    _cui_input_event_id_button_left_shoulder_released,
    _cui_input_event_id_button_right_shoulder_released,
    _cui_input_event_id_stick_left_thumb_released,
    _cui_input_event_id_stick_right_thumb_released,
    _cui_input_event_id_stick_left_stick_left_released,
    _cui_input_event_id_stick_left_stick_right_released,
    _cui_input_event_id_stick_left_stick_up_released,
    _cui_input_event_id_stick_left_stick_down_released,
    _cui_input_event_id_stick_right_stick_left_released,
    _cui_input_event_id_stick_right_stick_right_released,
    _cui_input_event_id_stick_right_stick_up_released,
    _cui_input_event_id_stick_right_stick_down_released,
    _cui_input_event_id_magnitude,
    _cui_input_event_id_automation,
    k_cui_input_event_id_count,
};

/* ---------- definitions */

class c_cui_input_event
{
public:
    c_cui_input_event(void);
    c_cui_input_event(e_event_type event_type, e_controller_index controller_index, e_controller_component component, short value);
    s_event_record const * get_event_record(void) const;
    e_event_type get_event_type(void) const;
    e_controller_index get_controller_index(void) const;
    e_controller_component get_controller_component(void) const;
    short get_input_value(void) const;
    void set_event_type(e_event_type event_type);
    void set_controller_index(e_controller_index controller_index);
    void set_controller_component(e_controller_component component);
    void set_input_value(short value);
    bool is_consumed(void) const;
    void set_consumed(bool consumed);

private:
    enum e_flags
    {
        _flag_consumed = 0,
        k_flag_count = 1
    };

    s_event_record m_event_record;
    c_flags<e_flags, unsigned char, k_flag_count> m_flags;
};

/* ---------- prototypes */

extern e_cui_input_event_id cui_input_event_get_id(s_event_record const * event_record);
extern long cui_input_event_get_name(e_cui_input_event_id id);
extern c_static_string<128> cui_input_event_to_string(c_cui_input_event const & input_event);

/* ---------- globals */

/* ---------- public code */

inline c_cui_input_event::c_cui_input_event(e_event_type event_type, e_controller_index controller_index, e_controller_component component, short value) :
    m_flags()
{
    m_event_record.type = event_type;
    m_event_record.controller = controller_index;
    m_event_record.component = component;
    m_event_record.event_value = value;
}

inline long cui_input_event_get_name(s_event_record const * event_record)
{
    long name = cui_input_event_get_name(cui_input_event_get_id(event_record));
    assert_tag_debug_untracked_jul_11_2011(176, name != k_string_id_invalid);
    return name;
}

inline long cui_input_event_get_name(c_cui_input_event const * input_event)
{
    assert_tag_debug_untracked_jul_11_2011(184, input_event);
    return cui_input_event_get_name(input_event->get_event_record());
}

inline bool c_cui_input_event::is_consumed(void) const
{
    return m_flags.test(_flag_consumed);
}

inline void c_cui_input_event::set_consumed(bool consumed)
{
    m_flags.set(_flag_consumed, consumed);
}

inline e_cui_input_event_id cui_input_event_get_id(c_cui_input_event const * input_event)
{
    assert_tag_debug_untracked_jul_11_2011(160, input_event);
    return cui_input_event_get_id(input_event->get_event_record());
}

inline void c_cui_input_event::set_event_type(e_event_type event_type)
{
    m_event_record.type = event_type;
}

inline void c_cui_input_event::set_controller_index(e_controller_index controller_index)
{
    m_event_record.controller = controller_index;
}

inline void c_cui_input_event::set_controller_component(e_controller_component component)
{
    m_event_record.component = component;
}

inline void c_cui_input_event::set_input_value(short value)
{
    m_event_record.event_value = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_INPUT_EVENT_H__

