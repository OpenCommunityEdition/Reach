#include "havok/hkpcollide/hkpListAgent3.h"
#include "havok/hkpcollide/hkpAgent1nMachine.h"
#include "havok/hkpcollide/hkpAgentMachineUtil.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"
#include "havok/hkpcollide/hkpListShapeClass.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkUnionFind.h"

#define __FILE_HAVOK__ ".\\Agent3\\List3\\hkpListAgent3.cpp"

void hkListAgent3::initAgentFunc(hkpCollisionDispatcher::Agent3Funcs & funcs)
{
    funcs.m_createFunc = create;
    funcs.m_processFunc = process;
    funcs.m_sepNormalFunc = HK_NULL;
    funcs.m_cleanupFunc = HK_NULL;
    funcs.m_removePointFunc = HK_NULL;
    funcs.m_commitPotentialFunc = HK_NULL;
    funcs.m_createZombieFunc = HK_NULL;
    funcs.m_updateFilterFunc = updateFilter;
    funcs.m_calcStatisticsFunc = calcStatistics;
    funcs.m_invalidateTimFunc = invalidateTim;
    funcs.m_warpTimeFunc = warpTime;
    funcs.m_destroyFunc = destroy;
    funcs.m_isPredictive = true;
}

void hkListAgent3::registerAgent3(hkpCollisionDispatcher * dispatcher)
{
    hkpCollisionDispatcher::Agent3Funcs funcs;
    initAgentFunc(funcs);
    dispatcher->registerAgent3(funcs, HK_SHAPE_ALL, HK_SHAPE_LIST);
}

void * hkListAgent3::create(hkpAgent3Input const & input, hkpAgentEntry *, void * agentData)
{
    hkpShapeType const t = input.m_bodyB->getShape()->getType();
#line 65
    HK_ASSERT2(0xf031ed46, input.m_input->m_dispatcher->hasAlternateType(t, HK_SHAPE_BV_TREE) || input.m_input->m_dispatcher->hasAlternateType(t, HK_SHAPE_COLLECTION), "The bodyB's shape must implement the hkpShapeCollection or hkpBvTreeShape interface.");

    hkpAgent1nTrack * agent1nTrack = static_cast<hkpAgent1nTrack *>(agentData);
    new (agent1nTrack) hkpAgent1nTrack();
    hkAgent1nMachine_Create(agent1nTrack);
    return hkAddByteOffset(agentData, (sizeof(hkpAgent1nTrack) + 15) & ~15);
}

void hkListAgent3::destroy(hkpAgentEntry *, void * agentData, hkpContactMgr * mgr, hkpConstraintOwner & owner, hkpCollisionDispatcher * dispatcher)
{
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_Destroy(agent, dispatcher, mgr, owner);
}

void * hkListAgent3::process(hkpAgent3ProcessInput const & input, hkpAgentEntry *, void * agentData, hkVector4 *, hkpProcessCollisionOutput & output)
{
    HK_MONITOR_TIMER("TtList3");
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
#line 89
    HK_ASSERT(0xf031ed45, input.m_bodyB->getShape()->getType() == HK_SHAPE_LIST);
    hkpListShape const * listShape = static_cast<hkpListShape const *>(input.m_bodyB->getShape());
    int numChildren = listShape->m_childInfo.getSize();
    hkLocalBuffer<hkpShapeKey> enabledKeys(numChildren + 1, "ListAgent3");
    {
        int numKeys = 0;
        for (int i = 0; i < numChildren; ++i)
        {
            if (listShape->isChildEnabled(i))
            {
                enabledKeys[numKeys++] = i;
            }
        }
        enabledKeys[numKeys] = HK_INVALID_SHAPE_KEY;
        numChildren = numKeys;
    }
    hkAgent1nMachine_Process(agent, input, listShape, enabledKeys.begin(), output);
    HK_MONITOR_TIMER("Et");
    return hkAddByteOffset(agentData, (sizeof(hkpAgent1nTrack) + 15) & ~15);
}

void hkListAgent3::updateFilter(hkpAgentEntry *, void * agentData, hkpCdBody const & bodyA, hkpCdBody const & bodyB, hkpCollisionInput const & input, hkpContactMgr * mgr, hkpConstraintOwner & owner)
{
#line 158
    HK_ASSERT(0xf031ed45, input.m_dispatcher->hasAlternateType(bodyB.getShape()->getType(), HK_SHAPE_COLLECTION));
    hkpShapeContainer const * container = bodyB.getShape()->getContainer();
    hkpAgent1nMachine_VisitorInput filterInput;
    filterInput.m_bodyA = &bodyA;
    filterInput.m_bodyB = &bodyB;
    filterInput.m_input = &input;
    filterInput.m_contactMgr = mgr;
    filterInput.m_constraintOwner = &owner;
    filterInput.m_containerB = container;
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_UpdateShapeCollectionFilter(agent, filterInput);
}

void hkListAgent3::calcStatistics(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input, hkStatisticsCollector * collector)
{
    collector->pushDir("hkListAgent3");
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkpAgentMachineUtil::calc1nStatistics(*agent, input, collector);
    collector->popDir();
}

void hkListAgent3::invalidateTim(hkpAgentEntry *, void * agentData, hkpCollisionInput const & input)
{
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_InvalidateTim(agent, input);
}

void hkListAgent3::warpTime(hkpAgentEntry *, void * agentData, float oldTime, float newTime, hkpCollisionInput const & input)
{
    hkpAgent1nTrack * agent = static_cast<hkpAgent1nTrack *>(agentData);
    hkAgent1nMachine_WarpTime(agent, oldTime, newTime, input);
}
