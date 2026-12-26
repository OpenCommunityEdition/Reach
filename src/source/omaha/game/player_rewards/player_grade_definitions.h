#pragma once
#ifndef __PLAYER_GRADE_DEFINITIONS_H__
#define __PLAYER_GRADE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\integer_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_player_grade_count = 21
};

enum
{
    k_maximum_player_sub_grades_per_grade = 5,
    PLAYER_GRADE_GLOBALS_DEFINITION_TAG = 'pggd'
};

static long const k_player_grade_bits = required_encoding_bits_for_count(k_player_grade_count);

/* ---------- definitions */

struct s_player_sub_grade_definition
{
    long cookie_threshold;
    long name;
    short sprite_index;
    short pad0;
};

struct s_player_grade_definition
{
    s_tag_block sub_grades;
};

struct s_player_grade_globals_definition
{
    s_tag_block player_grades;
};

/* ---------- prototypes */

extern s_player_grade_globals_definition const * player_grade_globals_try_and_get(void);

#endif // __PLAYER_GRADE_DEFINITIONS_H__
