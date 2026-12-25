#pragma once
#ifndef __GROUNDED_FRICTION_H__
#define __GROUNDED_FRICTION_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_grounded_friction_definition;

struct s_grounded_friction_update_input
{
    s_grounded_friction_definition * definition;
};

class c_grounded_friction_component
{
public:
    void initialize(long object_index);
    void update(s_grounded_friction_update_input * input);
    void notify_of_acceleration(vector3d const * acceleration, s_grounded_friction_definition * definition);

private:
    bool find_flattest_contact_surface(float * slope);

    long m_object_index;
    unsigned short m_grounded_ticks;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GROUNDED_FRICTION_H__
