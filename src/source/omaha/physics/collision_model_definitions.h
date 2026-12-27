#pragma once
#ifndef __COLLISION_MODEL_DEFINITIONS_H__
#define __COLLISION_MODEL_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    COLLISION_MODEL_DEFINITION_TAG = 'coll',
};

/* ---------- definitions */

struct collision_model_bsp
{
    short node_index;                   // 0x00
    unsigned char pad2[0x6E];
};

struct collision_model_permutation_block
{
    long name;                          // 0x00
    s_tag_block bsps;                   // 0x04
    unsigned char pad10[0x18];
};

struct collision_model_region
{
    long name;                          // 0x00
    s_tag_block permutations;           // 0x04
};

struct collision_model_definition
{
    union
    {
    unsigned char pad0[0x20];
        struct
        {
            unsigned char pad_to_errors[0x04];
            s_tag_block errors;         // 0x04
        };
    };
    s_tag_block regions;                // 0x20 (32)
    unsigned char pad2C[0x18];
    s_tag_block nodes;                  // 0x44 (68)
};

/* ---------- prototypes */

extern void collision_model_fixup(long collision_model_index, long model_index);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISION_MODEL_DEFINITIONS_H__

