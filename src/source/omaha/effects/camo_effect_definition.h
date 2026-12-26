#pragma once
#ifndef __CAMO_EFFECT_DEFINITION_H__
#define __CAMO_EFFECT_DEFINITION_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"

/* ---------- constants */

enum { CAMO_EFFECT_TAG = 'cmoe' };

/* ---------- definitions */

struct s_camo_function
{
    long input_variable;
    long range_variable;
    c_function_definition mapping;
};

struct s_camo_function_state
{
    float eval_string_id(long string_id, float default_value) const;

    long object_index;
    float render_time;
    float event_time;
};

struct s_camo_effect_definition
{
    static bool on_new(void * address);
    static bool postprocess(long tag_index, void * address, bool new_tag);
    void evaluate(long object_index, float event_time, long * out_camo, long * out_shadow) const;

    unsigned short flags;
    unsigned char pad_02[2];
    s_camo_function active_camo_amount;
    s_camo_function shadow_amount;
};

/* ---------- prototypes */

extern void init_scalar_function(s_camo_function * function, float minimum, float maximum);
extern float eval_scalar_function(s_camo_function const * function, s_camo_function_state const * state);

/* ---------- globals */

extern struct s_tag_block_definition camo_block;
extern struct s_tag_reference_definition global_camo_effect_reference;
extern struct s_tag_group camo_group;

/* ---------- public code */

#endif // __CAMO_EFFECT_DEFINITION_H__

