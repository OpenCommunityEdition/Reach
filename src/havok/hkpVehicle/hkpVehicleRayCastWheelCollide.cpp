#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpVehicle/hkpVehicleRayCastWheelCollide.h"
#include "havok/hkpVehicle/hkpVehicleData.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpAabbPhantom.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\WheelCollide\\RayCast\\hkpVehicleRayCastWheelCollide.cpp"

hkpVehicleRayCastWheelCollide::hkpVehicleRayCastWheelCollide()
    : m_wheelCollisionFilterInfo(0), m_phantom(HK_NULL)
{
    m_alreadyUsed = false;
    m_type = RAY_CAST_WHEEL_COLLIDE;
}

void hkpVehicleRayCastWheelCollide::init(hkpVehicleInstance const * vehicle)
{
#line 31
    HK_ASSERT2(0x70660634, m_phantom == HK_NULL, "init() will create a new phantom. The phantom must be HK_NULL when init is called");
    hkAabb aabb;
    calcWheelsAABB(vehicle, aabb);
    m_phantom = new hkpAabbPhantom(aabb, m_wheelCollisionFilterInfo);
    m_rejectRayChassisListener.m_chassis = vehicle->getChassis()->getCollidable();
    m_phantom->addPhantomOverlapListener(&m_rejectRayChassisListener);
}

void hkpVehicleRayCastWheelCollide::getPhantoms(hkArray<hkpPhantom *> & phantoms)
{
    phantoms.pushBack(m_phantom);
}

hkpVehicleWheelCollide * hkpVehicleRayCastWheelCollide::clone(hkpRigidBody const & chassis, hkArray<hkpPhantom *> const & newPhantoms) const
{
    hkpVehicleRayCastWheelCollide * copy = new hkpVehicleRayCastWheelCollide();
#line 55
    HK_ASSERT2(0x1ffe7ea3, newPhantoms[0]->getType() == HK_PHANTOM_AABB, "Phantom of wrong phantom type provided to clone.");
    copy->m_phantom = static_cast<hkpAabbPhantom *>(newPhantoms[0]);
    copy->m_phantom->addReference();
    copy->m_phantom->removePhantomOverlapListener(const_cast<hkpRejectChassisListener *>(&m_rejectRayChassisListener));
    copy->m_phantom->addPhantomOverlapListener(&copy->m_rejectRayChassisListener);
    copy->m_rejectRayChassisListener.m_chassis = chassis.getCollidable();
    copy->m_wheelCollisionFilterInfo = m_wheelCollisionFilterInfo;
    return copy;
}

hkpVehicleRayCastWheelCollide::~hkpVehicleRayCastWheelCollide()
{
    if (m_phantom)
    {
        if (m_memSizeAndFlags && m_phantom->m_memSizeAndFlags)
        {
            m_phantom->removePhantomOverlapListener(&m_rejectRayChassisListener);
        }
        m_phantom->removeReference();
    }
}

void hkpVehicleRayCastWheelCollide::calcWheelsAABB(hkpVehicleInstance const * vehicle, hkAabb & aabb) const
{
    aabb.m_min.setMin4(vehicle->m_wheelsInfo[0].m_hardPointWs, vehicle->m_wheelsInfo[0].m_rayEndPointWs);
    aabb.m_max.setMax4(vehicle->m_wheelsInfo[0].m_hardPointWs, vehicle->m_wheelsInfo[0].m_rayEndPointWs);
    for (int i = 1; i < vehicle->m_data->m_numWheels; ++i)
    {
        hkpVehicleInstance::WheelInfo const & wheelInfo = vehicle->m_wheelsInfo[i];
        aabb.m_min.setMin4(aabb.m_min, wheelInfo.m_rayEndPointWs);
        aabb.m_min.setMin4(aabb.m_min, wheelInfo.m_hardPointWs);
        aabb.m_max.setMax4(aabb.m_max, wheelInfo.m_rayEndPointWs);
        aabb.m_max.setMax4(aabb.m_max, wheelInfo.m_hardPointWs);
    }
}

void hkpVehicleRayCastWheelCollide::updateBeforeCollisionDetection(hkpVehicleInstance const * vehicle)
{
    hkAabb aabb;
    calcWheelsAABB(vehicle, aabb);
    m_phantom->markForWrite();
    m_phantom->setAabb(aabb);
    m_phantom->unmarkForWrite();
}

void hkpVehicleRayCastWheelCollide::castSingleWheel(hkpVehicleInstance::WheelInfo const & wheel, hkpWorldRayCastOutput & output) const
{
    hkpWorldRayCastInput input;
    input.m_from = wheel.m_hardPointWs;
    input.m_to = wheel.m_rayEndPointWs;
    input.m_enableShapeCollectionFilter = true;
    input.m_filterInfo = m_wheelCollisionFilterInfo;
    m_phantom->castRay(input, output);
}

void hkpVehicleRayCastWheelCollide::collideWheels(float deltaTime, hkpVehicleInstance const * vehicle, CollisionDetectionWheelOutput * output)
{
#line 127
    HK_ASSERT2(0x676876e3, m_phantom->getWorld() != HK_NULL, "The phantom for the wheelCollide component must be added to the world before using a hkpVehicleInstance.");
    hkUint8 numWheels = vehicle->m_data->m_numWheels;
    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        CollisionDetectionWheelOutput & collisionOutput = output[i];
        hkpVehicleInstance::WheelInfo const & wheelData = vehicle->m_wheelsInfo[i];
        hkpWorldRayCastOutput rayCastOutput;
        castSingleWheel(wheelData, rayCastOutput);
        if (rayCastOutput.hasHit())
        {
            getCollisionOutputFromCastResult(vehicle, i, rayCastOutput, collisionOutput);
        }
        else
        {
            // The original no-hit call uses a fixed wheel index.
            getCollisionOutputWithoutHit(vehicle, 1, collisionOutput);
        }
        wheelCollideCallback(vehicle, i, collisionOutput);
    }
}

void hkpVehicleRayCastWheelCollide::getCollisionOutputFromCastResult(hkpVehicleInstance const * vehicle, hkUint8 wheel,
    hkpWorldRayCastOutput const & rayCastOutput, CollisionDetectionWheelOutput & output) const
{
#line 153
    HK_ASSERT2(0x1ee3f67b, rayCastOutput.hasHit(), "Cannot convert to collision output when there is no hit.");
    float suspensionLength = vehicle->m_suspension->m_wheelParams[wheel].m_length;
    hkpVehicleInstance::WheelInfo const & wheelData = vehicle->m_wheelsInfo[wheel];
    output.m_contactPoint.setNormal(rayCastOutput.m_normal);
    int numKeys = hkMath::min2(int(hkpShapeRayCastOutput::MAX_HIERARCHY_DEPTH),
        int(sizeof(output.m_contactShapeKey) / sizeof(output.m_contactShapeKey[0])));
    for (int i = 0; i < numKeys; ++i)
    {
        output.m_contactShapeKey[i] = rayCastOutput.m_shapeKeys[i];
    }

    hkpRigidBody * groundRigidBody = hkGetRigidBody(rayCastOutput.m_rootCollidable);
#line 168
    HK_ASSERT2(0x1f3b75d4, groundRigidBody, "Your car raycast hit a phantom object. If you don't want this to happen, disable collisions between the wheel raycast phantom and phantoms.\t\t\nTo do this, change hkpVehicleRayCastWheelCollide::m_wheelCollisionFilterInfo or hkpCollisionFilter::isCollisionEnabled( const hkpCollidable& a, const hkpCollidable& b )");
    output.m_contactBody = groundRigidBody;
    float wheelRadius = vehicle->m_data->m_wheelParams[wheel].m_radius;
    float hitDistance = rayCastOutput.m_hitFraction * (suspensionLength + wheelRadius);
    output.m_currentSuspensionLength = hitDistance - wheelRadius;
    hkVector4 hitPosition;
    hitPosition.setAddMul4(wheelData.m_hardPointWs, wheelData.m_suspensionDirectionWs, hitDistance);
    output.m_contactPoint.setPosition(hitPosition);
    output.m_contactPoint.setDistance(output.m_currentSuspensionLength);
    output.m_contactFriction = output.m_contactBody->getMaterial().getFriction();

    float cosTheta = output.m_contactPoint.getNormal().dot3(wheelData.m_suspensionDirectionWs);
#line 183
    HK_ASSERT(0x66b55978, cosTheta < 0.f);
    if (cosTheta < -vehicle->m_data->m_normalClippingAngleCos)
    {
        hkVector4 chassisVelocityWs, groundVelocity, relVel;
        vehicle->getChassis()->getPointVelocity(output.m_contactPoint.getPosition(), chassisVelocityWs);
        groundRigidBody->getPointVelocity(output.m_contactPoint.getPosition(), groundVelocity);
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

void hkpVehicleRayCastWheelCollide::getCollisionOutputWithoutHit(hkpVehicleInstance const * vehicle, hkUint8 wheel,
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

int hkpVehicleRayCastWheelCollide::buildRayCastCommands(hkpVehicleInstance const * vehicle, hkpCollisionFilter const * filter,
    int filterSize, hkpShapeRayCastCommand * commands, hkpWorldRayCastOutput * results) const
{
    m_phantom->ensureDeterministicOrder();
    int numCollidables = m_phantom->getOverlappingCollidables().getSize();
    if (numCollidables > 0)
    {
        hkInt8 numWheels = vehicle->m_data->m_numWheels;
        for (hkInt8 i = 0; i < numWheels; ++i, ++commands, ++results)
        {
            hkpVehicleInstance::WheelInfo const & wheelInfo = vehicle->m_wheelsInfo[i];
            hkVector4 const & hardPointWs = wheelInfo.m_hardPointWs;
            hkVector4 const & rayEntPointWs = wheelInfo.m_rayEndPointWs;
#line 246
            HK_ASSERT2(0x16656fd2, hardPointWs.isOk3(), "Input 'from' vector is invalid.");
            HK_ASSERT2(0x1d9b6f86, rayEntPointWs.isOk3(), "Input 'to' vector is invalid.");
            {
                hkAabb rayAabb;
                rayAabb.m_min.setMin4(hardPointWs, rayEntPointWs);
                rayAabb.m_max.setMax4(hardPointWs, rayEntPointWs);
#line 257
                HK_ASSERT2(0x26c49b67, m_phantom->getAabb().contains( rayAabb ), "The aabb of the hkpAabbPhantom does not include the ray. Did you forget to call setAabb");
            }

            commands->m_rayInput.m_from = hardPointWs;
            commands->m_rayInput.m_to = rayEntPointWs;
            commands->m_rayInput.m_filterInfo = m_wheelCollisionFilterInfo;
            commands->m_rayInput.m_rayShapeCollectionFilter = filter;
            commands->m_filterType = filter->m_type;
            commands->m_filterSize = filterSize;
            commands->m_useCollector = false;
            commands->m_collidables = m_phantom->getOverlappingCollidables().begin();
            commands->m_numCollidables = numCollidables;
            commands->m_resultsCapacity = 1;
            commands->m_numResultsOut = 0;
            commands->m_results = results;
        }
        return numWheels;
    }
    else
    {
        return 0;
    }
}

void hkpVehicleRayCastWheelCollide::addToWorld(hkpWorld * world)
{
    world->addPhantom(m_phantom);
}

void hkpVehicleRayCastWheelCollide::removeFromWorld()
{
#line 295
    HK_ASSERT2(0xe441bc9e, m_phantom->isAddedToWorld(), "Phantom not added to world.");
    hkpWorld * world = m_phantom->getWorld();
    world->removePhantom(m_phantom);
}

void hkpVehicleRayCastWheelCollide::setCollisionFilterInfo(unsigned int filterInfo)
{
    m_wheelCollisionFilterInfo = filterInfo;
    if (m_phantom)
    {
        m_phantom->getCollidableRw()->setCollisionFilterInfo(filterInfo);
    }
}

void * hkpVehicleRayCastWheelCollide::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return object;
}
