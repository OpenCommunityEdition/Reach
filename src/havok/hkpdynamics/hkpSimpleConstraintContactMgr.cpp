#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD

#include "havok/hkpdynamics/hkpSimpleConstraintContactMgr.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpEntityCallbackUtil.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorldConstraintUtil.h"
#include "havok/hkpdynamics/hkpConstraintAtomUtil.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkClass.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Collide\\hkpSimpleConstraintContactMgr.cpp"

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkpSimpleConstraintContactMgrClass;

extern void hkLs_doSimpleCollisionResponse(hkpWorld * world, hkpToiEvent const & event, float rotateNormal, hkArray<hkpEntity *> & toBeActivated);

hkClass const hkpSimpleConstraintContactMgrClass(
    "hkpSimpleConstraintContactMgr",
    &hkReferencedObjectClass,
    sizeof(hkpSimpleConstraintContactMgr),
    HK_NULL,
    0,
    HK_NULL,
    0,
    HK_NULL,
    0,
    HK_NULL,
    HK_NULL,
    0,
    0);

hkpDynamicsContactMgr::hkpDynamicsContactMgr(Type type)
    : hkpContactMgr(type)
{
}

hkpContactPointProperties * hkpDynamicsContactMgr::getContactPointProperties(unsigned short id)
{
    return HK_NULL;
}

hkContactPoint * hkpDynamicsContactMgr::getContactPoint(unsigned short id)
{
    return HK_NULL;
}

void hkpDynamicsContactMgr::getAllContactPointIds(hkArray<unsigned short> & ids) const
{
}

void hkpDynamicsContactMgr::toiCollisionResponseBeginCallback(hkContactPoint const & point,
    hkpSimpleConstraintInfoInitInput & a, hkpBodyVelocity & va,
    hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb)
{
}

void hkpDynamicsContactMgr::toiCollisionResponseEndCallback(hkContactPoint const & point, float impulse,
    hkpSimpleConstraintInfoInitInput & a, hkpBodyVelocity & va,
    hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb)
{
}

hkpConstraintInstance * hkpDynamicsContactMgr::getConstraintInstance()
{
    return HK_NULL;
}

void hkpDynamicsContactMgr::fireCallbacksForEarliestToi(hkpToiEvent & event, float & rotateNormal)
{
}

void hkpDynamicsContactMgr::confirmToi(hkpToiEvent & event, float rotateNormal, hkArray<hkpEntity *> & toBeActivated)
{
}

hkpSimpleConstraintContactMgr::Factory::Factory(hkpWorld * world)
    : m_world(world)
{
}

hkpContactMgr * hkpSimpleConstraintContactMgr::Factory::createContactMgr(hkpCollidable const & a, hkpCollidable const & b, hkpCollisionInput const & input)
{
    hkpRigidBody * bodyA = static_cast<hkpRigidBody *>(a.getOwner());
    hkpRigidBody * bodyB = static_cast<hkpRigidBody *>(b.getOwner());
    hkpContactMgr * mgr = new hkpSimpleConstraintContactMgr(m_world, bodyA, bodyB);
    return mgr;
}

hkpDynamicsCpIdMgr::~hkpDynamicsCpIdMgr()
{
}

void hkpDynamicsCpIdMgr::freeId(int id)
{
    if (m_values[id] == FREE_VALUE)
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "M_VALUE_GET_VALUE(id) != FREE_VALUE" << "\n";
        ostr << "Too many contact points in a single collision pair. The system only handles 255 contact points or less between two objects.This is probably the result of creating bad collision geometries (i.e. meshes with many triangles in the same place) or having a too large collision tolerance. It can also result from not creating a hkpBvTreeShape about your mesh shape.";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x1fd4eea3, buf,
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Contact/hkpDynamicsCpIdMgr.inl", 66))
        {
            __debugbreak();
        }
    }
    m_values[id] = FREE_VALUE;
}

void hkpDynamicsCpIdMgr::decrementValuesGreater(int value)
{
    for (int i = m_values.getSize() - 1; i >= 0; --i)
    {
        if (m_values[i] == FREE_VALUE)
            continue;
        if (m_values[i] > value)
        {
            m_values[i]--;
        }
    }
}

unsigned char hkpDynamicsCpIdMgr::getValueAt(int id) const
{
    return m_values[id];
}

void hkpDynamicsCpIdMgr::getAllUsedIds(hkArray<unsigned short> & ids) const
{
    for (int i = 0; i < m_values.getSize(); ++i)
    {
        if (m_values[i] != FREE_VALUE)
        {
            unsigned short id = static_cast<unsigned short>(i);
            ids.pushBack(id);
        }
    }
}

hkpSimpleContactConstraintData::~hkpSimpleContactConstraintData()
{
    if (m_atom)
    {
        hkpSimpleContactConstraintAtomUtil::deallocateAtom(m_atom);
    }
}

void hkpSimpleContactConstraintAtomUtil::removeAtAndCopy(hkpSimpleContactConstraintAtom * atom, int index)
{
#line 399
    HK_ASSERT2(0x724b10b5, index >= 0 && index < atom->m_numContactPoints, "Out of bound error.");
    int size = atom->m_numContactPoints - 1;
    atom->m_numContactPoints = static_cast<unsigned short>(size);

    hkContactPoint * dstCp = atom->getContactPoints() + index;
    int cpStride = atom->getContactPointPropertiesStriding();
    hkpContactPointPropertiesStream * dstProps = hkAddByteOffset(atom->getContactPointPropertiesStream(), static_cast<long>(static_cast<short>(index) * static_cast<short>(cpStride)));

    for (int i = index; i < size; ++i)
    {
        *dstCp = *(dstCp + 1);
        hkpContactPointPropertiesStream * nextProp = hkAddByteOffset(dstProps, static_cast<long>(cpStride));
        hkString::memCpy4(dstProps, nextProp, cpStride >> 2);
        dstCp = dstCp + 1;
        dstProps = nextProp;
    }
}

hkpContactPointProperties * hkpSimpleContactConstraintData::getContactPointProperties(int id)
{
    int index = m_idMgrA.getValueAt(id);
    if (index == hkpDynamicsCpIdMgr::FREE_VALUE)
    {
        return HK_NULL;
    }
    return m_atom->getContactPointPropertiesStream(index)->asProperties();
}

hkContactPoint & hkpSimpleContactConstraintData::getContactPoint(int id)
{
    int index = m_idMgrA.getValueAt(id);
    if (index == hkpDynamicsCpIdMgr::FREE_VALUE)
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "index != hkpDynamicsCpIdMgr::FREE_VALUE" << "\n";
        ostr << "Invalid contact point";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x456e434e, buf,
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/Contact/hkpSimpleContactConstraintData.inl", 45))
        {
            __debugbreak();
        }
    }
    return m_atom->getContactPoints()[index];
}

int hkpSimpleContactConstraintData::freeContactPoint(hkpConstraintOwner & owner, unsigned short id)
{
    int mid = id;
#line 421
    HK_ASSERT2(0x7d4661da, mid>=0, "hkContactConstraint::freeContactPoint(): Contact point was not found in current list");
    hkpSimpleContactConstraintAtom * localAtom = m_atom;
    int index = m_idMgrA.getValueAt(mid);
    m_idMgrA.freeId(mid);

    hkpConstraintInfo info;
    info.clear();
    hkpSimpleContactConstraintAtom * initAtom = m_atom;
    hkPadSpu<hkBool> moved(hkBool(false));

    int size = localAtom->m_numContactPoints;
    if (size == 2)
    {
        info.add(32, 1, 1);
    }
    if (size & 1)
    {
        info.add(48, 1, 1);
    }
    else
    {
        info.add(64, 1, 1);
    }

    hkpSimpleContactConstraintAtomUtil::removeAtAndCopy(localAtom, index);
    {
        unsigned char * flags = &localAtom->getContactPointPropertiesStream(index)->asProperties()->m_flags;
        *flags &= ~hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2;
    }
    m_atom = hkpSimpleContactConstraintAtomUtil::optimizeCapacity(m_atom, 1, moved);
    localAtom = m_atom;
    m_idMgrA.decrementValuesGreater(index);
    owner.subConstraintInfo(m_constraint, info);
    if (moved.val())
    {
        hkpWorldConstraintUtil::updateFatherOfMovedAtom(m_constraint, initAtom, m_atom, m_atom->m_sizeOfAllAtoms);
        m_atomSize = m_atom->m_sizeOfAllAtoms;
    }
    localAtom->m_info.m_flags |= 5;
    return size - 1;
}

bool hkpEntity::areContactListenersAdded() const
{
    return m_contactListeners.getSize() > 0;
}

unsigned short hkpEntity::getContactPointCallbackDelay() const
{
    return m_contactPointCallbackDelay;
}

hkpContactPointRemovedEvent::hkpContactPointRemovedEvent(hkUint16 id, hkpDynamicsContactMgr * mgr, hkpConstraintOwner * owner,
    hkpContactPointProperties * props, hkpEntity * a, hkpEntity * b)
{
    m_contactPointId = id;
    m_contactPointProperties = props;
    m_entityA = a;
    m_entityB = b;
    m_internalContactMgr = mgr;
    m_constraintOwner = owner;
}

void hkFireContactPointRemovedCallback(hkpWorld * world, hkpEntity * entityA, hkpEntity * entityB, hkpContactPointRemovedEvent & event)
{
    hkpWorldCallbackUtil::fireContactPointRemoved(world, event);
    hkpEntityCallbackUtil::fireContactPointRemoved(entityA, event);
    hkpEntityCallbackUtil::fireContactPointRemoved(entityB, event);
}

void hkpEntityCallbackUtil::fireContactPointRemoved(hkpEntity * entity, hkpContactPointRemovedEvent & event)
{
    if (entity->m_contactListeners.getSize() != 0)
    {
        fireContactPointRemovedInternal(entity, event);
    }
}

hkpToiPointAddedEvent::hkpToiPointAddedEvent(hkpDynamicsContactMgr * mgr, hkpProcessCollisionInput const * input,
    hkpProcessCollisionOutput * output, hkpCdBody const * a, hkpCdBody const * b, hkContactPoint * point,
    hkpGskCache const * cache, hkpContactPointProperties * props, float time, float velocity)
    : hkpContactPointAddedEvent(mgr, input, output, a, b, point, cache, props, velocity, TYPE_TOI)
{
    m_time = time;
}

hkpContactProcessEvent::hkpContactProcessEvent(hkpDynamicsContactMgr * mgr, hkpCollidable const * a, hkpCollidable const * b,
    hkpProcessCollisionData * data)
{
    m_collidableA = a;
    m_collidableB = b;
    m_collisionData = data;
    m_internalContactMgr = mgr;
}

void hkFireContactProcessCallback(hkpWorld * world, hkpEntity * entityA, hkpEntity * entityB, hkpContactProcessEvent & event)
{
    hkpWorldCallbackUtil::fireContactProcess(world, event);
    hkpEntityCallbackUtil::fireContactProcess(entityA, event);
    hkpEntityCallbackUtil::fireContactProcess(entityB, event);
}

void hkpEntityCallbackUtil::fireContactProcess(hkpEntity * entity, hkpContactProcessEvent & event)
{
    if (entity->m_contactListeners.getSize() != 0)
    {
        fireContactProcessInternal(entity, event);
    }
}

void hkVector4::storeUncached(void * dest) const
{
    *static_cast<hkVector4 *>(dest) = *this;
}

hkpProcessCdPoint * hkpProcessCollisionData::getFirstContactPoint()
{
    return &m_contactPoints[0];
}

void * hkpContactMgr::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * obj = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    obj->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return obj;
}

template<typename T>
T hkSelectOther(T a, T b, T c)
{
    return reinterpret_cast<T>(reinterpret_cast<unsigned long>(a) ^ reinterpret_cast<unsigned long>(b) ^ reinterpret_cast<unsigned long>(c));
}

template hkpRigidBody * hkSelectOther<hkpRigidBody *>(hkpRigidBody *, hkpRigidBody *, hkpRigidBody *);

template hkPadSpu<hkBool>::hkPadSpu(hkBool value);
template hkpConstraintOwner * hkPadSpu<hkpConstraintOwner *>::operator->() const;

template hkpContactPointProperties * hkAddByteOffset<hkpContactPointProperties>(hkpContactPointProperties *, long);

hkpConstraintInstance * hkpSimpleConstraintContactMgr::getConstraintInstance()
{
    return &m_constraint;
}

hkpSimpleConstraintContactMgr::hkpSimpleConstraintContactMgr(hkpWorld * world, hkpRigidBody * bodyA, hkpRigidBody * bodyB)
    : hkpDynamicsContactMgr(TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR),
      m_contactConstraintData(&m_constraint, bodyA, bodyB),
      m_constraint(hkpConstraintInstance::PRIORITY_PSI)
{
    m_constraint.m_data = &m_contactConstraintData;
    m_constraint.m_entities[0] = bodyA;
    m_constraint.m_entities[1] = bodyB;
#line 69
    HK_ASSERT2(0xf0fe4356, bodyA, "EntityA not set.");
    m_constraint.m_uid = 0xffffffff;
    m_world = world;
    m_contactPointCallbackDelay = 0;
    m_reservedContactPoints = 0;
    m_contactConstraintData.m_memSizeAndFlags = 0;
    m_constraint.m_memSizeAndFlags = 0;

    hkpCollidableQualityType qualA = bodyA->getCollidable()->getQualityType();
    hkpCollidableQualityType qualityB = bodyB->getCollidable()->getQualityType();
    hkpCollisionDispatcher * disp = world->getCollisionDispatcher();
    signed char index = disp->getCollisionQualityIndex(qualA, qualityB);
    hkpCollisionQualityInfo * cqi = disp->getCollisionQualityInfo(index);
    hkpConstraintInstance::ConstraintPriority constraintPriority = static_cast<hkpConstraintInstance::ConstraintPriority>(cqi->m_constraintPriority);
    m_constraint.setPriority(constraintPriority);
}

hkpSimpleConstraintContactMgr::~hkpSimpleConstraintContactMgr()
{
    int numContacts = m_contactConstraintData.m_atom->m_numContactPoints;
    if (numContacts != 0)
    {
        hkpWorldOperationUtil::removeConstraintImmediately(m_world, &m_constraint, hkpWorldOperationUtil::FIRE_CALLBACKS);
    }
    m_constraint.m_entities[0] = HK_NULL;
    m_constraint.m_entities[1] = HK_NULL;
    m_constraint.m_data = HK_NULL;
}

hkResult hkpSimpleConstraintContactMgr::reserveContactPointsImpl(int count)
{
    hkpSimpleContactConstraintAtom * atom = m_contactConstraintData.m_atom;
    int numPoints = atom->m_numContactPoints;
    if (numPoints + count + m_reservedContactPoints > atom->m_maxNumContactPoints - 2)
    {
#line 134
        HK_WARN_ONCE(0xf0e31234, "Maximum number of ContactPoints reached, dropping points Note: This message is fired only once and it means that one object has too many triangles in a specific area");
        return HK_FAILURE;
    }
    m_reservedContactPoints = static_cast<unsigned short>(static_cast<unsigned char>(m_reservedContactPoints + count));
    return HK_SUCCESS;
}

void hkpSimpleConstraintContactMgr::removeToiImpl(hkpConstraintOwner & owner, hkpContactPointProperties & properties)
{
    hkpRigidBody * bodyA = m_constraint.getRigidBodyA();
    hkpRigidBody * bodyB = m_constraint.getRigidBodyB();
    hkpContactPointRemovedEvent ev(0xffff, this, &owner, &properties, bodyA, bodyB);
    hkFireContactPointRemovedCallback(m_world, bodyA, bodyB, ev);
}

void hkpSimpleConstraintContactMgr::fireCallbacksForEarliestToi(hkpToiEvent & event, float & rotateNormal)
{
    unsigned int * keys = event.m_extendedUserData;
    hkpContactPointEvent ev(hkpCollisionEvent::SOURCE_WORLD, event.m_entities[0], event.m_entities[1], this,
        hkpContactPointEvent::TYPE_TOI, &event.m_contactPoint, &event.m_properties, &event.m_separatingVelocity,
        &rotateNormal, false, false, false, keys, HK_NULL, HK_NULL);
    hkpWorld * world = event.m_entities[0]->getWorld();
    hkpWorldCallbackUtil::fireContactPointCallback(world, ev);
    ev.m_source = hkpCollisionEvent::SOURCE_A;
    hkpEntityCallbackUtil::fireContactPointCallback(event.m_entities[0], ev);
    ev.m_source = hkpCollisionEvent::SOURCE_B;
    hkpEntityCallbackUtil::fireContactPointCallback(event.m_entities[1], ev);
}

void hkpSimpleConstraintContactMgr::confirmToi(hkpToiEvent & event, float rotateNormal, hkArray<hkpEntity *> & toBeActivated)
{
    hkpWorld * world = event.m_entities[0]->getWorld();
    if (!(event.m_properties.m_flags & hkContactPointMaterial::CONTACT_IS_DISABLED))
    {
        hkpEntity * bodyA = event.m_entities[0];
        hkpEntity * bodyB = event.m_entities[1];
        if (!bodyA->isFixedOrKeyframed() || !bodyB->isFixedOrKeyframed())
        {
            hkLs_doSimpleCollisionResponse(world, event, rotateNormal, toBeActivated);
        }
    }
}

hkpRigidBody * hkpSimpleConstraintContactMgr::setContactPointProperties(hkpCdBody const & a, hkpCdBody const & b, int maxNumExtraDataInEvent, hkpContactPointProperties * properties)
{
    hkpRigidBody * entA = m_constraint.getRigidBodyA();
    hkpRigidBody * entityB = m_constraint.getRigidBodyB();
    hkpMaterial & matPtrA = entA->getMaterial();
    hkpMaterial & materialB = entityB->getMaterial();
    properties->setFriction(hkpMaterial::getCombinedFriction(matPtrA.getFriction(), materialB.getFriction()));
    properties->setRestitution(hkpMaterial::getCombinedRestitution(matPtrA.getRestitution(), materialB.getRestitution()));
    properties->m_maxImpulse.m_value = 0;

    hkpRigidBody * cdBodyA = static_cast<hkpRigidBody *>(a.getRootCollidable()->getOwner());
    hkpSimpleContactConstraintAtom * localAtom = m_contactConstraintData.m_atom;
    int numUserDatasA = localAtom->m_numUserDatasForBodyA;
    int nUserDatasB = localAtom->m_numUserDatasForBodyB;
    if (numUserDatasA + nUserDatasB != 0)
    {
        hkpCdBody const * bodyCurA;
        hkpCdBody const * bodyCurB;
        if (cdBodyA == entA)
        {
            bodyCurA = &a;
            bodyCurB = &b;
        }
        else
        {
            cdBodyA = entityB;
            bodyCurA = &b;
            bodyCurB = &a;
        }
#line 245
        if (!(numUserDatasA + nUserDatasB <= maxNumExtraDataInEvent))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "numUserDatasA + numUserDatasB <= maxNumExtraDataInEvent" << "\n";
            ostr << "Not enough room for userDatas in toi point. This assert is ok to ignore, given that you will not try to access the data later....";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xad8966aa, buf, __FILE_HAVOK__, 245))
            {
                __debugbreak();
            }
        }
        numUserDatasA = hkMath::min2(numUserDatasA, maxNumExtraDataInEvent);
        nUserDatasB = hkMath::min2(nUserDatasB, maxNumExtraDataInEvent - numUserDatasA);

        unsigned int * udA = reinterpret_cast<unsigned int *>(hkAddByteOffset(properties, static_cast<long>(sizeof(hkpContactPointProperties))));
        unsigned int * dataB = reinterpret_cast<unsigned int *>(hkAddByteOffset(properties, static_cast<long>(sizeof(hkpContactPointProperties) + (numUserDatasA << 2))));

        for (int i = 0; bodyCurA && i < numUserDatasA; ++i, bodyCurA = bodyCurA->getParent())
        {
            udA[i] = bodyCurA->getShapeKey();
        }
        for (int i = 0; bodyCurB && i < nUserDatasB; ++i, bodyCurB = bodyCurB->getParent())
        {
            dataB[i] = bodyCurB->getShapeKey();
        }
    }
    return cdBodyA;
}

hkpContactMgr::ToiAccept hkpSimpleConstraintContactMgr::addToiImpl(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
    hkpProcessCollisionOutput & output, float toi, hkContactPoint & cp, hkpGskCache const * gskCache, float & projectedVelocity, hkpContactPointProperties & properties)
{
    hkpRigidBody * rbA = setContactPointProperties(a, b, 7, &properties);
    hkpRigidBody * bodyB = hkSelectOther(rbA, m_constraint.getRigidBodyA(), m_constraint.getRigidBodyB());

    hkpToiPointAddedEvent event(this, &input, &output, &a, &b, &cp, gskCache, &properties, toi, projectedVelocity);
    hkFireContactPointAddedCallback(m_world, rbA, bodyB, event);

    if (event.m_status == hkpContactPointAddedEvent::STATUS_REJECT)
    {
        removeToiImpl(*output.m_constraintOwner.val(), properties);
    }
    else
    {
        projectedVelocity = event.m_projectedVelocity;
    }
    return static_cast<ToiAccept>(event.m_status);
}

unsigned short hkpSimpleConstraintContactMgr::addContactPointImpl(hkpCdBody const & a, hkpCdBody const & b, hkpProcessCollisionInput const & input,
    hkpProcessCollisionOutput & output, hkpGskCache const * cache, hkContactPoint & cp)
{
    float vel;
    hkpSimpleContactConstraintAtom * localAtom = m_contactConstraintData.m_atom;
    int num = localAtom->m_numContactPoints;
    if (num + m_reservedContactPoints > localAtom->m_maxNumContactPoints - 2)
    {
#line 310
        HK_WARN_ONCE(0x11fce585, "Maximum number of ContactPoints reached, dropping points. Note: This message is fired only once and it means that one object has too many triangles in a specific area");
        return 0xffff;
    }
    if (num == 0)
    {
        output.m_constraintOwner->addConstraintToCriticalLockedIsland(&m_constraint);
    }
    hkpContactPointProperties * dstProps;
    unsigned short id;
    hkpRigidBody * bodyA;
    hkpRigidBody * bodyB;
    {
        hkContactPoint * cpOut;
        id = m_contactConstraintData.allocateContactPoint(*output.m_constraintOwner, &cpOut, &dstProps);
        localAtom = HK_NULL;
        *cpOut = cp;

        bodyA = setContactPointProperties(a, b, 10000, dstProps);
        bodyB = hkSelectOther(bodyA, m_constraint.getRigidBodyA(), m_constraint.getRigidBodyB());

        hkVector4 velA;
        hkVector4 vB;
        bodyA->getPointVelocity(cp.getPosition(), velA);
        bodyB->getPointVelocity(cp.getPosition(), vB);
        hkVector4 dv;
        dv.setSub4(velA, vB);
        vel = dv.dot3(cp.getNormal());

        dstProps->m_impulseApplied = 0.0f;
        dstProps->setUserData(0);

        hkpManifoldPointAddedEvent evt(id, this, &input, &output, &a, &b, &cp, cache, dstProps, vel);
        hkFireContactPointAddedCallback(m_world, bodyA, bodyB, evt);

        if (evt.m_status == hkpContactPointAddedEvent::STATUS_REJECT)
        {
            removeContactPoint(id, *output.m_constraintOwner);
            return 0xffff;
        }

        m_contactPointCallbackDelay = evt.m_nextProcessCallbackDelay;
    }
    if (!input.m_processingFlagB || dstProps->getRestitution() != 0.0f || bodyA->areContactListenersAdded() || bodyB->areContactListenersAdded())
    {
        output.m_constraintOwner->addCallbackRequest(m_contactConstraintData.m_constraint, hkConstraintInternal::CALLBACK_REQUEST_NEW_CONTACT_POINT);
    }
    else
    {
        float sumInvMass = bodyA->getMassInv() + bodyB->getMassInv();
        float effMass = 1.0f / (sumInvMass + 1e-10f);
        dstProps->m_impulseApplied = -0.2f * effMass * vel;
        dstProps->m_internalSolverData = 0.0f;
        dstProps->m_internalData = cp.getDistance();
    }
    return id;
}

void hkpSimpleConstraintContactMgr::removeContactPointImpl(unsigned short id, hkpConstraintOwner & owner)
{
    hkpEntity * rbA = m_constraint.getEntityA();
    hkpEntity * bodyB = m_constraint.getEntityB();
    hkpContactPointProperties * props = m_contactConstraintData.getContactPointProperties(id);
    hkpContactPointRemovedEvent event(id, this, &owner, props, rbA, bodyB);
    hkFireContactPointRemovedCallback(m_world, rbA, bodyB, event);
    int n = m_contactConstraintData.freeContactPoint(owner, id);
    if (n == 0)
    {
        owner.removeConstraintFromCriticalLockedIsland(&m_constraint);
    }
}

hkContactPoint * hkpSimpleConstraintContactMgr::getContactPoint(unsigned short id)
{
    hkContactPoint * cp = &m_contactConstraintData.getContactPoint(id);
    return cp;
}

hkpContactPointProperties * hkpSimpleConstraintContactMgr::getContactPointProperties(unsigned short id)
{
    return m_contactConstraintData.getContactPointProperties(id);
}

void hkpSimpleConstraintContactMgr::getAllContactPointIds(hkArray<unsigned short> & ids) const
{
    m_contactConstraintData.m_idMgrA.getAllUsedIds(ids);
}

void hkpSimpleConstraintContactMgr::toiCollisionResponseBeginCallback(hkContactPoint const & point,
    hkpSimpleConstraintInfoInitInput & a, hkpBodyVelocity & va,
    hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb)
{
    m_contactConstraintData.collisionResponseBeginCallback(point, a, va, b, vb);
}

void hkpSimpleConstraintContactMgr::toiCollisionResponseEndCallback(hkContactPoint const & point, float impulse,
    hkpSimpleConstraintInfoInitInput & a, hkpBodyVelocity & va,
    hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb)
{
    m_contactConstraintData.collisionResponseEndCallback(point, impulse, a, va, b, vb);
}

void hkpSimpleConstraintContactMgr::processContactImpl(hkpCollidable const & a, hkpCollidable const & b, hkpProcessCollisionInput const & input, hkpProcessCollisionData & collisionData)
{
    int size = collisionData.getNumContactPoints();
    hkpSimpleContactConstraintAtom * localAtom = m_contactConstraintData.m_atom;
#line 553
    HK_ASSERT2(0x25d95ef3, size < localAtom->m_maxNumContactPoints, "Too many contact points in a single collision pair. The system only handles 255 contact points or less between two objects.This is probably the result of creating bad collision geometries (i.e. meshes with many triangles in the same place) or having a too large collision tolerance. It can also result from not creating a hkpBvTreeShape about your mesh shape.");
#line 558
    HK_ASSERT2(0x38847077, collisionData.getNumContactPoints() <= localAtom->m_maxNumContactPoints, "Too many contact points between colliding entities");
    for (int i = 1; i < size; ++i)
    {
        hkpProcessCdPoint & pp = collisionData.m_contactPoints[i];
#line 563
        HK_ASSERT2(0xf0f3eaad, hkMath::equal( pp.m_contact.getNormal().lengthSquared3(), 1.0f, 0.01f), "CollisionNormal is not normalized");
        for (int j = 0; j < i; ++j)
        {
#line 566
            HK_ASSERT2(0x31ac481b, pp.m_contactPointId != collisionData.m_contactPoints[j].m_contactPointId, "Agent reported a contact point twice");
        }
    }

    {
        int delay = m_contactPointCallbackDelay;
        if (delay-- == 0)
        {
            hkpEntity * entA = static_cast<hkpEntity *>(a.getOwner());
            hkpEntity * eB = static_cast<hkpEntity *>(b.getOwner());
            delay = hkMath::min2(entA->getContactPointCallbackDelay(), eB->getContactPointCallbackDelay());

            hkpContactProcessEvent event(this, &a, &b, &collisionData);
            hkpProcessCdPoint * pEnd = collisionData.getEnd();
            hkpContactPointProperties ** props = event.m_contactPointProperties;
            for (hkpProcessCdPoint * p = collisionData.getFirstContactPoint(); p < pEnd; ++p)
            {
                *props = m_contactConstraintData.getContactPointProperties(p->m_contactPointId);
                props++;
            }
            hkFireContactProcessCallback(m_world, entA, eB, event);
            collisionData.m_constraintOwner->addCallbackRequest(m_contactConstraintData.m_constraint, hkConstraintInternal::CALLBACK_REQUEST_CONTACT_POINT_CALLBACK);
        }
        m_contactPointCallbackDelay = static_cast<unsigned short>(delay);
    }

    for (hkpProcessCdPoint * pEnd = collisionData.getEnd(), * ptr = collisionData.getFirstContactPoint(); ptr < pEnd; ++ptr)
    {
        hkContactPoint & dst = m_contactConstraintData.getContactPoint(ptr->m_contactPointId);
        ptr->m_contact.getPosition().storeUncached(&dst.getPosition());
        ptr->m_contact.getSeparatingNormal().storeUncached(&dst.getSeparatingNormal());
    }
}

void hkpSimpleConstraintContactMgr::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->pushDir("hkpSimpleConstraintContactMgr");
    collector->addNormalChunk("ContactAtom", m_contactConstraintData.m_atom, m_contactConstraintData.m_atom->m_sizeOfAllAtoms, 0);
    collector->addArray("ContactIds", m_contactConstraintData.m_idMgrA.m_values);
    collector->popDir();
}

void hkpSimpleConstraintContactMgr::cleanup()
{
    delete this;
}

hkpContactMgr::Type hkpSimpleConstraintContactMgr::getType() const
{
    return TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR;
}

hkClass const * hkpSimpleConstraintContactMgr::getClassType() const
{
    return &hkpSimpleConstraintContactMgrClass;
}
