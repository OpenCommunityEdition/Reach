/* ---------- headers */

#include "omaha\interface\user_interface_mapping.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\main\main_game.h"
#include "omaha\main\main_render.h"
#include "omaha\interface\c_controller.h"
#include "omaha\game\player_mapping.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

/* ---------- public code */

long user_interface_get_local_user_for_controller(e_controller_index controller_index)
{
    long user_index = NONE;
    c_controller_interface const * controller = controller_get(controller_index);
    if (controller->in_use())
    {
        user_index = controller->get_output_user_index();
    }
    return user_index;
}

e_controller_index user_interface_get_controller_for_local_output_user(e_output_user_index user_index)
{
    return controller_index_from_output_user_index(user_index);
}

long user_interface_get_player_for_local_output_user(e_output_user_index user_index)
{
    return player_mapping_get_player_by_output_user(user_index);
}

long user_interface_get_local_user_window_count(void)
{
    return main_render_get_player_window_count();
}

e_window_index user_interface_get_window_for_local_output_user(e_output_user_index user_index)
{
    e_controller_index controller_index = user_interface_get_controller_for_local_output_user(user_index);
    return user_interface_get_window_for_controller(controller_index);
}

long user_interface_get_player_for_controller(e_controller_index controller)
{
    return player_mapping_get_player_by_input_controller(controller);
}

e_window_index user_interface_get_window_for_controller(e_controller_index controller)
{
    long window_count = user_interface_get_local_user_window_count();
    e_window_index window = _console_window;
    if (!game_is_ui_shell() &&
        player_mapping_output_user_active_count() > 0 &&
        controller != k_no_controller &&
        controller != k_any_controller)
    {
        window = controller_get_game_render_window(controller);
        if (!VALID_INDEX(window, window_count))
        {
            window = _console_window;
        }
    }
    return window;
}

/* ---------- private code */
