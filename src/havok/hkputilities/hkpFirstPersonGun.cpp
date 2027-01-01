#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpcollide/hkpClosestCdPointCollector.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"
#include "havok/hkputilities/hkpFirstPersonGun.h"
#include <float.h>

hkpFirstPersonGun::hkpFirstPersonGun()
    : m_type(WEAPON_TYPE_INVALID), m_name(""), m_keyboardKey(KEY_F2)
{
}

hkpFirstPersonGun::hkpFirstPersonGun(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_name(flag)
{
    if (flag.m_finishing)
    {
        m_type = WEAPON_TYPE_INVALID;
    }
}

hkpFirstPersonGun::~hkpFirstPersonGun()
{
    for (int i = 0; i < m_listeners.getSize(); ++i)
    {
        m_listeners[i]->removeReference();
    }
}

char const * hkpFirstPersonGun::getName() const
{
    return m_name;
}

void hkpFirstPersonGun::quitGun(hkpWorld * world)
{
    reset(world);
}

hkResult hkpFirstPersonGun::sweepSphere(hkpWorld const * world, hkVector4 const & from, float radius,
    hkVector4 const & to, SweepSphereOut & result)
{
    hkpSphereShape * sphere = new hkpSphereShape(radius);
    hkTransform trans;
    trans.setIdentity();
    trans.getTranslation() = from;
    hkpCollidable coll(sphere, &trans, 0);
    hkpClosestCdPointCollector pointCollector;
    {
        hkpLinearCastInput input;
        input.m_to = to;
        world->linearCast(&coll, input, pointCollector, HK_NULL);
    }
    sphere->removeReference();
    if (pointCollector.hasHit())
    {
        result.m_contactPoint = pointCollector.getHitContact();
        hkpRigidBody * body = hkGetRigidBody(pointCollector.getHit().m_rootCollidableB);
        result.m_body = body;
        result.m_shapeKey = pointCollector.getHit().m_shapeKeyB;
        return HK_SUCCESS;
    }
    else
    {
        result.m_body = HK_NULL;
        result.m_contactPoint.setPosition(to);
        result.m_contactPoint.setNormal(hkVector4::getZero());
        result.m_shapeKey = 0xffffffff;
        return HK_FAILURE;
    }
}

void hkpFirstPersonGun::calcVelocityToTarget(hkVector4 const & from, hkVector4 const & to,
    hkVector4 const & gravity, float speed, hkVector4 & velocity)
{
    hkVector4 delta;
    delta.setSub4(to, from);
    float distance = delta.length3();
    if (distance > FLT_EPSILON)
    {
        float flightTime = distance / speed;
        hkVector4 correction;
        correction.setMul4(-0.5f * flightTime, gravity);
        float length = correction.length3();
        if (length > speed)
        {
            correction.mul4(speed / length);
        }
        velocity.setAddMul4(correction, delta, speed / distance);
    }
    else
    {
        velocity = delta;
    }
}

void hkpFirstPersonGun::reset(hkpWorld * world)
{
    // The retail base callback only spills its arguments and returns.
}

hkpLinearCastInput::hkpLinearCastInput()
    : m_maxExtraPenetration(FLT_EPSILON), m_startPointTolerance(FLT_EPSILON)
{
}

void hkContactPoint::setPosition(hkVector4 const & value)
{
    m_position = value;
}

void hkContactPoint::setNormal(hkVector4 const & value)
{
    m_separatingNormal.setXYZ(value);
}

#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Query/Collector/PointCollector/hkpClosestCdPointCollector.inl"
hkContactPoint const & hkpClosestCdPointCollector::getHitContact() const
{
#line 39
    HK_ASSERT2(0x7368e429, hasHit(), "You cannot call getHit() if there is no hit");
    return m_hit.m_contact;
}
#undef __FILE_HAVOK__

hkContactPoint & hkContactPoint::operator=(hkContactPoint const & other)
{
    m_position = other.m_position;
    m_separatingNormal = other.m_separatingNormal;
    return *this;
}
