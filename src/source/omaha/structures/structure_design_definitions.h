#pragma once
#ifndef __STRUCTURE_DESIGN_DEFINITIONS_H__
#define __STRUCTURE_DESIGN_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\structures\structure_physics_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_structure_design
{
    unsigned char m_pad_00[0x30];
    s_structure_design_physics physics;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STRUCTURE_DESIGN_DEFINITIONS_H__

