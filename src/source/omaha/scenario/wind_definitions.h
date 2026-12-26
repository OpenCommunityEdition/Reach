#pragma once
#ifndef __WIND_DEFINITIONS_H__
#define __WIND_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    WIND_DEFINITION_TAG = 'wind',
};

/* ---------- definitions */

struct s_wind_definition
{
    unsigned char pad_000[0x68];
    s_tag_reference wind_bitmap;

    static s_wind_definition const * get(long wind_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WIND_DEFINITIONS_H__

