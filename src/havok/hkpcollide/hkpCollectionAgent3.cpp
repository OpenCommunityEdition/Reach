#include "havok/hkpcollide/hkpCollectionAgent3.h"
#include "havok/hkpcollide/hkpCollectionCollectionAgent3.h"
#include "havok/hkpcollide/hkpListAgent3.h"
#include "havok/hkpcollide/hkpAgent1nMachine.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpListShapeClass.h"
#include "havok/hkbase/hkMonitorStream.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent3\\Collection3\\hkpCollectionAgent3.cpp"

void hkpCollectionAgent3::initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs)
{
    hkListAgent3::initAgentFunc(funcs);
    funcs.m_processFunc = process;
}

void hkpCollectionAgent3::registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::Agent3Funcs funcs;
    initAgentFunc(funcs);
    dispatcher->registerAgent3(funcs, HK_SHAPE_CONVEX, HK_SHAPE_COLLECTION);
}

void * hkpCollectionAgent3::process(hkpAgent3ProcessInput const & input, hkpAgentEntry * entry, void * agentData, hkVector4 * separatingNormal, hkpProcessCollisionOutput & output)
{
    HK_MONITOR_TIMER("TtColl3");
    hkpAgent3ProcessInput modifiedInput(input);

    // Wrap the convex shape in a single-child list for collection dispatch.
    hkpShape const * originalShapeA = input.m_bodyA->m_shape;
    int const listShapeSize = sizeof(hkpListShape);
    __declspec(align(16)) char buffer[listShapeSize];
    hkpListShape * list = new (buffer) hkpListShape(&originalShapeA, 1, hkpShapeContainer::REFERENCE_POLICY_IGNORE);

    hkpCollidable collidable(HK_NULL, static_cast<hkMotionState const *>(HK_NULL), 0);
    if (!input.m_bodyA->m_parent)
    {
        hkpCollidable const * root = static_cast<hkpCollidable const *>(input.m_bodyA.val());
        collidable.m_boundingVolumeData = root->m_boundingVolumeData;
    }
    hkpCdBody * newBodyA = new (&collidable) hkpCdBody(input.m_bodyA->m_parent, &input.m_bodyA->getTransform());
    newBodyA->setShape(list, HK_INVALID_SHAPE_KEY);
    // The third body pointer is the override for A in this collection dispatch.
    if (modifiedInput.m_bodyBInWorld)
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "!modifiedInput.m_overrideBodyA" << "\n";
        ostr << "This may be an incorrect assert. Just testing.";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xad893433, buf, __FILE_HAVOK__, 104))
        {
            __debugbreak();
        }
    }
    modifiedInput.m_bodyBInWorld = input.m_bodyA;
    modifiedInput.m_bodyA = newBodyA;
    void * agentEnd = hkpCollectionCollectionAgent3::process(modifiedInput, entry, agentData, separatingNormal, output);

    // The child is borrowed from the original body.
    list->m_childInfo.setSize(0);
    list->~hkpListShape();
    HK_MONITOR_TIMER("Et");
    return agentEnd;
}

hkpCollidable::hkpCollidable(hkpShape const * shape, hkMotionState const * motion, int type)
    : hkpCdBody(shape, motion), m_ownerOffset(0), m_broadPhaseHandle(type), m_allowedPenetrationDepth(-1.0f)
{
    m_broadPhaseHandle.setOwner(this);
    m_forceCollideOntoPpu = 0;
    m_shapeSizeOnSpu = 0;
    checkPerformance();
}

hkpCdBody::hkpCdBody(hkpShape const * shape, hkMotionState const * motion)
    : m_shape(shape), m_motion(motion), m_parent(HK_NULL)
{
    m_shapeKey = HK_INVALID_SHAPE_KEY;
}
