#pragma once
#ifndef __OBSERVER_H__
#define __OBSERVER_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_observer_result
{
    real_point3d position;
    unsigned char m_data_0C[0x1C - 0x0C];
    vector3d velocity;
    vector3d forward;
    vector3d up;
    float horizontal_field_of_view;
};

/* ---------- prototypes */

extern s_observer_result const * observer_get_camera(e_output_user_index user_index);

/* ---------- globals */

/* ---------- public code */

#endif // __OBSERVER_H__

