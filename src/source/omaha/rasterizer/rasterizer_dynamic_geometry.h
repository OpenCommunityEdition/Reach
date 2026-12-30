#pragma once
#ifndef __RASTERIZER_DYNAMIC_GEOMETRY_H__
#define __RASTERIZER_DYNAMIC_GEOMETRY_H__

#include "omaha\math\real_math.h"
#include "omaha\math\color_math.h"
#include "omaha\interface\user_interface_internal.h"

struct rasterizer_vertex_debug
{
    real_point3d position;
    unsigned long color;
};

#endif // __RASTERIZER_DYNAMIC_GEOMETRY_H__
