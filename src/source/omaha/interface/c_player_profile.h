#ifndef __C_PLAYER_PROFILE_H__
#define __C_PLAYER_PROFILE_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_remappable_button
{
    _remappable_button_left_trigger = 0,
    _remappable_button_right_trigger = 1,
    _remappable_button_left_thumb = 2,
    _remappable_button_right_thumb = 3,
    _remappable_button_a = 4,
    _remappable_button_b = 5,
    _remappable_button_x = 6,
    _remappable_button_y = 7,
    _remappable_button_left_bumper = 8,
    _remappable_button_right_bumper = 9,
    k_remappable_button_count = 10
};

// indexed by button action: jump, switch grenade, switch weapon, context primary, melee attack,
// equipment, throw grenade, fire primary, crouch, scope zoom
static c_enum<e_remappable_button, char, 0, k_remappable_button_count> const k_remappable_action_defaults[] =
{
    _remappable_button_a,
    _remappable_button_x,
    _remappable_button_y,
    _remappable_button_right_bumper,
    _remappable_button_b,
    _remappable_button_left_bumper,
    _remappable_button_left_trigger,
    _remappable_button_right_trigger,
    _remappable_button_left_thumb,
    _remappable_button_right_thumb
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __C_PLAYER_PROFILE_H__

