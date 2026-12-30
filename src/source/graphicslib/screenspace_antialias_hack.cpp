/* ---------- headers */

#include "graphicslib\screenspace_antialias_hack.h"
#include "graphicslib\render_globals.h"
#include "core\corelib\cseries\cseries_events.h"
#include "baselib\system_time_xenon.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\first_person_weapons.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\objects.h"
#include "omaha\render\render_cameras.h"

/* ---------- constants */

enum
{
    k_first_person_weapon_trigger_marker_id = 0x101,
    k_special_object_marker_id = 0x4AC,
    k_missing_marker_event_interval_ms = 10000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

float c_screenspace_antialias_scale_hack::first_person_speed_mapping_offset = -0.0005f;
float c_screenspace_antialias_scale_hack::first_person_speed_mapping_scale = 0.55f;
float c_screenspace_antialias_scale_hack::special_object_speed_mapping_offset = -0.0005f;
float c_screenspace_antialias_scale_hack::special_object_speed_mapping_scale = 4.3f;

c_screenspace_antialias_scale_hack g_screenspace_antialias_scale_hack;

/* ---------- public code */

void c_screenspace_antialias_scale_hack::update_speed_first_person_weapon(
    e_output_user_index user_index,
    long object_index,
    vector3d * out_speed)
{
    s_cache_entry * entry = &m_first_person_entries[user_index];
    long frame_index = c_render_globals::get_frame_index();

    if (entry->last_frame_index == frame_index)
    {
        *out_speed = entry->last_speed;
    }
    else
    {
        object_marker marker;
        if (first_person_weapon_get_markers_by_string_id(user_index, k_first_person_weapon_trigger_marker_id, &marker, 1) == 1)
        {
            update_speed_internal(entry, object_index, marker, out_speed);
            entry->last_frame_index = frame_index;
        }
        else
        {
            *out_speed = *global_zero_vector3d;

            static unsigned long last_error_time = 0;
            if (system_milliseconds() > last_error_time + k_missing_marker_event_interval_ms)
            {
                generate_event(
                    _event_error,
                    "render:first_person_weapons: didn't find trigger marker for weapon for antialias scale hack index: 0x%x, description: %s",
                    object_index,
                    object_describe(object_index));
                last_error_time = system_milliseconds();
            }
        }
    }
}

void c_screenspace_antialias_scale_hack::update_speed_special_object(
    e_output_user_index user_index,
    long object_index,
    vector3d * out_speed)
{
    *out_speed = *global_zero_vector3d;

    object_marker marker;
    if (object_get_markers_by_string_id(object_index, k_special_object_marker_id, &marker, 1) == 1)
    {
        s_cache_entry * entry;
        long frame_index = c_render_globals::get_frame_index();
        entry = NULL;

        for (long index = 0; index < k_maximum_special_object_cache_entries; index++)
        {
            if (m_special_object_entries[user_index][index].object_index == object_index)
            {
                entry = &m_special_object_entries[user_index][index];
                break;
            }
        }

        if (entry == NULL)
        {
            s_cache_entry * oldest = NULL;
            long oldest_frame_index = frame_index - 1;

            for (long index = 0; index < k_maximum_special_object_cache_entries; index++)
            {
                if (m_special_object_entries[user_index][index].last_frame_index < oldest_frame_index)
                {
                    oldest = &m_special_object_entries[user_index][index];
                    oldest_frame_index = m_special_object_entries[user_index][index].last_frame_index;
                }
            }

            if (oldest != NULL)
            {
                oldest->last_position = marker.matrix.position;
                oldest->object_index = object_index;
                oldest->last_frame_index = frame_index;
                oldest->last_speed = *global_zero_vector3d;
            }
        }
        else if (entry->last_frame_index == frame_index)
        {
            *out_speed = entry->last_speed;
        }
        else
        {
            update_speed_internal(entry, object_index, marker, out_speed);
            entry->last_frame_index = frame_index;
        }
    }
    else
    {
        long parent_object_index = static_cast<object_datum *>(object_get_and_verify_type_const(object_index, static_cast<unsigned long>(NONE)))->object.parent_object_index;
        if (parent_object_index != NONE)
        {
            update_speed_special_object(user_index, parent_object_index, out_speed);
        }
    }
}

/* ---------- private code */

void c_screenspace_antialias_scale_hack::update_speed_internal(
    s_cache_entry * entry,
    long object_index,
    object_marker & marker,
    vector3d * out_speed)
{
    XMVECTOR position;
    position.x = marker.matrix.position.x;
    position.y = marker.matrix.position.y;
    position.z = marker.matrix.position.z;
    position.w = 1.0f;

    position = XMVector3Transform(position, c_player_view::get_current()->m_rasterizer_projection.m_world_to_camera);

    real_point3d current_position;
    current_position.x = position.x;
    current_position.y = position.y;
    current_position.z = position.z;

    vector3d speed;
    vector_from_points3d(&current_position, &entry->last_position, &speed);

    entry->last_speed = speed;
    *out_speed = entry->last_speed;
    entry->last_position = current_position;
    entry->object_index = object_index;
}
