/* ---------- headers */

#include "omaha\interface\gui_screens\scoreboard\gui_screen_scoreboard.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

enum
{
    k_string_id_gui_scoreboard = 0x000200CF,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float c_gui_screen_scoreboard::m_scoreboard_alpha[k_number_of_controllers];
float c_gui_screen_scoreboard::m_console_scoreboard_alpha;

/* ---------- public code */

bool c_gui_screen_scoreboard::is_scoreboard_displayed(e_controller_index controller_index)
{
    e_window_index window_index = user_interface_get_window_for_controller(controller_index);
    return cui_screen_manager_get()->category_active(window_index, _cui_screen_category_scoreboard);
}

bool c_gui_screen_scoreboard::is_scoreboard_interactive(e_controller_index controller_index)
{
    e_window_index window_index = user_interface_get_window_for_controller(controller_index);
    c_cui_screen_widget * screen = cui_screen_manager_get()->get_active_in_category(window_index, _cui_screen_category_scoreboard);
    return screen != 0 && screen->is_enabled();
}

void c_gui_screen_scoreboard::show_scoreboard(e_controller_index controller_index, bool is_interactive)
{
    e_window_index window_index = user_interface_get_window_for_controller(controller_index);

    if (!is_interactive)
    {
        if (cui_screen_manager_get()->category_active(_cui_screen_category_default))
        {
            cui_screen_manager_get()->close_all_in_category(_cui_screen_category_default);
        }
    }

    if (cui_screen_manager_get()->category_active(_cui_screen_category_console))
    {
        cui_screen_manager_get()->close_all_in_category(_cui_screen_category_console);
    }

    if (is_scoreboard_displayed(controller_index))
    {
        c_cui_screen_widget * scoreboard_screen = cui_screen_manager_get()->get_active_in_category(window_index, _cui_screen_category_scoreboard);
        if (scoreboard_screen != 0)
        {
            scoreboard_screen->set_enabled(is_interactive);
        }
    }
    else
    {
        c_cui_screen_manager * manager = cui_screen_manager_get();
        c_cui_screen_widget * screen = manager->load_and_add_by_name(window_index, k_string_id_gui_scoreboard, k_cui_default_theme);
        if (screen != 0)
        {
            c_cui_update_context update_context(manager->get_milliseconds(), manager, screen);
            screen->set_controller_index_input(controller_index, true);
            screen->pre_update(&update_context);
            screen->update(&update_context);
            screen->initialize(&update_context);
            screen->transition_in();
        }
    }
}

void c_gui_screen_scoreboard::hide_scoreboard(e_controller_index controller_index)
{
    e_window_index window_index = user_interface_get_window_for_controller(controller_index);
    cui_screen_manager_get()->close_in_category(window_index, _cui_screen_category_scoreboard);
}

void c_gui_screen_scoreboard::update_scoreboard_alpha(e_controller_index controller_index)
{
    float alpha = 0.0f;

    if (VALID_CONTROLLER(controller_index) || controller_index == k_any_controller)
    {
        e_window_index window_index = user_interface_get_window_for_controller(controller_index);
        c_cui_screen_widget * screen = cui_screen_manager_get()->get_active_in_category(window_index, _cui_screen_category_scoreboard);
        if (screen != 0)
        {
            argb_color tint_color;
            screen->get_tint_color(&tint_color);
            alpha = int_min(screen->get_opacity(), tint_color.alpha);
        }

        if (controller_index == k_any_controller)
        {
            m_console_scoreboard_alpha = alpha;
        }
        else
        {
            m_scoreboard_alpha[controller_index] = alpha;
        }
    }
}

float c_gui_screen_scoreboard::get_scoreboard_alpha(e_controller_index controller_index)
{
    assert_decomp(VALID_CONTROLLER(controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\gui_screens\\scoreboard\\gui_screen_scoreboard.cpp", 126);
    return MAX(m_scoreboard_alpha[controller_index], m_console_scoreboard_alpha);
}
