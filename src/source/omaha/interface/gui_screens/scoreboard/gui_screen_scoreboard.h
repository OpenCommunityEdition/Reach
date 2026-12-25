#pragma once
#ifndef __GUI_SCREEN_SCOREBOARD_H__
#define __GUI_SCREEN_SCOREBOARD_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

class c_gui_screen_scoreboard
{
public:
    static bool is_scoreboard_displayed(e_controller_index controller_index);
    static bool is_scoreboard_interactive(e_controller_index controller_index);
    static void show_scoreboard(e_controller_index controller_index, bool is_interactive);
    static void hide_scoreboard(e_controller_index controller_index);
    static void update_scoreboard_alpha(e_controller_index controller_index);
    static float get_scoreboard_alpha(e_controller_index controller_index);

private:
    static float m_scoreboard_alpha[k_number_of_controllers];
    static float m_console_scoreboard_alpha;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GUI_SCREEN_SCOREBOARD_H__
