#pragma once
#ifndef __EQUIPMENT_DEFINITIONS_H__
#define __EQUIPMENT_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

enum e_multiplayer_powerup_flavor
{
    _powerup_flavor_red = 0,
    _powerup_flavor_blue = 1,
    _powerup_flavor_yellow = 2,
    k_multiplayer_powerup_flavor_count = 3,
    _powerup_flavor_none = -1,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline e_multiplayer_powerup_flavor operator++(e_multiplayer_powerup_flavor & powerup_flavor, int)
{
    e_multiplayer_powerup_flavor previous_powerup_flavor = powerup_flavor;
    powerup_flavor = static_cast<e_multiplayer_powerup_flavor>(powerup_flavor + 1);
    return previous_powerup_flavor;
}

#endif // __EQUIPMENT_DEFINITIONS_H__
