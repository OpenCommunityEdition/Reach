#pragma once
#ifndef __AI_GLOBALS_H__
#define __AI_GLOBALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_ai_global_state
{
    union
    {
    unsigned char pad_00[0x7D8];
        struct
        {
            unsigned char pad_000[0x424];
            long last_placed_squad_index;
        };
    };
};

struct s_ai_globals_definition;

struct s_ai_globals_trait_vision_definition
{
    unsigned char m_data[8];
};

struct s_ai_globals_trait_sound_definition
{
    unsigned char m_data[4];
};

struct s_ai_globals_trait_luck_definition
{
    unsigned char m_data[44];
};

struct s_ai_globals_trait_grenade_definition
{
    unsigned char m_data[28];
};

struct s_ai_globals_data
{
    unsigned char pad_000[0x16C];
    s_tag_block vision_traits;
    s_tag_block sound_traits;
    s_tag_block luck_traits;
    s_tag_block grenade_traits;
};

/* ---------- prototypes */

extern s_ai_globals_data * ai_globals_try_and_get_data(s_ai_globals_definition const * definition);

/* ---------- globals */

extern __declspec(thread) s_ai_global_state * ai_global_state;

/* ---------- public code */

#endif // __AI_GLOBALS_H__

