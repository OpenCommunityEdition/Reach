#pragma once
#ifndef __GAME_DIRECTOR_H__
#define __GAME_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\director.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_director :
    public c_director
{
public:
    static e_camera_mode get_dead_desired_camera_mode(long dead_unit_index, e_output_user_index output_user_index);
};

/* ---------- prototypes */

extern bool game_director_get_player_cinematic_camera_position(long player_index, real_point3d * position, vector3d * forward);
extern bool game_director_get_player_firefight_start_camera_position(long player_index, real_point3d * position, vector3d * forward);
extern bool game_director_get_player_multiplayer_start_camera_position(long player_index, real_point3d * position, vector3d * forward);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_DIRECTOR_H__

