#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_listeners.cpp"

/* ---------- headers */

#include <new>

#include "omaha\physics\havok_listeners.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\materials.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_contact_points.h"
#include "omaha\physics\havok_entity_iterator.h"
#include "omaha\physics\havok_shapes.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long g_world_entity_listener_buffer[1];
long g_entity_listener_buffer[14];
c_entity_listener * c_entity_listener::g_entity_listener;
c_world_entity_listener * c_world_entity_listener::g_entity_listener;
c_havok_error g_havok_error;

/* ---------- public code */

c_entity_listener::c_entity_listener(void) :
    hkpEntityActivationListener(),
    hkpCollisionListener(),
    m_deactivated_entities(),
    m_deactivated_entity_queue_lock(0)
{
    m_deactivated_entity_queue_index = NONE;
    m_deactivated_entity_queue_active = false;
    clear_deactivated_entity_queue();
}

void c_entity_listener::entityDeactivatedCallback(hkpEntity * entity)
{
    m_deactivated_entity_queue_lock.enter();
    queue_deactivated_entity(entity);
    c_havok_entity_iterator::notify_entity_activation_change();
    m_deactivated_entity_queue_lock.leave();
}

void c_entity_listener::entityActivatedCallback(hkpEntity * entity)
{
    m_deactivated_entity_queue_lock.enter();
    c_havok_entity_iterator::notify_entity_activation_change();
    m_deactivated_entity_queue_lock.leave();
}

void c_entity_listener::contactPointAddedCallback(hkpContactPointAddedEvent & event)
{
    if (event.m_status != hkpContactPointAddedEvent::EVENT_REJECT)
    {
        hkpRigidBody * rigid_body_a = hkGetRigidBody(event.m_bodyA->getRootCollidable());
        hkpRigidBody * rigid_body_b = hkGetRigidBody(event.m_bodyB->getRootCollidable());
        if (rigid_body_a != NULL && rigid_body_b != NULL)
        {
            if (event.m_type == hkpContactPointAddedEvent::TYPE_MANIFOLD)
            {
                unsigned short contact_point_id = event.asManifoldEvent().m_contactPointId;
                determinism_debug_manager_trace(4, &contact_point_id, sizeof(contact_point_id), "contactPointAddedCallback");
                if (event.m_callbackFiredFrom == rigid_body_a)
                {
                    add_contact_point_to_havok_component(
                        false,
                        event.m_internalContactMgr,
                        contact_point_id,
                        event.m_bodyA,
                        event.m_bodyB,
                        rigid_body_a,
                        rigid_body_b,
                        event.m_bodyB);
                }
                else
                {
                    assert_tag_debug_untracked_jul_11_2011(106, event.m_callbackFiredFrom==rigid_body_b);
                    add_contact_point_to_havok_component(
                        true,
                        event.m_internalContactMgr,
                        contact_point_id,
                        event.m_bodyB,
                        event.m_bodyA,
                        rigid_body_b,
                        rigid_body_a,
                        event.m_bodyA);
                }
            }
        }
    }
}

void c_entity_listener::contactPointRemovedCallback(hkpContactPointRemovedEvent & event)
{
    determinism_debug_manager_trace(4, &event, 2, "contactPointRemovedCallback");
    hkpRigidBody * rigid_body_a = event.m_entityA;
    hkpRigidBody * rigid_body_b = event.m_entityB;
    long havok_component_index_a = havok_entity_get_havok_component_index(rigid_body_a);
    long havok_component_index_b = havok_entity_get_havok_component_index(rigid_body_b);
    if (event.m_callbackFiredFrom == rigid_body_a)
    {
        get_havok_component(havok_component_index_a)->notify_contact_point_removed(&event, rigid_body_a, rigid_body_b);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(246, event.m_callbackFiredFrom==rigid_body_b);
        get_havok_component(havok_component_index_b)->notify_contact_point_removed(&event, rigid_body_b, rigid_body_a);
    }
}

void c_entity_listener::contactProcessCallback(hkpContactProcessEvent & event)
{
    hkpRigidBody * rigid_body_a = hkGetRigidBody(event.m_collidableA);
    hkpRigidBody * rigid_body_b = hkGetRigidBody(event.m_collidableB);
    if (rigid_body_a != NULL && rigid_body_b != NULL)
    {
        long havok_component_index_a = havok_entity_get_havok_component_index(rigid_body_a);
        long havok_component_index_b = havok_entity_get_havok_component_index(rigid_body_b);
        long rigid_body_index_a = havok_entity_get_havok_component_rigid_body_index(rigid_body_a);
        long rigid_body_index_b = havok_entity_get_havok_component_rigid_body_index(rigid_body_b);
        if (event.m_callbackFiredFrom == rigid_body_a)
        {
            long structure_bsp_index = havok_entity_get_structure_bsp_index(rigid_body_b);
            assert_tag_debug_untracked_jul_11_2011(272, havok_entity_get_structure_bsp_index(rigid_body_a)==NONE);
            get_havok_component(havok_component_index_a)->notify_contact_point_process(
                &event,
                structure_bsp_index,
                havok_component_index_a,
                havok_component_index_b,
                rigid_body_index_a,
                rigid_body_index_b);
        }
        else
        {
            long structure_bsp_index = havok_entity_get_structure_bsp_index(rigid_body_a);
            assert_tag_debug_untracked_jul_11_2011(280, havok_entity_get_structure_bsp_index(rigid_body_b)==NONE);
            assert_tag_debug_untracked_jul_11_2011(281, event.m_callbackFiredFrom == rigid_body_b);
            get_havok_component(havok_component_index_b)->notify_contact_point_process(
                &event,
                structure_bsp_index,
                havok_component_index_b,
                havok_component_index_a,
                rigid_body_index_b,
                rigid_body_index_a);
        }
    }
}

void c_entity_listener::contactPointConfirmedCallback(hkpContactPointConfirmedEvent & event)
{
}

void c_entity_listener::clear_deactivated_entity_queue(void)
{
    while (!is_deactivated_entity_queue_empty())
    {
        dequeue_deactivated_entity();
    }
    m_deactivated_entity_queue_index = NONE;
    m_deactivated_entities.clear();
}

hkpEntity * c_entity_listener::dequeue_deactivated_entity(void)
{
    assert_tag_debug_untracked_jul_11_2011(309, !is_deactivated_entity_queue_empty());
    m_deactivated_entity_queue_index++;
    hkpEntity * entity = m_deactivated_entities[m_deactivated_entity_queue_index];
    assert_tag_debug_untracked_jul_11_2011(314, entity!=NULL);
    vassert_tag_debug_untracked_jul_11_2011(315, reinterpret_cast<hkReferencedObject *>(entity)->getReferenceCount()>1 || (reinterpret_cast<hkReferencedObject *>(entity)->getReferenceCount()==1&&havok_entity_get_havok_component_index(entity)==NONE), "entity->getReferenceCount()>1 || (entity->getReferenceCount()==1&&havok_entity_get_havok_component_index(entity)==NONE)");
    reinterpret_cast<hkReferencedObject *>(entity)->removeReference();
    return entity;
}

void c_entity_listener::activate_deactivated_entity_queue(void)
{
    assert_tag_debug_untracked_jul_11_2011(337, !m_deactivated_entity_queue_active);
    m_deactivated_entity_queue_active = true;
}

void c_entity_listener::deactivate_deactivated_entity_queue(void)
{
    m_deactivated_entity_queue_active = false;
}

bool c_entity_listener::is_deactivated_entity_queue_empty(void) const
{
    return (m_deactivated_entity_queue_index + 1) >= m_deactivated_entities.getSize();
}

c_entity_listener * c_entity_listener::get_global_entity_listener(void)
{
    assert_tag_debug_untracked_jul_11_2011(361, g_entity_listener != NULL);
    return g_entity_listener;
}

void c_entity_listener::intialize_for_new_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(369, g_entity_listener == NULL);
    g_entity_listener = new (g_entity_listener_buffer) c_entity_listener();
}

void c_entity_listener::dispose_from_old_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(379, g_entity_listener != NULL);
    g_entity_listener->~c_entity_listener();
    g_entity_listener = NULL;
}

void c_entity_listener::dispose_from_old_map_fast(void)
{
    assert_tag_debug_untracked_jul_11_2011(390, g_entity_listener != NULL);
    g_entity_listener = NULL;
}

c_world_entity_listener::c_world_entity_listener(void) :
    hkpCollisionListener()
{
}

void c_world_entity_listener::contactPointAddedCallback(hkpContactPointAddedEvent & event)
{
}

void c_world_entity_listener::contactPointRemovedCallback(hkpContactPointRemovedEvent & event)
{
}

void c_world_entity_listener::contactProcessCallback(hkpContactProcessEvent & event)
{
}

void c_world_entity_listener::contactPointConfirmedCallback(hkpContactPointConfirmedEvent & event)
{
}

c_world_entity_listener * c_world_entity_listener::get_global_entity_listener(void)
{
    assert_tag_debug_untracked_jul_11_2011(418, g_entity_listener!=NULL);
    return g_entity_listener;
}

void c_world_entity_listener::intialize_for_new_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(426, g_entity_listener == NULL);
    g_entity_listener = new (g_world_entity_listener_buffer) c_world_entity_listener();
}

void c_world_entity_listener::dispose_from_old_map(void)
{
    assert_tag_debug_untracked_jul_11_2011(436, g_entity_listener != NULL);
    g_entity_listener->~c_world_entity_listener();
    g_entity_listener = NULL;
}

void c_world_entity_listener::dispose_from_old_map_fast(void)
{
    assert_tag_debug_untracked_jul_11_2011(447, g_entity_listener != NULL);
    g_entity_listener = NULL;
}

c_broad_phase_border::c_broad_phase_border(hkpWorld * world) :
    hkpBroadPhaseBorder(world, hkpWorldCinfo::BROADPHASE_BORDER_ASSERT, false)
{
}

void c_broad_phase_border::maxPositionExceededCallback(hkpEntity * entity)
{
    if (entity != NULL)
    {
        long havok_component_index = havok_entity_get_havok_component_index(entity);
        long rigid_body_index = havok_entity_get_havok_component_rigid_body_index(entity);
        if (havok_component_index != NONE)
        {
            c_havok_component * havok_component = get_havok_component(havok_component_index);
            if (havok_component->get_rigid_body_is_dynamic(rigid_body_index))
            {
                havok_component->set_rigid_body_exceeded_broadbase(rigid_body_index, true);
            }
        }
    }
}

void c_broad_phase_border::collidableAddedCallback(hkpCollidableAddedEvent const & event)
{
    maxPositionExceededCallback(hkGetRigidBody(event.m_collidable));
}

void c_broad_phase_border::collidableRemovedCallback(hkpCollidableRemovedEvent const & event)
{
}

hkError * get_havok_error_handler(void)
{
    return &g_havok_error;
}

c_havok_error::c_havok_error(void) :
    hkError(),
    m_disabled_message_count(0)
{
}

void c_havok_error::setEnabled(int id, hkBool enabled)
{
    if (enabled)
    {
        for (long i = 0; i < m_disabled_message_count; ++i)
        {
            if (m_disabled_message_ids[i] == id)
            {
                m_disabled_message_count--;
                for (long j = i; j < m_disabled_message_count; ++j)
                {
                    m_disabled_message_ids[i] = m_disabled_message_ids[i + 1];
                }
                break;
            }
        }
    }
    else
    {
        if (isEnabled(id))
        {
            m_disabled_message_ids[m_disabled_message_count] = id;
            m_disabled_message_count++;
        }
    }
}

hkBool c_havok_error::isEnabled(int id)
{
    hkBool enabled(true);
    switch (id)
    {
    case -1389077981:
    case -1387932607:
    case -607958783:
    case -266124475:
    case 301786501:
    case 696021572:
    case 804831596:
    case 804831597:
    case 804831599:
    case 887051412:
    case 955328365:
    case 1468854096:
    case 1608883224:
    case 1854740027:
    case 1971816382:
    case 2031129148:
        enabled = false;
        break;
    case -265099758:
    case -265099757:
    case -1:
    case 2111199637:
        enabled = false;
        break;
    }

    for (long i = 0; i < m_disabled_message_count; ++i)
    {
        if (m_disabled_message_ids[i] == id)
        {
            enabled = false;
            break;
        }
    }
    return enabled;
}

void c_havok_error::enableAll(void)
{
    halt_tag_debug_untracked_jul_11_2011(601, "unreachable");
}

int c_havok_error::message(hkError::Message msg, int id, char const * description, char const * file, int line)
{
    if (isEnabled(id))
    {
        switch (msg)
        {
        case hkError::MESSAGE_REPORT:
            generate_event(_event_warning, "havok report (0x%x, %s:%d): %s", id, file, line, description);
            havok_verify_state(false);
            break;
        case hkError::MESSAGE_WARNING:
            generate_event(_event_warning, "havok warning (0x%x, %s:%d): %s", id, file, line, description);
            havok_verify_state(false);
            break;
        case hkError::MESSAGE_ASSERT:
            generate_event(_event_error, "havok assert (0x%x, %s:%d): %s", id, file, line, description);
            havok_verify_state(true);
            vassert_tag_debug_untracked_jul_11_2011(636, false, c_string_builder("havok assert (0x%x, %s:%d): %s", id, file, line, description));
            break;
        case hkError::MESSAGE_ERROR:
            generate_event(_event_error, "havok error (0x%x, %s:%d): %s", id, file, line, description);
            havok_verify_state(true);
            vassert_tag_debug_untracked_jul_11_2011(641, false, c_string_builder("havok error (0x%x, %s:%d): %s", id, file, line, description));
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(644, "unreachable");
            break;
        }
        return 1;
    }
    else
    {
        return 0;
    }
}

hkError::hkError(void)
{
}

/* ---------- private code */

void c_entity_listener::add_contact_point_to_havok_component(
    bool flipped,
    hkpDynamicsContactMgr * contact_mgr,
    unsigned short contact_point_id,
    hkpCdBody const * body_a,
    hkpCdBody const * body_b,
    hkpRigidBody * rigid_body_a,
    hkpRigidBody * rigid_body_b,
    hkpCdBody const * contact_body)
{
    assert_tag_debug_untracked_jul_11_2011(127, contact_body != NULL);

    long const havok_component_index_a = havok_entity_get_havok_component_index(rigid_body_a);
    long const havok_component_rigid_body_index_a = havok_entity_get_havok_component_rigid_body_index(rigid_body_a);
    long const havok_component_index_b = havok_entity_get_havok_component_index(rigid_body_b);
    long const havok_component_rigid_body_index_b = havok_entity_get_havok_component_rigid_body_index(rigid_body_b);
    long const structure_bsp_index = havok_entity_get_structure_bsp_index(rigid_body_b);
    c_havok_component * havok_component = get_havok_component(havok_component_index_a);
    long result_contact_point_datum_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(137, havok_get_environment_shape_key_from_cd_body(body_b)==HK_INVALID_SHAPE_KEY || structure_bsp_index!=NONE);

    if (!havok_component->get_rigid_body_exceeded_broadbase(havok_component_rigid_body_index_a))
    {
        if (structure_bsp_index != NONE || havok_component_index_b != NONE)
        {
            for (c_havok_contact_point_iterator iterator(havok_component->get_object_index(), false);
                 iterator.valid();
                 iterator.next())
            {
                c_havok_contact_point * contact_point = iterator.get_contact_point();
                if (!contact_point->get_life_cycle_flag_is_deleted() &&
                    contact_point->matches_contact_description(
                        contact_point_id,
                        structure_bsp_index,
                        havok_component_index_b,
                        havok_component_rigid_body_index_a,
                        havok_component_rigid_body_index_b))
                {
                    halt_tag_debug_untracked_jul_11_2011(
                        148,
                        "contact_point->get_life_cycle_flag_is_deleted() || !contact_point->matches_contact_description(contact_point_id, structure_bsp_index, havok_component_index_b, havok_component_rigid_body_index_a, havok_component_rigid_body_index_b)");
                }
            }

            c_havok_component const * havok_component_b = (havok_component_index_b == NONE) ? NULL : get_havok_component(havok_component_index_b);
            long const object_index_b = (havok_component_b != NULL) ? havok_component_b->get_object_index() : NONE;
            bool has_collision_damage;
            unsigned char surface_flags = 0;

            long surface_index = NONE;
            c_global_material_type global_material_type_a = k_global_material_type_default;
            c_global_material_type global_material_type_b = k_global_material_type_default;
            float friction = 1.0f;
            float restitution = 0.0f;

            calculate_contact_point_properties(
                &friction,
                &restitution,
                &has_collision_damage,
                &global_material_type_a,
                &global_material_type_b,
                body_a,
                body_b,
                havok_component_index_a,
                havok_component_index_b,
                rigid_body_a,
                rigid_body_b,
                havok_get_environment_shape_key_from_cd_body(body_a),
                havok_get_environment_shape_key_from_cd_body(body_b),
                real_point3d_from_hkVector4_in_place(&contact_mgr->getContactPoint(contact_point_id)->getPosition()));

            if (contact_body->getShape()->getType() == HK_SHAPE_COLLISION_SURFACE_COLLECTION)
            {
                c_collision_surface_shape const * collision_surface_shape = static_cast<c_collision_surface_shape const *>(contact_body->getShape());
                surface_flags = collision_surface_shape->get_collision_surface_flags();
                surface_index = collision_surface_shape->get_surface_index();
            }

            result_contact_point_datum_index = havok_component->notify_contact_point_added(
                havok_component_index_a,
                contact_point_id,
                structure_bsp_index,
                has_collision_damage,
                havok_get_environment_shape_key_from_cd_body(body_b),
                surface_index,
                object_index_b,
                surface_flags,
                rigid_body_a,
                rigid_body_b,
                friction,
                restitution,
                global_material_type_a,
                global_material_type_b);

            determinism_debug_manager_trace(4, &result_contact_point_datum_index, sizeof(result_contact_point_datum_index), "add_contact_point_to_havok_component");

            if (result_contact_point_datum_index != NONE)
            {
                c_havok_contact_point * contact_point = static_cast<c_havok_contact_point *>(datum_get(g_havok_contact_point_data, result_contact_point_datum_index));
                hkContactPoint * havok_contact_point = contact_mgr->getContactPoint(contact_point_id);
                contact_point->update(
                    true,
                    &havok_contact_point->getPosition(),
                    &havok_contact_point->getNormal(),
                    contact_mgr,
                    contact_body->getShape(),
                    flipped,
                    havok_component_index_a,
                    havok_component_rigid_body_index_a);
            }
        }
    }
}

void c_entity_listener::calculate_contact_point_properties(
    float * out_friction,
    float * out_restitution,
    bool * out_has_collision_damage,
    c_global_material_type * out_material_a,
    c_global_material_type * out_material_b,
    hkpCdBody const * body_a,
    hkpCdBody const * body_b,
    long havok_component_index_a,
    long havok_component_index_b,
    hkpRigidBody const * rigid_body_a,
    hkpRigidBody const * rigid_body_b,
    unsigned int shape_key_a,
    unsigned int shape_key_b,
    real_point3d const * position)
{
    long const k_bodies_count = 2;

    c_global_material_type * materials[k_bodies_count] = { out_material_a, out_material_b };
    hkpCdBody const * bodies[k_bodies_count] = { body_a, body_b };
    unsigned int keys[k_bodies_count] = { shape_key_a, shape_key_b };
    float frictions[k_bodies_count];
    float restitutions[k_bodies_count];

    *out_has_collision_damage = false;

    for (long body_index = 0; body_index < k_bodies_count; ++body_index)
    {
        hkpCdBody const * body = bodies[body_index];
        hkpShape const * shape = body->getShape();
        bool has_flag;
        calculate_havok_shape_properties(
            shape,
            hkGetRigidBody(body->getRootCollidable()),
            position,
            keys[body_index],
            &frictions[body_index],
            &restitutions[body_index],
            materials[body_index],
            &has_flag);
        *out_has_collision_damage |= has_flag;
    }

    *out_friction = hkpMaterial::getCombinedFriction(frictions[0], frictions[1]);
    *out_restitution = hkpMaterial::getCombinedRestitution(restitutions[0], restitutions[1]);
}

void c_entity_listener::queue_deactivated_entity(hkpEntity * entity)
{
    if (m_deactivated_entity_queue_active)
    {
        reinterpret_cast<hkReferencedObject *>(entity)->addReference();
        m_deactivated_entities.pushBack(entity);
    }
}
