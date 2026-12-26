#pragma once
#ifndef __DAMAGE_EFFECT_OBSTACLES_H__
#define __DAMAGE_EFFECT_OBSTACLES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct obstacles;

class c_damage_effect_obstacles
{
public:
    struct damage_effect_obstacle
    {
        short num_members;
        real_point3d position;
        float radius;
    };

private:
    short m_obstacle_count;
    damage_effect_obstacle m_obstacles[32];

    float const effect_score_obstacle(real_point3d const * position, float radius, short index);
    void effect_add_to_obstacle(real_point3d const * position, float radius, short index);
    void effect_create_new_obstacle(real_point3d const * position, float radius);

public:
    c_damage_effect_obstacles(void);
    void add_effect(real_point3d const * position, float radius);
    void debug_render(void);
    void get_effect_obstacles_in_sphere(obstacles * obstacle_list, real_point3d const * center, float radius);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DAMAGE_EFFECT_OBSTACLES_H__

