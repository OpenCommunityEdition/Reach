#pragma once
#ifndef __VEHICLE_AUTO_TURRET_H__
#define __VEHICLE_AUTO_TURRET_H__

/* ---------- headers */

#include "omaha\objects\damage_owner.h"

/* ---------- definitions */

struct s_damage_owner;

class c_vehicle_auto_turret
{
public:
    void reset(void);
    void handle_deleted_object(long vehicle_index, long deleted_object_index);
    bool init(long vehicle_index, long trigger_volume, float min_range, float alt_range, float alt_time, long creator_object_index);
    bool control(long vehicle_index);
    bool get_damage_owner(long vehicle_index, s_damage_owner * damage_owner);
    void set_damage_owner(long damage_owner_index);

private:
    float score_target(long vehicle_index, long target_object_index);
    void update_auto_target(long vehicle_index);
    void track_auto_target(long vehicle_index);

    long m_target_object_index;
    long m_last_target_change_time;
    long m_in_range_time;
    long m_target_hold_time;
    s_damage_owner m_damage_owner;
    bool m_damage_owner_set;
    long m_trigger_volume_index;
    float m_min_range;
    float m_alt_range;
    float m_alt_time;
};

#endif // __VEHICLE_AUTO_TURRET_H__
