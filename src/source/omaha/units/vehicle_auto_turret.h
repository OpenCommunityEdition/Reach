#pragma once
#ifndef __VEHICLE_AUTO_TURRET_H__
#define __VEHICLE_AUTO_TURRET_H__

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
};

#endif // __VEHICLE_AUTO_TURRET_H__
