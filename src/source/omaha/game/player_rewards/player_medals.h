#pragma once
#ifndef __PLAYER_MEDALS_H__
#define __PLAYER_MEDALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    GAME_MEDAL_GLOBALS_TAG = 'gmeg',
};

/* ---------- definitions */

struct s_game_medal_definition
{
    enum
    {
        k_maximum_game_medal_definitions = 128,
    };

    long name;
    long description;
    float horizontal_scale;
    float vertical_scale;
    char sequence_index;
    char medal_class;
    short rank;
    long maximum_stat_count;
};

struct s_game_medal_globals
{
    s_tag_block medals;
};

class c_game_medal_block_struct_vtable
{
public:
    static bool postprocess_proc(long tag_index, void * address, bool new_tag);
    static bool on_new_proc(void * address);
};

/* ---------- prototypes */

extern long game_medal_definition_get_count(void);
extern s_game_medal_definition const * game_medal_definition_get(long medal_index);
extern long game_medal_definition_find(long medal_name);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MEDALS_H__

