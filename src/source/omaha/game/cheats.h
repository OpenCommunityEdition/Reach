#pragma once
#ifndef __CHEATS_H__
#define __CHEATS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_model_customization_region_permutation;

/* ---------- prototypes */

extern long cheat_drop_tag(unsigned long group_tag, char const * tag_name, char const * variant_name, s_model_customization_region_permutation const * permutations, long permutation_count);
extern void cheat_drop_tag_name(char const * tag_name);

/* ---------- globals */

/* ---------- public code */

#endif // __CHEATS_H__
