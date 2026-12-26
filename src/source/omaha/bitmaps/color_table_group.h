#pragma once
#ifndef __COLOR_TABLE_GROUP_H__
#define __COLOR_TABLE_GROUP_H__

/* ---------- headers */

#include "omaha\math\color_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    COLOR_TABLE_TAG = 'colo',
};

/* ---------- definitions */

struct color_table_color
{
    char name[32];
    argb_color real_color;
};

struct color_table
{
    s_tag_block colors;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __COLOR_TABLE_GROUP_H__

