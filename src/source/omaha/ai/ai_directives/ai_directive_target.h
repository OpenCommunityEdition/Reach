#pragma once
#ifndef __AI_DIRECTIVE_TARGET_H__
#define __AI_DIRECTIVE_TARGET_H__

/* ---------- headers */

#include "omaha\ai\ai_directive_manager.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct ai_directive_target
{
    long actor_ai_index;
    long squad_ai_index;
    real_point3d leader_origin;
};

/* ---------- prototypes */

extern void ai_directive_target_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_target_activate(long ai_directive_index);
extern void ai_directive_target_deactivate(long ai_directive_index, e_ai_directive_types next_directive);
extern void ai_directive_target_handle_actor_deletion(long ai_directive_index, long actor_index);
extern bool ai_directive_target_data_match(long ai_directive_index, fire_team_directive_data const * directive_data);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIRECTIVE_TARGET_H__

