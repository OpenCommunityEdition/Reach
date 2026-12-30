#pragma once
#ifndef __CHUD_MOTION_SENSOR_H__
#define __CHUD_MOTION_SENSOR_H__

/* ---------- headers */

#include "omaha\game\player_mapping.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_chud_navpoint_manager;

class c_chud_motion_sensor
{
public:
    enum
    {
        k_history_count = 10,
        k_max_tracked_entities_per_motion_sensor = 20,
        k_max_blips_per_history = 16,
        k_max_custom_blips_count = 20,
        k_max_scripted_pings_count = 10
    };

    enum e_motion_sensor_tracking_flags
    {
        _track_moving_friendlies_bit = 0,
        _track_moving_enemies_bit,
        _track_stationary_friendlies_bit,
        _track_stationary_enemies_bit,
        _track_moving_neutral_vehicles_bit,
        k_motion_sensor_tracking_flags_count
    };

    enum e_blip_type
    {
        _blip_type_none = -1,
        _blip_type_self = 0,
        _blip_type_friend,
        _blip_type_enemy,
        _blip_type_neutral,
        _blip_type_fireteam,
        _blip_type_custom_onscreen,
        _blip_type_custom_offscreen,
        _blip_type_ping,
        k_blip_type_count
    };

    enum e_blip_size
    {
        _blip_size_normal = 0,
        _blip_size_small,
        _blip_size_large,
        k_blip_size_count
    };

    enum e_blip_shape
    {
        _blip_shape_none = -1,
        _blip_shape_normal = 0,
        _blip_shape_waypoint_onscreen,
        _blip_shape_waypoint_offscreen,
        _blip_shape_ping,
        k_blip_shape_count = 6
    };

    struct s_motion_sensor_tracked_entity
    {
        long tracked_object_index;
        float squared_distance;
        long ping_timer;
    };

    struct s_motion_sensor_blip
    {
        s_motion_sensor_blip(void);

        real_point3d position;
        float yaw;
        c_enum<e_blip_type, unsigned char, 0, k_blip_type_count> blip_type;
        c_enum<e_blip_size, unsigned char, 0, k_blip_size_count> blip_size;
        c_enum<e_blip_shape, unsigned char, 0, k_blip_shape_count> blip_shape;
        unsigned char pad_13;
        float squared_distance;
    };

    struct s_motion_sensor_history
    {
        s_motion_sensor_history(void);
        s_motion_sensor_blip * create_new_blip(real_point3d const & position);

        long blip_count;
        s_motion_sensor_blip blips[k_max_blips_per_history];
    };

    struct s_motion_sensor_scripted_ping
    {
        s_motion_sensor_scripted_ping(void);

        long object_index;
        real_point3d position;
        float yaw;
        long start_time;
        long duration;
        float scale;
        c_enum<e_blip_type, unsigned char, 0, k_blip_type_count> blip_type;
        c_enum<e_blip_size, unsigned char, 0, k_blip_size_count> blip_size;
        c_enum<e_blip_shape, unsigned char, 0, k_blip_shape_count> blip_shape;
        unsigned char pad_23;
    };

    c_chud_motion_sensor(void);
    void initialize(e_output_user_index user_index);
    void reset(void);
    bool enemies_nearby(void);
    bool slow_moving_boardable_enemy_vehicles_nearby(void);
    static bool should_use_3d_motion_tracker(e_output_user_index user_index);
    static bool relative_to_player_camera_space(e_output_user_index user_index);
    void invalidate(void);
    bool should_use_vehicle_3d_motion_tracker(void);
    void update(bool find_new_objects, c_chud_navpoint_manager const * navpoint_manager);
    static bool object_velocity_exceeds_threshold(long object_index);
    void submit_scripted_ping(long object_index, long duration, float scale);

private:
    bool get_sensor_origin(real_point3d * sensor_origin);
    void invalidate_tracked_entity(long tracked_entity_index);
    void object_get_position(long object_index, real_point3d * position);
    float get_gutter_distance_squared(long object_index);
    bool object_should_be_tracked(long object_index);
    long new_tracked_entity(long object_index);
    void update_tracked_entity(long tracked_entity_index);
    void update_user_properties(void);
    void update_scripted_pings(void);
    void update_tracked_entities(bool find_new_objects);
    bool entity_is_equipment(long tracked_entity_index);
    long object_get_scripted_ping_time(long object_index);
    bool entity_create_blip(long history_index, real_point3d const * position, float yaw);
    bool entity_create_blip(long tracked_entity_index, long history_index, float yaw);
    bool create_custom_blip(real_point3d const * custom_point, s_motion_sensor_blip * dest_blip, float yaw);
    bool entity_should_ping(long tracked_entity_index) const;
    void entity_create_ping_blip(long history_index, s_motion_sensor_blip const * source_blip);
    void build_new_history(c_chud_navpoint_manager const * navpoint_manager);
    e_blip_type object_get_blip_type(long object_index);
    static e_blip_size object_get_blip_size(long object_index);
    bool object_should_show_on_sensor(long object_index);
    void set_radar_distance(float radar_distance);
    bool scripted_ping_valid(long scripted_ping_index);

    s_motion_sensor_tracked_entity m_tracked_entities[k_max_tracked_entities_per_motion_sensor];
    s_motion_sensor_history m_histories[k_history_count];
    s_motion_sensor_blip m_custom_blips[k_max_custom_blips_count];
    s_motion_sensor_scripted_ping m_scripted_pings[k_max_scripted_pings_count];
    float m_custom_blip_alphas[k_max_custom_blips_count];
    c_flags<e_motion_sensor_tracking_flags, unsigned long, k_motion_sensor_tracking_flags_count> m_multiplayer_tracking_flags;
    long m_custom_blip_count;
    e_output_user_index m_user_index;
    long m_player_index;
    long m_recent_history_index;
    float m_radar_distance;
    float m_oo_radar_distance;
    float m_gutter_distance;
    float m_vehicle_gutter_distance;
    float m_user_yaw;
    real_point3d m_sensor_origin;
    bool m_should_use_vehicle_3d_motion_tracker;
};

/* ---------- prototypes */

extern void chud_add_noisemaker_zone(long player_index, long object_index, union real_point3d const * center, float radius, float duration, long count);

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_MOTION_SENSOR_H__

