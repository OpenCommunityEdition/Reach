#pragma once
#ifndef __PATH_OBSTACLES_H__
#define __PATH_OBSTACLES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct obstacles;
union real_point3d;

/* ---------- prototypes */

extern bool obstacles_add_disc(obstacles * obstacle_list, long hint, short flags, real_point3d const * center, float radius);

/* ---------- globals */

/* ---------- public code */

#endif // __PATH_OBSTACLES_H__

