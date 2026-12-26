#pragma once
#ifndef __SCENARIO_KILL_TRIGGER_VOLUMES_H__
#define __SCENARIO_KILL_TRIGGER_VOLUMES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_scenario_kill_volume_test_result
{
    bool inside_hard_kill_volume;
    bool inside_soft_kill_volume;
    bool outside_hard_safe_volumes;
    bool outside_soft_safe_volumes;
};

/* ---------- prototypes */

extern void scenario_kill_trigger_volume_test_object(long object_index, bool is_player, s_scenario_kill_volume_test_result * result);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_KILL_TRIGGER_VOLUMES_H__

