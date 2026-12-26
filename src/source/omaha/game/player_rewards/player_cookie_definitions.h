#pragma once
#ifndef __PLAYER_COOKIE_DEFINITIONS_H__
#define __PLAYER_COOKIE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    COOKIE_GLOBALS_DEFINITION_TAG = 'cook'
};

/* ---------- definitions */

struct s_cookie_award_definition
{
    long name;
    long cookie_amount;
};

struct s_cookie_globals_definition
{
    s_tag_block cookie_awards;
};

/* ---------- prototypes */

extern long cookie_globals_get_cookie_award_definition_index_by_name(s_cookie_globals_definition const * globals, long name);
extern s_cookie_award_definition const * cookie_globals_get_cookie_award_definition_by_name(s_cookie_globals_definition const * globals, long name);
extern s_cookie_globals_definition const * cookie_globals_try_and_get(void);
/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_COOKIE_DEFINITIONS_H__

