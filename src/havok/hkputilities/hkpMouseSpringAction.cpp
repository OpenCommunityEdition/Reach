#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkputilities/hkpMouseSpringAction.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpClosestCdPointCollector.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpSphereShapeClass.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"

char hkpMouseSpringAction::s_name[] = "hkpMouseSpringAction";

hkpMouseSpringAction::hkpMouseSpringAction(hkpRigidBody * rigidBody)
    : hkpUnaryAction(rigidBody, 0)
    , m_springDamping(0.5f)
    , m_springElasticity(0.3f)
    , m_maxRelativeForce(250.0f)
    , m_objectDamping(0.95f)
{
    m_positionInRbLocal.setZero4();
    m_mousePositionInWorld.setZero4();
    m_shapeKey = 0xffffffff;
    m_name = s_name;
}

hkpMouseSpringAction::hkpMouseSpringAction(hkVector4 const & localPosition, hkVector4 const & mousePosition,
    float springDamping, float springElasticity, float objectDamping, hkpRigidBody * body,
    hkArray<ApplyCallback> const * callbacks)
    : hkpUnaryAction(body, 0)
    , m_positionInRbLocal(localPosition)
    , m_mousePositionInWorld(mousePosition)
    , m_springDamping(springDamping)
    , m_springElasticity(springElasticity)
    , m_objectDamping(objectDamping)
{
    m_maxRelativeForce = 250.0f;
    if (callbacks)
    {
        m_applyCallbacks = *callbacks;
    }

    hkpWorld * world = body->getWorld();
    m_shapeKey = 0xffffffff;
    if (world)
    {
        hkpSphereShape probeSphere(1.0f);
        hkTransform t(static_cast<hkRotation const &>(hkMatrix3::getIdentity()), mousePosition);
        hkpCollidable sphereCollidable(&probeSphere, &t, 0);
        hkpShapeType typeA = probeSphere.getType();
        hkpShapeType typeB = body->getCollidable()->getShape()->getType();
        hkpCollisionDispatcher::GetClosestPointsFunc getClosestPointsFunc =
            world->m_collisionDispatcher->getGetClosestPointsFunc(typeA, typeB);
        hkpCollisionInput input(*world->m_collisionInput);
        hkpClosestCdPointCollector collector;
        getClosestPointsFunc(sphereCollidable, *body->getCollidable(), input, collector);
        if (collector.hasHit())
        {
            m_shapeKey = collector.getHit().m_shapeKeyB;
        }
    }

    m_name = s_name;
}

void hkpMouseSpringAction::setMousePosition(hkVector4 const & position)
{
    if (!position.equals3(m_mousePositionInWorld, 0.001f))
    {
        hkpRigidBody * rb = getRigidBody();
        if (rb && rb->isAddedToWorld())
        {
            rb->activate();
        }
    }
    m_mousePositionInWorld = position;
}

void hkpMouseSpringAction::setMaxRelativeForce(float maxForce)
{
    m_maxRelativeForce = maxForce;
}

void hkpMouseSpringAction::applyAction(hkStepInfo const & step)
{
    hkpRigidBody * rbPtr = getRigidBody();
    hkVector4 const * pMouse = &m_mousePositionInWorld;
    hkVector4 posInWorld;
    posInWorld.setTransformedPos(rbPtr->getTransform(), m_positionInRbLocal);
    hkVector4 springDiff;
    springDiff.setSub4(posInWorld, *pMouse);

    hkpMotion * storedMotion = rbPtr->getStoredDynamicMotion() ? rbPtr->getStoredDynamicMotion() : rbPtr->getMotion();
    hkMatrix3 K;
    float oneOverMass = storedMotion->getMassInv();
    hkVector4 r;
    r.setSub4(posInWorld, rbPtr->getCenterOfMassInWorld());
    hkMatrix3 skewSymMat;
    skewSymMat.setCrossSkewSymmetric(r);
    hkMatrix3 inertiaInv;
    storedMotion->getInertiaInvWorld(inertiaInv);
    K.setDiagonal(oneOverMass, oneOverMass, oneOverMass);
    hkMatrix3 tmp1;
    tmp1.setMul(skewSymMat, inertiaInv);
    hkMatrix3 mat2;
    mat2.setMul(tmp1, skewSymMat);
    K.sub(mat2);
    hkResult invertResult = K.invert(1e-7f);
    if (invertResult != HK_SUCCESS)
    {
        return;
    }

    hkVector4 linearVelocity;
    hkVector4 angV;
    linearVelocity = rbPtr->getLinearVelocity();
    linearVelocity.mul4(m_objectDamping);
    rbPtr->setLinearVelocity(linearVelocity);
    angV = rbPtr->getAngularVelocity();
    angV.mul4(m_objectDamping);
    rbPtr->setAngularVelocity(angV);

    hkVector4 totalVel;
    hkVector4 rbPointVel;
    rbPtr->getPointVelocity(posInWorld, rbPointVel);
    totalVel.setMul4(m_springElasticity * step.m_invDeltaTime, springDiff);
    totalVel.addMul4(m_springDamping, rbPointVel);

    hkVector4 J;
    J.setMul3(K, totalVel);
    J.setNeg4(J);

    float len2 = J.lengthSquared3();
    float impulseLimit;
    float entityMass = storedMotion->getMass();
    impulseLimit = entityMass * step.m_deltaTime * m_maxRelativeForce;
    if (len2 > impulseLimit * impulseLimit)
    {
        float scale = impulseLimit * hkMath::sqrtInverse(len2);
        J.mul4(scale);
    }

    rbPtr->applyPointImpulse(J, posInWorld);

    for (int i = 0; i < m_applyCallbacks.getSize(); ++i)
    {
        m_applyCallbacks[i](this, step, J);
    }
}

void hkpMouseSpringAction::entityRemovedCallback(hkpEntity * entity)
{
    hkpUnaryAction::entityRemovedCallback(entity);
    m_entity = HK_NULL;
}

hkpAction * hkpMouseSpringAction::clone(hkArray<hkpEntity *> const & newEntities, hkArray<hkpPhantom *> const & newPhantoms) const
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Actions\\MouseSpring\\hkpMouseSpringAction.cpp"
#line 214
    HK_ASSERT2(0xf578efca, newEntities.getSize() == 1, "Wrong clone parameters given to a mousespring action (needs 1 body).");
    if (newEntities.getSize() != 1)
    {
        return HK_NULL;
    }
#line 218
    HK_ASSERT2(0x5b74e112, newPhantoms.getSize() == 0, "Wrong clone parameters given to a mousespring action (needs 0 phantoms).");
    if (newPhantoms.getSize() != 0)
    {
        return HK_NULL;
    }
#pragma pop_macro("__FILE_HAVOK__")

    hkpMouseSpringAction * action = new hkpMouseSpringAction(static_cast<hkpRigidBody *>(newEntities[0]));
    action->m_positionInRbLocal = m_positionInRbLocal;
    action->m_mousePositionInWorld = m_mousePositionInWorld;
    action->m_springDamping = m_springDamping;
    action->m_springElasticity = m_springElasticity;
    action->m_maxRelativeForce = m_maxRelativeForce;
    action->m_objectDamping = m_objectDamping;
    action->m_userData = m_userData;
    action->m_shapeKey = m_shapeKey;
    action->m_applyCallbacks = m_applyCallbacks;
    return action;
}
