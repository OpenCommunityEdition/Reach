#pragma once
#ifndef __PLAYER_MODEL_WIDGET_H__
#define __PLAYER_MODEL_WIDGET_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_model_camera_state;

struct s_cui_player_model_camera_settings_definition
{
    unsigned char m_data[0x5C];
    real m_field_5C;
};

struct s_cui_player_model_control_settings_definition;

class c_player_model_widget
{
public:
    static void get_settings(
        s_cui_player_model_camera_settings_definition const ** out_camera_settings,
        s_cui_player_model_control_settings_definition const ** out_control_settings,
        long camera_name,
        long controls_name,
        long arg5,
        long arg6,
        long arg7);

    static void calculate_camera_orientation(
        s_cui_player_model_camera_settings_definition const * camera_settings,
        s_cui_player_model_control_settings_definition const * control_settings,
        real pitch_or_zoom,
        real yaw,
        long biped_name,
        s_player_model_camera_state * out_camera_state);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_WIDGET_H__
