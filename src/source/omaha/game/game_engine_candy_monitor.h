#pragma once
#ifndef __GAME_ENGINE_CANDY_MONITOR_H__
#define __GAME_ENGINE_CANDY_MONITOR_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\object_types.h"

/* ---------- constants */

enum
{
    _object_mask_multiplayer_candy_monitored = FLAG(_object_type_vehicle) | FLAG(_object_type_weapon) | FLAG(_object_type_equipment) | FLAG(_object_type_control) | FLAG(_object_type_crate)
};

/* ---------- definitions */

class c_candy_spawner
{
public:
    enum e_candy_spawner_flags
    {
        _initial_spawn_performed_bit = 0,
        _unique_spawn_object_bit,
        _respawn_timer_starts_on_disturbance_bit,
        _respawn_timer_starts_on_death_bit,
        k_number_of_candy_spawner_flags
    };

    void initialize(void);
    void initialize(long spawned_object_index);
    void update(void);
    bool respawn_timer_starts_on_disturbance(void) const;
    bool respawn_timer_starts_on_death(void) const;
    long get_last_object_spawned_index(void) const;
    void set_last_spawned_object_index(long object_index);
    short get_respawn_timer_seconds(void) const;
    bool monitoring_something(void) const;
    void respawn_timer_update(void);
    bool spawn_object(bool only_spawn_if_safe);
    void debug_render(void) const;
    short get_map_variant_index(void) const;

private:
    c_flags_no_init<e_candy_spawner_flags, char, k_number_of_candy_spawner_flags> m_flags; // 0x0
    long m_map_variant_index; // 0x4
    long m_last_object_spawned_index; // 0x8
    short m_respawn_timer_seconds; // 0xC
    short m_pad; // 0xE
};

class c_candy_monitor
{
public:
    void initialize(long object_index);
    void update(void);
    long get_spawned_object_index(void) const;
    short get_abandoned_seconds(void) const;
    bool disturbed_from_initial_placement(void) const;
    void set_disturbed_from_initial_placement(bool disturbed);
    bool monitoring_something(void) const;
    void abandoned_timer_update(void);
    void abandoned_timer_reset(void);
    void delete_object(bool destroy);
    void debug_render(void) const;

private:
    long m_spawned_object_index; // 0x0
    short m_abandoned_seconds; // 0x4
    bool m_disturbed_from_initial_placement; // 0x6
    bool m_pad[3]; // 0x7
    short m_abandonment_timeout; // 0xA
};

class c_multiplayer_candy_monitor_manager
{
public:
    enum
    {
        k_maximum_number_of_monitored_pieces_of_candy = 715,
        k_insignificant_object_abandonment_threshold_seconds = 10
    };

    void initialize_for_new_map(void);
    static void initialize_for_new_round(void);
    void dispose_from_old_round(void);
    void map_reset(void);
    void update(void);
    void debug_render(void);
    void monitor_object(long map_variant_index, long object_index);
    void detach_object(long object_index);
    static long get_candy_monitor_object_definition_index(long map_variant_index);
    long get_active_object_count(long map_variant_index, long object_definition_index);
    bool quotas_permit_spawn(long map_variant_index, bool * quotas_demand_spawn);
    void try_to_spawn_new_object(long map_variant_index, c_candy_spawner * preferred_spawner);
    c_candy_spawner * spawner_try_and_get(long map_variant_index);
    c_candy_monitor * monitor_try_and_get(long object_index);
    void debug_dump_state_to_disk(void) const;

private:
    s_static_array<c_candy_spawner, k_maximum_number_of_monitored_pieces_of_candy> m_candy_spawners; // 0x0
    s_static_array<c_candy_monitor, k_maximum_number_of_monitored_pieces_of_candy> m_candy_monitors; // 0x2CB0
};

/* ---------- prototypes */

struct s_file_reference;

extern void game_engine_register_object(long object_index);
extern void game_engine_unregister_map_variant_object(long map_variant_index);
extern void game_engine_unregister_object(long object_index);
extern void game_engine_candy_monitor_prepare_for_promotion_to_simulation_authority(void);
extern void game_engine_candy_monitor_debug_dump_state_to_disk(void);
extern long upload_game_engine_candy_monitor_dump_start(long maximum_file_count, s_file_reference * out_file_list);
extern void game_engine_candy_monitor_manager_debug_render(void);
extern bool game_engine_object_is_item_in_inventory(long object_index);

/* ---------- globals */

extern bool debug_objects_spawn_timers;

/* ---------- public code */

#endif // __GAME_ENGINE_CANDY_MONITOR_H__
