#pragma once
#ifndef __AI_DIRECTIVE_MANAGER_H__
#define __AI_DIRECTIVE_MANAGER_H__

#include "foundation\baselib\datatypes\static_array.h"

#include "omaha\memory\static_arrays.h"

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

enum e_ai_directive_types
{
    _ai_directive_none = 0,
    _ai_directive_enter_vehicle = 1,
    _ai_directive_interact = 2,
    _ai_directive_target = 3,
    _ai_directive_hold_position = 4,
    _ai_directive_objective = 5,
    k_ai_directive_count = 6
};

struct fire_team_directive_data;

struct ai_directive_score
{
    ai_directive_score(void);

    long actor_index;
    float score;
};

struct ai_directive_datum
{
    union
    {
    unsigned char pad_00[0x08];
        struct
        {
            short identifier;
            c_enum<e_ai_directive_types, unsigned short, _ai_directive_none, k_ai_directive_count> directive_type;
            long fire_team_index;
        };
    };
    s_static_array<ai_directive_score, 16> scores;
    long selected_score_index;
    unsigned char pad_8C[0x7C];
};

struct s_ai_directive_program
{
    e_ai_directive_types type;
    void (*evaluate)(long ai_directive_index, fire_team_directive_data const * directive_data);
    void (*activate)(long ai_directive_index);
    void (*deactivate)(long ai_directive_index, e_ai_directive_types new_directive_type);
    void (*handle_actor_deletion)(long ai_directive_index, long actor_index);
    void (*handle_object_deletion)(long ai_directive_index, long object_index);
    bool (*directive_match)(long ai_directive_index, fire_team_directive_data const * directive_data);
    bool (*directive_finished)(long ai_directive_index);
};

template<typename t_directive_data>
extern t_directive_data * ai_directive_get_data(ai_directive_datum * directive);

extern __declspec(thread) struct s_data_array * ai_directive_data;

extern s_ai_directive_program g_ai_directive_none;
extern s_ai_directive_program g_ai_directive_enter_vehicle;
extern s_ai_directive_program g_ai_directive_interact;
extern s_ai_directive_program g_ai_directive_target;
extern s_ai_directive_program g_ai_directive_hold_position;
extern s_ai_directive_program g_ai_directive_objective;
extern s_ai_directive_program * g_ai_directive_program_defitinions[k_ai_directive_count];

extern long ai_directive_new(void);
extern void ai_directive_delete(long ai_directive_index);
extern void ai_directive_setup(long ai_directive_index, long fire_team_index, e_directive_types directive, long target_object_index);
extern bool ai_directive_data_match(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_deactivate(long ai_directive_index, long fire_team_index);
extern void ai_directive_handle_deleted_actor(long ai_directive_index, long actor_index);
extern void ai_directive_handle_deleted_object(long ai_directive_index, long object_index);

extern void ai_directive_program_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_program_activate(long ai_directive_index);
extern void ai_directive_program_deactivate(long ai_directive_index, long new_directive_index);
extern bool ai_directive_program_directive_match(long ai_directive_index, fire_team_directive_data const * directive_data);
extern bool ai_directive_program_directive_finished(long ai_directive_index);
extern void ai_directive_program_handle_actor_deletion(long ai_directive_index, long actor_index);
extern void ai_directive_program_handle_object_deletion(long ai_directive_index, long object_index);
extern s_ai_directive_program const * debug_ai_directive_program_definition_get(e_ai_directive_types directive_type);

extern bool ai_directive_has_been_scored(long ai_directive_index);
extern void ai_directive_scoring_begin(long ai_directive_index);
extern void ai_directive_scoring_end(long ai_directive_index);
extern void ai_directive_score_actor(long ai_directive_index, long actor_index, float score);
extern long ai_directive_get_next_scored_actor(long ai_directive_index);

#endif // __AI_DIRECTIVE_MANAGER_H__
