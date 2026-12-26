#pragma once
#ifndef __MODEL_CUSTOMIZATION_H__
#define __MODEL_CUSTOMIZATION_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_maximum_model_customization_region_permutations = 16
};

/* ---------- definitions */

struct s_model_customization_region_permutation
{
    long region_name; // 0x0
    long permutation_name; // 0x4
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MODEL_CUSTOMIZATION_H__
