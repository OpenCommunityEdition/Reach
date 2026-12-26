#pragma once
#ifndef __USER_INTERFACE_PLAYER_MODEL_CAMERA_H__
#define __USER_INTERFACE_PLAYER_MODEL_CAMERA_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_model_camera_state
{
    real_point3d model_position;
    real_point3d target;
    real distance;
    vector3d forward;
    vector3d up;
    real field_of_view;
    real yaw;
};

class c_user_interface_player_model_camera
{
public:
    c_user_interface_player_model_camera();
    bool initialize();
    void dispose();
    void update();
    void set_desired_camera_state(s_player_model_camera_state const * state, real transition_time);
    s_player_model_camera_state const * get_current_camera_state();

private:
    s_player_model_camera_state m_current;
    s_player_model_camera_state m_desired;
    real m_transition_time;
    unsigned long m_last_update_time;
};

/* ---------- prototypes */

extern void user_interface_player_model_camera_initialize();
extern void user_interface_player_model_camera_dispose();
extern void user_interface_player_model_camera_initialize_for_new_map();
extern void user_interface_player_model_camera_dispose_from_old_map();
extern void user_interface_player_model_camera_update();
extern c_user_interface_player_model_camera * user_interface_player_model_camera_get();
extern c_user_interface_player_model_camera * user_interface_player_model_camera_try_and_get();

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_PLAYER_MODEL_CAMERA_H__

