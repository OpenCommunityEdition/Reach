#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\user_interface_rewards.cpp"

/* ---------- headers */

#include "interfacelib\user_interface_rewards.h"

#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void user_interface_notify_daily_offline_cookie_cap_reached(e_controller_index controller_index)
{
    user_interface_controller_set_daily_offline_cookie_cap_reached(controller_index, true);
}

void user_interface_notify_daily_online_cookie_cap_reached(e_controller_index controller_index)
{
    user_interface_controller_set_daily_online_cookie_cap_reached(controller_index, true);
}

void user_interface_ask_user_to_become_online_rewards_player(e_controller_index controller_index, long loss_count)
{
    user_interface_controller_set_online_cookie_loss_count(controller_index, loss_count);
}

void user_interface_notify_cookie_award_granted(e_controller_index controller_index, long cookie_count, e_cookie_award_type award_type)
{
    if (VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(controller_index);
        c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
        if (player_profile)
        {
            switch (award_type)
            {
            case _cookie_award_type_new_user_loyalty_bonus:
                player_profile->set_new_user_loyalty_bonus(static_cast<short>(cookie_count), true);
                break;
            case _cookie_award_type_generic_bonus:
                player_profile->set_generic_bonus(static_cast<short>(cookie_count), true);
                break;
            }
        }
    }
}

/* ---------- private code */
