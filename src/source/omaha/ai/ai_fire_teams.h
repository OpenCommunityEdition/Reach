#pragma once
#ifndef __AI_FIRE_TEAMS_H__
#define __AI_FIRE_TEAMS_H__

#include "omaha\math\real_math.h"

static float const k_leader_ideal_fraction_value = 0.8f;
static float const k_leader_ideal_fraction = k_leader_ideal_fraction_value;
static float const k_leader_combat_range_scale = k_cosine60;

extern void ai_fire_team_debug_render(long fire_team_index);

#endif // __AI_FIRE_TEAMS_H__
