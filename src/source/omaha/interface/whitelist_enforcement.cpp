/* ---------- headers */

#include "omaha\interface\whitelist_enforcement.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\film_farm.h"
#include "networkinglib\network_whitelist.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void whitelist_enforcement_update(void)
{
    bool leave_session;
    if (g_user_interface_is_alpha)
    {
        c_flags<e_restricted_activity, unsigned char, k_restricted_activity_count> permitted_activities =
            network_whitelist_get_permitted_activities();
        leave_session = false;

        switch (user_interface_squad_get_ui_game_mode())
        {
        case k_gui_game_mode_none:
            break;

        case _gui_game_mode_campaign:
            break;

        case _gui_game_mode_campaign_lobby:
            leave_session = true;
            break;

        case _gui_game_mode_matchmaking_lobby:
            leave_session = !permitted_activities.test(_restricted_activity_0);
            break;

        case _gui_game_mode_custom_games_lobby:
            leave_session = !permitted_activities.test(_restricted_activity_1);
            break;

        case _gui_game_mode_map_editor_lobby:
            leave_session = true;
            break;

        case _gui_game_mode_theater_lobby:
            leave_session = !permitted_activities.test(_restricted_activity_0) &&
                !permitted_activities.test(_restricted_activity_1);
            break;

        case _gui_game_mode_survival_lobby:
            leave_session = true;
            break;

        default:
            assert_decomp(0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\whitelist_enforcement.cpp", 68);
            leave_session = true;
            break;
        }

        if (film_farm_is_active())
        {
            leave_session = false;
        }

        if (leave_session)
        {
            user_interface_leave_sessions(
                _user_interface_session_leave_to_main_menu,
                _user_interface_session_leaving_whitelist_violation);
        }
    }
}

/* ---------- private code */
