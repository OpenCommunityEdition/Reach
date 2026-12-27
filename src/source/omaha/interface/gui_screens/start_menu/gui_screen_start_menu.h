#pragma once
#ifndef __GUI_SCREEN_START_MENU_H__
#define __GUI_SCREEN_START_MENU_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_identifier;
struct s_service_record;
struct s_start_menu_breadcrumb;
class c_controller_input_message;

class c_start_menu_screen_widget
{
public:
    static bool handle_global_start_button_press(c_controller_input_message const * message);
    static bool load_start_menu(e_controller_index controller_index, s_player_identifier const * target_player_identifier, unsigned __int64 const * target_player_xuid, s_service_record const * service_record, s_start_menu_breadcrumb const * initial_breadcrumbs, long initial_breadcrumb_count);
    static void close_start_menu(void);

private:
    static bool load_start_menu_internal(e_controller_index controller_index, s_player_identifier const * target_player_identifier, unsigned __int64 const * target_player_xuid, s_service_record const * service_record, s_start_menu_breadcrumb const * initial_breadcrumbs, long initial_breadcrumb_count, bool load_even_if_already_present, bool show_transition);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GUI_SCREEN_START_MENU_H__

