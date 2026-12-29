/* ---------- headers */

#include <math.h>
#include <ppcintrinsics.h>
#include <VectorIntrinsics.h>

#include "omaha\physics\havok_proxies.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\flags.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_performance_throttle_definitions.h"
#include "omaha\game\game_time.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\havok.h"
#include "omaha\physics\havok_base.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\physics\physics_models.h"
#include "omaha\profiler\profiler.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_proxies.cpp"

/* ---------- constants */

enum
{
    k_desired_empty_proxy_count = 2,
};

#ifndef TEST_FLAG
#define TEST_FLAG(flags, bit) ((flags).test(bit))
#endif
#ifndef TEST_MASK
#define TEST_MASK(flags, mask) (((flags) & (mask)) != 0)
#endif

/* ---------- definitions */

struct s_havok_proxy_datum
{
    short identifier;
    hkpRigidBody * rigid_body;
    real_matrix4x3 transform;
    long object_index;
    long creation_time;
};

/* ---------- prototypes */

static bool havok_proxy_aquire_internal(long object_index, bool allocate_datum);
static void havok_proxy_release_internal(long object_index, bool release_datum);
static void havok_proxies_apply_hard_key_frame(hkVector4 const & desired_position, hkQuaternion const & desired_orientation, float inverse_delta_time, hkVector4 const & target_linear_velocity, hkpRigidBody * rigid_body);
static bool limit3d(hkVector4 & vector, float length);
static bool is_player_controlled_object(long object_index);
static long object_get_havok_proxy_index(long object_index);

/* ---------- globals */

bool g_havok_proxy_rigid_bodies_active = false;
__declspec(thread) s_data_array * g_havok_proxy_data = NULL;
t_restricted_allocation_manager<k_game_state_update_region, NULL, NULL, &__tls_set_g_havok_proxy_data_allocator> g_havok_proxy_data_allocator;

/* ---------- private variables */

static long const k_minimum_proxy_existance_time = 1;

/* ---------- public code */

void __tls_set_g_havok_proxy_data_allocator(void * new_address)
{
    data_set_new_base_address(&g_havok_proxy_data, static_cast<s_data_array *>(new_address));
}

void havok_proxies_initialize(void)
{
    g_havok_proxy_data = data_new("havok proxies", k_maximum_proxy_count, sizeof(s_havok_proxy_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 60, &g_havok_proxy_data_allocator);
}

void havok_proxies_dispose(void)
{
    data_dispose(g_havok_proxy_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 68);
}

void havok_proxies_initialize_for_new_map(void)
{
    data_make_valid(g_havok_proxy_data);
}

void havok_proxies_dispose_from_old_map(void)
{
    data_make_invalid(g_havok_proxy_data);
}

void havok_proxy_release(long object_index)
{
    havok_proxy_release_internal(object_index, true);
}

static void havok_proxy_release_internal(long object_index, bool release_datum)
{
    long havok_proxy_index = object_get_havok_proxy_index(object_index);

    havok_prepare_fpu_for_update();

    if (havok_proxy_index != NONE)
    {
        s_havok_proxy_datum * havok_proxy = DATUM_GET(g_havok_proxy_data, s_havok_proxy_datum, havok_proxy_index);
        object_datum * object = static_cast<object_datum *>(object_get(object_index));

        assert_tag_debug_untracked_jul_11_2011(174, object_index==havok_proxy->object_index);

        if (havok_proxy->rigid_body != NULL)
        {
            havok_world_remove_entity(havok_proxy->rigid_body);
            reinterpret_cast<hkReferencedObject *>(havok_proxy->rigid_body)->removeReference();
            havok_proxy->rigid_body = NULL;
        }

        if (release_datum)
        {
            object->object.physics_flags.set(_object_has_proxy_bit, false);
            datum_delete(g_havok_proxy_data, havok_proxy_index);
        }
    }

    havok_restore_fpu_from_update();
}

void havok_proxy_rebuild(long object_index)
{
    object_header_datum const * header = DATUM_GET(object_header_data, object_header_datum, object_index);
    object_datum const * object = header->datum;
    if (object->object.physics_flags.test(_object_has_proxy_bit))
    {
        bool active = (header->flags & FLAG(_object_header_active_bit)) != 0;
        bool physical = object->object.physics_flags.test(_object_connected_to_physics_bit);

        if (!active || !physical)
        {
            havok_proxy_release(object_index);
        }
        else
        {
            havok_proxy_release_internal(object_index, false);
            havok_proxy_aquire_internal(object_index, false);
        }
    }
}

static bool havok_proxy_aquire_internal(long object_index, bool allocate_datum)
{
    object_header_datum const * object_header = DATUM_GET(object_header_data, object_header_datum, object_index);
    object_datum * object = object_header->datum;
    bool aquired = false;

    havok_prepare_fpu_for_update();

    if (object->object.havok_component_index != NONE && !TEST_BIT(object_header->flags, _object_header_being_deleted_bit))
    {
        c_havok_component * havok_component = get_havok_component(object->object.havok_component_index);
        long const rigid_body_index = havok_component->get_object_postion_controlling_rigid_body_index();

        if (rigid_body_index != NONE)
        {
            long const havok_proxy_index = allocate_datum ? datum_new(g_havok_proxy_data) : object_get_havok_proxy_index(object_index);

            if (havok_proxy_index != NONE)
            {
                s_havok_proxy_datum * havok_proxy = DATUM_GET(g_havok_proxy_data, s_havok_proxy_datum, havok_proxy_index);
                hkTransform transform;

                if (allocate_datum)
                {
                    assert_tag_debug_untracked_jul_11_2011(129, !TEST_FLAG(object->object.physics_flags, _object_has_proxy_bit));

                    havok_component->get_rigid_body_transform_direct(rigid_body_index, &havok_proxy->transform);
                    havok_proxy->creation_time = game_time_get();
                }

                hkTransform_from_matrix4x3(&transform, &havok_proxy->transform);

                havok_proxy->rigid_body = NULL;
                havok_proxy->object_index = object_index;
                havok_proxy->rigid_body = havok_component->construct_proxy_rigid_body(rigid_body_index);
                havok_proxy->rigid_body->setTransform(transform);

                object->object.physics_flags.set(_object_has_proxy_bit, true);
                havok_world_add_entity(havok_proxy->rigid_body, object->object.physics_flags.test(_object_physics_at_rest_bit));

                aquired = true;
            }
        }
    }

    havok_restore_fpu_from_update();

    return aquired;
}

void havok_proxies_initialize_rigid_bodies(void)
{
    assert_tag_debug_untracked_jul_11_2011(224, !g_havok_proxy_rigid_bodies_active);

    g_havok_proxy_rigid_bodies_active = true;

    c_data_iterator<s_havok_proxy_datum> iterator;
    iterator.begin(g_havok_proxy_data);
    while (iterator.next())
    {
        iterator.get_datum()->rigid_body = NULL;

        if (!havok_proxy_aquire_internal(iterator.get_datum()->object_index, false))
        {
            havok_proxy_release(iterator.get_datum()->object_index);
        }
    }
}

void havok_proxies_dispose_rigid_bodies(void)
{
    assert_tag_debug_untracked_jul_11_2011(248, g_havok_proxy_rigid_bodies_active);

    g_havok_proxy_rigid_bodies_active = false;

    c_data_iterator<s_havok_proxy_datum> iterator;
    iterator.begin(g_havok_proxy_data);

    havok_prepare_fpu_for_update();

    while (iterator.next())
    {
        if (iterator.get_datum()->rigid_body != NULL)
        {
            havok_proxy_release_internal(iterator.get_datum()->object_index, false);
        }
    }

    havok_restore_fpu_from_update();
}

void havok_proxies_dispose_rigid_bodies_fast(void)
{
    assert_tag_debug_untracked_jul_11_2011(273, g_havok_proxy_rigid_bodies_active);

    g_havok_proxy_rigid_bodies_active = false;

    c_data_iterator<s_havok_proxy_datum> iterator;
    iterator.begin(g_havok_proxy_data);

    havok_prepare_fpu_for_update();

    while (iterator.next())
    {
        if (iterator.get_datum()->rigid_body != NULL)
        {
            iterator.get_datum()->rigid_body = NULL;
        }
    }

    havok_restore_fpu_from_update();
}

void havok_proxies_update(void)
{
    s_game_performance_throttle_profile const * throttle_profile = game_performance_throttle_profile_get();
    long const max_proxies = throttle_profile != NULL ? MIN(throttle_profile->maximum_havok_proxy_count, k_maximum_proxy_count) : k_maximum_proxy_count;

    static unsigned short x_mtp_index = profiler_get_index("objects", "hk_proxy", static_cast<e_mt_color>(6));
    c_mtp_profiler_context mt_scope(x_mtp_index);

    vassert_tag_debug_untracked_jul_11_2011(304, max_proxies!=0 || g_havok_proxy_data->actual_count==0, "maximum_proxy_count!=0 || g_havok_proxy_data->actual_count==0");

    if (max_proxies != 0)
    {
        {
            c_object_iterator<unit_datum> unit_iterator;
            unit_iterator.begin(FLAG(_object_type_biped) | FLAG(_object_type_vehicle), 0);
            while (unit_iterator.next() && g_havok_proxy_data->actual_count < max_proxies)
            {
                object_header_datum const * header = DATUM_GET(object_header_data, object_header_datum, unit_iterator.get_index());
                unit_datum const * unit = unit_iterator.get_datum();
                bool const is_dead = unit->object.damage_flags.test(_object_dead_bit);
                bool const being_deleted = TEST_BIT(header->flags, _object_header_being_deleted_bit);
                bool const active = (header->flags & FLAG(_object_header_active_bit)) != 0;
                bool const physical = unit->object.physics_flags.test(_object_connected_to_physics_bit);
                long const empty_proxies = max_proxies - g_havok_proxy_data->actual_count;

                if (unit->object.physics_flags.test(_object_has_proxy_bit))
                {
                    long havok_proxy_index = object_get_havok_proxy_index(unit_iterator.get_index());
                    s_havok_proxy_datum const * havok_proxy = DATUM_GET(g_havok_proxy_data, s_havok_proxy_datum const, havok_proxy_index);

                    if (!active || !physical || is_dead)
                    {
                        havok_proxy_release(unit_iterator.get_index());
                    }
                    else if (empty_proxies < k_desired_empty_proxy_count && game_time_get() > havok_proxy->creation_time + game_seconds_integer_to_ticks(k_minimum_proxy_existance_time) && !is_player_controlled_object(unit_iterator.get_index()))
                    {
                        havok_proxy_release(unit_iterator.get_index());
                    }
                }
                else if (active && physical && !is_dead && !being_deleted)
                {
                    if (empty_proxies > k_desired_empty_proxy_count || (empty_proxies != 0 && is_player_controlled_object(unit_iterator.get_index())))
                    {
                        havok_proxy_aquire(unit_iterator.get_index());
                    }
                }
            }
        }

        {
            float const dt = game_tick_length();
            float const inverse_dt = 1.0f / dt;
            c_data_iterator<s_havok_proxy_datum> iterator;

            iterator.begin(g_havok_proxy_data);
            while (iterator.next())
            {
                s_havok_proxy_datum * havok_proxy = iterator.get_datum();
                object_datum const * object = static_cast<object_datum const *>(object_get(havok_proxy->object_index));

                if (object->object.havok_component_index != NONE && havok_proxy->rigid_body != NULL)
                {
                    if (havok_proxy->rigid_body->isActive() || !object->object.physics_flags.test(_object_physics_at_rest_bit))
                    {
                        c_havok_component const * havok_component = get_havok_component(object->object.havok_component_index);
                        real_matrix4x3 matrix;
                        long const rigid_body_index = havok_component->get_object_postion_controlling_rigid_body_index();
                        hkTransform transform;
                        hkQuaternion quaternion;
                        hkVector4 havok_linear_velocity;
                        real_vector3d angular_velocity;
                        real_vector3d linear_velocity;

                        havok_component->get_rigid_body_transform_direct(rigid_body_index, &matrix);
                        havok_component->get_rigid_body_linear_velocity(rigid_body_index, &linear_velocity);
                        havok_component->get_rigid_body_angular_velocity(rigid_body_index, &angular_velocity);

                        float angular_velocity_magnitude = normalize3d(&angular_velocity);
                        if (angular_velocity_magnitude != 0.0f)
                        {
                            real_matrix4x3 rotation_matrix;
                            matrix4x3_rotation_from_axis_and_angle(&rotation_matrix, &angular_velocity, sine(angular_velocity_magnitude * dt), cosine(angular_velocity_magnitude * dt));
                            matrix3x3_multiply(&rotation_matrix.matrix3x3, &matrix.matrix3x3, &matrix.matrix3x3);
                        }

                        point_from_line3d(&matrix.origin, &linear_velocity, dt, &matrix.origin);
                        hkTransform_from_matrix4x3(&transform, &matrix);
                        quaternion.set(transform.getRotation());
                        hkVector4_from_real_vector3d(&havok_linear_velocity, &linear_velocity);

                        havok_proxies_apply_hard_key_frame(transform.getTranslation(), quaternion, inverse_dt, havok_linear_velocity, havok_proxy->rigid_body);
                    }
                }
            }
        }
    }
}

void havok_proxy_aquire(long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
    if (!object->object.physics_flags.test(_object_has_proxy_bit))
    {
        havok_proxy_aquire_internal(object_index, true);
    }
}

static void havok_proxies_apply_hard_key_frame(hkVector4 const & desired_position, hkQuaternion const & desired_orientation, float inverse_delta_time, hkVector4 const & target_linear_velocity, hkpRigidBody * rigid_body)
{
    float const k_maximum_linear_acceleration = 1.0f;
    float const k_maximum_angular_acceleration = 0.75f * k_pi;
    float const k_maximum_linear_velocity = 3.0f;
    float const k_maximum_angular_velocity = 1.0f * k_pi;

    {
        hkVector4 const & current_linear_velocity = rigid_body->getLinearVelocity();
        float const target_linear_velocity_length_squared = target_linear_velocity.lengthSquared3();
        float maximum_linear_velocity_tilt = 0.0f;
        hkVector4 linear_velocity_difference;
        hkVector4 linear_velocity;
        hkVector4 new_center_of_mass_position;

        new_center_of_mass_position.setRotatedDir(desired_orientation, rigid_body->getCenterOfMassLocal());
        new_center_of_mass_position.add4(desired_position);
        linear_velocity.setSub4(new_center_of_mass_position, rigid_body->getCenterOfMassInWorld());
        linear_velocity.setMul4(inverse_delta_time, linear_velocity);

        if (target_linear_velocity_length_squared > k_real_epsilon * k_real_epsilon)
        {
            hkVector4 target_linear_velocity_normal;
            target_linear_velocity_normal.setMul4(1.0f / square_root(target_linear_velocity_length_squared), target_linear_velocity);

            maximum_linear_velocity_tilt = target_linear_velocity.dot3(linear_velocity);
            maximum_linear_velocity_tilt = MAX(maximum_linear_velocity_tilt, 0.0f);
        }

        linear_velocity_difference.setSub4(linear_velocity, current_linear_velocity);
        limit3d(linear_velocity_difference, k_maximum_linear_acceleration);
        linear_velocity.setAdd4(current_linear_velocity, linear_velocity_difference);
        limit3d(linear_velocity, k_maximum_linear_velocity + maximum_linear_velocity_tilt);
        rigid_body->setLinearVelocity(linear_velocity);
    }

    {
        hkVector4 const & current_angular_velocity = rigid_body->getAngularVelocity();
        hkVector4 angular_velocity_difference;
        hkVector4 angular_velocity;
        hkQuaternion quaternion_difference;
        float angle;

        quaternion_difference.setMulInverse(desired_orientation, rigid_body->getRotation());
        quaternion_difference.normalize();
        angle = quaternion_difference.getAngle();

        if (angle < k_real_epsilon || !quaternion_difference.hasValidAxis())
        {
            angular_velocity.setZero4();
        }
        else
        {
            quaternion_difference.getAxis(angular_velocity);
            angular_velocity.setMul4(angle * inverse_delta_time, angular_velocity);
        }

        angular_velocity_difference.setSub4(angular_velocity, current_angular_velocity);
        limit3d(angular_velocity_difference, k_maximum_angular_acceleration);
        angular_velocity.setAdd4(current_angular_velocity, angular_velocity_difference);
        limit3d(angular_velocity, k_maximum_angular_velocity);
        rigid_body->setAngularVelocity(angular_velocity);
    }
}

static bool limit3d(hkVector4 & vector, float length)
{
    float magnitude_squared = vector.lengthSquared3();

    if (magnitude_squared > length * length)
    {
        vector.mul4(length * reciprocal_square_root(magnitude_squared));
        return true;
    }

    return false;
}

void havok_proxies_move(void)
{
    c_data_iterator<s_havok_proxy_datum> iterator;
    iterator.begin(g_havok_proxy_data);
    while (iterator.next())
    {
        s_havok_proxy_datum * havok_proxy = iterator.get_datum();

        if (havok_proxy->rigid_body != NULL)
        {
            matrix4x3_from_hkTransform(&havok_proxy->transform, &havok_proxy->rigid_body->getTransform());
        }
    }
}

long havok_proxy_rigid_bodies_get(s_static_array<hkpRigidBody *, k_maximum_proxy_count> * rigid_bodies)
{
    long count = 0;
    c_data_iterator<s_havok_proxy_datum> iterator;
    iterator.begin(g_havok_proxy_data);
    while (iterator.next())
    {
        s_havok_proxy_datum * havok_proxy = iterator.get_datum();

        if (havok_proxy->rigid_body != NULL)
        {
            (*rigid_bodies)[count++] = havok_proxy->rigid_body;
        }
    }

    return count;
}

void havok_proxy_get_transform_for_object(long object_index, real_matrix4x3 * transform)
{
    long proxy_datum_index = object_get_havok_proxy_index(object_index);
    assert_tag_debug_untracked_jul_11_2011(554, proxy_datum_index!=NONE);
    s_havok_proxy_datum const * havok_proxy = DATUM_GET(g_havok_proxy_data, s_havok_proxy_datum const, proxy_datum_index);
    *transform = havok_proxy->transform;
}

static bool is_player_controlled_object(long object_index)
{
    bool is_local_player_controlled = false;
    if (TEST_MASK(FLAG(object_get_type(object_index)), _object_type_mask_unit))
    {
        unit_datum const * unit = unit_get(object_index);
        if (unit->unit.player_index != NONE)
        {
            is_local_player_controlled = true;
        }
        else
        {
            unit_passenger_iterator iterator;
            unit_passenger_iterator_new(object_index, &iterator);

            unit_datum const * passenger;
            while ((passenger = unit_passenger_iterator_next(&iterator)) != NULL)
            {
                if (passenger->unit.player_index != NONE)
                {
                    is_local_player_controlled = true;
                    break;
                }
            }
        }
    }

    return is_local_player_controlled;
}

static long object_get_havok_proxy_index(long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get(object_index));
    long havok_proxy_index = NONE;
    if (object->object.physics_flags.test(_object_has_proxy_bit))
    {
        c_data_iterator<s_havok_proxy_datum> iterator;
        iterator.begin(g_havok_proxy_data);
        while (iterator.next())
        {
            if (iterator.get_datum()->object_index == object_index)
            {
                havok_proxy_index = iterator.get_index();
                break;
            }
        }

        assert_tag_debug_untracked_jul_11_2011(620, havok_proxy_index!=NONE);
    }

    return havok_proxy_index;
}

void havok_proxies_render_debug(void)
{
    if (restricted_region_locked_for_current_thread(k_game_state_update_region))
    {
        c_data_iterator<s_havok_proxy_datum> iterator;
        iterator.begin(g_havok_proxy_data);
        while (iterator.next())
        {
            s_havok_proxy_datum * havok_proxy = iterator.get_datum();

            if (havok_proxy->rigid_body != NULL)
            {
                real_matrix4x3 transform;
                matrix4x3_from_hkTransform(&transform, &havok_proxy->rigid_body->getTransform());

                render_debug_physics_shape(
                    havok_proxy->rigid_body->getCollidable()->getShape(),
                    &transform,
                    havok_proxy->rigid_body->isActive() ? global_real_argb_pink : global_real_argb_orange);
            }
        }
    }
}

/* ---------- Havok inline definitions */

void hkVector4::setMul4(hkSimdReal const & s, hkVector4 const & v)
{
    *reinterpret_cast<__vector4 *>(m_quad) = __vmulfp(*reinterpret_cast<__vector4 const *>(v.m_quad), s.getQuad());
}

hkSimdReal hkVector4::lengthSquared3(void) const
{
    hkSimdReal result;
    result.getQuad() = __vmsum3fp(*reinterpret_cast<__vector4 const *>(m_quad), *reinterpret_cast<__vector4 const *>(m_quad));
    return result;
}

void hkVector4::setRotatedDir(hkQuaternion const & q, hkVector4 const & v)
{
    hkVector4 minusHalf;
    minusHalf.getQuad() = hkQuadRealMinusHalf;
    hkVector4 qreal;
    qreal.setBroadcast(q.m_vec, 3);
    hkVector4 w2;
    w2.setAddMul4(minusHalf, qreal, qreal);
    hkVector4 ret;
    ret.setMul4(v, w2);
    hkVector4 qimag_dot_v;
    qimag_dot_v.getQuad() = q.getImag().dot3(v).getQuad();
    qimag_dot_v.broadcast(0);
    ret.addMul4(qimag_dot_v, q.getImag());
    hkVector4 t;
    t.setCross(q.getImag(), v);
    ret.addMul4(qreal, t);
    setAdd4(ret, ret);
}

__vector4 & hkVector4::getQuad(void)
{
    return *reinterpret_cast<__vector4 *>(m_quad);
}

void hkVector4::addMul4(hkVector4 const & a, hkVector4 const & b)
{
    *reinterpret_cast<__vector4 *>(m_quad) = __vmaddfp(*reinterpret_cast<__vector4 const *>(a.m_quad), *reinterpret_cast<__vector4 const *>(b.m_quad), *reinterpret_cast<__vector4 const *>(m_quad));
}

void hkVector4::setAddMul4(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c)
{
    *reinterpret_cast<__vector4 *>(m_quad) = __vmaddfp(*reinterpret_cast<__vector4 const *>(b.m_quad), *reinterpret_cast<__vector4 const *>(c.m_quad), *reinterpret_cast<__vector4 const *>(a.m_quad));
}

void hkVector4::broadcast(int i)
{
    setBroadcast(*this, i);
}

void hkQuaternion::setMulInverse(hkQuaternion const & q0, hkQuaternion const & q1)
{
    hkVector4 xyz;
    xyz.setCross(q1.getImag(), q0.getImag());
    xyz.subMul4(q0.m_vec.getSimdAt(3), q1.getImag());
    xyz.addMul4(q1.m_vec.getSimdAt(3), q0.getImag());
    hkVector4 w;
    w.setAll(q0.m_vec.dot4(q1.m_vec));
    m_vec.setXYZW(xyz, w);
}

void hkVector4::subMul4(hkSimdReal const & s, hkVector4 const & b)
{
    *reinterpret_cast<__vector4 *>(m_quad) = __vnmsubfp(*reinterpret_cast<__vector4 const *>(b.m_quad), s.getQuad(), *reinterpret_cast<__vector4 const *>(m_quad));
}

hkSimdReal hkVector4::dot4(hkVector4 const & a) const
{
    hkSimdReal result;
    result.getQuad() = __vmsum4fp(*reinterpret_cast<__vector4 const *>(m_quad), *reinterpret_cast<__vector4 const *>(a.m_quad));
    return result;
}

float hkQuaternion::getAngle(void) const
{
    float angle = hkMath::fabs(m_vec(3));
    angle = hkMath::acos(angle);
    angle *= 2.0f;
    return angle;
}

float hkMath::fabs(float r)
{
    return fabsf(r);
}

float hkMath::acos(float r)
{
    if (hkMath::fabs(r) >= 1.001f)
    {
        if (hkError::getInstance().message(
                hkError::MESSAGE_ASSERT,
                0x41278654,
                "hkMath::fabs(r) < 1.001f",
                "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Math/Functions/hkFpuMathFuncs.inl",
                72))
        {
            __debugbreak();
        }
    }
    if (hkMath::fabs(r) >= 1.0f)
    {
        r = (r > 0.0f) ? 0.0f : 3.1415927410125732f;
        return r;
    }
    return acosf(r);
}

hkBool hkQuaternion::hasValidAxis(void) const
{
    return m_vec.length3() > 1.1920928955078125e-07f;
}

void hkQuaternion::getAxis(hkVector4 & axis) const
{
    hkVector4 axis_tmp;
    if (!hasValidAxis())
    {
        char assert_buffer[512];
        hkErrStream assert_stream(assert_buffer, sizeof(assert_buffer));
        assert_stream << "hasValidAxis()" << "\n";
        assert_stream << "Cannot extract axis from a Quaternion representing (within numerical tolerance) the Identity rotation (or Quaternion may not be normalized).";
        if (hkError::getInstance().message(
                hkError::MESSAGE_ASSERT,
                0x266e2bd7,
                assert_buffer,
                "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Common/Base/Math/Quaternion/hkQuaternion.inl",
                194))
        {
            __debugbreak();
        }
    }
    axis_tmp = m_vec;
    axis_tmp.normalize3();
    hkVector4 zero;
    zero.setZero4();
    if (m_vec.compareLessThan4(zero).anyIsSet(hkVector4Comparison::MASK_W))
    {
        axis_tmp.setNeg4(axis_tmp);
    }
    axis = axis_tmp;
}

int hkVector4Comparison::anyIsSet(Mask m) const
{
    __vector4 cmp = __vand(m_mask, s_maskFromBits[m]);
    unsigned int cr;
    __vcmpequwR(cmp, __vspltisw(0), &cr);
    return (~cr) & 0x80;
}

hkVector4Comparison hkVector4::compareLessThan4(hkVector4 const & a) const
{
    hkVector4Comparison result;
    result.m_mask = __vcmpgtfp(*reinterpret_cast<__vector4 const *>(a.m_quad), *reinterpret_cast<__vector4 const *>(m_quad));
    return result;
}

void hkVector4::normalize3(void)
{
    __vector4 invLen = lengthInverse3().getQuad();
    invLen = __vspltw(invLen, 0);
    *reinterpret_cast<__vector4 *>(m_quad) = __vmulfp(*reinterpret_cast<__vector4 const *>(m_quad), invLen);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
