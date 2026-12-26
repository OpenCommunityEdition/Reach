#pragma once
#ifndef __VARIANT_DEFINITIONS_H__
#define __VARIANT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_engine_settings_definition
{
    unsigned char pad_00[0x1C];
    s_tag_block sandbox_variants; // 0x1C, s_game_engine_sandbox_variant_definition
    s_tag_block survival_variants; // 0x28, s_game_engine_survival_variant_definition
};

/* ---------- prototypes */

extern s_game_engine_settings_definition const * game_engine_settings_try_and_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __VARIANT_DEFINITIONS_H__

