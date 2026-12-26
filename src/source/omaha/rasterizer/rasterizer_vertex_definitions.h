#pragma once
#ifndef __RASTERIZER_VERTEX_DEFINITIONS_H__
#define __RASTERIZER_VERTEX_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\cseries\runtime_platform.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct rasterizer_vertex_register_mapping
{
    unsigned char attribute;
    unsigned char format;
    unsigned char usage;
    unsigned char usage_index;
};

struct rasterizer_vertex_declaration
{
    unsigned char type;
    rasterizer_vertex_register_mapping xenon_mappings[13];
    rasterizer_vertex_register_mapping pc_mappings[13];
};

extern rasterizer_vertex_declaration const * rasterizer_vertex_get_declaration(long vertex_declaration_index);

struct rasterizer_vertex_transparent
{
    real_point3d position;
    vector2d texcoord;
    unsigned long color;
};

struct rasterizer_vertex_screen
{
    real_point2d position;
    unsigned char reserved_08[0x14 - 0x08];
};

/* ---------- prototypes */

extern unsigned char rasterizer_vertex_get_stride_from_declaration_platform(long declaration_type, e_runtime_platform_type platform);
extern unsigned char rasterizer_vertex_get_stride_from_declaration(long declaration_type);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_VERTEX_DEFINITIONS_H__
