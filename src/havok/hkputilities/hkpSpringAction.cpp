/* ---------- headers */

#include "havok\hkputilities\hkpSpringAction.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkpdynamics/hkpMotion.h"
#include "havok/hkpdynamics/hkpRigidBody.h"

#define __FILE_HAVOK__ ".\\Actions\\Spring\\hkpSpringAction.cpp"

hkpSpringAction::hkpSpringAction(hkpRigidBody * bodyA, hkpRigidBody * bodyB, unsigned long userData)
    : hkpBinaryAction(bodyA, bodyB, userData),
      m_restLength(1.0f), m_strength(1000.0f), m_damping(0.1f),
      m_onCompression(true), m_onExtension(true)
{
}

void hkpSpringAction::setPositionsInWorldSpace(hkVector4 const & pivotA, hkVector4 const & pivotB)
{
    hkpRigidBody * rbA = static_cast<hkpRigidBody *>(m_entityA);
    hkpRigidBody * rbB = static_cast<hkpRigidBody *>(m_entityB);
#line 26
    HK_ASSERT2(0xf568efca, rbA && rbB, "Bodies not set in spring.");
    m_positionAinA.setTransformedInversePos(rbA->getTransform(), pivotA);
    m_positionBinB.setTransformedInversePos(rbB->getTransform(), pivotB);

    hkVector4 distance;
    distance.setSub4(pivotA, pivotB);
    m_restLength = distance.length3();
}

void hkpSpringAction::setPositionsInBodySpace(hkVector4 const & pivotA, hkVector4 const & pivotB)
{
    hkpRigidBody * rbA = static_cast<hkpRigidBody *>(m_entityA);
    hkpRigidBody * rbB = static_cast<hkpRigidBody *>(m_entityB);
#line 39
    HK_ASSERT2(0xf568efca, rbA && rbB, "Bodies not set in spring.");
    m_positionAinA = pivotA;
    m_positionBinB = pivotB;

    hkVector4 distance, posAWorld, posBWorld;
    posAWorld.setTransformedPos(rbA->getTransform(), pivotA);
    posBWorld.setTransformedPos(rbB->getTransform(), pivotB);
    distance.setSub4(posAWorld, posBWorld);
    m_restLength = distance.length3();
}

void hkpSpringAction::applyAction(hkStepInfo const & step)
{
    hkpRigidBody * ra = static_cast<hkpRigidBody *>(m_entityA);
    hkpRigidBody * rb = static_cast<hkpRigidBody *>(m_entityB);
#line 59
    HK_ASSERT2(0xf568efca, ra && rb, "Bodies not set in spring.");

    hkVector4 posA;
    posA.setTransformedPos(ra->getTransform(), m_positionAinA);
    hkVector4 posB;
    posB.setTransformedPos(rb->getTransform(), m_positionBinB);
    hkVector4 springDir;
    springDir.setSub4(posB, posA);
    float length = springDir.length3();
    if (length < 0.001f)
    {
        return;
    }
    springDir.mul4(1.0f / length);
    if (!m_onCompression && length < m_restLength)
    {
        return;
    }
    if (!m_onExtension && length > m_restLength)
    {
        return;
    }

    {
        hkVector4 velA;
        ra->getPointVelocity(posA, velA);
        hkVector4 velB;
        rb->getPointVelocity(posB, velB);
        hkVector4 relativeVelocity;
        relativeVelocity.setSub4(velB, velA);
        float relVel = relativeVelocity.dot3(springDir);
        float force = relVel * m_damping + (length - m_restLength) * m_strength;

        m_lastForce.setMul4(-force, springDir);
        rb->applyForce(step.m_deltaTime, m_lastForce, posB);
        m_lastForce.setMul4(force, springDir);
        ra->applyForce(step.m_deltaTime, m_lastForce, posA);
    }
}

hkpAction * hkpSpringAction::clone(hkArray<hkpEntity *> const & newEntities, hkArray<hkpPhantom *> const & newPhantoms) const
{
#line 109
    HK_ASSERT2(0xf568efca, newEntities.getSize() == 2, "Wrong clone parameters given to a spring action (needs 2 bodies).");
    if (newEntities.getSize() != 2)
    {
        return 0;
    }
#line 113
    HK_ASSERT2(0x58828b7c, newPhantoms.getSize() == 0, "Wrong clone parameters given to a spring action (needs 0 phantoms).");
    if (newPhantoms.getSize() != 0)
    {
        return 0;
    }

    hkpSpringAction * copy = new hkpSpringAction(static_cast<hkpRigidBody *>(newEntities[0]),
        static_cast<hkpRigidBody *>(newEntities[1]), m_userData);
    copy->m_positionAinA = m_positionAinA;
    copy->m_positionBinB = m_positionBinB;
    copy->m_restLength = m_restLength;
    copy->m_strength = m_strength;
    copy->m_damping = m_damping;
    copy->m_onCompression = m_onCompression;
    copy->m_onExtension = m_onExtension;
    return copy;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Entity/hkpRigidBody.inl"

void hkpRigidBody::applyForce(float deltaTime, hkVector4 const & force, hkVector4 const & p)
{
#line 197
    HK_ASSERT2(0x5817ffd7, force.isOk3(), "Force passed to hkpRigidBody::applyForce is invalid.");
    HK_ASSERT2(0x6f65e274, p.isOk3(), "Point passed to hkpRigidBody::applyForce is invalid.");
    activate();
    getRigidMotion()->applyForce(deltaTime, force, p);
}

void * hkpAction::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return object;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpSpringAction::hkpSpringAction(class hkpRigidBody *, class hkpRigidBody *, unsigned long);
// public: void hkpSpringAction::setPositionsInWorldSpace(class hkVector4const &, class hkVector4const &);
// public: void hkpSpringAction::setPositionsInBodySpace(class hkVector4const &, class hkVector4const &);
// public: virtual void hkpSpringAction::applyAction(class hkStepInfo const &);
// public: virtual class hkpAction * hkpSpringAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const;
// public: void hkpRigidBody::applyForce(float, class hkVector4const &, class hkVector4const &);
// public: static void * hkpAction::operator new(unsigned int);

//public: hkpSpringAction::hkpSpringAction(class hkpRigidBody *, class hkpRigidBody *, unsigned long)
//{
//    mangled_ppc("??0hkpSpringAction@@QAA@PAVhkpRigidBody@@0K@Z");
//};

//public: void hkpSpringAction::setPositionsInWorldSpace(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setPositionsInWorldSpace@hkpSpringAction@@QAAXABVhkVector4@@0@Z");
//};

//public: void hkpSpringAction::setPositionsInBodySpace(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setPositionsInBodySpace@hkpSpringAction@@QAAXABVhkVector4@@0@Z");
//};

//public: virtual void hkpSpringAction::applyAction(class hkStepInfo const &)
//{
//    mangled_ppc("?applyAction@hkpSpringAction@@UAAXABVhkStepInfo@@@Z");
//};

//public: virtual class hkpAction * hkpSpringAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const
//{
//    mangled_ppc("?clone@hkpSpringAction@@UBAPAVhkpAction@@ABV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@ABV?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkpRigidBody::applyForce(float, class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?applyForce@hkpRigidBody@@QAAXMABVhkVector4@@0@Z");
//};

//public: static void * hkpAction::operator new(unsigned int)
//{
//    mangled_ppc("??2hkpAction@@SAPAXI@Z");
//};

