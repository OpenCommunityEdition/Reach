#pragma once
#ifndef __SCENARIO_FAUX_DATA_DEFINITIONS_H__
#define __SCENARIO_FAUX_DATA_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    SCENARIO_FAUX_DATA_TAG = 'sFdT',
};

/* ---------- definitions */

struct s_faux_data_lightmap_group_data
{
    unsigned char m_pad_00[0x22 - 0x00];
    short bsp_index;
    unsigned char m_pad_24[0x74 - 0x24];
};

struct s_scenario_faux_data
{
    unsigned char m_pad_00[0x08 - 0x00];
    s_tag_block lightmap_groups;
};

/* ---------- prototypes */

extern s_faux_data_lightmap_group_data * faux_data_find_lightgroup_for_bsp(long faux_data_index, long bsp_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_FAUX_DATA_DEFINITIONS_H__
