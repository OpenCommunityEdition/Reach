#pragma once
#ifndef __SECTOR_H__
#define __SECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_sector_ref
{
public:
    void clear(void);
    bool valid(void) const;

    short bsp_index;
    short sector_index;
};

class c_ai_point3d;
union real_point3d;
union vector3d;
struct collision_result;

/* ---------- prototypes */

extern c_sector_ref sector_from_vector(real_point3d const * origin, vector3d const * vector, c_ai_point3d * point, collision_result & collision);

/* ---------- globals */

/* ---------- public code */

#endif // __SECTOR_H__

