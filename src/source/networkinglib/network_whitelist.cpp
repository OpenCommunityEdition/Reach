/* ---------- headers */

#include "networkinglib\network_whitelist.h"

#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool network_whitelist_initialize(void)
{
    return true;
}

void network_whitelist_dispose(void)
{
}

void network_whitelist_update(void)
{
}

e_whitelist_state network_whitelist_get_state(void)
{
    return _whitelist_state_6;
}

bool network_whitelist_are_activities_permitted(c_flags<e_restricted_activity, unsigned char, k_restricted_activity_count> activities)
{
    bool permitted = false;
    c_flags<e_restricted_activity, unsigned char, k_restricted_activity_count> permitted_activities = network_whitelist_get_permitted_activities();
    permitted = (permitted_activities & activities) == activities;
    return permitted;
}

c_flags<e_restricted_activity, unsigned char, k_restricted_activity_count> network_whitelist_get_permitted_activities(void)
{
    c_flags<e_restricted_activity, unsigned char, k_restricted_activity_count> activities(0);
    activities.set_all();
    activities.set(_restricted_activity_2, false);
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (user_interface_controller_get_bungienet_user(controller_index).test(_bungienet_user_flag_6_bit))
        {
            activities.set(_restricted_activity_2, true);
        }
    }
    return activities;
}

/* ---------- private code */
