#pragma once
#ifndef __MEGALOGAMENGINE_OBJECT_DATA_H__
#define __MEGALOGAMENGINE_OBJECT_DATA_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_variable_metadata.h"

/* ---------- constants */

/* ---------- definitions */

struct s_megalo_object_datum
{
    unsigned char m_data_00[0x3C];
    s_variable_values<s_object_variable_traits> m_variables; // 0x3C
    unsigned char m_data_78[0x84 - 0x78];
};

/* ---------- prototypes */

extern s_megalo_object_datum * megalo_object_datum_get(long object_index, bool create_if_missing);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_OBJECT_DATA_H__

