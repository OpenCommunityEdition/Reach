#pragma once
#ifndef __CAMPAIGN_METAGAME_DEFINITIONS_H__
#define __CAMPAIGN_METAGAME_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_campaign_metagame_globals_count = 1
};

/* ---------- definitions */

struct s_campaign_metagame_globals
{
    s_tag_block styles;
    s_tag_block difficulty;
    s_tag_block skulls;
    long friendly_death_point_count;
    long player_death_point_count;
    long player_betrayal_point_count;
    float transient_score_time;
    float emp_kill_window;
};

/* ---------- prototypes */

extern char * campaign_metagame_difficulty_format(long tag_index, __int64 field_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern char * campaign_metagame_skull_format(long tag_index, __int64 field_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern s_campaign_metagame_globals * campaign_metagame_globals_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CAMPAIGN_METAGAME_DEFINITIONS_H__

