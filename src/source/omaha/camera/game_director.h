#pragma once
#ifndef __GAME_DIRECTOR_H__
#define __GAME_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\director.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_game_camera_type
{
    _game_camera_type_default = 0,
    _game_camera_type_1 = 1,
};

/* ---------- definitions */

class c_game_director :
    public c_director
{
public:
    c_game_director(void);
    c_game_director(e_output_user_index output_user_index);

    virtual e_director_mode get_type(void) const;
    virtual void update(float dt);
    virtual bool inhibits_input(void) const;
    virtual bool inhibits_facing(void) const;
    virtual bool should_draw_hud_normal(void) const;
    virtual bool should_draw_hud_saved_film(void) const;

    static e_camera_mode get_dead_desired_camera_mode(long dead_unit_index, e_output_user_index output_user_index);

private:
    long m_unknown_184;
};

/* ---------- prototypes */

extern e_director_perspective director_game_camera_deterministic_with_type(long unit_index, real_point3d * position, vector3d * forward, e_game_camera_type camera_type);

extern bool game_director_get_player_cinematic_camera_position(long player_index, real_point3d * position, vector3d * forward);
extern bool game_director_get_player_firefight_start_camera_position(long player_index, real_point3d * position, vector3d * forward);
extern bool game_director_get_player_multiplayer_start_camera_position(long player_index, real_point3d * position, vector3d * forward);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_DIRECTOR_H__

