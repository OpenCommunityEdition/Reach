#pragma once
#ifndef __MODEL_DEFINITIONS_H__
#define __MODEL_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\models\models.h"

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MODEL_DEFINITION_TAG = 'hlmt',
    MAXIMUM_PERMUTATIONS_PER_MODEL_REGION = 32,
    k_number_of_model_states = 5,
    k_number_of_model_state_property_flags = 4,
    _model_state_default = 0,
    _model_permutation_cannot_be_chosen_randomly_bit = 0,
    _model_instance_group_choose_all_members = 1,
    MODEL_ROOT_NODE_INDEX = 0,
};

enum e_model_target_flags
{
    _model_target_headshot_bit = 2,
    k_model_target_flag_count
};

/* ---------- definitions */

struct s_model_permutation_possibility
{
    long region_permutation_index;
    long variant_permutation_index;
    long state;
    long state_property_flags;
    float probability;
};

struct s_model_target
{
    c_flags_no_init<e_model_target_flags, unsigned char, k_model_target_flag_count, s_default_enum_string_resolver> flags; // 0x0
    unsigned char pad_01[3];
    long marker_name; // 0x4
};

struct s_model_variant_state
{
    long permutation_name;
    union
    {
    unsigned char pad4[8];
        struct
        {
            char runtime_permutation_index; // 0x04
            unsigned char state_property_flags; // 0x05
            unsigned short state; // 0x06
            float initial_probability; // 0x08
        };
    };
};

struct s_model_variant_permutation
{
    long name;
    union
    {
        struct
        {
    char runtime_permutation_index;
    unsigned char pad5[7];
        };
        struct
        {
            unsigned char permutation_data[4];
            float probability; // 0x08
        };
    };
    s_tag_block states;                 // 0x0C
    unsigned char pad18[12];
};

struct s_model_variant_region
{
    long name;
    char runtime_region_index;
    unsigned char pad5[3];
    s_tag_block permutations;           // 0x08
    unsigned char pad14[4];
};

struct s_model_variant
{
    long name;                          // 0x00
    union
    {
    unsigned char pad4[16];
        char runtime_variant_region_indices[16]; // 0x04
    };
    s_tag_block regions;                // 0x14 (20)
    unsigned char pad20[12];
    long instance_group_index;          // 0x2C (44)
    unsigned char pad30[8];
};

struct s_model_instance_group_member
{
    union
    {
    unsigned char pad0[12];
        struct
        {
            long subgroup_block_index; // 0x00
            unsigned char pad4[4];
            float probability; // 0x08
        };
    };
    unsigned long instance_placement_mask[4]; // 0x0C
};

struct s_model_instance_group
{
    union
    {
    unsigned char pad0[8];
        struct
        {
            long name; // 0x00
            long choice; // 0x04
        };
    };
    s_tag_block member_list;            // 0x08
    union
    {
    unsigned char pad14[4];
        float total_probability; // 0x14
    };
};

struct s_model_permutation
{
    long name;                          // 0x00
    union
    {
    unsigned char pad4[1];
        unsigned char flags; // 0x04
    };
    char collision_permutation_index;   // 0x05
    unsigned char pad6[2];
};

struct s_model_region
{
    long name;                          // 0x00
    char collision_region_index;        // 0x04
    union
    {
    unsigned char pad5[3];
        char physics_region_index; // 0x05
    };
    s_tag_block permutations;           // 0x08
};



/* ---------- prototypes */

extern long model_definition_get_target_count(struct s_model_definition const * definition);
extern s_model_target const * model_definition_get_target(struct s_model_definition const * definition, long target_index);

/* ---------- globals */

/* ---------- public code */

#endif // __MODEL_DEFINITIONS_H__
