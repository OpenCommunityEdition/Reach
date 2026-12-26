#pragma once
#ifndef __OBJECT_ITERATORS_H__
#define __OBJECT_ITERATORS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\object_types.h"

/* ---------- constants */

enum
{
    _object_mask_all = -1,
};

enum e_object_iteration_match_flags
{
    _object_iteration_match_multiplayer_object_bit = 0,
    _object_iteration_match_ordinary_bit = 1,
    _object_iteration_match_player_spawn_location_bit = 2,
    _object_iteration_match_player_initial_spawn_location_bit = 3,
    _object_iteration_match_player_respawn_zone_bit = 4,
    _object_iteration_match_teleporter_receiver_bit = 5,
    _object_iteration_match_teleporter_sender_bit = 6,
    _object_iteration_match_teleporter_2way_bit = 7,
    _object_iteration_match_projectile_or_grenade_bit = 8,
    _object_iteration_match_secondary_objective_bit = 9,
    _object_iteration_match_primary_objective_bit = 10,
    _object_iteration_match_danger_zone_bit = 11,
    _object_iteration_match_named_location_area_bit = 12,
    _object_iteration_match_safe_or_kill_volume_bit = 13,
    _object_iteration_match_cinematic_camera_position_bit = 14,
};

/* ---------- definitions */

struct object_datum;

class c_object_iterator_base
{
public:
    long get_index(void) const
    {
        return m_iterator.index;
    }

protected:
    bool object_iterator_next_with_match_flags_internal(void);
    void object_iterator_begin_internal(unsigned long type_flags, unsigned long header_flags, unsigned long iteration_match_flags, long next_absolute_index);
    bool object_iterator_next_internal(void);
    object_datum * get_datum_internal(void);

private:
    struct s_object_iterator
    {
        unsigned long type_flags;
        unsigned long header_flags;
        unsigned long iteration_match_flags;
        long next_absolute_index;
        long index;
        unsigned long signature;
    };

    object_datum * m_object;
    s_object_iterator m_iterator;
};

template<typename t_object_type>
class c_object_iterator :
    public c_object_iterator_base
{
public:
    void begin(unsigned long type_flags, unsigned char header_flags)
    {
        object_iterator_begin_internal(type_flags, header_flags, 0, NONE);
    }

    bool next(void)
    {
        return object_iterator_next_internal();
    }

    t_object_type * get_datum(void)
    {
        return reinterpret_cast<t_object_type *>(get_datum_internal());
    }
};

template<typename t_object_type>
class c_multiplayer_object_iterator :
    public c_object_iterator_base
{
public:
    void begin(unsigned long type_flags, unsigned char header_flags, unsigned long iteration_match_flags)
    {
        object_iterator_begin_internal(type_flags, header_flags, iteration_match_flags | FLAG(_object_iteration_match_multiplayer_object_bit), NONE);
    }

    bool next(void)
    {
        return object_iterator_next_with_match_flags_internal();
    }

    t_object_type * get_datum(void)
    {
        return reinterpret_cast<t_object_type *>(get_datum_internal());
    }
};

/* ---------- prototypes */

extern void object_delete_immediately(long object_index);
extern e_object_type object_get_type(long object_index);
extern void * object_get_and_verify_type(long object_index, unsigned long type_mask);
extern void * object_get_and_verify_type_const(long object_index, unsigned long type_mask);
extern void * object_try_and_get_and_verify_type(long object_index, unsigned long type_mask);
extern real_point3d * object_get_origin(long object_index, real_point3d * origin);
extern real_point3d * object_get_center_of_mass(long object_index, real_point3d * center_of_mass);
extern real_matrix4x3 * object_get_world_matrix(long object_index, real_matrix4x3 * matrix);
extern void object_get_bounding_sphere(long object_index, real_point3d * center, float * radius);
extern void object_get_velocities(long object_index, vector3d * linear_velocity, vector3d * angular_velocity);
extern bool object_is_at_rest(long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __OBJECT_ITERATORS_H__
