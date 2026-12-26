#pragma once
#ifndef __AI_FIRE_TEAMS_H__
#define __AI_FIRE_TEAMS_H__

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\ai\ai_directive_manager.h"
#include "omaha\math\real_math.h"

static float const k_leader_ideal_fraction_value = 0.8f;
static float const k_leader_ideal_fraction = k_leader_ideal_fraction_value;
static float const k_leader_combat_range_scale = k_cosine60;

template<typename t_directive_data>
t_directive_data * ai_directive_get_data(ai_directive_datum * ai_directive)
{
    assert_decomp(ai_directive, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_fire_teams.h", 107);
    return reinterpret_cast<t_directive_data *>(ai_directive->pad_8C);
}

extern void ai_fire_team_debug_render(long fire_team_index);

#endif // __AI_FIRE_TEAMS_H__
