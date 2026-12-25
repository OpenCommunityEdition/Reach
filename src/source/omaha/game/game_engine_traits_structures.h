#pragma once
#ifndef __GAME_ENGINE_TRAITS_STRUCTURES_H__
#define __GAME_ENGINE_TRAITS_STRUCTURES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_player_traits;

class c_game_engine_map_override_options
{
public:
    c_player_traits const * get_red_powerup_traits(void) const;
    c_player_traits const * get_blue_powerup_traits(void) const;
    c_player_traits const * get_yellow_powerup_traits(void) const;
    unsigned char get_red_powerup_duration_seconds(void) const;
    unsigned char get_blue_powerup_duration_seconds(void) const;
    unsigned char get_yellow_powerup_duration_seconds(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_TRAITS_STRUCTURES_H__
