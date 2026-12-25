#pragma once
#ifndef __MODEL_DEFINITIONS_H__
#define __MODEL_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\models\models.h"

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MODEL_DEFINITION_TAG = 'hlmt',
};

/* ---------- definitions */

struct s_model_variant_state
{
    long permutation_name;
    unsigned char pad4[8];
};

struct s_model_variant_permutation
{
    long name;
    char runtime_permutation_index;
    unsigned char pad5[7];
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
    unsigned char pad4[16];
    s_tag_block regions;                // 0x14 (20)
    unsigned char pad20[12];
    long instance_group_index;          // 0x2C (44)
    unsigned char pad30[8];
};

struct s_model_instance_group_member
{
    unsigned char pad0[12];
    unsigned long instance_placement_mask[4]; // 0x0C
};

struct s_model_instance_group
{
    unsigned char pad0[8];
    s_tag_block member_list;            // 0x08
    unsigned char pad14[4];
};

struct s_model_permutation
{
    long name;                          // 0x00
    unsigned char pad4[1];
    char collision_permutation_index;   // 0x05
    unsigned char pad6[2];
};

struct s_model_region
{
    long name;                          // 0x00
    char collision_region_index;        // 0x04
    unsigned char pad5[3];
    s_tag_block permutations;           // 0x08
};



/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MODEL_DEFINITIONS_H__
