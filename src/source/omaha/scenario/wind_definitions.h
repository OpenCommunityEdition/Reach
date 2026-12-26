#pragma once
#ifndef __WIND_DEFINITIONS_H__
#define __WIND_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    WIND_DEFINITION_TAG = 'wind',
};

/* ---------- definitions */

struct s_wind_values;

struct s_wind_definition
{
    union
    {
    unsigned char pad_000[0x68];
        struct
        {
            c_function_definition direction;
            c_function_definition speed;
            c_function_definition bend;
            c_function_definition oscillation;
            c_function_definition frequency;
            float gust_size;
        };
    };
    s_tag_reference wind_bitmap;

    static s_wind_definition const * get(long wind_index);
    static bool postprocess(long tag_index, void * data, bool for_editor);
    static bool initialize_on_new(void * data);
    void update(s_wind_values * values) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WIND_DEFINITIONS_H__

