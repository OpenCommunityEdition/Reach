#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\input\\input.cpp"

#include "omaha\input\input.h"
#include "omaha\input\input_xinput.h"
#include "omaha\input\controllers.h"
#include "core\corelib\cseries\cseries_asserts.h"

bool input_any_controller_button_down(e_gamepad_button button)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(16, (button >= 0) && (button < NUMBER_OF_GAMEPAD_BUTTONS));

    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        gamepad_state const * state = input_get_gamepad_state(static_cast<short>(controller_index));
        if (state && state->button_frames[button] != 0)
            result = true;
    }
    return result;
}

bool input_any_controller_button_down_this_frame(e_gamepad_button button)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(39, (button >= 0) && (button < NUMBER_OF_GAMEPAD_BUTTONS));

    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        gamepad_state const * state = input_get_gamepad_state(static_cast<short>(controller_index));
        if (state && state->button_frames[button] == 1)
            result = true;
    }
    return result;
}

e_controller_index gamepad_from_memory_unit(e_memory_unit mu)
{
    assert_tag_debug_untracked_jul_11_2011(61, mu!=_memory_unit_hard_drive);
    e_controller_index controller_index = static_cast<e_controller_index>((mu - 1) * 2 / k_number_of_controllers);
    assert_tag_debug_untracked_jul_11_2011(63, 0<=controller_index && controller_index<k_number_of_controllers);
    return controller_index;
}
