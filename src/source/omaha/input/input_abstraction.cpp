/* ---------- headers */

#include "omaha\input\input_abstraction.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\units\vehicles.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include "omaha\bink\bink_playback.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game_globals.h"
#include "omaha\scenario\scenario.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\input\\input_abstraction.cpp"

/* ---------- constants */

enum
{
    INPUT_DEVICE_ENUMERATION_TIME_MILLISECONDS = 2000,
    k_short_max = 32767,
    k_short_min = -32768,
};

#define VALID_INDEX(index, count) ((index) >= 0 && (index) < (count))
#define CLAMP(val, lo, hi) (__min(__max((val), (lo)), (hi)))

static float const k_player_default_look_yaw_rate = 120.0f;
static float const k_player_default_look_pitch_rate = 60.0f;
static float const MOUSE_YAW_SCALE = k_full_circle / 2000.0f;
static float const MOUSE_PITCH_SCALE = k_full_circle / 2000.0f;
static short const k_default_axial_dead_zones[k_abstract_gamepad_stick_count] = { 7849, 8689 };
static float const k_one_over_short_max = 1.0f / 32767.0f;

/* ---------- definitions */

struct s_abstract_button_layout
{
    unsigned short m_down_msec;
    unsigned char m_down_frames;
    unsigned char m_flags;
    float m_down_amount;
    e_button_action m_button_accessor_index;
    e_button_action m_button_locked_index;
};

#define PREFS_LAYOUT(p) reinterpret_cast<s_gamepad_input_preferences_layout *>(p)
#define PREFS_LAYOUT_CONST(p) reinterpret_cast<s_gamepad_input_preferences_layout const *>(p)

/* ---------- globals */

bool jaime_control_hack;
bool bertone_control_hack;
s_input_abstraction_globals input_abstraction_globals;

/* ---------- public code */

void input_abstraction_initialize(void)
{
    memset(&input_abstraction_globals, 0, sizeof(input_abstraction_globals));

    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        input_abstraction_get_default_preferences(&input_abstraction_globals.player_controller_settings[controller_index]);
        input_abstraction_globals.controller_available[controller_index] = input_has_gamepad(static_cast<short>(controller_index));

        for (long button_index = 0; button_index < k_abstract_gamepad_button_count; button_index++)
        {
            input_abstraction_globals.input_state[controller_index].abstract_gamepad_buttons[button_index].unlock();
        }
    }

    input_abstraction_reset_controller_detection_timer();
    input_abstraction_globals.initialized = true;
}

void input_abstraction_dispose(void)
{
    memset(&input_abstraction_globals, 0, sizeof(input_abstraction_globals));
}

void input_abstraction_initialize_for_new_map(void)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        for (long button_index = 0; button_index < k_abstract_gamepad_button_count; button_index++)
        {
            input_abstraction_globals.input_state[controller_index].abstract_gamepad_buttons[button_index].unlock();
        }
    }

    input_abstraction_globals.initialized_for_new_map = true;
}

void input_abstraction_dispose_from_old_map(void)
{
    input_abstraction_globals.initialized_for_new_map = false;
}

void input_abstraction_reset_controller_detection_timer(void)
{
    input_abstraction_globals.device_enumeration_startup_timer = system_milliseconds();
}

short input_abstraction_get_axial_dead_zone(long stick_index)
{
    assert_tag_debug_untracked_jul_11_2011(176, VALID_INDEX(stick_index, k_abstract_gamepad_stick_count));

    short dead_zone = k_default_axial_dead_zones[stick_index];
    {
        s_game_globals_input_abstraction const * input_globals = get_global_input_abstraction();
        if (input_globals != NULL)
        {
            dead_zone = static_cast<short>(CLAMP(input_globals->axial_dead_zone, 0.0f, 1.0f) * 32767.0f);
        }
    }

    return dead_zone;
}

s_game_globals_input_abstraction const * get_global_input_abstraction(void)
{
    s_game_globals_input_abstraction const * result = NULL;
    if (input_abstraction_globals.initialized_for_new_map)
    {
        result = scenario_get_game_globals()->controller_input.count
            ? static_cast<s_game_globals_input_abstraction const *>(tag_block_get_element_with_size(&scenario_get_game_globals()->controller_input, 0, sizeof(s_game_globals_input_abstraction)))
            : NULL;
    }

    return result;
}

short input_abstraction_get_radial_dead_zone(long stick_index)
{
    assert_tag_debug_untracked_jul_11_2011(192, VALID_INDEX(stick_index, k_abstract_gamepad_stick_count));

    float radial_dead_zone = 0.0f;
    {
        s_game_globals_input_abstraction const * input_globals = get_global_input_abstraction();
        if (input_globals != NULL)
        {
            radial_dead_zone = CLAMP(input_globals->radial_dead_zone, 0.0f, 1.0f) * 32767.0f;
        }
    }

    return static_cast<short>(radial_dead_zone);
}

void input_abstraction_update(void)
{
    for (e_controller_index controller_index = first_controller(); controller_index != k_no_controller; controller_index = next_controller(controller_index))
    {
        gamepad_state const * gamepad = input_get_gamepad_state(static_cast<short>(controller_index));
        s_gamepad_input_preferences * preferences = &input_abstraction_globals.player_controller_settings[controller_index];
        s_game_input_state * input = &input_abstraction_globals.input_state[controller_index];

        for (long button_index = 0; button_index < k_button_action_count; button_index++)
        {
            e_gamepad_button gamepad_button = PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[button_index];
            reinterpret_cast<e_gamepad_button *>(input->m_data_100)[button_index] = gamepad_button;
        }

        if (gamepad != NULL)
        {
            input->aim_instantaneously = false;

            for (long stick_index = 0; stick_index < k_abstract_gamepad_stick_count; stick_index++)
            {
                input->abstract_sticks[stick_index] = gamepad->sticks[stick_index];
                input_abstraction_apply_dead_zones(controller_index, stick_index, &input->abstract_sticks[stick_index], &input->stick_angles[stick_index]);
            }

            for (long button_index = 0; button_index < k_abstract_gamepad_button_count; button_index++)
            {
                unsigned char down_amount = gamepad->button_frames[button_index] != 0 ? 0xFF : 0;
                if (VALID_INDEX(button_index, NUMBER_OF_GAMEPAD_ANALOG_BUTTONS))
                {
                    down_amount = gamepad->analog_buttons[button_index];
                }

                input->abstract_gamepad_buttons[button_index].update(
                    gamepad->button_msec[button_index],
                    gamepad->button_frames[button_index],
                    down_amount);
            }

            {
                real_point2d sticks[k_abstract_gamepad_stick_count];
                sticks[_gamepad_stick_left].x = static_cast<float>(input->abstract_sticks[_gamepad_stick_left].x) * k_one_over_short_max;
                sticks[_gamepad_stick_left].y = static_cast<float>(input->abstract_sticks[_gamepad_stick_left].y) * k_one_over_short_max;
                sticks[_gamepad_stick_left].x = CLAMP(sticks[_gamepad_stick_left].x, -1.0f, 1.0f);
                sticks[_gamepad_stick_left].y = CLAMP(sticks[_gamepad_stick_left].y, -1.0f, 1.0f);

                sticks[_gamepad_stick_right].x = static_cast<float>(input->abstract_sticks[_gamepad_stick_right].x) * k_one_over_short_max;
                sticks[_gamepad_stick_right].y = static_cast<float>(input->abstract_sticks[_gamepad_stick_right].y) * k_one_over_short_max;
                sticks[_gamepad_stick_right].x = CLAMP(sticks[_gamepad_stick_right].x, -1.0f, 1.0f);
                sticks[_gamepad_stick_right].y = CLAMP(sticks[_gamepad_stick_right].y, -1.0f, 1.0f);

                real_point2d * left_stick = &sticks[_gamepad_stick_left];
                real_point2d * right_stick = &sticks[_gamepad_stick_right];

                switch (PREFS_LAYOUT(preferences)->joystick_controls)
                {
                case _joystick_preset_south_paw:
                    input->yaw = -left_stick->x;
                    input->lookstick_pitch = left_stick->y;
                    input->pitch = left_stick->y;
                    input->strafe = -right_stick->x;
                    input->forward_movement = right_stick->y;
                    break;

                case _joystick_preset_legacy:
                    input->yaw = -left_stick->x;
                    input->pitch = right_stick->y;
                    input->lookstick_pitch = right_stick->y;
                    input->forward_movement = left_stick->y;
                    input->strafe = -right_stick->x;
                    break;

                case _joystick_preset_legacy_south_paw:
                    input->yaw = -right_stick->x;
                    input->pitch = left_stick->y;
                    input->lookstick_pitch = left_stick->y;
                    input->forward_movement = right_stick->y;
                    input->strafe = -left_stick->x;
                    break;

                default:
                    generate_event(_event_warning, "unknown joystick preset");
                case _joystick_preset_standard:
                    input->strafe = -left_stick->x;
                    input->forward_movement = left_stick->y;
                    input->yaw = -right_stick->x;
                    input->lookstick_pitch = right_stick->y;
                    input->pitch = right_stick->y;
                    break;
                }
            }

            input->aircraft_pitch = input->pitch;

            if (PREFS_LAYOUT(preferences)->invert_look)
            {
                input->pitch = -input->pitch;
                input->aircraft_pitch = -input->aircraft_pitch;
            }

            if (PREFS_LAYOUT(preferences)->invert_aircraft_control)
            {
                input->aircraft_pitch = -input->aircraft_pitch;
            }

            assert_tag_debug_untracked_jul_11_2011(407, input->yaw>=-1.0f && input->yaw<=+1.0f);
            assert_tag_debug_untracked_jul_11_2011(408, input->pitch>=-1.0f && input->pitch<=+1.0f);
            assert_tag_debug_untracked_jul_11_2011(409, input->forward_movement>=-1.0f && input->forward_movement<=+1.0f);
            assert_tag_debug_untracked_jul_11_2011(410, input->strafe>=-1.0f && input->strafe<=+1.0f);

            if (!input_abstraction_globals.controller_available[controller_index])
            {
                input_abstraction_globals.controller_available[controller_index] = true;
            }
        }
        else
        {
            if (input_abstraction_globals.controller_available[controller_index])
            {
                for (long button_index = 0; button_index < k_abstract_gamepad_button_count; button_index++)
                {
                    input->abstract_gamepad_buttons[button_index].update(0, 0, 0);
                }

                for (long stick_index = 0; stick_index < k_abstract_gamepad_stick_count; stick_index++)
                {
                    set_point2d(&input->abstract_sticks[stick_index], 0, 0);
                }

                input->forward_movement = 0.0f;
                input->strafe = 0.0f;
                input->yaw = 0.0f;
                input->pitch = 0.0f;
                input->aircraft_pitch = 0.0f;
                input->lookstick_pitch = 0.0f;
            }

            input_abstraction_globals.controller_available[controller_index] = false;
        }
    }
}

void input_abstraction_apply_dead_zones(e_controller_index controller_index, long stick_index, int16_point2d * stick, float * stick_angle)
{
    short axial_dead_zone = 0;
    short radial_dead_zone = 0;

    assert_tag_debug_untracked_jul_11_2011(233, stick_angle);

    axial_dead_zone = input_abstraction_get_axial_dead_zone(stick_index);
    stick->x = static_cast<short>(input_abstraction_dead_zone_and_rescale(stick->x, axial_dead_zone));
    stick->y = static_cast<short>(input_abstraction_dead_zone_and_rescale(stick->y, axial_dead_zone));
    *stick_angle = arctangent(static_cast<float>(stick->y), static_cast<float>(stick->x));

    radial_dead_zone = input_abstraction_get_radial_dead_zone(stick_index);
    if (radial_dead_zone > 0)
    {
        real64_vector2d stick_vector;
        stick_vector.i = static_cast<double>(stick->x);
        stick_vector.j = static_cast<double>(stick->y);

        {
            double stick_magnitude = CLAMP(magnitude2d(&stick_vector), -32768.0, 32767.0);
            if (stick_magnitude > static_cast<double>(radial_dead_zone))
            {
                double new_magnitude = (32767.0 * (stick_magnitude - static_cast<double>(radial_dead_zone))) / (32767.0 - static_cast<double>(radial_dead_zone));
                set_point2d(
                    stick,
                    static_cast<short>(new_magnitude * cosine(*stick_angle)),
                    static_cast<short>(new_magnitude * sine(*stick_angle)));
            }
            else
            {
                set_point2d(stick, 0, 0);
            }
        }
    }

    s_input_abstraction_debug * input_debug = &input_abstraction_globals.input_debug[controller_index];
    input_debug->sticks_after_dead_zone[stick_index] = *stick;
}

double input_abstraction_dead_zone_and_rescale(double value, double dead_zone)
{
    double result = 0.0;
    if (value > dead_zone)
    {
        result = (32767.0 * (value - dead_zone)) / (32767.0 - dead_zone);
    }
    if (value < -dead_zone)
    {
        result = (-32768.0 * (value + dead_zone)) / (-32768.0 + dead_zone);
    }
    return result;
}

void input_abstraction_get_default_preferences(s_gamepad_input_preferences * preferences)
{
    PREFS_LAYOUT(preferences)->yaw_rate = k_player_default_look_yaw_rate;
    PREFS_LAYOUT(preferences)->pitch_rate = k_player_default_look_pitch_rate;

    memset(PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping, NONE, sizeof(PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping));

    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[0] = static_cast<e_gamepad_button>(_gamepad_binary_button_a);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[1] = static_cast<e_gamepad_button>(_gamepad_binary_button_b);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[2] = static_cast<e_gamepad_button>(_gamepad_binary_button_y);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[3] = static_cast<e_gamepad_button>(_gamepad_binary_button_x);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[4] = static_cast<e_gamepad_button>(_gamepad_binary_button_right_bumper);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[5] = static_cast<e_gamepad_button>(_gamepad_binary_button_left_bumper);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[6] = static_cast<e_gamepad_button>(_gamepad_analog_button_left_trigger);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[7] = static_cast<e_gamepad_button>(_gamepad_analog_button_right_trigger);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[8] = static_cast<e_gamepad_button>(_gamepad_binary_button_left_thumb);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[9] = static_cast<e_gamepad_button>(_gamepad_binary_button_right_thumb);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[10] = static_cast<e_gamepad_button>(_gamepad_analog_button_left_trigger);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[11] = static_cast<e_gamepad_button>(_gamepad_binary_button_b);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[12] = static_cast<e_gamepad_button>(_gamepad_binary_button_right_bumper);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[13] = static_cast<e_gamepad_button>(_gamepad_binary_button_left_bumper);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[14] = static_cast<e_gamepad_button>(_gamepad_binary_button_b);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[15] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_up);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[16] = static_cast<e_gamepad_button>(_gamepad_binary_button_start);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[17] = static_cast<e_gamepad_button>(_gamepad_binary_button_back);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[18] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_left);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[19] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_right);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[20] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_left);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[21] = static_cast<e_gamepad_button>(_gamepad_binary_button_a);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[22] = static_cast<e_gamepad_button>(_gamepad_binary_button_b);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[23] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_down);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[24] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_up);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[25] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_left);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[26] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_right);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[27] = static_cast<e_gamepad_button>(_gamepad_binary_button_right_bumper);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[28] = static_cast<e_gamepad_button>(_gamepad_binary_button_left_bumper);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[29] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_up);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[30] = static_cast<e_gamepad_button>(_gamepad_binary_button_y);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[31] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_up);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[32] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_down);
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[33] = static_cast<e_gamepad_button>(_gamepad_binary_button_back);
    if (g_objective_buy_menu_screen_button_override_dpad_up)
    {
        PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[34] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_up);
    }
    else
    {
        PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[34] = static_cast<e_gamepad_button>(_gamepad_binary_button_dpad_left);
    }
    PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[35] = static_cast<e_gamepad_button>(_gamepad_binary_button_x);

    for (long control_button_index = 0; control_button_index < k_button_action_count; control_button_index++)
    {
        long gamepad_button_index = PREFS_LAYOUT(preferences)->control_to_gamepad_button_mapping[control_button_index];
        assert_tag_debug_untracked_jul_11_2011(570, gamepad_button_index>=0 && gamepad_button_index<NUMBER_OF_GAMEPAD_BUTTONS);
    }

    PREFS_LAYOUT(preferences)->joystick_controls = _joystick_preset_standard;
    PREFS_LAYOUT(preferences)->invert_look = false;
    PREFS_LAYOUT(preferences)->invert_aircraft_control = false;
    preferences->panning = _camera_panning_hold_to_pan;
    preferences->flying_camera_speed = 1.0f;
    preferences->flying_camera_thrust = 1.0f;
}

void input_abstraction_get_controller_preferences(e_controller_index controller_index, s_gamepad_input_preferences * preferences)
{
    assert_tag_debug_untracked_jul_11_2011(588, controller_index>=0 && controller_index<k_number_of_controllers);
    assert_tag_debug_untracked_jul_11_2011(589, preferences);

    memcpy(preferences, &input_abstraction_globals.player_controller_settings[controller_index], sizeof(s_gamepad_input_preferences));
}

void input_abstraction_set_controller_preferences(e_controller_index controller_index, s_gamepad_input_preferences const * preferences)
{
    assert_tag_debug_untracked_jul_11_2011(600, controller_index>=0 && controller_index<k_number_of_controllers);
    assert_tag_debug_untracked_jul_11_2011(601, preferences);
    vassert_tag_debug_untracked_jul_11_2011(
        605,
        PREFS_LAYOUT_CONST(preferences)->control_to_gamepad_button_mapping[_button_action_start] == static_cast<e_gamepad_button>(_gamepad_binary_button_start) &&
        PREFS_LAYOUT_CONST(preferences)->control_to_gamepad_button_mapping[_button_action_back] == static_cast<e_gamepad_button>(_gamepad_binary_button_back),
        "invalid controller preferences; can't remap start & back buttons");

    for (long control_button_index = 0; control_button_index < k_button_action_count; control_button_index++)
    {
        long gamepad_button_index = PREFS_LAYOUT_CONST(preferences)->control_to_gamepad_button_mapping[control_button_index];
        assert_tag_debug_untracked_jul_11_2011(615, gamepad_button_index>=0 && gamepad_button_index<NUMBER_OF_GAMEPAD_BUTTONS);
    }

    for (long abstract_button_index = 0; abstract_button_index < k_abstract_gamepad_button_count; abstract_button_index++)
    {
        input_abstraction_globals.input_state[controller_index].abstract_gamepad_buttons[abstract_button_index].unlock();
    }

    memcpy(&input_abstraction_globals.player_controller_settings[controller_index], preferences, sizeof(s_gamepad_input_preferences));
}

void input_abstraction_get_input_state(e_controller_index controller_index, s_game_input_state ** input_state)
{
    assert_tag_debug_untracked_jul_11_2011(638, input_state);
    assert_tag_debug_untracked_jul_11_2011(639, controller_index>=0 && controller_index<k_number_of_controllers);

    *input_state = &input_abstraction_globals.input_state[controller_index];
}

short input_abstraction_get_abstract_stick_pitch(e_controller_index controller_index)
{
    short result = 0;
    s_gamepad_input_preferences * preferences = NULL;
    {
        s_game_input_state * input_state = NULL;

        assert_tag_debug_untracked_jul_11_2011(653, controller_index>=0 && controller_index<k_number_of_controllers);

        preferences = &input_abstraction_globals.player_controller_settings[controller_index];
        input_state = &input_abstraction_globals.input_state[controller_index];

        switch (PREFS_LAYOUT(preferences)->joystick_controls)
        {
        case _joystick_preset_south_paw:
        case _joystick_preset_legacy_south_paw:
            result = input_state->abstract_sticks[_gamepad_stick_left].y;
            break;
        default:
            result = input_state->abstract_sticks[_gamepad_stick_right].y;
            break;
        }
    }

    return result;
}

void input_abstraction_get_input_debug(e_controller_index controller_index, s_input_abstraction_debug ** input_state)
{
    assert_tag_debug_untracked_jul_11_2011(679, input_state);
    assert_tag_debug_untracked_jul_11_2011(680, VALID_CONTROLLER(controller_index));

    *input_state = &input_abstraction_globals.input_debug[controller_index];
}

void input_abstraction_update_device_changes(unsigned long device_change_flags)
{
    if (input_abstraction_globals.initialized)
    {
        static unsigned long time_of_first_device_insertion = 0;
        if (device_change_flags != 0)
        {
            if (!(system_milliseconds() - input_abstraction_globals.device_enumeration_startup_timer < INPUT_DEVICE_ENUMERATION_TIME_MILLISECONDS) ||
                (time_of_first_device_insertion != 0 && !(system_milliseconds() - time_of_first_device_insertion < INPUT_DEVICE_ENUMERATION_TIME_MILLISECONDS)))
            {
                bink_playback_stop_due_to_input_device_change();
            }

            if ((device_change_flags & DEVICES_REMOVED) != 0)
            {
                // Device removal handling stripped in this build.
            }
        }
        if ((device_change_flags & DEVICES_INSERTED) != 0 && time_of_first_device_insertion == 0)
        {
            time_of_first_device_insertion = system_milliseconds();
        }
    }
}

void input_abstraction_get_player_look_angular_velocity(e_controller_index controller_index, euler_angles2d * angular_velocity)
{
    assert_tag_debug_untracked_jul_11_2011(726, controller_index>=0 && controller_index<k_number_of_controllers);
    assert_tag_debug_untracked_jul_11_2011(727, angular_velocity);

    angular_velocity->yaw = PREFS_LAYOUT(&input_abstraction_globals.player_controller_settings[controller_index])->yaw_rate * k_degrees_to_radians;
    angular_velocity->pitch = PREFS_LAYOUT(&input_abstraction_globals.player_controller_settings[controller_index])->pitch_rate * k_degrees_to_radians;
}

void input_abstraction_latch_all_buttons(e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(739, VALID_CONTROLLER(controller_index));

    for (long button_index = 0; button_index < k_button_action_count; button_index++)
    {
        input_abstraction_globals.input_state[controller_index].get_button(static_cast<e_button_action>(button_index)).latch();
    }
}

void c_abstract_button::update(unsigned short down_msec, unsigned short down_frames, unsigned char down_amount)
{
    reinterpret_cast<s_abstract_button_layout *>(this)->m_down_msec = down_msec;
    reinterpret_cast<s_abstract_button_layout *>(this)->m_down_frames = static_cast<unsigned char>(down_frames);
    reinterpret_cast<s_abstract_button_layout *>(this)->m_down_amount = static_cast<float>(down_amount) / 255.0f;

    if (reinterpret_cast<s_abstract_button_layout *>(this)->m_down_frames == 0 && latched())
    {
        set_latch_bit(false);
    }
}

void s_stick_throw_data::clear(void)
{
    direction = NONE;
    timer = NONE;
    x = 0.0f;
    y = 0.0f;
}

c_abstract_button::c_abstract_button(void)
{
    reinterpret_cast<s_abstract_button_layout *>(this)->m_button_locked_index = k_button_action_invalid;
    reinterpret_cast<s_abstract_button_layout *>(this)->m_button_accessor_index = k_button_action_invalid;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
