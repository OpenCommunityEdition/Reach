#pragma once
#ifndef __CHALLENGE_DEFINITION_ITERATOR_H__
#define __CHALLENGE_DEFINITION_ITERATOR_H__

#include "omaha\game\challenges\challenge_definitions.h"
#include "omaha\tag_files\tag_groups.h"

enum { CHALLENGE_GLOBALS_DEFINITION_TAG = 'chdg' };

enum e_challenge_category
{
    _challenge_category_bounties = 0,
    _challenge_category_weekly = 1,
    _challenge_category_campaign = 2,
    _challenge_category_survival = 3,
    _challenge_category_multiplayer = 4,
    k_challenge_category_count = 5
};

struct s_challenge_category_definition
{
    long category_name;
    char challenge_category;
    unsigned char unused[3];
    s_tag_block challenges;
};

struct s_challenge_globals_definition
{
    s_tag_block challenge_categories;
};

class c_challenge_definition_iterator
{
public:
    c_challenge_definition_iterator(s_challenge_globals_definition const * globals);
    bool next(void);
    s_challenge_definition const * get(void);
    s_challenge_category_definition const * get_category(void);

private:
    short m_category_index;
    short m_challenge_index;
    s_challenge_globals_definition const * m_globals;
};

extern s_challenge_definition const * challenge_definition_find(long challenge_name);
extern s_challenge_globals_definition const * challenge_globals_definition_try_and_get(void);
extern bool challenge_globals_postprocess(long tag_index, bool for_editor);

#endif // __CHALLENGE_DEFINITION_ITERATOR_H__
