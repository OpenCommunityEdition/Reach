#pragma once
#ifndef __HAVOK_LISTENERS_H__
#define __HAVOK_LISTENERS_H__

/* ---------- headers */

#include "omaha\physics\havok.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

/* ---------- definitions */

class c_global_material_type;
class hkpCollidable;
class hkpDynamicsContactMgr;
class hkpWorld;
class hkpEntity;
class hkpRigidBody;
class hkpShape;

struct _RTL_CRITICAL_SECTION;
extern "C" void __stdcall RtlEnterCriticalSection(struct _RTL_CRITICAL_SECTION * CriticalSection);
extern "C" void __stdcall RtlLeaveCriticalSection(struct _RTL_CRITICAL_SECTION * CriticalSection);

class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount = 0);
    ~hkCriticalSection(void);
    void enter(void)
    {
        RtlEnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
    }
    void leave(void)
    {
        RtlLeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
    }

private:
    unsigned long m_section[7];
};

namespace hkMath
{
    extern float sqrt(float x);
}

class hkpMaterial
{
public:
    static float getCombinedFriction(float frictionA, float frictionB)
    {
        return hkMath::sqrt(frictionA * frictionB);
    }

    static float getCombinedRestitution(float restitutionA, float restitutionB)
    {
        return hkMath::sqrt(restitutionA * restitutionB);
    }
};

class hkContactPoint
{
public:
    hkVector4 & getPosition(void);
    hkVector4 const & getNormal(void) const;
};

class hkpCdBody
{
public:
    hkpCollidable const * getRootCollidable(void) const;
    hkpShape const * getShape(void) const;
};

class hkpDynamicsContactMgr
{
public:
    virtual ~hkpDynamicsContactMgr(void);
    virtual void contactMgrSlot1(void);
    virtual void contactMgrSlot2(void);
    virtual void contactMgrSlot3(void);
    virtual void contactMgrSlot4(void);
    virtual void contactMgrSlot5(void);
    virtual void contactMgrSlot6(void);
    virtual void contactMgrSlot7(void);
    virtual void contactMgrSlot8(void);
    virtual void contactMgrSlot9(void);
    virtual void contactMgrSlot10(void);
    virtual hkContactPoint * getContactPoint(unsigned short id);
};

template<typename t_enum, typename t_storage>
class hkEnum
{
public:
    hkEnum(void) {}
    hkEnum(t_enum value) : m_storage(static_cast<t_storage>(value)) {}

    hkBool operator==(t_enum value) const
    {
        return m_storage == value;
    }

private:
    t_storage m_storage;
};

class hkpCollisionEvent;
class hkpContactPointEvent;
struct hkpManifoldPointAddedEvent;
struct hkpContactPointConfirmedEvent;
struct hkpCollidableAddedEvent
{
    void const * m_phantom;
    hkpCollidable const * m_collidable;
};
struct hkpCollidableRemovedEvent;

struct hkpContactPointAddedEvent
{
    enum Type
    {
        TYPE_POINT_ADDED = 0,
        TYPE_MANIFOLD = 1,
    };

    enum EventStatus
    {
        EVENT_ACCEPT = 0,
        EVENT_REJECT = 1,
    };

    hkpManifoldPointAddedEvent & asManifoldEvent(void);

    hkpCdBody const * m_bodyA;                  // 0x00
    hkpCdBody const * m_bodyB;                  // 0x04
    hkEnum<Type, int> m_type;                   // 0x08
    hkpEntity * m_callbackFiredFrom;            // 0x0C
    unsigned long m_reserved10[4];              // 0x10
    int m_status;                               // 0x20
    hkpDynamicsContactMgr * m_internalContactMgr; // 0x24
    unsigned long m_reserved28[2];              // 0x28
};

struct hkpManifoldPointAddedEvent : public hkpContactPointAddedEvent
{
    unsigned short m_contactPointId;            // 0x30
};

struct hkpContactPointRemovedEvent
{
    unsigned short m_contactPointId;            // 0x00
    unsigned short m_reserved02[3];             // 0x02
    hkpRigidBody * m_entityA;                   // 0x08
    hkpRigidBody * m_entityB;                   // 0x0C
    hkpEntity * m_callbackFiredFrom;            // 0x10
};

struct hkpContactProcessEvent
{
    hkpCollidable const * m_collidableA;        // 0x00
    hkpCollidable const * m_collidableB;        // 0x04
    hkpEntity * m_callbackFiredFrom;            // 0x08
};

class hkpContactListener
{
public:
    virtual void contactPointCallback(hkpContactPointEvent const & event) {}
    virtual void collisionAddedCallback(hkpCollisionEvent const & event) {}
    virtual void collisionRemovedCallback(hkpCollisionEvent const & event) {}
    virtual ~hkpContactListener(void) {}
    virtual void contactPointAddedCallback(hkpContactPointAddedEvent & event) {}
    virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent & event) {}
    virtual void contactProcessCallback(hkpContactProcessEvent & event) {}
};

class hkpCollisionListener : public hkpContactListener
{
public:
    virtual void contactPointCallback(hkpContactPointEvent const & event);
    virtual void contactPointAddedCallback(hkpContactPointAddedEvent & event) {}
    virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent & event) {}
    virtual void contactProcessCallback(hkpContactProcessEvent & event) {}
    virtual void contactPointConfirmedCallback(hkpContactPointConfirmedEvent & event) {}
    virtual ~hkpCollisionListener(void) {}
};

class hkpEntityActivationListener
{
public:
    virtual ~hkpEntityActivationListener(void) {}
    virtual void entityDeactivatedCallback(hkpEntity * entity) = 0;
    virtual void entityActivatedCallback(hkpEntity * entity) = 0;
};

class hkpWorldDeletionListener
{
public:
    virtual ~hkpWorldDeletionListener(void);
    virtual void worldDeletedCallback(hkpWorld * world) = 0;
    virtual void worldRemoveAllCallback(hkpWorld * world) {}
};

class hkpPhantomOverlapListener
{
public:
    virtual void collidableAddedCallback(hkpCollidableAddedEvent const & event) = 0;
    virtual void collidableRemovedCallback(hkpCollidableRemovedEvent const & event) = 0;
    virtual ~hkpPhantomOverlapListener(void);
};

class hkpWorldPostSimulationListener
{
public:
    virtual ~hkpWorldPostSimulationListener(void);
    virtual void postSimulationCallback(hkpWorld * world) = 0;
    virtual void inactiveEntityMovedCallback(hkpEntity * entity) {}
};

class hkpWorldCinfo
{
public:
    enum BroadPhaseBorderBehaviour
    {
        BROADPHASE_BORDER_ASSERT = 0,
    };
};

class hkpBroadPhaseBorder : public hkReferencedObject,
                            public hkpWorldDeletionListener,
                            public hkpPhantomOverlapListener,
                            public hkpWorldPostSimulationListener
{
public:
    static void operator delete(void * pointer);
    hkpBroadPhaseBorder(hkpWorld * world, hkpWorldCinfo::BroadPhaseBorderBehaviour type, hkBool b);
    virtual ~hkpBroadPhaseBorder(void);
    virtual void worldDeletedCallback(hkpWorld * world);
    virtual void postSimulationCallback(hkpWorld * world);
    virtual void maxPositionExceededCallback(hkpEntity * body);
    virtual void deactivate(void);
};

class c_entity_listener : public hkpEntityActivationListener, public hkpCollisionListener
{
public:
    c_entity_listener(void);
    virtual void entityDeactivatedCallback(hkpEntity * entity);
    virtual void entityActivatedCallback(hkpEntity * entity);
    virtual void contactPointAddedCallback(hkpContactPointAddedEvent & event);
    virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent & event);
    virtual void contactProcessCallback(hkpContactProcessEvent & event);
    virtual void contactPointConfirmedCallback(hkpContactPointConfirmedEvent & event);

    void clear_deactivated_entity_queue(void);
    hkpEntity * dequeue_deactivated_entity(void);
    void activate_deactivated_entity_queue(void);
    void deactivate_deactivated_entity_queue(void);
    bool is_deactivated_entity_queue_empty(void) const;

    static c_entity_listener * get_global_entity_listener(void);
    static void intialize_for_new_map(void);
    static void dispose_from_old_map(void);
    static void dispose_from_old_map_fast(void);

private:
    void add_contact_point_to_havok_component(
        bool flipped,
        hkpDynamicsContactMgr * contact_mgr,
        unsigned short contact_point_id,
        hkpCdBody const * body_a,
        hkpCdBody const * body_b,
        hkpRigidBody * rigid_body_a,
        hkpRigidBody * rigid_body_b,
        hkpCdBody const * contact_body);
    static void calculate_contact_point_properties(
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
        real_point3d const * position);
    void queue_deactivated_entity(hkpEntity * entity);

    static c_entity_listener * g_entity_listener;

    hkArray<hkpEntity *, hkContainerHeapAllocator> m_deactivated_entities; // 0x08
    long m_deactivated_entity_queue_index;                                 // 0x14
    bool m_deactivated_entity_queue_active;                                // 0x18
    hkCriticalSection m_deactivated_entity_queue_lock;                     // 0x1C
};

class c_world_entity_listener : public hkpCollisionListener
{
public:
    c_world_entity_listener(void);
    virtual void contactPointAddedCallback(hkpContactPointAddedEvent & event);
    virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent & event);
    virtual void contactProcessCallback(hkpContactProcessEvent & event);
    virtual void contactPointConfirmedCallback(hkpContactPointConfirmedEvent & event);

    static c_world_entity_listener * get_global_entity_listener(void);
    static void intialize_for_new_map(void);
    static void dispose_from_old_map(void);
    static void dispose_from_old_map_fast(void);

private:
    static c_world_entity_listener * g_entity_listener;
};

class c_broad_phase_border : public hkpBroadPhaseBorder
{
public:
    c_broad_phase_border(hkpWorld * world);
    virtual void maxPositionExceededCallback(hkpEntity * entity);
    virtual void collidableAddedCallback(hkpCollidableAddedEvent const & event);
    virtual void collidableRemovedCallback(hkpCollidableRemovedEvent const & event);
};

class c_havok_error : public hkError
{
public:
    c_havok_error(void);
    virtual int message(hkError::Message msg, int id, char const * description, char const * file, int line);
    virtual void setEnabled(int id, hkBool enabled);
    virtual hkBool isEnabled(int id);
    virtual void enableAll(void);

private:
    s_static_array<long, 16> m_disabled_message_ids; // 0x08
    long m_disabled_message_count;                   // 0x48
};

/* ---------- prototypes */

extern hkError * get_havok_error_handler(void);
extern hkpRigidBody * hkGetRigidBody(hkpCollidable const * collidable);
extern unsigned int havok_get_environment_shape_key_from_cd_body(hkpCdBody const * body);
extern real_point3d * real_point3d_from_hkVector4_in_place(hkVector4 * vector);
extern void calculate_havok_shape_properties(
    hkpShape const * shape,
    hkpRigidBody const * rigid_body,
    real_point3d const * position,
    unsigned int shape_key,
    float * out_friction,
    float * out_restitution,
    c_global_material_type * out_material,
    bool * out_flag);
extern void havok_verify_state(bool force);
extern void determinism_debug_manager_trace(long trace_type, void const * data, long size, char const * format, ...);

/* ---------- globals */

extern c_havok_error g_havok_error;
extern long g_entity_listener_buffer[14];
extern long g_world_entity_listener_buffer[1];

/* ---------- public code */

#pragma push_macro("HK_FILE")
#undef HK_FILE
#define HK_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\libraries\\havok\\source\\Physics/Dynamics/Collide/Deprecated/hkpCollisionEvents.inl"

inline hkpManifoldPointAddedEvent & hkpContactPointAddedEvent::asManifoldEvent(void)
{
#line 121
    HK_ASSERT2(0xf043dea2, m_type == this->TYPE_MANIFOLD, "Invalid upcast from hkpContactPointAddedEvent to hkpManifoldPointAddedEvent");
    return *static_cast<hkpManifoldPointAddedEvent *>(this);
}

#pragma pop_macro("HK_FILE")

inline void hkpBroadPhaseBorder::operator delete(void * pointer)
{
    hkReferencedObject * ref_obj = static_cast<hkReferencedObject *>(pointer);
    hkMemoryRouter::getInstance().heap().blockFree(pointer, ref_obj->m_memSizeAndFlags);
}

#endif // __HAVOK_LISTENERS_H__


