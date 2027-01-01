#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"
#include "havok/hkpVehicle/hkpVehicleLinearCastWheelCollide.h"
#include "havok/hkpVehicle/hkpVehicleInstance.h"
#include "havok/hkpVehicle/hkpVehicleData.h"
#include "havok/hkpdynamics/hkpAabbPhantom.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpClosestCdPointCollector.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"
#include "havok/hkpcollide/hkpCylinderShapeClass.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkbase/hkAabbUtil.h"
#include <float.h>

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\WheelCollide\\LinearCast\\hkpVehicleLinearCastWheelCollide.cpp"
#define HK_REAL_EPSILON FLT_EPSILON

hkpVehicleLinearCastWheelCollide::hkpVehicleLinearCastWheelCollide()
    : m_maxExtraPenetration(HK_REAL_EPSILON), m_startPointTolerance(HK_REAL_EPSILON)
{
    m_alreadyUsed = false;
    m_type = LINEAR_CAST_WHEEL_COLLIDE;
}

void hkpVehicleLinearCastWheelCollide::setWheelShapes(hkpVehicleInstance const * vehicle, hkArray<hkpShape *> const & shapes)
{
    int numWheels = vehicle->getNumWheels();
    if (m_wheelStates.getSize())
    {
#line 49
        HK_WARN(0x5efe3917, "Wheel shapes probably already provided.");
    }
#line 50
    HK_ASSERT2(0x5efe3917, shapes.getSize() >= numWheels, "Not enough shape pointers provided.");
    m_wheelStates.setSize(numWheels);
    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        m_wheelStates[i].m_shape = shapes[i];
        shapes[i]->addReference();
    }
}

hkpCylinderShape * hkpVehicleLinearCastWheelCollide::createWheelShape(float width, float radius)
{
    hkVector4 vertexB, vertexA;
    vertexB.set(0.f, 0.f, 0.5f * width, 0.f);
    vertexA.setNeg3(vertexB);
    return new hkpCylinderShape(vertexB, vertexA, radius, 0.f);
}

void hkpVehicleLinearCastWheelCollide::init(hkpVehicleInstance const * vehicle)
{
    int numWheels = vehicle->getNumWheels();
    if (m_wheelStates.getSize() == 0)
    {
        m_wheelStates.setSize(numWheels);
        for (hkUint8 i = 0; i < numWheels; ++i)
        {
            hkpVehicleData::WheelComponentParams const & wheelParams = vehicle->m_data->m_wheelParams[i];
            m_wheelStates[i].m_shape = createWheelShape(wheelParams.m_width, wheelParams.m_radius);
        }
    }
    else
    {
#line 96
        HK_ASSERT2(0x9fee4145, m_wheelStates.getSize() == numWheels, "Wheel states set to the wrong size.");
        for (hkUint8 i = 0; i < numWheels; ++i)
        {
            hkpShape const * shape = m_wheelStates[i].m_shape;
            if (shape->getType() == HK_SHAPE_CYLINDER)
            {
                hkpCylinderShape const * cylinder = static_cast<hkpCylinderShape const *>(shape);
                float radius = cylinder->getCylinderRadius();
                float width = cylinder->getVertex(0).distanceTo3(cylinder->getVertex(1));
                hkpVehicleData::WheelComponentParams const & wheelParams = vehicle->m_data->m_wheelParams[i];
#line 106
                HK_ASSERT2(0x9fee4145, hkMath::fabs( radius - wheelParams.m_radius ) < HK_REAL_EPSILON, "Provided wheel shape has wrong radius.");
                HK_ASSERT2(0x9fee4145, hkMath::fabs( width - wheelParams.m_width ) < HK_REAL_EPSILON, "Provided wheel shape has wrong width.");
            }
        }
    }
    m_rejectChassisListener.m_chassis = vehicle->getChassis()->getCollidable();
    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        updateWheelState(vehicle, i);
        hkAabb aabb;
        calcAabbOfWheel(vehicle, i, aabb);
        m_wheelStates[i].m_phantom = new hkpAabbPhantom(aabb, m_wheelCollisionFilterInfo);
        m_wheelStates[i].m_phantom->addPhantomOverlapListener(&m_rejectChassisListener);
    }
}

hkpVehicleLinearCastWheelCollide::~hkpVehicleLinearCastWheelCollide()
{
    int numWheels = m_wheelStates.getSize();
    for (int i = 0; i < numWheels; ++i)
    {
        WheelState & wheelState = m_wheelStates[i];
        wheelState.m_shape->removeReference();
        hkpAabbPhantom * phantom = wheelState.m_phantom;
        if (m_memSizeAndFlags && phantom->m_memSizeAndFlags)
        {
            phantom->removePhantomOverlapListener(&m_rejectChassisListener);
        }
        phantom->removeReference();
    }
}

void hkpVehicleLinearCastWheelCollide::collideWheels(float deltaTime, hkpVehicleInstance const * vehicle, CollisionDetectionWheelOutput * output)
{
    hkUint8 numWheels = vehicle->m_data->m_numWheels;
    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        CollisionDetectionWheelOutput & collisionOutput = output[i];
        hkpRootCdPoint hit;
        if (castSingleWheel(vehicle, i, hit))
        {
            getCollisionOutputFromCastResult(vehicle, i, hit, collisionOutput);
        }
        else
        {
            getCollisionOutputWithoutHit(vehicle, i, collisionOutput);
        }
        wheelCollideCallback(vehicle, i, collisionOutput);
    }
}

void hkpVehicleLinearCastWheelCollide::updateBeforeCollisionDetection(hkpVehicleInstance const * vehicle)
{
    int numWheels = m_wheelStates.getSize();
    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        updateWheelState(vehicle, i);
        hkAabb aabb;
        calcAabbOfWheel(vehicle, i, aabb);
        hkpAabbPhantom * phantom = m_wheelStates[i].m_phantom;
        phantom->markForWrite();
        phantom->setAabb(aabb);
        phantom->unmarkForWrite();
    }
}

hkpVehicleWheelCollide * hkpVehicleLinearCastWheelCollide::clone(hkpRigidBody const & chassis, hkArray<hkpPhantom *> const & newPhantoms) const
{
    hkpVehicleLinearCastWheelCollide * copy = new hkpVehicleLinearCastWheelCollide();
    int numWheels = m_wheelStates.getSize();
    copy->m_wheelStates.setSize(numWheels);
#line 208
    HK_ASSERT2(0x1ffe7ea3, newPhantoms.getSize() >= numWheels, "Not enough phantoms provided to clone.");
    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        WheelState const & original = m_wheelStates[i];
        WheelState & destination = copy->m_wheelStates[i];
        destination.m_shape = original.m_shape;
        destination.m_shape->addReference();
#line 223
        HK_ASSERT2(0x1ffe7ea3, newPhantoms[i]->getType() == HK_PHANTOM_AABB, "Phantom of wrong phantom type provided to clone.");
        hkpAabbPhantom * clonedPhantom = static_cast<hkpAabbPhantom *>(newPhantoms[i]);
        destination.m_phantom = clonedPhantom;
        clonedPhantom->addReference();
        clonedPhantom->removePhantomOverlapListener(const_cast<hkpRejectChassisListener *>(&m_rejectChassisListener));
        clonedPhantom->addPhantomOverlapListener(&copy->m_rejectChassisListener);
        copy->m_rejectChassisListener.m_chassis = chassis.getCollidable();
    }
    copy->m_wheelCollisionFilterInfo = m_wheelCollisionFilterInfo;
    copy->m_maxExtraPenetration = m_maxExtraPenetration;
    copy->m_startPointTolerance = m_startPointTolerance;
    return copy;
}

int hkpVehicleLinearCastWheelCollide::getTotalNumCommands() const
{
    int commandCount = 0;
    int wheelCount = m_wheelStates.getSize();
    for (hkUint8 i = 0; i < wheelCount; ++i)
    {
        commandCount += getNumCommands(i);
    }
    return commandCount;
}

int hkpVehicleLinearCastWheelCollide::getNumCommands(hkUint8 wheel) const
{
    hkpAabbPhantom * phantom = m_wheelStates[wheel].m_phantom;
    phantom->ensureDeterministicOrder();
    return phantom->getOverlappingCollidables().getSize();
}

int hkpVehicleLinearCastWheelCollide::buildLinearCastCommands(hkpVehicleInstance const * vehicle, hkpCollisionFilter const * filter,
    hkpCollidable * collidables, hkpPairLinearCastCommand * commands, hkpRootCdPoint * results) const
{
    int commandCount = 0;
    int wheelCount = m_wheelStates.getSize();
    for (hkInt8 i = 0; i < wheelCount; ++i)
    {
        WheelState const & wheelState = m_wheelStates[i];
        new (collidables) hkpCollidable(wheelState.m_shape, &wheelState.m_transform, 0);
        wheelState.m_phantom->ensureDeterministicOrder();
        hkArray<hkpCollidable *> const & overlaps = wheelState.m_phantom->getOverlappingCollidables();
        int numCollidables = overlaps.getSize();
        for (hkInt8 j = 0; j < numCollidables; ++j)
        {
            commands->m_collidableA = collidables;
            commands->m_collidableB = overlaps[j];
            commands->m_from = wheelState.m_transform.getTranslation();
            commands->m_to = wheelState.m_to;
            commands->m_results = results;
            commands->m_resultsCapacity = 1;
            // The original writes the results pointer again before disabling start-point results.
            commands->m_results = results;
            commands->m_startPointResultsCapacity = 0;
            ++commands;
            ++results;
            ++commandCount;
        }
        ++collidables;
    }
    return commandCount;
}

hkBool hkpVehicleLinearCastWheelCollide::castSingleWheel(hkpVehicleInstance const * vehicle, hkUint8 wheel, hkpRootCdPoint & result) const
{
    WheelState const & wheelState = m_wheelStates[wheel];
    hkpCollidable collidable(wheelState.m_shape, &wheelState.m_transform, 0);
    collidable.setCollisionFilterInfo(m_wheelCollisionFilterInfo);
    hkpLinearCastInput input;
    input.m_to = wheelState.m_to;
    input.m_maxExtraPenetration = m_maxExtraPenetration;
    input.m_startPointTolerance = m_startPointTolerance;
    hkpClosestCdPointCollector collector;
    wheelState.m_phantom->linearCast(&collidable, input, collector, HK_NULL);
    if (collector.hasHit())
    {
        result = collector.getHit();
        return true;
    }
    else
    {
        return false;
    }
}

hkpRootCdPoint const * hkpVehicleLinearCastWheelCollide::determineNearestHit(hkUint8 wheel, hkpPairLinearCastCommand const * commands) const
{
    int numCommands = getNumCommands(wheel);
    hkpRootCdPoint const * nearestHit = HK_NULL;
    for (int i = 0; i < numCommands; ++i)
    {
        hkpPairLinearCastCommand const & command = commands[i];
        if (command.m_numResultsOut)
        {
            hkpRootCdPoint const * hit = command.m_results;
            if (!nearestHit || *hit < *nearestHit)
            {
                nearestHit = hit;
            }
        }
    }
    return nearestHit;
}

void hkpVehicleLinearCastWheelCollide::getCollisionOutputFromCastResult(hkpVehicleInstance const * vehicle, hkUint8 wheel,
    hkpRootCdPoint const & result, CollisionDetectionWheelOutput & output) const
{
    float suspensionLength = vehicle->m_suspension->m_wheelParams[wheel].m_length;
    hkpVehicleInstance::WheelInfo const & wheelData = vehicle->m_wheelsInfo[wheel];
    output.m_contactPoint = result.m_contact;
    output.m_contactBody = hkGetRigidBody(result.m_rootCollidableB);
#line 413
    HK_ASSERT2(0x1f3b75d4, output.m_contactBody, "The wheel hit a phantom object.");
    output.m_contactFriction = output.m_contactBody->getMaterial().getFriction();
    output.m_contactShapeKey[0] = result.m_shapeKeyB;
    output.m_contactShapeKey[1] = HK_INVALID_SHAPE_KEY;
    output.m_currentSuspensionLength = suspensionLength * result.m_contact.getDistance();

    float cosTheta = output.m_contactPoint.getNormal().dot3(wheelData.m_suspensionDirectionWs);
    if (cosTheta < -vehicle->m_data->m_normalClippingAngleCos)
    {
        hkVector4 chassisVelocityWs, groundVelocity, relVel;
        vehicle->getChassis()->getPointVelocity(output.m_contactPoint.getPosition(), chassisVelocityWs);
        output.m_contactBody->getPointVelocity(output.m_contactPoint.getPosition(), groundVelocity);
        relVel.setSub4(chassisVelocityWs, groundVelocity);
        float normalVelocity = output.m_contactPoint.getNormal().dot3(relVel);
        float invCosTheta = -1.f / cosTheta;
        output.m_suspensionClosingSpeed = normalVelocity * invCosTheta;
        output.m_suspensionScalingFactor = invCosTheta;
    }
    else
    {
        output.m_suspensionClosingSpeed = 0.f;
        output.m_suspensionScalingFactor = 1.f / vehicle->m_data->m_normalClippingAngleCos;
    }
}

void hkpVehicleLinearCastWheelCollide::getCollisionOutputWithoutHit(hkpVehicleInstance const * vehicle, hkUint8 wheel,
    CollisionDetectionWheelOutput & output) const
{
    hkVector4 normal;
    float fullExtension = vehicle->m_suspension->m_wheelParams[wheel].m_length;
    hkpVehicleInstance::WheelInfo const & wheelData = vehicle->m_wheelsInfo[wheel];
    output.m_contactBody = HK_NULL;
    output.m_currentSuspensionLength = fullExtension;
    output.m_suspensionClosingSpeed = 0.f;
    output.m_contactPoint.setPosition(wheelData.m_rayEndPointWs);
    normal.setNeg4(wheelData.m_suspensionDirectionWs);
    output.m_contactPoint.setNormal(normal);
    output.m_contactFriction = 0.f;
    output.m_suspensionScalingFactor = 1.f;
    output.m_contactPoint.setDistance(fullExtension);
}

void hkpVehicleLinearCastWheelCollide::calcAabbOfWheel(hkpVehicleInstance const * vehicle, hkUint8 wheel, hkAabb & aabb) const
{
    hkpVehicleData::WheelComponentParams const & wheelParams = vehicle->m_data->m_wheelParams[wheel];
    hkpVehicleSuspension::SuspensionWheelParameters const & suspension = vehicle->m_suspension->m_wheelParams[wheel];
    float halfLength = 0.5f * (suspension.m_length + wheelParams.m_radius);
    hkVector4 halfExtents, center;
    halfExtents.set(wheelParams.m_radius, halfLength, 0.5f * wheelParams.m_width, 0.f);
    center.set(0.f, -halfLength, 0.f, 0.f);
    hkAabbUtil::calcAabb(m_wheelStates[wheel].m_transform, halfExtents, center, 0.f, aabb);
}

void hkpVehicleLinearCastWheelCollide::updateWheelState(hkpVehicleInstance const * vehicle, hkUint8 wheel)
{
    hkpVehicleInstance::WheelInfo const & wheelData = vehicle->m_wheelsInfo[wheel];
    WheelState & wheelState = m_wheelStates[wheel];
    hkQuaternion rotation;
    rotation.setMul(vehicle->getChassis()->getRotation(), wheelData.m_steeringOrientationChassisSpace);
    wheelState.m_transform.set(rotation, wheelData.m_hardPointWs);
    wheelState.m_to.setAddMul4(wheelData.m_hardPointWs, wheelData.m_suspensionDirectionWs, vehicle->m_suspension->m_wheelParams[wheel].m_length);
}

void hkpVehicleLinearCastWheelCollide::getPhantoms(hkArray<hkpPhantom *> & phantoms)
{
    int numWheels = m_wheelStates.getSize();
    for (int i = 0; i < numWheels; ++i)
    {
        phantoms.pushBack(m_wheelStates[i].m_phantom);
    }
}

void hkpVehicleLinearCastWheelCollide::addToWorld(hkpWorld * world)
{
    int numWheels = m_wheelStates.getSize();
    for (int i = 0; i < numWheels; ++i)
    {
        world->addPhantom(m_wheelStates[i].m_phantom);
    }
}

void hkpVehicleLinearCastWheelCollide::removeFromWorld()
{
    int numWheels = m_wheelStates.getSize();
    for (int i = 0; i < numWheels; ++i)
    {
#line 528
        HK_ASSERT2(0xe441bc9e, m_wheelStates[i].m_phantom->isAddedToWorld(), "Phantom not added to world.");
        hkpWorld * world = m_wheelStates[i].m_phantom->getWorld();
        world->removePhantom(m_wheelStates[i].m_phantom);
    }
}

void hkpVehicleLinearCastWheelCollide::setCollisionFilterInfo(unsigned int filterInfo)
{
    m_wheelCollisionFilterInfo = filterInfo;
    int numWheels = m_wheelStates.getSize();
    for (int i = 0; i < numWheels; ++i)
    {
        hkpAabbPhantom * phantom = m_wheelStates[i].m_phantom;
        if (phantom)
        {
            phantom->getCollidableRw()->setCollisionFilterInfo(filterInfo);
        }
    }
}

void hkpVehicleLinearCastWheelCollide::wheelCollideCallback(hkpVehicleInstance const * vehicle, hkUint8 wheel, CollisionDetectionWheelOutput & output)
{
    centerWheelContactPoint(vehicle, wheel, output);
}

void hkpVehicleLinearCastWheelCollide::centerWheelContactPoint(hkpVehicleInstance const * vehicle, hkUint8 wheel, CollisionDetectionWheelOutput & output) const
{
    hkTransform const & transform = m_wheelStates[wheel].m_transform;
    hkVector4 localPosition, worldPosition;
    localPosition.setTransformedInversePos(transform, output.m_contactPoint.getPosition());
    localPosition(2) = 0.f;
    worldPosition.setTransformedPos(transform, localPosition);
    output.m_contactPoint.setPosition(worldPosition);
}

hkpRejectChassisListener::hkpRejectChassisListener()
{
}

hkpVehicleWheelCollide::hkpVehicleWheelCollide()
    : m_alreadyUsed(false)
{
    m_type = INVALID_WHEEL_COLLIDE;
}

hkUint8 hkpVehicleInstance::getNumWheels() const
{
    return m_data->m_numWheels;
}

hkpRigidBody * hkpVehicleInstance::getChassis() const
{
    return static_cast<hkpRigidBody *>(m_entity);
}

void * hkpVehicleLinearCastWheelCollide::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return object;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Dynamics/Phantom/hkpAabbPhantom.inl"

hkArray<hkpCollidable *> & hkpAabbPhantom::getOverlappingCollidables()
{
    if (m_orderDirty)
    {
#line 11
        HK_WARN_ONCE(0x5fe59c18, "Phantom queried for collidables without call to ensureDeterministicOrder(). The result is potentially nondeterministic.");
    }
    return m_overlappingCollidables;
}
