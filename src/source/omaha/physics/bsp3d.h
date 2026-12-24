#ifndef __BSP3D_H__
#define __BSP3D_H__
#pragma once

struct plane3d;

struct bsp3d
{
};

struct large_bsp3d
{
};

extern plane3d * bsp3d_get_plane_from_designator(bsp3d const * bsp, long plane_designator, bool flipped, plane3d * plane);
extern plane3d * bsp3d_get_plane_from_designator(large_bsp3d const * bsp, long plane_designator, bool flipped, plane3d * plane);

#endif // __BSP3D_H__
