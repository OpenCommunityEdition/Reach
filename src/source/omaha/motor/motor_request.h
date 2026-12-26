#ifndef __MOTOR_REQUEST_H__
#define __MOTOR_REQUEST_H__
#pragma once

/* ---------- headers */

#include "omaha\motor\action_system.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\motor_programs.h"

/* ---------- constants */

/* ---------- definitions */

class c_motor_request_base
{
public:
    virtual void const * cast_to(e_motor_task task) const;
    bool valid(void) const;

    bool m_valid;
    bool m_force;
    e_motor_task m_task;
    e_action m_action;
};

class c_motor_request_leap : public c_motor_request_base
{
public:
    real_point3d destination;
    vector3d destination_normal;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MOTOR_REQUEST_H__

