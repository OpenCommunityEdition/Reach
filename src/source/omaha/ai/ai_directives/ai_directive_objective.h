#pragma once
#ifndef __AI_DIRECTIVE_OBJECTIVE_H__
#define __AI_DIRECTIVE_OBJECTIVE_H__

/* ---------- headers */

#include "omaha\ai\ai_directive_manager.h"

/* ---------- constants */

/* ---------- definitions */

struct ai_directive_objective
{
    long object_index;
};

/* ---------- prototypes */

extern void ai_directive_objective_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_objective_activate(long ai_directive_index);
extern void ai_directive_objective_deactivate(long ai_directive_index, e_ai_directive_types new_directive_type);
extern void ai_directive_objective_handle_object_deletion(long ai_directive_index, long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIRECTIVE_OBJECTIVE_H__

