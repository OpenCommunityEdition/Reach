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

struct s_render_method_definition_category_option
{
    long option_name;
    s_tag_reference option;
    long vertex_function_name;
    long pixel_function_name;
};

struct s_render_method_definition_category
{
    long category_name;
    s_tag_block options;
    long vertex_function_name;
    long pixel_function_name;

    s_render_method_definition_category_option const * get_option(short option_index) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_METHOD_DEFINITIONS_H__

