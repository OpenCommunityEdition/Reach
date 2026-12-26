/* ---------- headers */

#include "omaha\interface\cui\cui_input_event.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_input_event.cpp"

/* ---------- constants */

static long const k_cui_input_event_names[] =
{
    0x00080000, // event_tab_up
    0x00080001, // event_tab_left
    0x00080002, // event_tab_right
    0x00080003, // event_tab_down
    0x00080004, // event_alt_stick_up
    0x00080005, // event_alt_stick_left
    0x00080006, // event_alt_stick_right
    0x00080007, // event_alt_stick_down
    0x00080008, // event_alt_tab_up
    0x00080009, // event_alt_tab_left
    0x0008000A, // event_alt_tab_right
    0x0008000B, // event_alt_tab_down
    0x0008000C, // event_button_a_pressed
    0x0008000D, // event_button_b_pressed
    0x0008000E, // event_button_x_pressed
    0x0008000F, // event_button_y_pressed
    0x00080010, // event_button_left_trigger_pressed
    0x00080011, // event_button_right_trigger_pressed
    0x00080012, // event_button_dpad_up_pressed
    0x00080014, // event_button_dpad_left_pressed
    0x00080015, // event_button_dpad_right_pressed
    0x00080013, // event_button_dpad_down_pressed
    0x00080016, // event_button_start_pressed
    0x00080017, // event_button_back_pressed
    0x00080018, // event_button_left_stick_pressed
    0x00080019, // event_button_right_stick_pressed
    0x0008001A, // event_button_left_shoulder_pressed
    0x0008001B, // event_button_right_shoulder_pressed
    0x0008001C, // event_stick_left_thumb_pressed
    0x0008001D, // event_stick_right_thumb_pressed
    0x0008001E, // event_stick_left_stick_left_pressed
    0x0008001F, // event_stick_left_stick_right_pressed
    0x00080020, // event_stick_left_stick_up_pressed
    0x00080021, // event_stick_left_stick_down_pressed
    0x00080022, // event_stick_right_stick_left_pressed
    0x00080023, // event_stick_right_stick_right_pressed
    0x00080024, // event_stick_right_stick_up_pressed
    0x00080025, // event_stick_right_stick_down_pressed
    0x0008002A, // event_button_a_released
    0x0008002B, // event_button_b_released
    0x0008002C, // event_button_x_released
    0x0008002D, // event_button_y_released
    0x0008002E, // event_button_left_trigger_released
    0x0008002F, // event_button_right_trigger_released
    0x00080030, // event_button_dpad_up_released
    0x00080032, // event_button_dpad_left_released
    0x00080033, // event_button_dpad_right_released
    0x00080031, // event_button_dpad_down_released
    0x00080034, // event_button_start_released
    0x00080035, // event_button_back_released
    0x00080036, // event_button_left_stick_released
    0x00080037, // event_button_right_stick_released
    0x00080038, // event_button_left_shoulder_released
    0x00080039, // event_button_right_shoulder_released
    0x0008003A, // event_stick_left_thumb_released
    0x0008003B, // event_stick_right_thumb_released
    0x0008003C, // event_stick_left_stick_left_released
    0x0008003D, // event_stick_left_stick_right_released
    0x0008003E, // event_stick_left_stick_up_released
    0x0008003F, // event_stick_left_stick_down_released
    0x00080040, // event_stick_right_stick_left_released
    0x00080041, // event_stick_right_stick_right_released
    0x00080042, // event_stick_right_stick_up_released
    0x00080043, // event_stick_right_stick_down_released
    0x00080049, // event_magnitude
    0x0008004A, // event_automation
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

e_cui_input_event_id cui_input_event_get_id(s_event_record const * event_record)
{
    assert_tag_debug_untracked_jul_11_2011(89, event_record);
    e_cui_input_event_id result = _cui_input_event_id_none;

    switch (event_record->type)
    {
    case _event_type_tab_up:
        result = _cui_input_event_id_tab_up;
        break;
    case _event_type_tab_left:
        result = _cui_input_event_id_tab_left;
        break;
    case _event_type_tab_right:
        result = _cui_input_event_id_tab_right;
        break;
    case _event_type_tab_down:
        result = _cui_input_event_id_tab_down;
        break;
    case _event_type_alt_stick_up:
        result = _cui_input_event_id_alt_stick_up;
        break;
    case _event_type_alt_stick_left:
        result = _cui_input_event_id_alt_stick_left;
        break;
    case _event_type_alt_stick_down:
        result = _cui_input_event_id_alt_stick_down;
        break;
    case _event_type_alt_stick_right:
        result = _cui_input_event_id_alt_stick_right;
        break;
    case _event_type_alt_tab_up:
        result = _cui_input_event_id_alt_tab_up;
        break;
    case _event_type_alt_tab_left:
        result = _cui_input_event_id_alt_tab_left;
        break;
    case _event_type_alt_tab_down:
        result = _cui_input_event_id_alt_tab_down;
        break;
    case _event_type_alt_tab_right:
        result = _cui_input_event_id_alt_tab_right;
        break;
    case _event_type_button_press:
        switch (event_record->component)
        {
        case _controller_component_button_a:
            result = _cui_input_event_id_button_a_pressed;
            break;
        case _controller_component_button_b:
            result = _cui_input_event_id_button_b_pressed;
            break;
        case _controller_component_button_x:
            result = _cui_input_event_id_button_x_pressed;
            break;
        case _controller_component_button_y:
            result = _cui_input_event_id_button_y_pressed;
            break;
        case _controller_component_button_left_trigger:
            result = _cui_input_event_id_button_left_trigger_pressed;
            break;
        case _controller_component_button_right_trigger:
            result = _cui_input_event_id_button_right_trigger_pressed;
            break;
        case _controller_component_button_dpad_up:
            result = _cui_input_event_id_button_dpad_up_pressed;
            break;
        case _controller_component_button_dpad_down:
            result = _cui_input_event_id_button_dpad_down_pressed;
            break;
        case _controller_component_button_dpad_left:
            result = _cui_input_event_id_button_dpad_left_pressed;
            break;
        case _controller_component_button_dpad_right:
            // The original maps both horizontal D-pad presses to the left event.
            result = _cui_input_event_id_button_dpad_left_pressed;
            break;
        case _controller_component_button_start:
            result = _cui_input_event_id_button_start_pressed;
            break;
        case _controller_component_button_back:
            result = _cui_input_event_id_button_back_pressed;
            break;
        case _controller_component_button_left_stick:
            result = _cui_input_event_id_button_left_stick_pressed;
            break;
        case _controller_component_button_right_stick:
            result = _cui_input_event_id_button_right_stick_pressed;
            break;
        case _controller_component_button_right_shoulder:
            result = _cui_input_event_id_button_right_shoulder_pressed;
            break;
        case _controller_component_button_left_shoulder:
            result = _cui_input_event_id_button_left_shoulder_pressed;
            break;
        case _controller_component_stick_left_thumb:
            result = _cui_input_event_id_stick_left_thumb_pressed;
            break;
        case _controller_component_stick_right_thumb:
            result = _cui_input_event_id_stick_right_thumb_pressed;
            break;
        case _controller_component_stick_left_stick_left:
            result = _cui_input_event_id_stick_left_stick_left_pressed;
            break;
        case _controller_component_stick_left_stick_right:
            result = _cui_input_event_id_stick_left_stick_right_pressed;
            break;
        case _controller_component_stick_left_stick_up:
            result = _cui_input_event_id_stick_left_stick_up_pressed;
            break;
        case _controller_component_stick_left_stick_down:
            result = _cui_input_event_id_stick_left_stick_down_pressed;
            break;
        case _controller_component_stick_right_stick_left:
            result = _cui_input_event_id_stick_right_stick_left_pressed;
            break;
        case _controller_component_stick_right_stick_right:
            result = _cui_input_event_id_stick_right_stick_right_pressed;
            break;
        case _controller_component_stick_right_stick_up:
            result = _cui_input_event_id_stick_right_stick_up_pressed;
            break;
        case _controller_component_stick_right_stick_down:
            result = _cui_input_event_id_stick_right_stick_down_pressed;
            break;
        }
        break;
    case _event_type_button_release:
        switch (event_record->component)
        {
        case _controller_component_button_a:
            result = _cui_input_event_id_button_a_released;
            break;
        case _controller_component_button_b:
            result = _cui_input_event_id_button_b_released;
            break;
        case _controller_component_button_x:
            result = _cui_input_event_id_button_x_released;
            break;
        case _controller_component_button_y:
            result = _cui_input_event_id_button_y_released;
            break;
        case _controller_component_button_left_trigger:
            result = _cui_input_event_id_button_left_trigger_released;
            break;
        case _controller_component_button_right_trigger:
            result = _cui_input_event_id_button_right_trigger_released;
            break;
        case _controller_component_button_dpad_up:
            result = _cui_input_event_id_button_dpad_up_released;
            break;
        case _controller_component_button_dpad_down:
            result = _cui_input_event_id_button_dpad_down_released;
            break;
        case _controller_component_button_dpad_left:
            result = _cui_input_event_id_button_dpad_left_released;
            break;
        case _controller_component_button_dpad_right:
            result = _cui_input_event_id_button_dpad_right_released;
            break;
        case _controller_component_button_start:
            result = _cui_input_event_id_button_start_released;
            break;
        case _controller_component_button_back:
            result = _cui_input_event_id_button_back_released;
            break;
        case _controller_component_button_left_stick:
            result = _cui_input_event_id_button_left_stick_released;
            break;
        case _controller_component_button_right_stick:
            result = _cui_input_event_id_button_right_stick_released;
            break;
        case _controller_component_button_right_shoulder:
            result = _cui_input_event_id_button_right_shoulder_released;
            break;
        case _controller_component_button_left_shoulder:
            result = _cui_input_event_id_button_left_shoulder_released;
            break;
        case _controller_component_stick_left_thumb:
            result = _cui_input_event_id_stick_left_thumb_released;
            break;
        case _controller_component_stick_right_thumb:
            result = _cui_input_event_id_stick_right_thumb_released;
            break;
        case _controller_component_stick_left_stick_left:
            result = _cui_input_event_id_stick_left_stick_left_released;
            break;
        case _controller_component_stick_left_stick_right:
            result = _cui_input_event_id_stick_left_stick_right_released;
            break;
        case _controller_component_stick_left_stick_up:
            result = _cui_input_event_id_stick_left_stick_up_released;
            break;
        case _controller_component_stick_left_stick_down:
            result = _cui_input_event_id_stick_left_stick_down_released;
            break;
        case _controller_component_stick_right_stick_left:
            result = _cui_input_event_id_stick_right_stick_left_released;
            break;
        case _controller_component_stick_right_stick_right:
            result = _cui_input_event_id_stick_right_stick_right_released;
            break;
        case _controller_component_stick_right_stick_up:
            result = _cui_input_event_id_stick_right_stick_up_released;
            break;
        case _controller_component_stick_right_stick_down:
            result = _cui_input_event_id_stick_right_stick_down_released;
            break;
        }
        break;
    }

    return result;
}

long cui_input_event_get_name(e_cui_input_event_id id)
{
    long result = k_string_id_invalid;
    if (VALID_INDEX(id, NUMBEROF(k_cui_input_event_names)))
    {
        result = k_cui_input_event_names[id];
    }
    else if (id == _cui_input_event_id_none)
    {
        result = 0x00080048; // event_none
    }
    return result;
}

c_static_string<128> cui_input_event_to_string(c_cui_input_event const & input_event)
{
    c_static_string<128> result;
    result.print(
        "controller: %d, name: %s, value: %d",
        input_event.get_controller_index(),
        string_id_get_string_const(cui_input_event_get_name(&input_event)),
        input_event.get_input_value());
    return result;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
