#pragma once
#ifndef __AIRSTRIKE_H__
#define __AIRSTRIKE_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    AIRSTRIKE_DEFINITION_TAG = 'airs',
};

enum e_airstrike_battery_state
{
    _airstrike_battery_state_idle = 0,
    _airstrike_battery_state_warmup = 1,
    _airstrike_battery_state_firing = 2,
    _airstrike_battery_state_fire_recovery = 3,
    _airstrike_battery_state_payload_arrived = 4,
    _airstrike_battery_state_cooldown = 5,
    _airstrike_battery_state_out_of_ammo = 6,
    k_airstrike_battery_state_count = 7,
};

/* ---------- definitions */

struct s_airstrike_battery_state_string_resolver
{
    static void to_string(e_airstrike_battery_state value, c_static_string<64> * buffer);
};

typedef c_enum<e_airstrike_battery_state, long, _airstrike_battery_state_idle, k_airstrike_battery_state_count, s_airstrike_battery_state_string_resolver> c_airstrike_battery_state;

struct s_airstrike_battery_definition
{
    enum
    {
        max_fire_locations = 16,
    };

    float launch_radius;
    float launch_z_height;
    float launch_warmup;
    float launch_arrival;
    float launch_cooldown;
    float launch_duration;
    long shots_per_launch;
    long initial_launches;
    s_tag_reference fire_effect;
    s_tag_block fire_offsets;
    s_tag_reference request_weapon;
};

struct s_airstrike_system_definition
{
    s_tag_block batteries;
};

struct s_airstrike_battery
{
    c_airstrike_battery_state state;
    long timer;
    long launch_start_time;
    s_damage_owner damage_owner;
    long launches_remaining;
    long shots_fired;
    long target_projectile_index;
    real_point3d target_position;
};

struct s_airstrike_system
{
    enum
    {
        max_airstrike_batteries = 1,
    };

    bool enabled;
    long definition_index;
    s_airstrike_battery batteries[max_airstrike_batteries];
};

/* ---------- prototypes */

extern void __tls_set_g_airstrike_system_allocator(void * new_address);
extern void airstrike_initialize(void);
extern void airstrike_dispose(void);
extern void airstrike_initialize_for_new_map(void);
extern void airstrike_dispose_from_old_map(void);
extern void airstrike_update(void);
extern void airstrike_enable(bool enable);
extern bool airstrike_is_enabled(void);
extern bool airstrike_launch_is_available(void);
extern long airstrike_find_available_battery(void);
extern bool airstrike_launch_is_underway(void);
extern bool airstrike_launch_is_disabled(void);
extern long airstrike_launch_state(void);
extern long airstrike_launches_remaining(void);
extern void airstrike_set_launches_remaining(long count);
extern float airstrike_launch_warmup_percentage_remaining(void);
extern float airstrike_launch_fire_count_percentage(void);
extern bool airstrike_weapons_exist(void);
extern real_point3d airstrike_get_target_position(void);
extern bool airstrike_request_launch(long projectile_index, s_damage_owner const * damage_owner, real_point3d * target_position);
extern void aistrike_debug_render(void);
extern bool airstrike_battery_on_new_proc(void * element);

/* ---------- globals */

extern char const * airstrike_battery_state_strings[k_airstrike_battery_state_count];
extern s_tag_block_definition airstrike_block;
extern struct s_tag_reference_definition global_airstrike_reference;
extern s_tag_group airstrike_group;
extern bool debug_airstrike;
extern __declspec(thread) s_airstrike_system * g_airstrike_system;

/* ---------- public code */

#endif // __AIRSTRIKE_H__

