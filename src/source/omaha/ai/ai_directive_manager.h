#pragma once
#ifndef __AI_DIRECTIVE_MANAGER_H__
#define __AI_DIRECTIVE_MANAGER_H__

#include "foundation\baselib\datatypes\static_array.h"

enum e_directive_types
{
    _directive_none = 0,
    _directive_hold = 1,
    _directive_regroup = 2,
    _directive_objective = 3,
    _directive_acquire = 4,
    _directive_target = 5,
    k_directive_type_count = 6
};

struct fire_team_directive_data;

struct ai_directive_score
{
    long actor_index;
    float score;
};

struct ai_directive_datum
{
    unsigned char pad_00[0x08];
    s_static_array<ai_directive_score, 16> scores;
    long selected_score_index;
    unsigned char pad_8C[0x7C];
};

extern __declspec(thread) struct s_data_array * ai_directive_data;

extern long ai_directive_new(void);
extern void ai_directive_delete(long ai_directive_index);
extern void ai_directive_setup(long ai_directive_index, long fire_team_index, e_directive_types directive, long target_object_index);
extern bool ai_directive_data_match(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_deactivate(long ai_directive_index, long fire_team_index);
extern void ai_directive_handle_deleted_actor(long ai_directive_index, long actor_index);
extern void ai_directive_handle_deleted_object(long ai_directive_index, long object_index);

#endif // __AI_DIRECTIVE_MANAGER_H__
