#ifndef __RASTERIZER_GLOBAL_DEFINITIONS_H__
#define __RASTERIZER_GLOBAL_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    RASTERIZER_GLOBALS_TAG = 'rasg'
};

/* ---------- definitions */

class c_rasterizer_globals
{
public:
    s_tag_reference const * get_default_performance_throttles_ref(void) const;

private:
    unsigned char m_pad_00[0x58];
    s_tag_reference m_default_performance_throttles;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_GLOBAL_DEFINITIONS_H__

