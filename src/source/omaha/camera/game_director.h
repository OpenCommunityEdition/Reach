#pragma once
#ifndef __GAME_DIRECTOR_H__
#define __GAME_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\director.h"

/* ---------- constants */

/* ---------- definitions */

class c_game_director :
    public c_director
{
public:
    static e_camera_mode get_dead_desired_camera_mode(long dead_unit_index, e_output_user_index output_user_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_DIRECTOR_H__

