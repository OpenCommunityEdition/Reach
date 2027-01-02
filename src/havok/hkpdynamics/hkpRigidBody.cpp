/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_RIGIDBODY_INTERNAL
#include "havok\hkpdynamics\hkpRigidBody.h"

#include "havok/hkpdynamics/hkpRigidBodyInternal.h"
#include "havok/hkpdynamics/hkpRigidBodyCinfo.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpEntityCallbackUtil.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkpdynamics/hkpKdTreeWorldManager.h"
#include "havok/hkpdynamics/hkpBoxMotion.h"
#include "havok/hkpdynamics/hkpThinBoxMotion.h"
#include "havok/hkpdynamics/hkpSphereMotion.h"
#include "havok/hkpdynamics/hkpCharacterMotion.h"
#include "havok/hkpdynamics/hkpFixedRigidMotion.h"
#include "havok/hkpdynamics/hkpKeyframedRigidMotion.h"
#include "havok/hkbase/hkLocalFrame.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkCheckDeterminismUtil.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkpcollide/hkpBvTreeShape.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Entity\\hkpRigidBody.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

// Retail determinism checks only spill their arguments before returning.
template<typename T>
void hkCheckDeterminismUtil::checkMt(int id, T const & value)
{
}

void estimateAllowedPenetrationDepth(hkpCollidable * collidable, float allowedPenetrationDepth, hkVector4 const & size)
{
    float minObjectDiameter = hkMath::min2(hkMath::min2(size(0), size(1)), size(2));
#line 55
    HK_ASSERT2(0xad65bbe4, minObjectDiameter > 0.0f, "Minimum object diameter cannot equal zero. The problem may be caused by the convex hull generator. E.g. in case of objects smaller than 1cm in size, all vertices may get welded together.");
    float const invFactor = 5.0f;
    if (minObjectDiameter < 0.5f)
    {
        collidable->m_allowedPenetrationDepth = minObjectDiameter * (1.0f / invFactor);
    }
    else
    {
        collidable->m_allowedPenetrationDepth = 0.1f;
    }
#line 67
    HK_ASSERT2(0xad65bbe4, collidable->m_allowedPenetrationDepth > 0.00001f, "Allowed penetration depth cannot be zero. (This assert fires when it is less than 0.00001 (0.01mm), so if you know what you're doing you may ignore it.)");
    if (collidable->m_allowedPenetrationDepth < 0.001f)
    {
#line 70
        HK_WARN(0xad65bbe4, "Allowed penetration depth cannot be zero. (This warning fires when it is less than 0.001 (1mm), so if you know what you're doing you may ignore it.)");
    }
}

void hkpRigidBody::updateCachedShapeInfo(hkpShape const * shape, hkVector4 & size)
{
#line 76
    HK_ASSERT2(0x7cdcd3a0, shape, "The rigid body must have a shape.");
    hkAabb aabb;
    shape->getAabb(hkTransform::getIdentity(), 0.0f, aabb);
    hkCheckDeterminismUtil::checkMt(0xf0000211, aabb);
    size.setSub4(aabb.m_max, aabb.m_min);
    hkVector4 com;
    reinterpret_cast<__vector4 &>(com) = reinterpret_cast<__vector4 const &>(getCenterOfMassLocal());
    hkVector4 maxCorner, minCorner;
    maxCorner.setSub4(aabb.m_max, com);
    minCorner.setSub4(aabb.m_min, com);
    float r2_0 = maxCorner.lengthSquared3();
    float r2_1 = minCorner.lengthSquared3();
    hkMotionState & ms = getRigidMotion()->m_motionState;
    ms.m_objectRadius = hkMath::sqrt(hkMath::max2(r2_0, r2_1));
}

void hkpRigidBody::createDynamicRigidMotion(
    hkpMotion::MotionType type,
    hkVector4 const & position,
    hkQuaternion const & rotation,
    float mass,
    hkMatrix3 const & inertiaLocal,
    hkVector4 const & centerOfMassLocal,
    float maxLinearVelocity,
    float maxAngularVelocity,
    hkpMaxSizeMotion * storage)
{
    hkCheckDeterminismUtil::checkMt(0xf0000020, type);
    hkCheckDeterminismUtil::checkMt(0xf0000021, position);
    hkCheckDeterminismUtil::checkMt(0xf0000022, rotation);
    hkCheckDeterminismUtil::checkMt(0xf0000023, mass);
    hkCheckDeterminismUtil::checkMt(0xf0000024, inertiaLocal);
    hkCheckDeterminismUtil::checkMt(0xf0000025, centerOfMassLocal);
    hkCheckDeterminismUtil::checkMt(0xf0000026, maxLinearVelocity);
    hkCheckDeterminismUtil::checkMt(0xf0000027, maxAngularVelocity);

    if (type != hkpMotion::MOTION_KEYFRAMED)
    {
#line 115
        HK_ASSERT2(0x305ac731, mass > 0, "Mass not valid (mass > 0)");
    }

    hkpMotion * motion;
    switch (type)
    {
    case hkpMotion::MOTION_SPHERE_INERTIA:
        motion = new (storage) hkpSphereMotion(position, rotation);
        break;
    case hkpMotion::MOTION_BOX_INERTIA:
        motion = new (storage) hkpBoxMotion(position, rotation);
        break;
    case hkpMotion::MOTION_THIN_BOX_INERTIA:
        if (maxAngularVelocity > 10.0f)
        {
#line 137
            HK_WARN(0xf03243df, "To get a stable thin box working, it is adviced to limit the angular velocity of the rigid body to be ~ 4.0f rad/sec");
        }
        motion = new (storage) hkpThinBoxMotion(position, rotation);
        break;
    case hkpMotion::MOTION_DYNAMIC:
        {
            float a = inertiaLocal(0, 0);
            float b = inertiaLocal(1, 1);
            float c = inertiaLocal(2, 2);
            float maxV = hkMath::max2(a, hkMath::max2(b, c));
            float minV = hkMath::min2(a, hkMath::min2(b, c));
            if (minV > maxV * 0.8f)
            {
                motion = new (storage) hkpSphereMotion(position, rotation);
            }
            else
            {
                motion = new (storage) hkpBoxMotion(position, rotation);
            }
        }
        break;
    case hkpMotion::MOTION_KEYFRAMED:
        maxLinearVelocity = 1000000.0f;
        maxAngularVelocity = 1000000.0f;
        motion = new (storage) hkpKeyframedRigidMotion(position, rotation);
        break;
    case hkpMotion::MOTION_CHARACTER:
        motion = new (storage) hkpCharacterMotion(position, rotation);
        break;
    default:
        motion = new (storage) hkpFixedRigidMotion(position, rotation);
#line 178
        HK_ASSERT2(0x6fd67199, 0, "Motiontype invalid in RigidBody constuction info. Cannot construct body.");
        break;
    }

    if (type != hkpMotion::MOTION_KEYFRAMED)
    {
#line 188
        HK_ASSERT2(0x11a9ad41, (inertiaLocal(0,0) > 0.f) || (inertiaLocal(1,1) > 0.f) || (inertiaLocal(2,2) > 0.f), "You have to specify a valid inertia tensor for rigid bodies in the hkpRigidBodyCinfo.");
#line 192
        HK_ASSERT2(0x245a804f, mass > 0, "You have to specify a valid mass for rigid bodies in the hkpRigidBodyCinfo.");
        motion->setInertiaLocal(inertiaLocal);
        motion->setCenterOfMassInLocal(centerOfMassLocal);
        motion->setMass(mass);
    }

    motion->getMotionState()->m_maxLinearVelocity = maxLinearVelocity;
    motion->getMotionState()->m_maxAngularVelocity = maxAngularVelocity;
}

hkpRigidBody::hkpRigidBody(hkpRigidBodyCinfo const & info)
    : hkpEntity(info.m_shape)
{
    m_material.setResponseType(info.m_collisionResponse);
    m_contactPointCallbackDelay = info.m_contactPointCallbackDelay;
    m_collidable.setCollisionFilterInfo(info.m_collisionFilterInfo);

    if (info.m_localFrame)
    {
        m_localFrame = info.m_localFrame;
        m_localFrame->addReference();
    }

#line 225
    HK_ASSERT2(0x492fb4e0, info.m_motionType > hkpMotion::MOTION_INVALID && info.m_motionType < hkpMotion::MOTION_MAX_ID, "Motiontype invalid (not yet specified) in RigidBody constuction info. Cannot construct body.");
#line 227
    HK_ASSERT2(0xf0010434, info.m_solverDeactivation > hkpRigidBodyCinfo::SOLVER_DEACTIVATION_INVALID, "m_solverDeactivation not set");

    if (info.m_motionType == hkpMotion::MOTION_FIXED)
    {
        hkpFixedRigidMotion * motion = new (&m_motion) hkpFixedRigidMotion(info.m_position, info.m_rotation);
        motion->getMotionState()->m_maxLinearVelocity = info.m_maxLinearVelocity;
        motion->getMotionState()->m_maxAngularVelocity = info.m_maxAngularVelocity;
        motion->setDeactivationClass(hkpRigidBodyCinfo::SOLVER_DEACTIVATION_OFF);
        hkMotionState * state = getRigidMotion()->getMotionState();
        m_collidable.setMotionState(state);
        if (info.m_allowedPenetrationDepth <= 0.0f)
        {
            m_collidable.m_allowedPenetrationDepth = 3.40282e+38f;
        }
        else
        {
            m_collidable.m_allowedPenetrationDepth = info.m_allowedPenetrationDepth;
        }
    }
    else
    {
        createDynamicRigidMotion(
            info.m_motionType,
            info.m_position,
            info.m_rotation,
            info.m_mass,
            info.m_inertiaTensor,
            info.m_centerOfMass,
            info.m_maxLinearVelocity,
            info.m_maxAngularVelocity,
            &m_motion);
        hkpMotion * motion = &m_motion;
        motion->setDeactivationClass(info.m_solverDeactivation);
        setLinearVelocity(info.m_linearVelocity);
        setAngularVelocity(info.m_angularVelocity);
        m_collidable.setMotionState(getRigidMotion()->getMotionState());
        getCollidableRw()->m_allowedPenetrationDepth = info.m_allowedPenetrationDepth;
    }

    enableDeactivation(info.m_enableDeactivation);
    setLinearDamping(info.m_linearDamping);
    setAngularDamping(info.m_angularDamping);

    if (getCollidable()->getShape())
    {
        hkVector4 size;
        updateCachedShapeInfo(getCollidable()->getShape(), size);
        if (getCollidable()->m_allowedPenetrationDepth <= 0.0f)
        {
            estimateAllowedPenetrationDepth(getCollidableRw(), getCollidable()->m_allowedPenetrationDepth, size);
        }
        checkPerformance();
    }
    else
    {
#line 286
        HK_ASSERT2(0x7cdcd39f, info.m_motionType == hkpMotion::MOTION_FIXED, "Cannot create an entity without a shape.");
    }

    if (info.m_qualityType != HK_COLLIDABLE_QUALITY_INVALID)
    {
        setQualityType(info.m_qualityType);
#line 292
        HK_ASSERT2(0xf0ed54f7, !isFixed() || (HK_COLLIDABLE_QUALITY_FIXED == info.m_qualityType), "Only fixed objects can have the HK_COLLIDABLE_QUALITY_FIXED type");
    }
    else if (isFixed())
    {
        setQualityType(HK_COLLIDABLE_QUALITY_FIXED);
    }
    else if (info.m_motionType == hkpMotion::MOTION_KEYFRAMED)
    {
        setQualityType(HK_COLLIDABLE_QUALITY_KEYFRAMED);
    }
    else
    {
        setQualityType(HK_COLLIDABLE_QUALITY_MOVING);
    }

    m_autoRemoveLevel = info.m_autoRemoveLevel;
    if (info.m_forceCollideOntoPpu)
    {
        m_collidable.m_forceCollideOntoPpu |= hkpCollidable::FORCE_PPU_USER_REQUEST;
    }
    getMaterial().setFriction(info.m_friction);
    getMaterial().setRestitution(info.m_restitution);
    m_motion.m_gravityFactor = info.m_gravityFactor;

    if (info.m_numShapeKeysInContactPointProperties < 128u)
    {
        m_numShapeKeysInContactPointProperties = info.m_numShapeKeysInContactPointProperties;
        if (m_numShapeKeysInContactPointProperties > 0 && m_numShapeKeysInContactPointProperties < hkpShapeDepthUtil::getShapeDepth(info.m_shape))
        {
#line 326
            HK_WARN(0x458a1bb2, "Shape key storage insufficient to store all possible branches. This may cause truncation of the shape key information.");
        }
    }
    else
    {
        m_numShapeKeysInContactPointProperties = hkpShapeDepthUtil::getShapeDepth(info.m_shape);
    }

    m_responseModifierFlags = info.m_responseModifierFlags;
}

hkpRigidBody::~hkpRigidBody()
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
}

void hkpRigidBody::getCinfo(hkpRigidBodyCinfo & info) const
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);

    info.m_forceCollideOntoPpu = (m_collidable.m_forceCollideOntoPpu & hkpCollidable::FORCE_PPU_USER_REQUEST) != 0;
    info.m_autoRemoveLevel = m_autoRemoveLevel;
    info.m_numShapeKeysInContactPointProperties = m_numShapeKeysInContactPointProperties;
    info.m_contactPointCallbackDelay = m_contactPointCallbackDelay;
    info.m_enableDeactivation = isDeactivationEnabled();
    info.m_localFrame = m_localFrame;
    info.m_friction = getMaterial().getFriction();
    info.m_collisionResponse = m_material.getResponseType();
    info.m_restitution = getMaterial().getRestitution();
    info.m_linearDamping = getLinearDamping();
    info.m_angularDamping = getAngularDamping();
    info.m_linearVelocity = getLinearVelocity();
    info.m_angularVelocity = getAngularVelocity();
    info.m_mass = getMass();
    getInertiaLocal(info.m_inertiaTensor);
    info.m_motionType = getMotionType();
    info.m_solverDeactivation = static_cast<hkpRigidBodyCinfo::SolverDeactivation>(getRigidMotion()->getDeactivationClass());
    info.m_maxLinearVelocity = getMaxLinearVelocity();
    info.m_maxAngularVelocity = getMaxAngularVelocity();
    info.m_position = getPosition();
    info.m_rotation = getRotation();
    info.m_centerOfMass = getCenterOfMassLocal();
    info.m_shape = m_collidable.getShape();
    info.m_collisionFilterInfo = m_collidable.getCollisionFilterInfo();
    info.m_allowedPenetrationDepth = getCollidable()->m_allowedPenetrationDepth;
    info.m_qualityType = getCollidable()->getQualityType();
    info.m_gravityFactor = m_motion.m_gravityFactor;
}

hkMotionState * hkpRigidBody::getMotionState()
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    return getRigidMotion()->getMotionState();
}

hkpRigidBody * hkpRigidBody::clone() const
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RO);

    hkpRigidBodyCinfo info;
    getCinfo(info);
    hkpRigidBody * newBody = new hkpRigidBody(info);

    hkString::memCpy16NonEmpty(&newBody->m_motion, &m_motion, sizeof(hkpMaxSizeMotion) / 16);
    if (m_motion.m_savedMotion)
    {
        newBody->m_motion.m_savedMotion = new hkpMaxSizeMotion();
        hkString::memCpy16NonEmpty(newBody->m_motion.m_savedMotion, m_motion.m_savedMotion, sizeof(hkpMaxSizeMotion) / 16);
    }

    newBody->getCollidableRw()->setMotionState(newBody->getMotionState());
    newBody->copyProperties(this);
    newBody->setName(getName());
    newBody->setUserData(getUserData());

    if (m_breakableBody)
    {
        newBody->m_breakableBody = m_breakableBody->cloneBreakableBody(newBody);
    }

    return newBody;
}

void hkpRigidBody::setMotionType(
    hkpMotion::MotionType newState,
    hkpEntityActivation initialActivationState,
    hkpUpdateCollisionFilterOnEntityMode collisionFilterUpdateMode)
{
    hkCheckDeterminismUtil::checkMt(0xf0000212, newState);
    if (getWorld() && getWorld()->areCriticalOperationsLocked())
    {
        hkWorldOperation::SetRigidBodyMotionType op;
        op.m_rigidBody = this;
        op.m_type = newState;
        op.m_activationState = initialActivationState;
        op.m_collisionFilterUpdateMode = collisionFilterUpdateMode;
        getWorld()->queueOperation(op);
        return;
    }

    addReference();
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);

    hkpWorldOperationUtil::setRigidBodyMotionType(this, newState, initialActivationState, collisionFilterUpdateMode);
    if (m_world)
    {
        hkpWorldCallbackUtil::fireEntitySetMotionType(m_world, this);
    }
    hkpEntityCallbackUtil::fireEntitySetMotionType(this);
    checkPerformance();
    removeReference();
}

hkWorldOperation::Result hkpRigidBody::setShape(hkpShape const * shape)
{
#line 493
    HK_ASSERT2(0x2005c7ff, shape, "Cannot setShape to NULL.");

    if (m_world && m_world->areCriticalOperationsLocked())
    {
        hkWorldOperation::SetWorldObjectShape op;
        op.m_worldObject = this;
        op.m_shape = shape;
        m_world->queueOperation(op);
        return hkWorldOperation::POSTPONED;
    }

    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);

    if (m_world)
    {
        m_world->lockCriticalOperations();
        hkpWorldOperationUtil::removeEntityBP(m_world, this);
    }

    {
        hkpShape const * oldShape = getCollidable()->getShape();
        getCollidableRw()->setShape(shape);
        shape->addReference();
        if (oldShape)
        {
            oldShape->removeReference();
        }

        checkPerformance();
        hkVector4 size;
        updateCachedShapeInfo(shape, size);

        if (oldShape && getCollidable()->m_allowedPenetrationDepth != 3.40282e+38f)
        {
            getCollidableRw()->m_allowedPenetrationDepth = -1.0f;
        }
        if (getCollidableRw()->m_allowedPenetrationDepth <= 0.0f)
        {
            estimateAllowedPenetrationDepth(getCollidableRw(), getCollidable()->m_allowedPenetrationDepth, size);
        }

        if (m_world)
        {
            setCachedShapeData(m_world, shape);
        }
        if (m_world)
        {
            hkpWorldCallbackUtil::fireEntityShapeSet(m_world, this);
        }
        hkpEntityCallbackUtil::fireEntityShapeSet(this);
        if (m_world)
        {
            hkpWorldOperationUtil::addEntityBP(m_world, this);
            m_world->unlockAndAttemptToExecutePendingOperations();
        }
        return hkWorldOperation::DONE;
    }
}

void hkpRigidBody::setCenterOfMassLocal(hkVector4 const & centerOfMass)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000213, centerOfMass);
    getRigidMotion()->setCenterOfMassInLocal(centerOfMass);
    hkVector4 size;
    updateCachedShapeInfo(m_collidable.getShape(), size);
}

void hkpRigidBody::enableDeactivation(bool enable)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000214, enable);
    if (enable)
    {
        if (m_world)
        {
            hkUint8 const * flags = m_world->m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag;
            m_motion.enableDeactivation(true, m_uid, flags[0], flags[1], m_world->m_dynamicsStepInfo.m_solverInfo.m_deactivationIntegrateCounter);
        }
        else
        {
            m_motion.enableDeactivation(true, m_uid, 0, 0, 0);
        }
    }
    else
    {
        m_motion.enableDeactivation(false, 0, 0, 0, 0);
    }
}

bool hkpRigidBody::isDeactivationEnabled() const
{
    return m_motion.isDeactivationEnabled();
}

hkpMotion * hkpRigidBody::getStoredDynamicMotion()
{
    if (m_motion.getType() == hkpMotion::MOTION_KEYFRAMED || m_motion.getType() == hkpMotion::MOTION_FIXED)
    {
        return m_motion.m_savedMotion;
    }
    else
    {
        return HK_NULL;
    }
}

hkpMotion const * hkpRigidBody::getStoredDynamicMotion() const
{
    if (m_motion.getType() == hkpMotion::MOTION_KEYFRAMED || m_motion.getType() == hkpMotion::MOTION_FIXED)
    {
        return m_motion.m_savedMotion;
    }
    else
    {
        return HK_NULL;
    }
}

void hkpRigidBody::updateBroadphaseAndResetCollisionInformationOfWarpedBody(hkpEntity * entity)
{
    hkCheckDeterminismUtil::checkMt(0xf0000215, entity->getUid());
    hkpWorld * world = entity->getWorld();
    if (world)
    {
        if (world->areCriticalOperationsLocked())
        {
            hkWorldOperation::UpdateMovedBodyInfo op;
            op.m_entity = entity;
            world->queueOperation(op);
            return;
        }

        hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_RW, entity->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);

        world->lockCriticalOperations();
        hkpEntity * entities[1];
        entities[0] = entity;
        world->m_simulation->resetCollisionInformationForEntities(entities, 1, world, hkpSimulation::RESET_ALL);

        if (entity->getCollidable()->getShape())
        {
            hkpSimulation::collideEntitiesBroadPhaseDiscrete(entities, 1, world);
        }

        if (!entity->isActive())
        {
            if (world->m_shouldActivateOnRigidBodyTransformChange && !entity->isFixed())
            {
                hkpSimulationIsland * island = entity->getSimulationIsland();
                if (!island->m_activeMark && island->m_isInActiveIslandsArray)
                {
#line 689
                    HK_WARN(0xf034546f, "You are calling hkpRigidBody::setTransform of a RigidBody, which tries to deactivate. This keeps the RigidBody alive at some extra performance cost. Try to avoid calling unnecessary setTransform() or disable deactivation for this body");
                    island->m_inPostCollideJob = true;
                }
                entity->activate();
            }
            hkpWorldCallbackUtil::fireInactiveEntityMoved(world, entity);
        }

        if (world->m_kdTreeManager)
        {
            world->m_kdTreeManager->setUpToDate(false);
        }
        world->unlockAndAttemptToExecutePendingOperations();
    }
}

void hkpRigidBody::setPosition(hkVector4 const & position)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000216, position);
#line 725
    HK_ASSERT2(0x43249f20, position.isOk3(), "Position passed to hkpRigidBody::setPosition is invalid");
    getRigidMotion()->setPosition(position);
    updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

void hkpRigidBody::setRotation(hkQuaternion const & rotation)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000216, rotation);
#line 737
    HK_ASSERT2(0x275ec1fd, rotation.isOk(), "hkQuaternion used in hkpRigidBody::setRotation() is not normalized/invalid!");
    getRigidMotion()->setRotation(rotation);
    updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

void hkpRigidBody::setPositionAndRotation(hkVector4 const & position, hkQuaternion const & rotation)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000217, position);
    hkCheckDeterminismUtil::checkMt(0xf0000218, rotation);
#line 751
    HK_ASSERT2(0x43249f20, position.isOk3(), "Position passed to hkpRigidBody::setPositionAndRotation is invalid");
#line 752
    HK_ASSERT2(0x4669e4a0, rotation.isOk(), "hkQuaternion used in hkpRigidBody::setPositionAndRotation() is not normalized/invalid!");
    getRigidMotion()->setPositionAndRotation(position, rotation);
    updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

void hkpRigidBody::setTransform(hkTransform const & transform)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000220, transform);
#line 763
    HK_ASSERT2(0x65fd5e95, transform.isOk(), "Transform passed to hkpRigidBody::setTransform is invalid");
    getRigidMotion()->setTransform(transform);
    updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

void hkpRigidBody::setMass(float mass)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000221, mass);
    getRigidMotion()->setMass(mass);
}

void hkpRigidBody::setMassInv(float massInv)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000222, massInv);
    getRigidMotion()->setMassInv(massInv);
}

void hkpRigidBody::setFriction(float newFriction, float ignored)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000223, newFriction);
    m_material.setFriction(newFriction);
}

void hkpRigidBody::setRestitution(float newRestitution)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000224, newRestitution);
    m_material.setRestitution(newRestitution);
}

void hkpRigidBody::setInertiaLocal(hkMatrix3 const & inertia)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000225, inertia);
    getRigidMotion()->setInertiaLocal(inertia);
}

void hkpRigidBody::setInertiaInvLocal(hkMatrix3 const & inertiaInv)
{
    hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkCheckDeterminismUtil::checkMt(0xf0000227, inertiaInv);
    getRigidMotion()->setInertiaInvLocal(inertiaInv);
}

void hkpRigidBody::setPositionAndRotationAsCriticalOperation(hkVector4 const & position, hkQuaternion const & rotation)
{
    hkCheckDeterminismUtil::checkMt(0xf0000228, position);
    hkCheckDeterminismUtil::checkMt(0xf0000229, rotation);
    if (getWorld() && getWorld()->areCriticalOperationsLocked())
    {
        hkWorldOperation::SetRigidBodyPositionAndRotation op;
        op.m_rigidBody = this;
        op.m_posAndRot = hkAllocateChunk<hkVector4>(2, 4);
        op.m_posAndRot[0] = position;
        op.m_posAndRot[1] = rotation.m_vec;
        getWorld()->queueOperation(op);
    }
    else
    {
        hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_RW, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
        setPositionAndRotation(position, rotation);
    }
}

void hkpRigidBody::setLinearVelocityAsCriticalOperation(hkVector4 const & newVel)
{
    hkCheckDeterminismUtil::checkMt(0xf0000230, newVel);
    if (getWorld() && getWorld()->areCriticalOperationsLocked())
    {
        hkWorldOperation::SetRigidBodyLinearVelocity op;
        op.m_rigidBody = this;
        op.m_linVel[0] = newVel(0);
        op.m_linVel[1] = newVel(1);
        op.m_linVel[2] = newVel(2);
        getWorld()->queueOperation(op);
    }
    else
    {
        hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
        setLinearVelocity(newVel);
    }
}

void hkpRigidBody::setAngularVelocityAsCriticalOperation(hkVector4 const & newVel)
{
    hkCheckDeterminismUtil::checkMt(0xf0000231, newVel);
    if (getWorld() && getWorld()->areCriticalOperationsLocked())
    {
        hkWorldOperation::SetRigidBodyAngularVelocity op;
        op.m_rigidBody = this;
        op.m_angVel[0] = newVel(0);
        op.m_angVel[1] = newVel(1);
        op.m_angVel[2] = newVel(2);
        getWorld()->queueOperation(op);
    }
    else
    {
        hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
        setAngularVelocity(newVel);
    }
}

void hkpRigidBody::applyLinearImpulseAsCriticalOperation(hkVector4 const & imp)
{
    hkCheckDeterminismUtil::checkMt(0xf0000210, imp);
    if (getWorld() && getWorld()->areCriticalOperationsLocked())
    {
        hkWorldOperation::ApplyRigidBodyLinearImpulse op;
        op.m_rigidBody = this;
        op.m_impulse[0] = imp(0);
        op.m_impulse[1] = imp(1);
        op.m_impulse[2] = imp(2);
        getWorld()->queueOperation(op);
    }
    else
    {
        hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
        applyLinearImpulse(imp);
    }
}

void hkpRigidBody::applyPointImpulseAsCriticalOperation(hkVector4 const & imp, hkVector4 const & p)
{
    hkCheckDeterminismUtil::checkMt(0xf0000233, imp);
    hkCheckDeterminismUtil::checkMt(0xf0000234, p);
    if (getWorld() && getWorld()->areCriticalOperationsLocked())
    {
        hkWorldOperation::ApplyRigidBodyPointImpulse op;
        op.m_rigidBody = this;
        op.m_pointAndImpulse = hkAllocateChunk<hkVector4>(2, 4);
        op.m_pointAndImpulse[0] = p;
        op.m_pointAndImpulse[1] = imp;
        getWorld()->queueOperation(op);
    }
    else
    {
        hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
        applyPointImpulse(imp, p);
    }
}

void hkpRigidBody::applyAngularImpulseAsCriticalOperation(hkVector4 const & imp)
{
    hkCheckDeterminismUtil::checkMt(0xf0000234, imp);
    if (getWorld() && getWorld()->areCriticalOperationsLocked())
    {
        hkWorldOperation::ApplyRigidBodyAngularImpulse op;
        op.m_rigidBody = this;
        op.m_impulse[0] = imp(0);
        op.m_impulse[1] = imp(1);
        op.m_impulse[2] = imp(2);
        getWorld()->queueOperation(op);
    }
    else
    {
        hkMultiThreadCheck::accessCheckWithParent(getWorld() ? &getWorld()->getMultiThreadCheck() : HK_NULL,
            hkMultiThreadCheck::HK_ACCESS_IGNORE, getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
        applyAngularImpulse(imp);
    }
}

hkBool hkpRigidBody::checkPerformance() const
{
    hkpShape const * shape = getCollidable()->getShape();
    if (!shape)
    {
        return false;
    }

    int const maxChildren = 100;
    hkpShapeType shapeType = shape->getType();
    hkBool result = true;

    if (!isFixedOrKeyframed())
    {
        if (shapeType == HK_SHAPE_MOPP || shapeType == HK_SHAPE_BV_TREE)
        {
            if (static_cast<hkpBvTreeShape const *>(shape)->getContainer()->getNumChildShapes() > maxChildren)
            {
#line 967
                HK_WARN(0x2ff8c16d, "Rigid body at address " << this << " is a complex mopp/bvtree shape (more than " << maxChildren << " children) \nand has motion type other than fixed.\nNote that this can cause a significant performance loss. \nConsider simplifying the shape representation.");
                result = false;
            }
        }
    }
    if (shapeType == HK_SHAPE_TRIANGLE_COLLECTION)
    {
        if (static_cast<hkpShapeCollection const *>(getCollidable()->getShape())->getNumChildShapes() > maxChildren)
        {
#line 981
            HK_WARN(0x2ff8c16e, "Rigid body at address " << this << " has a mesh shape.\nThis can cause a significant performance loss.\nThe collection of triangle shapes (hkpMeshShape) should not be used for dynamic bodies.\nYou should consider building an hkpMoppBvTreeShape around the mesh.\n");
            result = false;
        }
    }
    if (shapeType == HK_SHAPE_COLLECTION)
    {
        if (static_cast<hkpShapeCollection const *>(getCollidable()->getShape())->getNumChildShapes() > maxChildren)
        {
#line 991
            HK_WARN(0x578cef50, "Rigid body at address " << this << " has a shape collection without a hkpBvTreeShape.\nThis can cause performance loss. To avoid getting this message\nadd a hkpBvTreeShape above this shape.");
            result = false;
        }
    }
    if (shapeType == HK_SHAPE_TRANSFORM)
    {
#line 1001
        HK_WARN(0x2ff8c16f, "Rigid body at address " << this << " has a transform shape as the root shape.\nThis can cause a significant performance loss. To avoid getting this message\ncompose the transform into the collidable and remove the transform shape.\nPlease see the 'hkpTransformShape' documentation in the User Guide for more information.\n");
        result = false;
    }
    if (shapeType == HK_SHAPE_LIST)
    {
        if (static_cast<hkpShapeCollection const *>(shape)->getNumChildShapes() > maxChildren)
        {
#line 1011
            HK_WARN(0x2ff8c16c, "Rigid body at address " << this << " has an hkpListShape with > " << maxChildren << " children.\nThis can cause a significant performance loss when the shape is collided e.g. with another complex hkpListShape.\nWhen using hkpListShape with many children consider using hkpConvexListShape or buliding an hkpMoppBvTreeShape around it.\n");
            result = false;
        }
    }

    return result;
}

hkpCharacterMotion::hkpCharacterMotion(hkVector4 const & position, hkQuaternion const & rotation)
    : hkpMotion(position, rotation, false)
{
    m_type = MOTION_CHARACTER;
}

hkpSphereMotion::hkpSphereMotion(hkVector4 const & position, hkQuaternion const & rotation)
    : hkpMotion(position, rotation, false)
{
    m_type = MOTION_SPHERE_INERTIA;
}

void hkpRigidBody::setLinearDamping(float damping)
{
    getRigidMotion()->setLinearDamping(damping);
}

void hkpRigidBody::setAngularDamping(float damping)
{
    getRigidMotion()->setAngularDamping(damping);
}

void hkpCollidable::setCollisionFilterInfo(unsigned int filterInfo)
{
    m_broadPhaseHandle.setCollisionFilterInfo(filterInfo);
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Common/hkpMaterial.inl"
void hkpMaterial::setFriction(float newFriction)
{
#line 39
    HK_ASSERT2(0xf0160299, newFriction>=0.0f && newFriction <= 255.0f, "Friction value out of range");
    m_friction = newFriction;
}

void hkpMaterial::setRestitution(float newRestitution)
{
#line 45
    HK_ASSERT2(0xf0160256, newRestitution >= 0.0f && newRestitution < 1.99f, "Restitution value out of range");
    m_restitution = newRestitution;
}
#pragma pop_macro("__FILE_HAVOK__")

void hkpMaterial::setResponseType(hkpMaterial::ResponseType t)
{
    m_responseType = t;
}

hkpMaterial & hkpEntity::getMaterial()
{
    return m_material;
}

hkHalf::operator float() const
{
    union
    {
        unsigned int bits;
        float real;
    } value;
    value.bits = static_cast<unsigned int>(m_value) << 16;
    return value.real;
}

float hkpRigidBody::getMaxLinearVelocity() const
{
    return getRigidMotion()->getMotionState()->m_maxLinearVelocity;
}

float hkpRigidBody::getMaxAngularVelocity() const
{
    return getRigidMotion()->getMotionState()->m_maxAngularVelocity;
}

hkpMaterial::ResponseType hkpMaterial::getResponseType() const
{
    return m_responseType;
}

int hkpMotion::getDeactivationClass()
{
    return m_motionState.m_deactivationClass;
}

unsigned long hkpWorldObject::getUserData() const
{
    return m_userData;
}

void hkpWorldObject::setUserData(unsigned long data)
{
    m_userData = data;
}

void hkpWorldObject::setName(char const * name)
{
    m_name = name;
}

void hkpWorldObject::copyProperties(hkpWorldObject const * other)
{
    m_properties = other->m_properties;
}

hkWorldOperation::SetRigidBodyMotionType::SetRigidBodyMotionType()
    : BaseOperation(SET_RIGID_BODY_MOTION_TYPE)
{
}

hkWorldOperation::SetWorldObjectShape::SetWorldObjectShape()
    : BaseOperation(SET_WORLD_OBJECT_SHAPE)
{
}

void hkpCollidable::setShape(hkpShape const * shape)
{
    m_shape = shape;
    checkPerformance();
}

void hkpMotion::enableDeactivation(bool enable, int random, int selectFlag0, int selectFlag1, int integrateCounter)
{
    if (enable)
    {
        m_deactivationIntegrateCounter = static_cast<hkUint8>(random & 15);
        setWorldSelectFlagsNeg(selectFlag0, selectFlag1, integrateCounter);
    }
    else
    {
        m_deactivationIntegrateCounter = 0xff;
        m_deactivationNumInactiveFrames[0] = 0;
        m_deactivationNumInactiveFrames[1] = 0;
    }
}

bool hkpMotion::isDeactivationEnabled() const
{
    return m_deactivationIntegrateCounter != 0xff;
}

hkWorldOperation::UpdateMovedBodyInfo::UpdateMovedBodyInfo()
    : BaseOperation(UPDATE_MOVED_BODY_INFO)
{
}

hkWorldOperation::SetRigidBodyPositionAndRotation::SetRigidBodyPositionAndRotation()
    : BaseOperation(SET_RIGID_BODY_POSITION_AND_ROTATION)
{
}

hkWorldOperation::SetRigidBodyLinearVelocity::SetRigidBodyLinearVelocity()
    : BaseOperation(SET_RIGID_BODY_LINEAR_VELOCITY)
{
}

hkWorldOperation::SetRigidBodyAngularVelocity::SetRigidBodyAngularVelocity()
    : BaseOperation(SET_RIGID_BODY_ANGULAR_VELOCITY)
{
}

hkWorldOperation::ApplyRigidBodyLinearImpulse::ApplyRigidBodyLinearImpulse()
    : BaseOperation(APPLY_RIGID_BODY_LINEAR_IMPULSE)
{
}

hkWorldOperation::ApplyRigidBodyPointImpulse::ApplyRigidBodyPointImpulse()
    : BaseOperation(APPLY_RIGID_BODY_POINT_IMPULSE)
{
}

hkWorldOperation::ApplyRigidBodyAngularImpulse::ApplyRigidBodyAngularImpulse()
    : BaseOperation(APPLY_RIGID_BODY_ANGULAR_IMPULSE)
{
}

/* ---------- private code */
