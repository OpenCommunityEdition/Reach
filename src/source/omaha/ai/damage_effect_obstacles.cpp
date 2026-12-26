/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\damage_effect_obstacles.cpp"

#include <string.h>

#include "omaha\ai\damage_effect_obstacles.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\ai\path_obstacles.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\render\render_debug.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static float const k_max_obstacle_score = 1.0f;
static float const k_obstacle_radius_max = 3.0f;
static float const k_obstacle_radius_scale = 2.0f;
static float const k_obstacle_member_scale = 10.0f;
static float const k_min_obstacle_membership_radius = 1.0f;

/* ---------- public code */

c_damage_effect_obstacles::c_damage_effect_obstacles(void)
{
    m_obstacle_count = 0;
    memset(m_obstacles, 0, sizeof(m_obstacles));
}

void c_damage_effect_obstacles::add_effect(real_point3d const * position, float radius)
{
    float best_score = 0.0f;
    short best_index = NONE;
    for (short index = 0; index < m_obstacle_count; index++)
    {
        float score = effect_score_obstacle(position, radius, index);
        if (score > best_score)
        {
            best_index = index;
            best_score = score;
        }
    }

    if (best_index != NONE)
    {
        effect_add_to_obstacle(position, radius, best_index);
    }
    else if (static_cast<unsigned int>(m_obstacle_count) < NUMBEROF(m_obstacles))
    {
        effect_create_new_obstacle(position, radius);
    }
}

float const c_damage_effect_obstacles::effect_score_obstacle(real_point3d const * position, float radius, short index)
{
    damage_effect_obstacle * obstacle = 0;
    float score = 0.0f;

    assert_tag_debug_untracked_jul_11_2011(68, index<m_obstacle_count);

    obstacle = &m_obstacles[index];
    float distance = distance3d(position, &obstacle->position);
    if (distance < k_min_obstacle_membership_radius)
    {
        score = k_max_obstacle_score;
    }
    else if (distance < obstacle->radius)
    {
        score = PIN(k_obstacle_member_scale * obstacle->num_members / distance, 0.0f, k_max_obstacle_score);
    }
    return score;
}

void c_damage_effect_obstacles::effect_add_to_obstacle(real_point3d const * position, float radius, short index)
{
    assert_tag_debug_untracked_jul_11_2011(90, VALID_INDEX(index, NUMBEROF(m_obstacles)));
    m_obstacles[index].num_members++;
}

void c_damage_effect_obstacles::effect_create_new_obstacle(real_point3d const * position, float radius)
{
    assert_tag_debug_untracked_jul_11_2011(100, m_obstacle_count<NUMBEROF(m_obstacles));

    short index = m_obstacle_count++;
    assert_tag_debug_untracked_jul_11_2011(103, VALID_INDEX(index, NUMBEROF(m_obstacles)));

    m_obstacles[index].num_members = 1;
    m_obstacles[index].position = *position;
    m_obstacles[index].radius = CEILING(k_obstacle_radius_scale * radius, k_obstacle_radius_max);
}

void c_damage_effect_obstacles::debug_render(void)
{
    for (short index = 0; index < m_obstacle_count; index++)
    {
        damage_effect_obstacle * obstacle = &m_obstacles[index];
        render_debug_sphere(false, &obstacle->position, obstacle->radius, global_real_argb_yellow);
    }
}

void c_damage_effect_obstacles::get_effect_obstacles_in_sphere(obstacles * obstacle_list, real_point3d const * center, float radius)
{
    for (short index = 0; index < m_obstacle_count; index++)
    {
        damage_effect_obstacle * obstacle = &m_obstacles[index];
        if (point_in_sphere(&obstacle->position, center, obstacle->radius + radius))
        {
            obstacles_add_disc(obstacle_list, NONE, 0, &obstacle->position, obstacle->radius);
        }
    }
}

/* ---------- private code */
