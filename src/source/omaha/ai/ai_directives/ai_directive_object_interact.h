#pragma once
#ifndef __AI_DIRECTIVE_OBJECT_INTERACT_H__
#define __AI_DIRECTIVE_OBJECT_INTERACT_H__

/* ---------- headers */

#include "omaha\ai\ai_directive_manager.h"

/* ---------- constants */

/* ---------- definitions */

struct ai_directive_interact
{
    long object_index;
    long actor_index;
    long interact_mode;
};

/* ---------- prototypes */

void ai_directive_interact_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data);
void arbitrate_interact_directive(long ai_directive_index, long object_index);
void ai_directive_interact_activate(long ai_directive_index);
void ai_directive_interact_deactivate(long ai_directive_index, e_ai_directive_types new_directive);
bool ai_directive_interact_data_match(long ai_directive_index, fire_team_directive_data const * directive_data);
bool ai_directive_interact_finished(long ai_directive_index);
void ai_directive_interact_handle_actor_deletion(long ai_directive_index, long actor_index);
void ai_directive_interact_handle_object_deletion(long ai_directive_index, long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIRECTIVE_OBJECT_INTERACT_H__

