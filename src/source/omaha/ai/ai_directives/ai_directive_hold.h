#pragma once
#ifndef __AI_DIRECTIVE_HOLD_H__
#define __AI_DIRECTIVE_HOLD_H__

/* ---------- headers */

#include "omaha\ai\ai_directive_manager.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct ai_directive_hold
{
    real_point3d position;
    float radius;
};

/* ---------- prototypes */

extern void ai_directive_hold_activate(long ai_directive_index);
extern void ai_directive_hold_deactivate(long ai_directive_index, e_ai_directive_types new_directive_type);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIRECTIVE_HOLD_H__

