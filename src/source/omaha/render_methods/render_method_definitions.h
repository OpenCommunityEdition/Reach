#ifndef __RENDER_METHOD_DEFINITIONS_H__
#define __RENDER_METHOD_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_render_method_postprocess_texture
{
    s_tag_reference bitmap_reference;
    unsigned short bitmap_index;
    unsigned char unknown_12[0x18 - 0x12];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_METHOD_DEFINITIONS_H__

