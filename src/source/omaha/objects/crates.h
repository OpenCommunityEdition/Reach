#pragma once
#ifndef __CRATES_H__
#define __CRATES_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\objects\objects.h"

/* ---------- constants */

enum e_crate_flag
{
    _crate_non_collidable_bit = 0,
    _crate_does_not_block_aoe_bit,
    k_crate_flag_count,
};

typedef c_flags_no_init<e_crate_flag, unsigned long, k_crate_flag_count, s_default_enum_string_resolver> c_crate_flags;

/* ---------- definitions */

struct s_scenario_crate;

struct s_crate_data
{
    c_crate_flags flags;                // 0x00
    long self_destruction_timer;        // 0x04
};

struct crate_datum
{
    // The crate fields start in the opaque tail of the generic object layout.
    union
    {
        s_object_data object;
        struct
        {
            unsigned char object_prefix[0x1A8];
            s_crate_data crate; // 0x1A8
        };
    };
};

/* ---------- prototypes */

extern bool crate_new(long crate_index, s_object_placement_data * data, bool * out_of_memory);
extern void crate_place(long crate_index, s_scenario_crate * scenario_crate);
extern bool crate_update(long crate_index);
extern void crate_move(long object_index);
extern short crate_pathfinding_policy(long definition_index, s_scenario_crate const * crate_placement);
extern bool crate_compute_function_value(long crate_index, long function, long function_owner_definition_index, float * value, bool * active, bool * deterministic);
extern bool crate_will_self_destruct(long crate_index);

/* ---------- globals */

/* ---------- public code */

#endif // __CRATES_H__

