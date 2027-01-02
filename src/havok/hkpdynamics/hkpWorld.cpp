/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkJobThreadPool.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkWin32Semaphore.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpMultithreadConfig.h"
#include "havok/hkpdynamics/hkpNullContactMgr.h"
#include "havok/hkpdynamics/hkpNullContactMgrFactory.h"
#include "havok/hkpdynamics/hkpWorldOperationQueue.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpWorldMemoryUtil.h"
#include "havok/hkpdynamics/hkpBroadPhaseBorder.h"
#include "havok/hkpdynamics/hkpBroadPhaseBorderListener.h"
#include "havok/hkpdynamics/hkpPhantomBroadPhaseListener.h"
#include "havok/hkpdynamics/hkpEntityEntityBroadPhaseListener.h"
#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkpdynamics/hkpMultithreadedSimulation.h"
#include "havok/hkpdynamics/hkpKdTreeWorldManager.h"
#include "havok/hkpdynamics/hkpDefaultWorldMemoryWatchDog.h"
#include "havok/hkpdynamics/hkpPhysicsSystem.h"
#include "havok/hkpdynamics/hkpAabbPhantom.h"
#include "havok/hkpdynamics/hkpEntityAabbUtil.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpRigidBodyCinfo.h"
#include "havok/hkpdynamics/hkpConstraintData.h"
#include "havok/hkpdynamics/hkpBreakableConstraintData.h"
#include "havok/hkpdynamics/hkpConstraintInstance.h"
#include "havok/hkpdynamics/hkpConstraintChainInstance.h"
#include "havok/hkpdynamics/hkpConstraintChainInstanceAction.h"
#include "havok/hkpdynamics/hkpDefaultWorldMaintenanceMgr.h"
#include "havok/hkpdynamics/hkpCpuFireJacobianSetupCallbackJob.h"
#include "havok/hkpdynamics/hkpAabbTreeWorldManager.h"
#include "havok/hkpdynamics/hkpCollisionCallbackUtil.h"
#include "havok/hkpdynamics/hkpWorldConstraintUtil.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpEntityCallbackUtil.h"
#include "havok/hkpdynamics/hkpSimpleConstraintContactMgr.h"
#include "havok/hkpdynamics/hkpReportContactMgr.h"
#include "havok/hkpdynamics/hkpActionClass.h"
#include "havok/hkpdynamics/hkpDynamicsJobQueueUtils.h"
#include "havok/hkpcollide/hkpCollisionQueryJobQueueUtils.h"
#include "havok/hkpcollide/hkpRayCastQueryJobQueueUtils.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpNullCollisionFilter.h"
#include "havok/hkpcollide/hkpDefaultConvexListFilter.h"
#include "havok/hkpcollide/hkpNullAgent.h"
#include "havok/hkpcollide/hkpWeldingUtility.h"
#include "havok/hkpconstraintsolver/hkpChainBuildJacobian.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpWorldRayCaster.h"
#include "havok/hkpcollide/hkpSimpleWorldRayCaster.h"
#include "havok/hkpcollide/hkpWorldLinearCaster.h"
#include "havok/hkpcollide/hkpCdPointCollector.h"
#include "havok/hkpcollide/hkpClosestCdPointCollector.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

#ifdef __FILE_HAVOK__
#undef __FILE_HAVOK__
#endif
#define __FILE_HAVOK__ ".\\World\\hkpWorld.cpp"

template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}

extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);

hkBool hkpWorld::m_forceMultithreadedSimulation = false;

/* ---------- Wave B: helper classes & constructors */

hkpMultithreadConfig::hkpMultithreadConfig()
    : m_maxNumConstraintsSolvedSingleThreaded(70)
{
}

void * hkpNullContactMgrFactory::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkpNullContactMgrFactory * obj = static_cast<hkpNullContactMgrFactory *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)));
    obj->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return obj;
}

void hkpNullContactMgrFactory::operator delete(void * p)
{
    hkpNullContactMgrFactory * obj = static_cast<hkpNullContactMgrFactory *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, obj->m_memSizeAndFlags);
}

hkpNullContactMgrFactory::hkpNullContactMgrFactory()
{
}

void hkpContactMgrFactory::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    collector->pushDir("hkpContactMgrFactory");
    collector->popDir();
}

hkpContactMgr * hkpNullContactMgrFactory::createContactMgr(hkpCollidable const &, hkpCollidable const &, hkpCollisionInput const &)
{
    return &m_contactMgr;
}

hkpNullContactMgr::hkpNullContactMgr()
    : hkpContactMgr(static_cast<hkpContactMgr::Type>(3))
{
}

unsigned short hkpNullContactMgr::addContactPointImpl(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &,
    hkpProcessCollisionOutput &, hkpGskCache const *, hkContactPoint &)
{
    return 0;
}

hkResult hkpNullContactMgr::reserveContactPointsImpl(int)
{
    return HK_SUCCESS;
}

void hkpNullContactMgr::removeContactPointImpl(unsigned short, hkpConstraintOwner &)
{
}

void hkpNullContactMgr::processContactImpl(hkpCollidable const &, hkpCollidable const &, hkpProcessCollisionInput const &,
    hkpProcessCollisionData &)
{
}

hkpContactMgr::ToiAccept hkpNullContactMgr::addToiImpl(hkpCdBody const &, hkpCdBody const &, hkpProcessCollisionInput const &,
    hkpProcessCollisionOutput &, float, hkContactPoint &, hkpGskCache const *,
    float &, hkpContactPointProperties &)
{
    return TOI_ACCEPT;
}

void hkpNullContactMgr::removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &)
{
}

void hkpNullContactMgr::cleanup()
{
}

/* ---------- hkWorldOperation ctors */

hkWorldOperation::UpdateFilterOnWorld::UpdateFilterOnWorld() : BaseOperation(UPDATE_FILTER_ON_WORLD) {}
hkWorldOperation::UpdateFilterOnPhantom::UpdateFilterOnPhantom() : BaseOperation(UPDATE_FILTER_ON_PHANTOM) {}
hkWorldOperation::UpdateFilterOnEntityPair::UpdateFilterOnEntityPair() : BaseOperation(UPDATE_FILTER_ON_ENTITY_PAIR) {}
hkWorldOperation::UpdateFilterOnEntity::UpdateFilterOnEntity() : BaseOperation(UPDATE_FILTER_ON_ENTITY) {}
hkWorldOperation::ReintegrateAndRecollideEntityBatch::ReintegrateAndRecollideEntityBatch() : BaseOperation(REINTEGRATE_AND_RECOLLIDE_ENTITY_BATCH) {}
hkWorldOperation::AddEntity::AddEntity() : BaseOperation(ADD_ENTITY) {}
hkWorldOperation::AddEntityBatch::AddEntityBatch() : BaseOperation(ADD_ENTITY_BATCH) {}
hkWorldOperation::RemoveEntity::RemoveEntity() : BaseOperation(REMOVE_ENTITY) {}
hkWorldOperation::RemoveEntityBatch::RemoveEntityBatch() : BaseOperation(REMOVE_ENTITY_BATCH) {}
hkWorldOperation::ActivateRegion::ActivateRegion() : BaseOperation(ACTIVATE_REGION) {}
hkWorldOperation::AddConstraint::AddConstraint() : BaseOperation(ADD_CONSTRAINT) {}
hkWorldOperation::RemoveConstraint::RemoveConstraint() : BaseOperation(REMOVE_CONSTRAINT) {}
hkWorldOperation::AddAction::AddAction() : BaseOperation(ADD_ACTION) {}
hkWorldOperation::RemoveAction::RemoveAction() : BaseOperation(REMOVE_ACTION) {}
hkWorldOperation::AddPhantom::AddPhantom() : BaseOperation(ADD_PHANTOM) {}
hkWorldOperation::AddPhantomBatch::AddPhantomBatch() : BaseOperation(ADD_PHANTOM_BATCH) {}
hkWorldOperation::RemovePhantom::RemovePhantom() : BaseOperation(REMOVE_PHANTOM) {}
hkWorldOperation::RemovePhantomBatch::RemovePhantomBatch() : BaseOperation(REMOVE_PHANTOM_BATCH) {}
hkWorldOperation::UserCallbackOperation::UserCallbackOperation() : BaseOperation(USER_CALLBACK) {}

/* ---------- hkpWorld simple & listener methods */

void hkpWorld::operator delete(void * p)
{
    hkpWorld * obj = static_cast<hkpWorld *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, obj->m_memSizeAndFlags);
}

void hkpWorld::setGravity(hkVector4 const & gravity)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    m_gravity = gravity;
}

void hkpWorld::addActionListener(hkpActionListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2117
    HK_ASSERT2(0x7d1e9387, m_actionListeners.indexOf(worldListener) < 0, "You tried to add a world action listener twice");
    m_actionListeners.pushBack(worldListener);
}

void hkpWorld::removeActionListener(hkpActionListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_actionListeners.indexOf(worldListener);
#line 2126
    HK_ASSERT2(0x52e10e50, i >= 0, "You tried to remove a world action listener, which was never added");
    m_actionListeners[i] = HK_NULL;
}

void hkpWorld::addConstraintListener(hkpConstraintListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2134
    HK_ASSERT2(0x1a5b73b6, m_constraintListeners.indexOf( worldListener ) < 0, "You tried to add a world constraint listener twice");
    m_constraintListeners.pushBack(worldListener);
}

void hkpWorld::removeConstraintListener(hkpConstraintListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_constraintListeners.indexOf(worldListener);
#line 2143
    HK_ASSERT2(0x14e7d731, i >= 0, "You tried to remove a world constraint listener, which was never added");
    m_constraintListeners[i] = HK_NULL;
}

void hkpWorld::addEntityListener(hkpEntityListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2150
    HK_ASSERT2(0x41fecf63, m_entityListeners.indexOf(worldListener) < 0, "You tried to add a world entity listener twice");
    m_entityListeners.pushBack(worldListener);
}

void hkpWorld::removeEntityListener(hkpEntityListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_entityListeners.indexOf(worldListener);
#line 2158
    HK_ASSERT2(0x7e5dcf64, i >= 0, "You tried to remove a world entity listener, which was never added");
    m_entityListeners[i] = HK_NULL;
}

void hkpWorld::addPhantomListener(hkpPhantomListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2165
    HK_ASSERT2(0x4aa03aaf, m_phantomListeners.indexOf(worldListener) < 0, "You tried to add a world entity listener twice");
    m_phantomListeners.pushBack(worldListener);
}

void hkpWorld::removePhantomListener(hkpPhantomListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_phantomListeners.indexOf(worldListener);
#line 2173
    HK_ASSERT2(0x25ce777c, i >= 0, "You tried to remove a hkpPhantomListener, which was never added");
    m_phantomListeners[i] = HK_NULL;
}

void hkpWorld::addIslandActivationListener(hkpIslandActivationListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2180
    HK_ASSERT2(0x1a14bf93, m_islandActivationListeners.indexOf(worldListener) < 0, "You tried to add a world activation listener twice");
    m_islandActivationListeners.pushBack(worldListener);
}

void hkpWorld::removeIslandActivationListener(hkpIslandActivationListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_islandActivationListeners.indexOf(worldListener);
#line 2188
    HK_ASSERT2(0x137408f4, i >= 0, "You tried to remove a world activation listener, which was never added");
    m_islandActivationListeners[i] = HK_NULL;
}

void hkpWorld::addWorldPostCollideListener(hkpWorldPostCollideListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2195
    HK_ASSERT2(0x63a352b1, m_worldPostCollideListeners.indexOf(worldListener) < 0, "You tried to add a world post detection listener twice");
    m_worldPostCollideListeners.pushBack(worldListener);
}

void hkpWorld::removeWorldPostCollideListener(hkpWorldPostCollideListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_worldPostCollideListeners.indexOf(worldListener);
#line 2203
    HK_ASSERT2(0x67c333b0, i >= 0, "You tried to remove a world post detection listener, which was never added");
    m_worldPostCollideListeners[i] = HK_NULL;
}

void hkpWorld::addWorldPostSimulationListener(hkpWorldPostSimulationListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2211
    HK_ASSERT2(0x619dae7f, m_worldPostSimulationListeners.indexOf(worldListener) < 0, "You tried to add a world post simulation listener twice");
    m_worldPostSimulationListeners.pushBack(worldListener);
}

void hkpWorld::removeWorldPostSimulationListener(hkpWorldPostSimulationListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_worldPostSimulationListeners.indexOf(worldListener);
#line 2219
    HK_ASSERT2(0x5eb3cb29, i >= 0, "You tried to remove a world post simulation listener, which was never added");
    m_worldPostSimulationListeners[i] = HK_NULL;
}

void hkpWorld::addWorldPostIntegrateListener(hkpWorldPostIntegrateListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2226
    HK_ASSERT2(0x619dae7f, m_worldPostIntegrateListeners.indexOf(worldListener) < 0, "You tried to add a world post simulation listener twice");
    m_worldPostIntegrateListeners.pushBack(worldListener);
}

void hkpWorld::removeWorldPostIntegrateListener(hkpWorldPostIntegrateListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_worldPostIntegrateListeners.indexOf(worldListener);
#line 2234
    HK_ASSERT2(0x5eb3cb29, i >= 0, "You tried to remove a world post simulation listener, which was never added");
    m_worldPostIntegrateListeners[i] = HK_NULL;
}

void hkpWorld::addIslandPostCollideListener(hkpIslandPostCollideListener * islandListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2242
    HK_ASSERT2(0x5c983e76, m_islandPostCollideListeners.indexOf(islandListener) < 0, "You tried to add a island post detection listener twice");
    m_islandPostCollideListeners.pushBack(islandListener);
}

void hkpWorld::removeIslandPostCollideListener(hkpIslandPostCollideListener * islandListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_islandPostCollideListeners.indexOf(islandListener);
#line 2250
    HK_ASSERT2(0x60701a8c, i >= 0, "You tried to remove a island post detection listener, which was never added");
    m_islandPostCollideListeners[i] = HK_NULL;
}

void hkpWorld::addIslandPostIntegrateListener(hkpIslandPostIntegrateListener * islandListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2258
    HK_ASSERT2(0x4654251a, m_islandPostIntegrateListeners.indexOf(islandListener) < 0, "You tried to add a island post simulation listener twice");
    m_islandPostIntegrateListeners.pushBack(islandListener);
}

void hkpWorld::removeIslandPostIntegrateListener(hkpIslandPostIntegrateListener * islandListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_islandPostIntegrateListeners.indexOf(islandListener);
#line 2266
    HK_ASSERT2(0x143fdef2, i >= 0, "You tried to remove a island post simulation listener, which was never added");
    m_islandPostIntegrateListeners[i] = HK_NULL;
}

void hkpWorld::addContactListener(hkpContactListener * collisionListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2274
    HK_ASSERT2(0x1debcc37, m_contactListeners.indexOf(collisionListener) < 0, "You tried to add a world collision listener twice");
    m_contactListeners.pushBack(collisionListener);
}

void hkpWorld::removeContactListener(hkpContactListener * collisionListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_contactListeners.indexOf(collisionListener);
#line 2283
    HK_ASSERT2(0x6c3fe017, i >= 0, "You tried to remove a world collision listener, which was never added");
    m_contactListeners[i] = HK_NULL;
}

void hkpWorld::addWorldDeletionListener(hkpWorldDeletionListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2291
    HK_ASSERT2(0x2ad1617f, m_worldDeletionListeners.indexOf( worldListener ) < 0, "You tried to add a world deletion listener twice");
    m_worldDeletionListeners.pushBack(worldListener);
}

void hkpWorld::removeWorldDeletionListener(hkpWorldDeletionListener * worldListener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_worldDeletionListeners.indexOf(worldListener);
#line 2299
    HK_ASSERT2(0x12f005e2, i >= 0, "You tried to remove a world deletion listener, which was never added");
    m_worldDeletionListeners[i] = HK_NULL;
}

void hkpWorld::addContactImpulseLimitBreachedListener(hkpContactImpulseLimitBreachedListener * listener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 2306
    HK_ASSERT2(0x2ad1617f, m_contactImpulseLimitBreachedListeners.indexOf( listener ) < 0, "You tried to add a hkpContactImpulseLimitBreachedListener twice");
    m_contactImpulseLimitBreachedListeners.pushBack(listener);
}

void hkpWorld::removeContactImpulseLimitBreachedListener(hkpContactImpulseLimitBreachedListener * listener)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    int i = m_contactImpulseLimitBreachedListeners.indexOf(listener);
#line 2314
    HK_ASSERT2(0x12f005e2, i >= 0, "You tried to remove a hkpContactImpulseLimitBreachedListener, which was never added");
    m_contactImpulseLimitBreachedListeners[i] = HK_NULL;
}

/* ---------- simulation wrappers */

float hkpWorld::getCurrentTime() const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    return m_simulation->getCurrentTime();
}

float hkpWorld::getCurrentPsiTime() const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    return m_simulation->getCurrentPsiTime();
}

hkpStepResult hkpWorld::stepDeltaTime(float physicsDeltaTime)
{
    lock();
    hkpWorldMemoryUtil::watchHeapMemory(this);
    hkpStepResult res = m_simulation->stepDeltaTime(physicsDeltaTime);
    if (m_kdTreeManager)
    {
        if (m_autoUpdateTree)
        {
            updateKdTree(HK_NULL, HK_NULL);
        }
        else
        {
            markTreeDirty();
        }
    }
    unlock();
    return res;
}

hkpStepResult hkpWorld::integrate(float physicsDeltaTime)
{
    lock();
    hkpStepResult res = m_simulation->integrate(physicsDeltaTime);
    unlock();
    return res;
}

hkpStepResult hkpWorld::collide()
{
    lock();
    hkpStepResult res = m_simulation->collide();
    unlock();
    return res;
}

hkpStepResult hkpWorld::advanceTime()
{
    lock();
    hkpStepResult res = m_simulation->advanceTime();
    unlock();
    return res;
}

void hkpWorld::setFrameTimeMarker(float frameDeltaTime)
{
    m_simulation->setFrameTimeMarker(frameDeltaTime);
}

bool hkpWorld::isSimulationAtMarker() const
{
    return m_simulation->isSimulationAtMarker();
}

bool hkpWorld::isSimulationAtPsi() const
{
    return m_simulation->isSimulationAtPsi();
}

static hkJobQueue::JobFunc s_dynamicsProcessJobFuncs[17];

void hkpWorld::registerWithJobQueue(hkJobQueue * jobQueue)
{
    hkJobQueue::hkJobHandlerFuncs jobFuncs;
    jobFuncs.m_popJobFunc = hkpJobQueueUtils::popDynamicsJob;
    jobFuncs.m_finishJobFunc = hkpJobQueueUtils::finishDynamicsJob;
    jobFuncs.initProcessJobFuncs(s_dynamicsProcessJobFuncs, 17);
    for (unsigned char i = 0; i < 17; ++i)
    {
        jobFuncs.registerProcessJobFunc(i, hkpMultiThreadedSimulation::processNextJob);
    }
    if (jobQueue->m_hwSetup.m_numCpuThreads < 2)
    {
        jobQueue->m_hwSetup.m_numCpuThreads = 2;
    }
    jobQueue->registerJobWithCpuThread(HK_JOB_TYPE_DYNAMICS, 12, 1);
    jobQueue->registerJobHandler(HK_JOB_TYPE_DYNAMICS, jobFuncs);
    jobQueue->registerJobHandler(HK_JOB_TYPE_COLLIDE, jobFuncs);
    hkpCollisionQueryJobQueueUtils::registerWithJobQueue(jobQueue);
    hkpRayCastQueryJobQueueUtils::registerWithJobQueue(jobQueue);
}

hkpStepResult hkpWorld::stepMultithreaded(hkJobQueue * jobQueue, hkJobThreadPool * threadPool, float physicsDeltaTime)
{
    hkpStepResult res = initMtStep(jobQueue, physicsDeltaTime);
    if (res != HK_STEP_RESULT_SUCCESS)
    {
        return res;
    }
    threadPool->processAllJobs(jobQueue, HK_JOB_TYPE_ALL);
    jobQueue->processAllJobs();
    threadPool->waitForCompletion();
    res = finishMtStep(jobQueue, threadPool);
    return res;
}

hkpStepResult hkpWorld::initMtStep(hkJobQueue * jobQueue, float physicsDeltaTime)
{
#line 2476
    HK_ASSERT2(0x1298af35, m_simulationType == hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED, "You cannot call this function on the world if you are not using a multithreaded simulation.");
    if (m_memoryWatchDog)
    {
        lock();
        hkpWorldMemoryUtil::watchHeapMemory(this);
        unlock();
    }
    return static_cast<hkpMultiThreadedSimulation *>(m_simulation)->stepBeginSt(jobQueue, physicsDeltaTime);
}

hkpStepResult hkpWorld::finishMtStep(hkJobQueue * jobQueue, hkJobThreadPool * threadPool)
{
#line 2496
    HK_ASSERT2(0x1298af35, m_simulationType == hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED, "You cannot call this function on the world if you are not using a multithreaded simulation.");
    hkpStepResult res = static_cast<hkpMultiThreadedSimulation *>(m_simulation)->finishMtStep(jobQueue, threadPool);
    if (res != HK_STEP_RESULT_SUCCESS)
    {
        return res;
    }
    if (m_kdTreeManager)
    {
        markForRead();
        if (m_autoUpdateTree)
        {
            updateKdTree(jobQueue, threadPool);
        }
        else
        {
            markTreeDirty();
        }
        unmarkForRead();
    }
    return HK_STEP_RESULT_SUCCESS;
}

void hkpWorld::getMultithreadConfig(hkpMultithreadConfig & config)
{
#line 2522
    HK_ASSERT2(0x192fa846, m_simulationType == hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED, "This function can only be called for a multithreaded simulation");
    static_cast<hkpMultiThreadedSimulation *>(m_simulation)->getMultithreadConfig(config);
}

void hkpWorld::setMultithreadConfig(hkpMultithreadConfig const & config, hkJobQueue * jobQueue)
{
#line 2528
    HK_ASSERT2(0x192fa846, m_simulationType == hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED, "This function can only be called for a multithreaded simulation");
    static_cast<hkpMultiThreadedSimulation *>(m_simulation)->setMultithreadConfig(config, jobQueue);
}

void hkpWorld::setCompressedMeshShapeOnSpu(hkJobQueue *, hkBool enable)
{
    m_compressedMeshShapeOnSpu = enable;
}

void hkpWorld::checkDeterminismOfIslandBroadPhase(hkpSimulationIsland const *)
{
}

void hkpWorld::checkDeterminism()
{
}

hkWorldMemoryAvailableWatchDog * hkpWorld::getMemoryWatchDog() const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    return m_memoryWatchDog;
}

void hkpWorld::setMemoryWatchDog(hkWorldMemoryAvailableWatchDog * watchDog)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    m_memoryWatchDog = watchDog;
}

void hkpWorld::setBroadPhaseBorder(hkpBroadPhaseBorder * bpb)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    if (m_broadPhaseBorder)
    {
        m_broadPhaseBorder->deactivate();
        m_broadPhaseBorder->removeReference();
    }
    m_broadPhaseBorder = bpb;
    if (bpb)
    {
        bpb->addReference();
    }
}

hkpBroadPhaseBorder * hkpWorld::getBroadPhaseBorder() const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    return m_broadPhaseBorder;
}

hkpBroadPhase const * hkpWorld::getBroadPhase() const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    return m_broadPhase;
}

void hkpWorld::queueOperation(hkWorldOperation::BaseOperation const & operation)
{
    m_pendingOperations->queueOperation(operation);
}

void hkpWorld::addBodyOperation(hkpRigidBody * body, hkpBodyOperation * operation, int priority, int executionState)
{
    m_pendingOperations->queueBodyOperation(reinterpret_cast<hkpEntity *>(body), operation, priority, static_cast<hkpBodyOperation::ExecutionState>(executionState));
}

hkWorldOperation::UserCallback * hkpWorld::queueCallback(hkWorldOperation::UserCallback * callback, hkUlong userData)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::UserCallbackOperation op;
        op.m_userCallback = callback;
        op.m_userData = userData;
        queueOperation(op);
        return callback;
    }
    callback->worldOperationUserCallback(userData);
    return callback;
}

void hkpWorld::internal_executePendingOperations()
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    m_pendingOperationsCount = 0;
    m_pendingOperations->executeAllPending();
}

void hkpWorld::internal_executePendingBodyOperations()
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    m_pendingBodyOperationsCount = 0;
    m_pendingOperations->executeAllPendingBodyOperations();
}

void hkpWorld::lock()
{
    hkReferencedObject::lockAll();
    markForWrite();
    ++m_isLocked;
}

void hkpWorld::unlock()
{
    --m_isLocked;
    unmarkForWrite();
    hkReferencedObject::unlockAll();
}

void hkpWorld::lockReadOnly()
{
    markForRead();
}

void hkpWorld::unlockReadOnly()
{
    unmarkForRead();
}

void hkpWorld::markTreeDirty()
{
    if (m_kdTreeManager)
    {
        m_kdTreeManager->setUpToDate(false);
    }
}

void hkpWorld::updateKdTree(hkJobQueue * jobQueue, hkJobThreadPool * threadPool)
{
    m_kdTreeManager->updateFromWorld(jobQueue, threadPool);
}

void hkpWorld::setMultithreadedAccessChecking(MtAccessChecking accessChecking)
{
    if (accessChecking == MT_ACCESS_CHECKING_ENABLED)
    {
        m_multiThreadCheck.enableChecks();
        m_broadPhase->getMultiThreadCheck().enableChecks();
    }
    else
    {
        m_multiThreadCheck.disableChecks();
        m_broadPhase->getMultiThreadCheck().disableChecks();
    }
}

hkpWorld::MtAccessChecking hkpWorld::getMultithreadedAccessChecking() const
{
#line 4284
    HK_ASSERT2(0xad906241, m_multiThreadCheck.isCheckingEnabled() == m_broadPhase->getMultiThreadCheck().isCheckingEnabled(), "hkpWorld's and hkpBroadPhase's m_multiThreadedChecks enable/disable state is not the same.");
    if (m_multiThreadCheck.isCheckingEnabled())
    {
        return MT_ACCESS_CHECKING_ENABLED;
    }
    else
    {
        return MT_ACCESS_CHECKING_DISABLED;
    }
}

void hkpWorld::markForRead() const
{
    const_cast<hkMultiThreadCheck &>(m_multiThreadCheck).markForRead(hkMultiThreadCheck::RECURSIVE);
    m_broadPhase->markForRead();
}

void hkpWorld::markForWrite()
{
    m_multiThreadCheck.markForWrite();
    m_broadPhase->markForWrite();
}

void hkpWorld::unmarkForRead() const
{
    const_cast<hkMultiThreadCheck &>(m_multiThreadCheck).unmarkForRead();
    m_broadPhase->unmarkForRead();
}

void hkpWorld::unmarkForWrite()
{
    m_broadPhase->unmarkForWrite();
    m_multiThreadCheck.unmarkForWrite();
}

void hkpWorld::allowCriticalOperations(hkBool allow)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    do
    {
        if (!(m_criticalOperationsAllowed ^ allow))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "m_criticalOperationsAllowed ^ allow" << "\n";
            ostr << "Internal Error: disabled/enabled critical operations multiple times...";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xad000201), buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/hkpWorld.inl", 202))
            {
                __debugbreak();
            }
        }
    } while (0);
    m_criticalOperationsAllowed = allow;
}

int hkpWorld::areCriticalOperationsLockedForPhantoms() const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    do
    {
        if (!m_criticalOperationsAllowed)
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "m_criticalOperationsAllowed" << "\n";
            ostr << "Warning: areCriticalOperationsLocked() queried while critical operations are disalloed (... and this query is (very probably) only performed when executing critical operations)";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xad000200), buf, "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/hkpWorld.inl", 157))
            {
                __debugbreak();
            }
        }
    } while (0);
    if (!(m_criticalOperationsLockCount + m_criticalOperationsLockCountForPhantoms >= 0))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x31a7f4ac, "m_criticalOperationsLockCount + m_criticalOperationsLockCountForPhantoms >= 0", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/hkpWorld.inl", 158))
        {
            __debugbreak();
        }
    }
    return m_criticalOperationsLockCount + m_criticalOperationsLockCountForPhantoms;
}

/* ---------- Wave C Batch 2A+2B */

hkpWorld::hkpWorld(hkFinishLoadedObjectFlag flag)
    : m_phantoms(flag)
{
}

void hkpWorld::checkAccessGetActiveSimulationIslands() const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    if (!const_cast<hkMultiThreadCheck &>(m_multiThreadCheck).isMarkedForWrite() &&
        !const_cast<hkMultiThreadCheck &>(m_multiThreadCheck).isMarkedForReadRecursive())
    {
#line 3599
        HK_ASSERT(0xf0232344, m_simulationType == hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED);
    }
}

bool hkpWorld::checkUnmarked()
{
    if (m_multiThreadCheck.isCheckingEnabled())
    {
        if (m_multiThreadCheck.isMarkedForWrite() || m_multiThreadCheck.isMarkedForReadRecursive())
        {
#line 4191
            HK_ASSERT2(0xf032e323, false, "You cannot have a lock on the world now");
        }
    }
    return true;
}

void hkpWorld::lockIslandForConstraintUpdate(hkpSimulationIsland * island)
{
    if (!m_modifyConstraintCriticalSection)
    {
        return;
    }
    if (!m_multiThreadCheck.isMarkedForWrite())
    {
#line 4208
        HK_ASSERT2(0xf02134ed, island->m_allowIslandLocking, "You can only call this function during collision callbacks or when the world is locked");
    }
    m_modifyConstraintCriticalSection->enter();
    island->markForWrite();
    m_fixedIsland->markForWrite();
}

void hkpWorld::lockForIslandSplit(hkpSimulationIsland * island)
{
    if (!m_modifyConstraintCriticalSection)
    {
        return;
    }
    m_modifyConstraintCriticalSection->enter();
    island->markForWrite();
    m_fixedIsland->markForWrite();
}

void hkpWorld::unlockIslandForConstraintUpdate(hkpSimulationIsland * island)
{
    if (!m_modifyConstraintCriticalSection)
    {
        return;
    }
    if (!m_multiThreadCheck.isMarkedForWrite())
    {
#line 4236
        HK_ASSERT2(0xf02134fd, island->m_allowIslandLocking, "You can only call this function during collision callbacks or when the world is locked");
    }
    island->unmarkForWrite();
    m_fixedIsland->unmarkForWrite();
    m_modifyConstraintCriticalSection->leave();
}

void hkpWorld::unlockForIslandSplit(hkpSimulationIsland * island)
{
    if (!m_modifyConstraintCriticalSection)
    {
        return;
    }
    island->unmarkForWrite();
    m_fixedIsland->unmarkForWrite();
    m_modifyConstraintCriticalSection->leave();
}

void hkpWorld::findInitialContactPoints(hkpEntity ** entities, int numEntities)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    m_simulation->assertThereIsNoCollisionInformationForEntities(entities, numEntities, this);
    hkStepInfo stepInfo(m_simulation->getCurrentPsiTime(), m_simulation->getCurrentPsiTime());
    m_simulation->collideEntitiesDiscrete(entities, numEntities, this, stepInfo, hkpSimulation::FIND_CONTACTS_EXTRA);
}

void hkpWorld::findInitialContactPointsOfAllEntities()
{
    hkArray<hkpSimulationIsland *> const & activeIslands = getActiveSimulationIslands();
    for (int i = 0; i < activeIslands.getSize(); ++i)
    {
        findInitialContactPoints(activeIslands[i]->m_entities.begin(), activeIslands[i]->m_entities.getSize());
    }
    for (int i = 0; i < m_inactiveSimulationIslands.getSize(); ++i)
    {
        findInitialContactPoints(m_inactiveSimulationIslands[i]->m_entities.begin(), m_inactiveSimulationIslands[i]->m_entities.getSize());
    }
}

void hkpWorld::getMemUsageForIntegration(MemUsageInfo & memInfo)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    memInfo.m_maxRuntimeBlockSize = 0;
    memInfo.m_sumRuntimeBlockSizes = 0;
    memInfo.m_largestIsland = HK_NULL;
    hkArray<hkpSimulationIsland *> const & activeIslands = getActiveSimulationIslands();
    for (int i = activeIslands.getSize() - 1; i >= 0; --i)
    {
        hkpSimulationIsland * activeIsland = activeIslands[i];
#line 4144
        HK_ASSERT(0x367e587f, activeIsland->m_storageIndex == i);
        int memSize = activeIsland->getMemUsageForIntegration();
        memInfo.m_sumRuntimeBlockSizes += memSize;
        if (memSize > memInfo.m_maxRuntimeBlockSize)
        {
            memInfo.m_maxRuntimeBlockSize = memSize;
            memInfo.m_largestIsland = activeIsland;
        }
    }
}

hkBool enumerateAllInactiveEntitiesInWorld(hkpWorld const * world, hkpPhysicsSystem * sys)
{
    hkBool found = false;
    hkpSimulationIsland * const * island;
    if (world->getFixedIsland() != HK_NULL)
    {
        hkArray<hkpEntity *> const & entities = world->getFixedIsland()->getEntities();
        for (int i = 0; i < entities.getSize(); ++i)
        {
            if (i == 0 && entities[i]->getCollidable()->getShape() == HK_NULL)
            {
                continue;
            }
            sys->addRigidBody(reinterpret_cast<hkpRigidBody *>(entities[i]));
        }
        found = entities.getSize() > 0;
    }
    hkArray<hkpSimulationIsland *> const & inactiveIslands = world->getInactiveSimulationIslands();
    for (island = inactiveIslands.begin(); island != inactiveIslands.end(); ++island)
    {
        hkArray<hkpEntity *> const & entities = (*island)->getEntities();
        for (int i = 0; i < entities.getSize(); ++i)
        {
            sys->addRigidBody(reinterpret_cast<hkpRigidBody *>(entities[i]));
        }
    }
    return inactiveIslands.getSize() > 0 || found;
}

hkBool enumerateAllActiveEntitiesInWorld(hkpWorld const * world, hkpPhysicsSystem * sys)
{
    hkArray<hkpSimulationIsland *> const & active = world->getActiveSimulationIslands();
    for (hkpSimulationIsland * const * it = active.begin(); it != active.end(); ++it)
    {
        hkArray<hkpEntity *> const & entities = (*it)->getEntities();
        for (int i = 0; i < entities.getSize(); ++i)
        {
            sys->addRigidBody(reinterpret_cast<hkpRigidBody *>(entities[i]));
        }
    }
    return active.getSize() > 0;
}

void enumerateAllEntitiesInWorld(hkpWorld const * world, hkpPhysicsSystem * sys)
{
    enumerateAllInactiveEntitiesInWorld(world, sys);
    sys->setActive(enumerateAllActiveEntitiesInWorld(world, sys));
}

void enumerateAllConstraintsInIsland(hkpSimulationIsland * island, hkpPhysicsSystem * sys)
{
    for (int i = 0; i < island->getEntities().getSize(); ++i)
    {
        hkpEntity * entity = island->getEntities()[i];
        hkSmallArray<hkConstraintInternal> const & masters = entity->getConstraintMasters();
        for (int j = 0; j < masters.getSize(); ++j)
        {
            hkConstraintInternal const & ci = masters[j];
            hkpConstraintAtom * atom = hkpWorldConstraintUtil::getTerminalAtom(&ci);
            hkpConstraintAtom::AtomType type = atom->getType();
            if (type != static_cast<hkpConstraintAtom::AtomType>(22))
            {
                sys->addConstraint(ci.m_constraint);
            }
        }
    }
}

void enumerateAllConstraintsInWorld(hkpWorld const * world, hkpPhysicsSystem * sys)
{
    hkpSimulationIsland * const * islandIt;
    hkArray<hkpSimulationIsland *> const & active = world->getActiveSimulationIslands();
    for (islandIt = active.begin(); islandIt != active.end(); ++islandIt)
    {
        enumerateAllConstraintsInIsland(*islandIt, sys);
    }
    hkArray<hkpSimulationIsland *> const & inactive = world->getInactiveSimulationIslands();
    for (islandIt = inactive.begin(); islandIt != inactive.end(); ++islandIt)
    {
        enumerateAllConstraintsInIsland(*islandIt, sys);
    }
}

void enumerateAllActionsInWorld(hkpWorld const * world, hkpPhysicsSystem * sys)
{
    hkpSimulationIsland * const * islandIt;
    hkArray<hkpSimulationIsland *> const & active = world->getActiveSimulationIslands();
    for (islandIt = active.begin(); islandIt != active.end(); ++islandIt)
    {
        hkArray<hkpAction *> const & actions = (*islandIt)->getActions();
        for (int i = 0; i < actions.getSize(); ++i)
        {
            sys->addAction(actions[i]);
        }
    }
    hkArray<hkpSimulationIsland *> const & inactive = world->getInactiveSimulationIslands();
    for (islandIt = inactive.begin(); islandIt != inactive.end(); ++islandIt)
    {
        hkArray<hkpAction *> const & actions = (*islandIt)->getActions();
        for (int i = 0; i < actions.getSize(); ++i)
        {
            sys->addAction(actions[i]);
        }
    }
}

void enumerateAllPhantomsInWorld(hkpWorld const * world, hkpPhysicsSystem * sys)
{
    hkpBroadPhaseBorder * border = world->getBroadPhaseBorder();
    hkArray<hkpPhantom *> const & phantoms = world->getPhantoms();
    if (border)
    {
        for (int i = 0; i < phantoms.getSize(); ++i)
        {
            hkpPhantom * p = phantoms[i];
            if (p == border->m_phantoms[0]) continue;
            if (p == border->m_phantoms[1]) continue;
            if (p == border->m_phantoms[2]) continue;
            if (p == border->m_phantoms[3]) continue;
            if (p == border->m_phantoms[4]) continue;
            if (p == border->m_phantoms[5]) continue;
            sys->addPhantom(p);
        }
    }
    else
    {
        for (int i = 0; i < phantoms.getSize(); ++i)
        {
            sys->addPhantom(phantoms[i]);
        }
    }
}

hkpPhysicsSystem * hkpWorld::getWorldAsOneSystem() const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    hkpPhysicsSystem * sys = new hkpPhysicsSystem();
    enumerateAllEntitiesInWorld(this, sys);
    enumerateAllPhantomsInWorld(this, sys);
    enumerateAllConstraintsInWorld(this, sys);
    enumerateAllActionsInWorld(this, sys);
    return sys;
}

void hkpWorld::getWorldAsSystems(hkArray<hkpPhysicsSystem *> & systems) const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    hkpPhysicsSystem * inactiveSystem = new hkpPhysicsSystem();
    if (enumerateAllInactiveEntitiesInWorld(this, inactiveSystem))
    {
        inactiveSystem->setActive(false);
        systems.pushBack(inactiveSystem);
        inactiveSystem = HK_NULL;
    }
    hkpPhysicsSystem * activeSystem = inactiveSystem ? inactiveSystem : new hkpPhysicsSystem();
    systems.pushBack(activeSystem);
    enumerateAllActiveEntitiesInWorld(this, activeSystem);
    enumerateAllPhantomsInWorld(this, activeSystem);
    enumerateAllConstraintsInWorld(this, activeSystem);
    enumerateAllActionsInWorld(this, activeSystem);
}

hkpConstraintInstance * hkpWorld::createAndAddConstraintInstance(hkpRigidBody * bodyA, hkpRigidBody * bodyB, hkpConstraintData * constraintData)
{
    hkpConstraintInstance * constraint = new hkpConstraintInstance(reinterpret_cast<hkpEntity *>(bodyA), reinterpret_cast<hkpEntity *>(bodyB), constraintData, hkpConstraintInstance::PRIORITY_PSI);
    constraint->setUserData(constraintData->getUserData());
    addConstraint(constraint);
    return constraint;
}

void hkpWorld::reintegrateAndRecollideEntities(hkpEntity ** entityBatch, int numEntities, ReintegrationRecollideMode mode)
{
    hkpWorld * world = this;
    if (world->areCriticalOperationsLocked())
    {
        hkWorldOperation::ReintegrateAndRecollideEntityBatch op;
        op.m_entities = entityBatch;
        op.m_numEntities = static_cast<unsigned short>(numEntities);
        op.m_mode = static_cast<unsigned char>(mode);
        world->queueOperation(op);
        return;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    m_simulation->reintegrateAndRecollideEntities(entityBatch, numEntities, this, static_cast<int>(mode));
}

void hkpWorld::activateRegion(hkAabb const & aabb)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::ActivateRegion op;
        op.m_aabb = hkAllocateChunk<hkAabb>(1, 4);
        hkString::memCpy(op.m_aabb, &aabb, sizeof(hkAabb));
        queueOperation(op);
        return;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    hkArray<hkpBroadPhaseHandlePair> pairs;
    m_broadPhase->querySingleAabb(aabb, pairs);
    for (int i = 0; i < pairs.getSize(); ++i)
    {
#line 1244
        HK_ASSERT2(0xf0ff0098, pairs[i].m_a == HK_NULL, "Internal check.");
        hkpCollidable * collidable = static_cast<hkpCollidable *>(static_cast<hkpTypedBroadPhaseHandle *>(pairs[i].m_b)->getOwner());
        hkpRigidBody * rigidBody;
        rigidBody = hkGetRigidBody(collidable);
        if (rigidBody)
        {
            rigidBody->activate();
        }
    }
}

void hkpWorld::setCollisionFilter(hkpCollisionFilter * filter, hkBool updateWorld, hkpUpdateCollisionFilterOnWorldMode mode, hkpUpdateCollectionFilterMode collectionMode)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    if (filter == HK_NULL)
    {
        filter = new hkpNullCollisionFilter();
    }
    else
    {
        filter->addReference();
    }
    m_collisionFilter->removeReference();
    m_collisionFilter = filter;
    m_collisionInput->m_filter = m_collisionFilter;
    if (updateWorld)
    {
        updateCollisionFilterOnWorld(mode, collectionMode);
    }
    else if (getActiveSimulationIslands().getSize() != 0 || m_inactiveSimulationIslands.getSize() != 0)
    {
#line 3586
        HK_WARN(0x4a5454cb, "You are setting the collision filter after adding entities. Collisions between these entities will not have been filtered correctly. You can use hkpWorld::updateCollisionFilter() to make sure the entities are filtered according to the new filter");
    }
}

void hkpWorld::castRayMt(hkpWorldRayCastCommand * commandArray, int numCommands, hkJobQueue * jobQueue, hkJobThreadPool * threadPool, hkSemaphore * semaphore, int numCommandsPerTask) const
{
    hkpCollisionQueryJobHeader * jobHeader = hkAllocateChunk<hkpCollisionQueryJobHeader>(1, 20);
    hkpWorldRayCastJob rayJob(getCollisionInput(), jobHeader, commandArray, numCommands, m_broadPhase, semaphore, 64);
    if (m_kdTreeManager)
    {
        if (m_kdTreeManager->isUpToDate())
        {
            rayJob.m_aabbTree = m_kdTreeManager->getAabbTree();
            rayJob.m_extraTree = m_kdTreeManager->getKdTree();
            rayJob.m_broadPhase = HK_NULL;
        }
        else
        {
#line 3683
            HK_WARN(0x67f2258a, "Broadphase is used for raycasting, which is slow. Tree manager have to be updated before raycasting to use fast raycast. ");
        }
    }
    while (rayJob.m_numCommands > 0)
    {
        hkpWorldRayCastJob task = rayJob;
        task.m_numCommands = hkMath::min2(rayJob.m_numCommands, numCommandsPerTask);
        rayJob.m_numCommands -= numCommandsPerTask;
        rayJob.m_commandArray += numCommandsPerTask;
        jobQueue->addJob(task, hkJobQueue::JOB_PRIORITY_LOW);
    }
    threadPool->processAllJobs(jobQueue, HK_JOB_TYPE_ALL);
    threadPool->waitForCompletion();
    semaphore->acquire();
    hkDeallocateChunk<hkpCollisionQueryJobHeader>(jobHeader, 1, 20);
}

void hkpWorld::linearCastMt(hkpWorldLinearCastCommand * commandArray, int numCommands, hkJobQueue * jobQueue, hkJobThreadPool * threadPool, hkSemaphore * semaphore, int numCommandsPerTask) const
{
    hkpCollisionQueryJobHeader * jobHeader = hkAllocateChunk<hkpCollisionQueryJobHeader>(1, 20);
    hkpWorldLinearCastJob linJob(getCollisionInput(), jobHeader, commandArray, numCommands, m_broadPhase, semaphore, 64);
    if (m_kdTreeManager && m_kdTreeManager->isUpToDate())
    {
        linJob.m_broadPhase = HK_NULL;
        linJob.m_aabbTree16 = m_kdTreeManager->getAabbTree();
        linJob.m_kdTree = m_kdTreeManager->getKdTree();
    }
    linJob.m_jobSpuType = HK_JOB_SPU_TYPE_ENABLED;
    while (linJob.m_numCommands > 0)
    {
        hkpWorldLinearCastJob task = linJob;
        task.m_numCommands = hkMath::min2(linJob.m_numCommands, numCommandsPerTask);
        linJob.m_numCommands -= numCommandsPerTask;
        linJob.m_commandArray += numCommandsPerTask;
        jobQueue->addJob(task, hkJobQueue::JOB_PRIORITY_LOW);
    }
    threadPool->processAllJobs(jobQueue, HK_JOB_TYPE_ALL);
    threadPool->waitForCompletion();
    semaphore->acquire();
    hkDeallocateChunk<hkpCollisionQueryJobHeader>(jobHeader, 1, 20);
}

void hkpWorld::removeAction(hkpAction * action)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::RemoveAction op;
        op.m_action = action;
        queueOperation(op);
        return;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 1615
    HK_ASSERT2(0xad000107, action->getWorld() == this, "Error: removing an action that already has been removed from the world (note: it may still be hanging on the actionList of some entity, as it is only removed form it in actionRemovedCallbacks. And those callbacks are not ordered.)");
    removeActionImmediately(action);
}

/* ---------- Wave C Batch 4: queries */

void hkpWorld::castRay(hkpWorldRayCastInput const & input, hkpRayHitCollector & collector) const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    HK_MONITOR_TIMER("TtworldCastRayCollector");
    hkTimeFunctionHelper timeHelper;
    if (m_kdTreeManager && m_kdTreeManager->isUpToDate())
    {
        m_kdTreeManager->castRay(input, getCollisionFilter(), collector);
    }
    else
    {
        if (m_kdTreeManager)
        {
#line 3641
            HK_WARN_ONCE(0xad810111, "KdTree is not up to date. Reverting to slow version of world raycast (hkp3AxisSweep). See comments on hkpWorld::updateKdTree and hkpWorldCinfo::m_autoUpdateTree for more information.");
        }
        hkpWorldRayCaster caster;
        caster.castRay(*getBroadPhase(), input, getCollisionFilter(), HK_NULL, collector);
    }
}

void hkpWorld::castRay(hkpWorldRayCastInput const & input, hkpWorldRayCastOutput & output) const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    HK_MONITOR_TIMER("TtworldCastRay");
    hkTimeFunctionHelper timeHelper;
    if (m_kdTreeManager && m_kdTreeManager->isUpToDate())
    {
        m_kdTreeManager->castRay(input, getCollisionFilter(), output);
    }
    else
    {
        if (m_kdTreeManager)
        {
#line 3661
            HK_WARN_ONCE(0xad810113, "KdTree is not up to date. Reverting to slow version of world raycast (hkp3AxisSweep). See comments on hkpWorld::updateKdTree and hkpWorldCinfo::m_autoUpdateTree for more information.");
        }
        hkpSimpleWorldRayCaster caster;
        caster.castRay(*getBroadPhase(), input, getCollisionFilter(), HK_NULL, output);
    }
}

void hkpWorld::linearCast(hkpCollidable const * collidable, hkpLinearCastInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector) const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    HK_MONITOR_TIMER("TtworldLinCast");
    hkTimeFunctionHelper timeHelper;
    if (m_kdTreeManager && m_kdTreeManager->isUpToDate())
    {
        m_kdTreeManager->linearCast(collidable, input, getCollisionFilter(), *getCollisionInput(), getCollisionInput()->m_config, collector, startCollector);
    }
    else
    {
        if (m_kdTreeManager)
        {
#line 3818
            HK_WARN_ONCE(0xad810112, "KdTree is not up to date. Reverting to slow version of world linear cast (hkp3AxisSweep). See comments on hkpWorld::updateKdTree and hkpWorldCinfo::m_autoUpdateTree for more information.");
        }
        hkpWorldLinearCaster caster;
        char * tmp = HK_NULL;
        caster.linearCast(*getBroadPhase(), collidable, input, getCollisionFilter(), *getCollisionInput(), getCollisionInput()->m_config, tmp, collector, startCollector);
    }
}

void hkpWorld::getClosestPoints(hkpCollidable const * collA, hkpCollisionInput const & input, hkpCdPointCollector & output) const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    HK_MONITOR_TIMER_LIST("LthkpWorld::getClosestPoints", "Stbroadphase");
    hkAabb aabb;
    float tolerance = input.getTolerance() - getCollisionInput()->getTolerance() * 0.5f;
    collA->getShape()->getAabb(collA->getTransform(), tolerance, aabb);
    hkInplaceArray<hkpBroadPhaseHandlePair, 128> handles;
    m_broadPhase->querySingleAabb(aabb, handles);
    hkpBroadPhaseHandlePair * cur = handles.begin();
    hkpShapeType typeA = collA->getShape()->getType();
    HK_MONITOR_TIMER("Stnarrowphase");
    for (int i = handles.getSize() - 1; i >= 0; ++cur, --i)
    {
        hkpTypedBroadPhaseHandle * handle = static_cast<hkpTypedBroadPhaseHandle *>(cur->m_b);
        hkpCollidable * collB = static_cast<hkpCollidable *>(handle->getOwner());
        if (collA == collB)
        {
            continue;
        }
        if (!getCollisionFilter()->isCollisionEnabled(*collA, *collB))
        {
            continue;
        }
        hkpShape const * shapeB = collB->getShape();
        if (!shapeB)
        {
            continue;
        }
        hkpShapeType typeB = shapeB->getType();
        hkpCollisionDispatcher::GetClosestPointsFunc func = input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB);
        func(*collA, *collB, input, output);
    }
    HK_MONITOR_TIMER("lt");
}

void hkpWorld::getPenetrations(hkpCollidable const * collA, hkpCollisionInput const & input, hkpCdBodyPairCollector & output) const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    HK_MONITOR_TIMER_LIST("LthkpWorld::getPenetrations", "Stbroadphase");
    hkAabb aabb;
    float tolerance = hkMath::max2(0.0f, input.getTolerance() - getCollisionInput()->getTolerance() * 0.5f);
    collA->getShape()->getAabb(collA->getTransform(), tolerance, aabb);
    hkInplaceArray<hkpBroadPhaseHandlePair, 128> handles;
    m_broadPhase->querySingleAabb(aabb, handles);
    hkpBroadPhaseHandlePair * cur = handles.begin();
    hkpShapeType typeA = collA->getShape()->getType();
    HK_MONITOR_TIMER("Stnarrowphase");
    for (int i = handles.getSize() - 1; i >= 0; ++cur, --i)
    {
        hkpTypedBroadPhaseHandle * handle = static_cast<hkpTypedBroadPhaseHandle *>(cur->m_b);
        hkpCollidable * collB = static_cast<hkpCollidable *>(handle->getOwner());
        if (collA == collB)
        {
            continue;
        }
        if (!getCollisionFilter()->isCollisionEnabled(*collA, *collB))
        {
            continue;
        }
        hkpShape const * shapeB = collB->getShape();
        if (!shapeB)
        {
            continue;
        }
        hkpShapeType typeB = shapeB->getType();
        hkpCollisionDispatcher::GetPenetrationsFunc func = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
        func(*collA, *collB, input, output);
        if (output.getEarlyOut())
        {
            break;
        }
    }
    HK_MONITOR_TIMER("lt");
}

/* ---------- Wave D Batch 1 */

void hkWorld_setupContactMgrFactories(hkpWorld * world, hkpCollisionDispatcher * dispatcher)
{
    hkpContactMgrFactory * simpleFactory;
    hkpContactMgrFactory * report;
    simpleFactory = new hkpSimpleConstraintContactMgr::Factory(world);
    report = new hkpReportContactMgr::Factory(world);
    hkpContactMgrFactory * nullFactory = new hkpNullContactMgrFactory();
    dispatcher->registerContactMgrFactoryWithAll(simpleFactory, 1);
    dispatcher->registerContactMgrFactoryWithAll(report, 2);
    dispatcher->registerContactMgrFactoryWithAll(nullFactory, 3);
    simpleFactory->removeReference();
    report->removeReference();
    nullFactory->removeReference();
}

void hkpWorldOperationUtil::putIslandOnDirtyList(hkpWorld * world, hkpSimulationIsland * island)
{
    hkMultiThreadCheck::accessCheckWithParent(world ? &world->getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, island->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    if (!(world == island->getWorld()))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, static_cast<int>(0xf0ff0064), "world == island->getWorld()", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/Util/hkpWorldOperationUtil.inl", 26))
        {
            __debugbreak();
        }
    }
    if (island->m_dirtyListIndex == 0xffff)
    {
        island->m_dirtyListIndex = static_cast<hkUint16>(world->m_dirtySimulationIslands.getSize());
        world->m_dirtySimulationIslands.pushBack(island);
    }
}

hkpPhantom * hkGetPhantom(hkpCollidable const * collidable)
{
    if (collidable->getType() == 2)
    {
        return static_cast<hkpPhantom *>(hkGetWorldObject(collidable));
    }
    return HK_NULL;
}

void hkpWorld::removeAll()
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    hkArray<hkpSimulationIsland *> const & activeIslands = getActiveSimulationIslands();
    while (m_phantoms.getSize() > 0)
    {
        removePhantom(m_phantoms[0]);
    }
    while (activeIslands.getSize() > 0 && activeIslands[0]->m_entities.getSize() != 0)
    {
        hkpEntity * entity = activeIslands[0]->m_entities[0];
        removeEntity(entity);
    }
    while (m_inactiveSimulationIslands.getSize() > 0)
    {
        removeEntity(m_inactiveSimulationIslands[0]->m_entities[0]);
    }
    m_fixedRigidBody->addReference();
    removeEntity(m_fixedRigidBody);
    while (m_fixedIsland->m_entities.getSize() > 0)
    {
        removeEntity(m_fixedIsland->m_entities[0]);
    }
    addEntity(m_fixedRigidBody, HK_ENTITY_ACTIVATION_ACTIVATE);
    m_fixedRigidBody->removeReference();
    if (!m_wantSimulationIslands)
    {
#line 195
        HK_ASSERT(0x2d89367f, activeIslands.getSize() == 1 && activeIslands[0]->getEntities().getSize() == 0);
        hkpWorldOperationUtil::removeIslandFromDirtyList(this, activeIslands.back());
        delete m_activeSimulationIslands.back();
        m_activeSimulationIslands.popBack();
    }
    hkpWorldCallbackUtil::fireWorldRemoveAll(this);
}
#line 1445

/* ---------- Wave D Batch 2 */

void hkWorld_updateFilterOnSinglePhantom(hkpPhantom * phantom, hkpCollidable * collidable, hkpCollisionFilter * filter)
{
    hkBool alreadyAdded = phantom->isOverlappingCollidableAdded(collidable);
    hkpCollidable * phantomColl = phantom->getCollidableRw();
    if (filter->isCollisionEnabled(*phantomColl, *collidable))
    {
        if (!alreadyAdded)
        {
            phantom->addOverlappingCollidable(collidable);
        }
        if (collidable->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
        {
            hkBool otherAdded = static_cast<hkpPhantom *>(collidable->getOwner())->isOverlappingCollidableAdded(phantomColl);
            if (!otherAdded)
            {
                static_cast<hkpPhantom *>(collidable->getOwner())->addOverlappingCollidable(phantomColl);
            }
        }
    }
    else
    {
        if (alreadyAdded)
        {
            phantom->removeOverlappingCollidable(collidable);
        }
        if (collidable->getType() == hkpWorldObject::BROAD_PHASE_PHANTOM)
        {
            hkBool otherAdded = static_cast<hkpPhantom *>(collidable->getOwner())->isOverlappingCollidableAdded(phantomColl);
            if (otherAdded)
            {
                static_cast<hkpPhantom *>(collidable->getOwner())->removeOverlappingCollidable(phantomColl);
            }
        }
    }
}

void hkpWorld::reenableCollisionBetweenEntityPair(hkpEntity * entityA, hkpEntity * entityB)
{
#line 549
    HK_ASSERT2(0x3af8c80f, ( entityA->getCollidable()->getShape() ) && ( entityB->getCollidable()->getShape() ), "You should not enable collisions where one of the entities does not have a shape.");
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::UpdateFilterOnEntityPair op;
        op.m_entityA = entityA;
        op.m_entityB = entityB;
        queueOperation(op);
        return;
    }
    bool overlapping = m_broadPhase->areAabbsOverlapping(entityA->getCollidable()->getBroadPhaseHandle(), entityB->getCollidable()->getBroadPhaseHandle());
    if (!overlapping)
    {
        return;
    }
    if (!m_collisionFilter->isCollisionEnabled(*entityA->getCollidable(), *entityB->getCollidable()))
    {
        return;
    }
    hkpAgentNnEntry * agent = hkAgentNnMachine_FindAgent(entityA->getLinkedCollidable(), entityB->getLinkedCollidable());
    if (agent)
    {
        return;
    }
    hkpTypedBroadPhaseHandlePair pair;
    pair.m_a = const_cast<hkpTypedBroadPhaseHandle *>(entityA->getCollidable()->getBroadPhaseHandle());
    pair.m_b = const_cast<hkpTypedBroadPhaseHandle *>(entityB->getCollidable()->getBroadPhaseHandle());
    m_broadPhaseDispatcher->addPairs(&pair, 1, m_collisionFilter);
}

void warnIfConstrainedDynamicBodiesCanCollide(hkpConstraintInstance const * constraint, hkBool warn, hkBool filtersAlreadyUpdated)
{
    hkpRigidBody * entityB = constraint->getRigidBodyA();
    hkpRigidBody * ownerA = constraint->getRigidBodyB();
    hkpCollidable const * cA = entityB->getCollidable();
    hkpCollidable const * col = ownerA->getCollidable();
    if (warn)
    {
        char infoBuf[512];
        if (entityB->getName() && ownerA->getName() && constraint->getName())
        {
            hkString::snprintf(infoBuf, sizeof(infoBuf) - 3, "Colliding body and constraint info; hkpRigidBody A name:'%s', pointer:0x%p, filter info:%d. hkpRigidBody B name:'%s', pointer:0x%p, filter info:%d. Constraint name:'%s', pointer:0x%p.",
                entityB->getName(), entityB, cA->getCollisionFilterInfo(),
                ownerA->getName(), ownerA, col->getCollisionFilterInfo(),
                constraint->getName(), constraint);
        }
        else
        {
            hkString::snprintf(infoBuf, sizeof(infoBuf) - 3, "Colliding body and constraint info; hkpRigidBody A pointer:0x%p, filter info:%d. hkpRigidBody B pointer:0x%p, filter info:%d. Constraint pointer:0x%p.",
                entityB, cA->getCollisionFilterInfo(),
                ownerA, col->getCollisionFilterInfo(),
                constraint);
        }
        if (filtersAlreadyUpdated)
        {
#line 1303
            HK_WARN(0x2a1db936, "Constraint added between two *colliding* dynamic rigid bodies. Check your collision filter logic and setup. Collision between constrained bodies typically leads to unintended artifacts e.g. adjacent, constrained ragdoll limbs colliding leading to 'ragdoll jitter'.");
            HK_WARN(0x2a1db936, infoBuf);
        }
        else
        {
#line 1308
            HK_WARN(0x68c4e1dc, "Constraint added between two *colliding* dynamic rigid bodies. The bodies will collide with one another unless one of the functions hkpWorld::updateCollisionFilter...() is called. Collision between constrained bodies typically leads to unintended artifacts e.g. adjacent, constrained ragdoll limbs colliding leading to 'ragdoll jitter'.");
            HK_WARN(0x68c4e1dc, infoBuf);
        }
    }
}

bool constrainedDynamicBodiesCanCollide(hkpWorld const * world, hkpConstraintInstance const * constraint)
{
    hkpRigidBody const * bodyA = constraint->getRigidBodyA();
    hkpRigidBody const * bodyB = constraint->getRigidBodyB();
    if (bodyA && bodyB && !bodyA->isFixedOrKeyframed() && !bodyB->isFixedOrKeyframed() && bodyA->getSimulationIsland() == bodyB->getSimulationIsland())
    {
        hkpLinkedCollidable const * lCollB = bodyA->getLinkedCollidable();
        hkpLinkedCollidable const * col = bodyB->getLinkedCollidable();
        if (hkAgentNnMachine_FindAgent(const_cast<hkpLinkedCollidable *>(lCollB), const_cast<hkpLinkedCollidable *>(col)))
        {
            hkpClosestCdPointCollector collector;
            hkpShapeType shapeA = lCollB->getShape()->getType();
            hkpShapeType shapeTypeB = col->getShape()->getType();
            hkpCollisionInput input = *world->getCollisionInput();
            hkpCollisionDispatcher::GetClosestPointsFunc type = world->getCollisionDispatcher()->getGetClosestPointsFunc(shapeA, shapeTypeB);
            type(*lCollB, *col, input, collector);
            return collector.hasHit();
        }
    }
    return false;
}

hkBool hkpWorld::removeConstraint(hkpConstraintInstance * constraint)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::RemoveConstraint op;
        op.m_constraint = constraint;
        queueOperation(op);
        return false;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 1504
    HK_ASSERT2(0x6c6f226b, constraint->getOwner() && static_cast<hkpSimulationIsland*>(constraint->getOwner())->getWorld() == this, "Trying to remove a constraint, that has not been added to the world or was added to a different world.");
    HK_ASSERT2(0xad000114, constraint->getData()->getType() != hkpConstraintData::CONSTRAINT_TYPE_CONTACT, "Error: trying to remove a constactConstraint which is owned and managed by agents only");
    lockCriticalOperations();
    if (constraint->getType() == hkpConstraintInstance::TYPE_CHAIN)
    {
        hkpConstraintChainInstance * chain = static_cast<hkpConstraintChainInstance *>(constraint);
        if (reinterpret_cast<hkpAction *>(chain->m_action)->getWorld() == this)
        {
            removeActionImmediately(reinterpret_cast<hkpAction *>(chain->m_action));
        }
    }
    constraint->addReference();
    hkpWorldOperationUtil::removeConstraintImmediately(this, constraint, hkpWorldOperationUtil::FIRE_CALLBACKS);
    constraint->setFixedRigidBodyPointersToZero(this);
    constraint->removeReference();
    unlockAndAttemptToExecutePendingOperations();
    return true;
}

hkpPhantom * hkpWorld::addPhantom(hkpPhantom * phantom)
{
#line 1733
    HK_ASSERT2(0x13c74a8e, phantom, "Cannot pass an HK_NULL as parameter to hkpWorld::addPhantom");
    if (areCriticalOperationsLockedForPhantoms())
    {
        hkWorldOperation::AddPhantom op;
        op.m_phantom = phantom;
        queueOperation(op);
        return HK_NULL;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 1749
    HK_ASSERT2(0x13c74a8e, phantom->getWorld() == HK_NULL, "Trying to add a phantom to a hkpWorld twice");
    lockCriticalOperations();
    if (phantom->m_collidable.getMotionState() == HK_NULL)
    {
        phantom->m_collidable.setMotionState(phantom->getMotionState());
    }
    phantom->setWorld(this);
    phantom->addReference();
    m_phantoms.pushBack(phantom);
    hkpWorldOperationUtil::addPhantomBP(this, phantom);
    hkpWorldCallbackUtil::firePhantomAdded(this, phantom);
    phantom->firePhantomAdded();
    unlockAndAttemptToExecutePendingOperations();
    return phantom;
}

void hkpWorld::removePhantom(hkpPhantom * phantom)
{
#line 1842
    HK_ASSERT2(0x13c74a8f, phantom, "Cannot pass an HK_NULL as parameter to hkpWorld::removePhantom");
    if (areCriticalOperationsLockedForPhantoms())
    {
        hkWorldOperation::RemovePhantom op;
        op.m_phantom = phantom;
        queueOperation(op);
        return;
    }
#line 1857
    HK_ASSERT2(0x627789e0, phantom->getWorld() == this, "Trying to remove a phantom from a hkpWorld to which it was not added");
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    lockCriticalOperations();
    hkpWorldCallbackUtil::firePhantomRemoved(this, phantom);
    phantom->firePhantomRemoved();
    hkpWorldOperationUtil::removePhantomBP(this, phantom);
    m_phantoms.removeAt(m_phantoms.indexOf(phantom));
    phantom->setWorld(HK_NULL);
    if (phantom->m_memSizeAndFlags == 0)
    {
        phantom->deallocateInternalArrays();
    }
    phantom->removeReference();
    unlockAndAttemptToExecutePendingOperations();
}
#line 1640

/* ---------- Wave D Batch 3 */

void hkpWorld::addPhantomBatch(hkpPhantom * const * phantomBatch, int numPhantoms)
{
    if (areCriticalOperationsLockedForPhantoms())
    {
        hkWorldOperation::AddPhantomBatch op;
        op.m_phantoms = const_cast<hkpPhantom **>(phantomBatch);
        op.m_numPhantoms = static_cast<unsigned short>(numPhantoms);
        queueOperation(op);
        return;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    lockCriticalOperations();
    hkLocalArray<hkpBroadPhaseHandle *> handles(numPhantoms);
    hkLocalArray<hkAabb> aabbs(numPhantoms);
    aabbs.setSizeUnchecked(numPhantoms);
    handles.setSizeUnchecked(numPhantoms);
    for (int i = 0; i < numPhantoms; ++i)
    {
        hkpPhantom * phantom = phantomBatch[i];
#line 1803
        HK_ASSERT2(0xad87bc8a, phantom, "An HK_NULL found in a phantom batch.");
        HK_ASSERT2(0xad87bc89, phantom->getWorld() == HK_NULL, "Trying to add a phantom which already belongs to an hkpWorld.");
        if (phantom->getCollidable()->getMotionState() == HK_NULL)
        {
            phantom->m_collidable.setMotionState(phantom->getMotionState());
        }
        phantom->setWorld(this);
        handles[i] = phantom->getCollidableRw()->getBroadPhaseHandle();
        phantom->calcAabb(aabbs[i]);
        phantom->setBoundingVolumeData(aabbs[i]);
        phantom->addReference();
        m_phantoms.pushBack(phantom);
        hkpWorldCallbackUtil::firePhantomAdded(this, phantom);
        phantom->firePhantomAdded();
    }
    hkLocalArray<hkpBroadPhaseHandlePair> newPairs(m_broadPhaseQuerySize);
    m_broadPhase->addObjectBatch(handles, aabbs, newPairs);
    m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(newPairs.begin()), newPairs.getSize(), getCollisionFilter());
    unlockAndAttemptToExecutePendingOperations();
}

void hkpWorld::removePhantomBatch(hkpPhantom * const * phantomBatch, int numPhantoms)
{
    if (areCriticalOperationsLockedForPhantoms())
    {
        hkWorldOperation::RemovePhantomBatch op;
        op.m_phantoms = const_cast<hkpPhantom **>(phantomBatch);
        op.m_numPhantoms = static_cast<unsigned short>(numPhantoms);
        queueOperation(op);
        return;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    lockCriticalOperations();
    hkLocalArray<hkpBroadPhaseHandle *> handles(numPhantoms);
    for (int i = 0; i < numPhantoms; ++i)
    {
        hkpPhantom * phantom = phantomBatch[i];
#line 1913
        HK_ASSERT2(0xad87bc87, phantom, "An HK_NULL pointer found in phantom batch.");
        HK_ASSERT2(0xad87bc88, phantom->getWorld() == this, "Trying to remove a phantom which does not belong to this hkpWorld.");
        handles.pushBackUnchecked(phantom->getCollidableRw()->getBroadPhaseHandle());
        hkpWorldCallbackUtil::firePhantomRemoved(this, phantom);
        phantom->firePhantomRemoved();
    }
    if (handles.getSize() != 0)
    {
        hkLocalArray<hkpBroadPhaseHandlePair> deletedPairs(m_broadPhaseQuerySize);
        m_broadPhase->removeObjectBatch(handles, deletedPairs);
        m_broadPhaseDispatcher->removePairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(deletedPairs.begin()), deletedPairs.getSize());
    }
    for (int i = 0; i < numPhantoms; ++i)
    {
        hkpPhantom * phantom = phantomBatch[i];
        phantom->setWorld(HK_NULL);
        m_phantoms.removeAt(m_phantoms.indexOf(phantom));
        if (phantom->m_memSizeAndFlags == 0)
        {
            phantom->deallocateInternalArrays();
        }
        phantom->removeReference();
    }
    unlockAndAttemptToExecutePendingOperations();
}

void hkpWorld::addPhysicsSystem(hkpPhysicsSystem const * sys)
{
    if (sys->getRigidBodies().getSize() > 0)
    {
        if (sys->getRigidBodies().indexOf(HK_NULL) == -1)
        {
            addEntityBatch(reinterpret_cast<hkpEntity * const *>(sys->getRigidBodies().begin()), sys->getRigidBodies().getSize(), sys->isActive() ? HK_ENTITY_ACTIVATION_ACTIVATE : HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE);
        }
        else
        {
#line 1967
            HK_WARN(0x31a2b8a3, "hkPhysicsSystem contains a HK_NULL rigid body.  Cannot add rigid bodies as batch.  Adding individually.");
            for (int i = 0; i < sys->getRigidBodies().getSize(); ++i)
            {
                if (sys->getRigidBodies()[i] != HK_NULL)
                {
                    addEntity(reinterpret_cast<hkpEntity *>(sys->getRigidBodies()[i]), sys->isActive() ? HK_ENTITY_ACTIVATION_ACTIVATE : HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE);
                }
            }
        }
    }
    if (sys->getPhantoms().getSize() > 0)
    {
        if (sys->getPhantoms().indexOf(HK_NULL) == -1)
        {
            addPhantomBatch(sys->getPhantoms().begin(), sys->getPhantoms().getSize());
        }
        else
        {
#line 1990
            HK_WARN(0x31a2b8a3, "hkPhysicsSystem contains a HK_NULL phantom.  Cannot add phantoms as batch.  Adding individually.");
            for (int i = 0; i < sys->getPhantoms().getSize(); ++i)
            {
                if (sys->getPhantoms()[i] != HK_NULL)
                {
                    addPhantom(sys->getPhantoms()[i]);
                }
            }
        }
    }
    for (int i = 0; i < sys->getActions().getSize(); ++i)
    {
        if (sys->getActions()[i] != HK_NULL)
        {
            addAction(sys->getActions()[i]);
        }
    }
    for (int i = 0; i < sys->getConstraints().getSize(); ++i)
    {
        if (sys->getConstraints()[i] != HK_NULL)
        {
            if (sys->getConstraints()[i]->getEntityA() == HK_NULL && sys->getConstraints()[i]->getEntityB() == HK_NULL)
            {
#line 2020
                HK_WARN(0x615d642c, "hkPhysicsSystem contains a constraint with both entities set to HK_NULL.  Constraint not added.");
            }
            else
            {
                addConstraint(sys->getConstraints()[i]);
            }
        }
        else
        {
#line 2029
            HK_WARN(0x615d642c, "hkPhysicsSystem contains a HK_NULL constraint.  HK_NULL constraint not added.");
        }
    }
}

void hkpWorld::removePhysicsSystem(hkpPhysicsSystem const * sys)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    for (int i = 0; i < sys->getConstraints().getSize(); ++i)
    {
        if (sys->getConstraints()[i] != HK_NULL)
        {
            removeConstraint(sys->getConstraints()[i]);
        }
    }
    for (int i = 0; i < sys->getActions().getSize(); ++i)
    {
        if (sys->getActions()[i] != HK_NULL)
        {
            removeAction(sys->getActions()[i]);
        }
    }
    if (sys->getRigidBodies().indexOf(HK_NULL) == -1)
    {
        removeEntityBatch(reinterpret_cast<hkpEntity * const *>(sys->getRigidBodies().begin()), sys->getRigidBodies().getSize());
    }
    else
    {
        for (int i = 0; i < sys->getRigidBodies().getSize(); ++i)
        {
            if (sys->getRigidBodies()[i] != HK_NULL)
            {
                removeEntity(reinterpret_cast<hkpEntity *>(sys->getRigidBodies()[i]));
            }
        }
    }
    if (sys->getPhantoms().indexOf(HK_NULL) == -1)
    {
        removePhantomBatch(sys->getPhantoms().begin(), sys->getPhantoms().getSize());
    }
    else
    {
#line 2084
        HK_WARN(0x31a2b8a3, "hkPhysicsSystem contains a HK_NULL phantom.  Cannot add phantoms as batch.  Adding individually.");
        for (int i = 0; i < sys->getPhantoms().getSize(); ++i)
        {
            if (sys->getPhantoms()[i] != HK_NULL)
            {
                removePhantom(sys->getPhantoms()[i]);
            }
        }
    }
}
#line 1850

/* ---------- Wave D Batch 4: actions */

hkpAction * hkpWorld::addAction(hkpAction * action)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::AddAction op;
        op.m_action = action;
        queueOperation(op);
        return HK_NULL;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 1545
    HK_ASSERT2(0xad000108, action->getWorld() == HK_NULL, "Error: trying to add an action, that already has been added to some world");
    action->addReference();
    lockCriticalOperations();
    hkInplaceArray<hkpEntity *, 4> entities;
    action->getEntities(entities);
    action->setWorld(this);
    hkpEntity * ent = HK_NULL;
    for (int i = 0; i < entities.getSize(); ++i)
    {
#line 1560
        HK_ASSERT2(0x3a26883f, entities[i]->m_world == this, "Error: You tried to add an action which depends on Entities which are not added to the physics");
        entities[i]->m_actions.pushBack(action);
        hkpSimulationIsland * island = entities[i]->getSimulationIsland();
        if (!island->isFixed())
        {
            if (ent == HK_NULL)
            {
                ent = entities[i];
                island->addAction(action);
            }
            else if (ent->getSimulationIsland() != entities[i]->getSimulationIsland())
            {
                hkpWorldOperationUtil::mergeIslands(this, ent, entities[i]);
            }
        }
    }
    if (ent == HK_NULL)
    {
#line 1586
        HK_ASSERT2(0xad34fe33, entities.getSize(), "You tried to add an action which has no entities specified.");
        entities[0]->getSimulationIsland()->addAction(action);
    }
    unlockAndAttemptToExecutePendingOperations();
    hkpWorldCallbackUtil::fireActionAdded(this, action);
    return action;
}

void hkpWorld::removeActionImmediately(hkpAction * action)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 1624
    HK_ASSERT2(0xad000600, this == action->getWorld(), "Removing an action which is not in this world.");
    action->addReference();
    lockCriticalOperations();
    hkpWorldCallbackUtil::fireActionRemoved(this, action);
    {
        hkInplaceArray<hkpEntity *, 4> entities;
        action->getEntities(entities);
        for (int i = 0; i < entities.getSize(); ++i)
        {
#line 1641
            HK_ASSERT2(0xad000220, entities[i]->getWorld() == this, "Error: action being removed is attached to an entity not insterted into its world.");
            int idx = entities[i]->m_actions.indexOf(action);
#line 1644
            HK_ASSERT2(0xad000240, idx >= 0, "You tried to remove an action that was never added while removing an action");
            entities[i]->m_actions.removeAt(idx);
        }
        hkpSimulationIsland * island = action->getSimulationIsland();
        island->removeAction(action);
        action->setWorld(HK_NULL);
        action->removeReference();
        hkpWorldOperationUtil::putIslandOnDirtyList(island->getWorld(), island);
    }
    unlockAndAttemptToExecutePendingOperations();
    action->removeReference();
}

void hkpWorld::attachActionToEntity(hkpAction * action, hkpEntity * entity)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 1665
    HK_ASSERT2(0xad000230, action->getWorld(), "Error: this function is only meant to be called from action, and only when they are inserted into the world");
#line 1668
    HK_ASSERT2(0xad000221, entity->getWorld() == this, "Error: attaching an entity not inserted into the world");
#line 1669
    HK_ASSERT2(0xad000222, entity->m_actions.indexOf(action) < 0, "Error: You tried to add the same action twice");
    entity->m_actions.pushBack(action);
    if (action->getSimulationIsland()->isFixed() && !entity->isFixed())
    {
        action->getSimulationIsland()->removeAction(action);
        entity->getSimulationIsland()->addAction(action);
    }
    else if (entity->getSimulationIsland() != action->getSimulationIsland() && !entity->isFixed())
    {
        hkpWorldOperationUtil::mergeIslands(this, entity, action->getSimulationIsland()->m_entities[0]);
    }
}

void hkpWorld::detachActionFromEntity(hkpAction * action, hkpEntity * entity)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 1691
    HK_ASSERT2(0xad000230, action->getWorld(), "Error: this function is only meant to be called from action, and only when they are inserted into the world");
    {
#line 1694
        HK_ASSERT2(0xad000223, entity->getWorld() == this, "Error: detaching from entity not inserted to the world");
        int idx = entity->m_actions.indexOf(action);
#line 1697
        HK_ASSERT2(0x3ef53a57, idx >= 0, "You tried to remove an action that was never added");
        entity->m_actions.removeAt(idx);
        entity->getSimulationIsland()->m_splitCheckRequested = 1;
        hkInplaceArray<hkpEntity *, 4> entities;
        action->getEntities(entities);
#line 1707
        HK_ASSERT2(0x46fe7c1a, entities.indexOf( entity ) >= 0, "Error: detaching from entity not attached to the action");
#line 1708
        HK_ASSERT2(0x69e11690, entities.getSize() > 1, "Cannot have an action with no entities in the world");
        hkpSimulationIsland * newIsland = HK_NULL;
        for (int i = 0; i < entities.getSize(); ++i)
        {
            if (entities[i] != entity)
            {
                newIsland = entities[i]->getSimulationIsland();
                if (!newIsland->isFixed())
                {
                    break;
                }
            }
        }
        if (newIsland != action->getSimulationIsland())
        {
            action->getSimulationIsland()->removeAction(action);
            newIsland->addAction(action);
        }
    }
}
#line 2025

/* ---------- Wave D Batch 5: getCinfo */

void hkpWorld::getCinfo(hkpWorldCinfo & cinfo) const
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    cinfo.m_gravity = m_gravity;
    cinfo.m_broadPhaseQuerySize = m_broadPhaseQuerySize;
    cinfo.m_broadPhaseWorldAabb.m_min = m_broadPhaseExtents[0];
    cinfo.m_broadPhaseWorldAabb.m_max = m_broadPhaseExtents[1];
    cinfo.m_collisionTolerance = m_collisionInput->getTolerance();
    cinfo.m_collisionFilter = m_collisionFilter;
    cinfo.m_convexListFilter = m_convexListFilter;
    cinfo.m_broadPhaseBorderBehaviour = m_broadPhaseBorder ? m_broadPhaseBorder->m_type : hkpWorldCinfo::BROADPHASE_BORDER_DO_NOTHING;
    cinfo.m_mtPostponeAndSortBroadPhaseBorderCallbacks = m_broadPhaseBorder ? m_broadPhaseBorder->m_postponeAndSortCallbacks : hkBool(false);
    cinfo.m_useKdTree = (m_kdTreeManager != HK_NULL);
    cinfo.m_autoUpdateKdTree = m_autoUpdateTree;
    cinfo.m_expectedMaxLinearVelocity = m_collisionDispatcher->m_maxLinearVelocity;
    cinfo.m_expectedMinPsiDeltaTime = m_collisionDispatcher->m_minDeltaTime;
    cinfo.m_snapCollisionToConvexEdgeThreshold = m_snapCollisionToConvexEdgeThreshold;
    cinfo.m_snapCollisionToConvexEdgeThreshold = m_snapCollisionToConcaveEdgeThreshold;
    cinfo.m_enableToiWeldRejection = m_enableToiWeldRejection;
    cinfo.m_memoryWatchDog = m_memoryWatchDog;
    cinfo.m_broadPhaseNumMarkers = m_broadPhaseNumMarkers;
    cinfo.m_sizeOfToiEventQueue = m_sizeOfToiEventQueue;
    cinfo.m_contactPointGeneration = m_contactPointGeneration;
    cinfo.m_allowToSkipConfirmedCallbacks = m_collisionInput->m_processingFlagB;
    cinfo.m_contactRestingVelocity = m_dynamicsStepInfo.m_solverInfo.m_contactRestingVelocity;
    cinfo.m_solverTau = m_dynamicsStepInfo.m_solverInfo.m_tau;
    cinfo.m_solverDamp = m_dynamicsStepInfo.m_solverInfo.m_damping;
    cinfo.m_solverIterations = m_dynamicsStepInfo.m_solverInfo.m_numSteps;
    cinfo.m_solverMicrosteps = m_dynamicsStepInfo.m_solverInfo.m_numMicroSteps;
    cinfo.m_forceCoherentConstraintOrderingInSolver = m_dynamicsStepInfo.m_solverInfo.m_forceCoherentConstraintOrderingInSolver;
    cinfo.m_deactivationNumInactiveFramesSelectFlag0 = m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag[0];
    cinfo.m_deactivationNumInactiveFramesSelectFlag1 = m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag[1];
    cinfo.m_deactivationIntegrateCounter = m_dynamicsStepInfo.m_solverInfo.m_deactivationIntegrateCounter;
    cinfo.m_iterativeLinearCastEarlyOutDistance = m_collisionInput->m_config->m_iterativeLinearCastEarlyOutDistance;
    cinfo.m_iterativeLinearCastMaxIterations = m_collisionInput->m_config->m_iterativeLinearCastMaxIterations;
    cinfo.m_enableDeprecatedWelding = m_collisionInput->m_processingFlagA;
    cinfo.m_shouldActivateOnRigidBodyTransformChange = m_shouldActivateOnRigidBodyTransformChange;
    cinfo.m_toiCollisionResponseRotateNormal = m_toiCollisionResponseRotateNormal;
    cinfo.m_maxSectorsPerCollideTask = m_maxSectorsPerCollideTask;
    cinfo.m_processToisMultithreaded = m_processToisMultithreaded;
    cinfo.m_maxEntriesPerToiCollideTask = m_maxEntriesPerToiCollideTask;
    cinfo.m_maxNumToiCollisionPairsSinglethreaded = m_maxNumToiCollisionPairsSinglethreaded;
    cinfo.m_deactivationReferenceDistance = m_deactivationReferenceDistance;
    cinfo.m_numToisTillAllowedPenetrationSimplifiedToi = m_numToisTillAllowedPenetrationSimplifiedToi;
    cinfo.m_numToisTillAllowedPenetrationToi = m_numToisTillAllowedPenetrationToi;
    cinfo.m_numToisTillAllowedPenetrationToiHigher = m_numToisTillAllowedPenetrationToiHigher;
    cinfo.m_numToisTillAllowedPenetrationToiForced = m_numToisTillAllowedPenetrationToiForced;
    cinfo.m_enableDeactivation = m_wantDeactivation;
    cinfo.m_simulationType = m_simulationType;
    cinfo.m_frameMarkerPsiSnap = m_simulation->m_frameMarkerPsiSnap;
    cinfo.m_enableSimulationIslands = m_wantSimulationIslands;
    cinfo.m_processActionsInSingleThread = m_processActionsInSingleThread;
    cinfo.m_minDesiredIslandSize = m_minDesiredIslandSize;
    cinfo.m_fireCollisionCallbacks = (m_collisionCallbackUtil != HK_NULL);
}
#line 2080

void hkpWorld::shiftBroadPhase(hkVector4 const & shiftDistance, hkVector4 & effectiveShiftDistanceOut, CachedAabbUpdate cachedAabbUpdate)
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 3465
    HK_ASSERT2(0xf0df2dfe, !areCriticalOperationsLocked(), "You cannot call this function from a callback");
    HK_MONITOR_TIMER("TtBroadphase Shift");
    hkArray<hkpBroadPhaseHandlePair> newPairs;
    m_broadPhase->shiftBroadPhase(shiftDistance, effectiveShiftDistanceOut, newPairs);
    m_broadPhase->getOffsetLowHigh32bit(m_collisionInput->m_aabb32Info.m_bitOffsetLow, m_collisionInput->m_aabb32Info.m_bitOffsetHigh);
    m_broadPhaseExtents[0].add4(effectiveShiftDistanceOut);
    m_broadPhaseExtents[1].add4(effectiveShiftDistanceOut);
    lockCriticalOperations();
    m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(newPairs.begin()), newPairs.getSize(), getCollisionFilter());
    if (m_broadPhaseBorder)
    {
        hkpPhantom * const * phantoms = m_broadPhaseBorder->m_phantoms;
        for (int i = 0; i < 6; ++i)
        {
            hkpPhantom * phantom = phantoms[i];
            switch (phantom->getType())
            {
            case HK_PHANTOM_AABB:
                {
                    hkpAabbPhantom * aabbPhantom = static_cast<hkpAabbPhantom *>(phantom);
                    hkAabb & aabb = const_cast<hkAabb &>(aabbPhantom->getAabb());
                    aabb.m_min.add4(effectiveShiftDistanceOut);
                    aabb.m_max.add4(effectiveShiftDistanceOut);
                }
                break;
            case HK_PHANTOM_SIMPLE_SHAPE:
            case HK_PHANTOM_CACHING_SHAPE:
                {
                    hkpShapePhantom * shapePhantom = static_cast<hkpShapePhantom *>(phantom);
                    hkTransform & t = const_cast<hkTransform &>(shapePhantom->getTransform());
                    t.getTranslation().add4(effectiveShiftDistanceOut);
                }
                break;
            default:
#line 3508
                HK_ASSERT2(0x0f041604, 0, "Unknown Phantom Type");
                break;
            }
        }
    }
    else
    {
#line 3514
        HK_WARN(0xad906071, "No broad phase border exists. You need to handle out-of-broadphase objects manaully");
    }
    if (cachedAabbUpdate == SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS)
    {
        hkArray<hkpEntity *> bodies;
        hkpSimulationIsland const * fixed = getFixedIsland();
        hkArray<hkpSimulationIsland *> const & active = getActiveSimulationIslands();
        hkArray<hkpSimulationIsland *> const & inactive = getInactiveSimulationIslands();
        hkArray<hkpSimulationIsland const *> allEntities(active.getSize() + inactive.getSize() + 1);
        int numFixed = fixed ? 1 : 0;
        hkArrayBase<hkpSimulationIsland const *>::copy(allEntities.begin(), fixed ? &fixed : HK_NULL, numFixed);
        hkArrayBase<hkpSimulationIsland const *>::copy(allEntities.begin() + numFixed, active.begin(), active.getSize());
        hkArrayBase<hkpSimulationIsland const *>::copy(allEntities.begin() + numFixed + active.getSize(), inactive.begin(), inactive.getSize());
        for (int i = 0; i < allEntities.getSize(); ++i)
        {
            hkpSimulationIsland const * island = allEntities[i];
            for (int j = 0; j < island->getEntities().getSize(); ++j)
            {
                if (island->getEntities()[j]->m_collidable.m_shape != HK_NULL)
                {
                    bodies.pushBack(island->getEntities()[j]);
                }
            }
        }
        hkpEntityAabbUtil::entityBatchRecalcAabb(m_collisionInput, bodies.begin(), bodies.getSize());
    }
    unlockAndAttemptToExecutePendingOperations();
    HK_MONITOR_TIMER("Et");
}
#line 2165

/* ---------- Wave D Batch 6: updateCollisionFilterOnPhantom */

void hkpWorld::updateCollisionFilterOnPhantom(hkpPhantom * phantom, hkpUpdateCollectionFilterMode updateCollectionFilterMode)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::UpdateFilterOnPhantom op;
        op.m_phantom = phantom;
        op.m_updateShapeCollectionFilter = updateCollectionFilterMode;
        queueOperation(op);
        return;
    }
#line 508
    HK_ASSERT2(0x6c6fbb7e, phantom->getWorld() == this, "Trying to update a phantom that has not been added to the world");
    hkMultiThreadCheck::accessCheckWithParent(this ? &getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RO, phantom->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    lockCriticalOperations();
    HK_MONITOR_TIMER_LIST("LtUpdateFilterOnPhantom", "Stbroadphase");
    hkpCollidable * phantomCollidable = phantom->getCollidableRw();
    hkLocalArray<hkpBroadPhaseHandlePair> pairsOut(m_broadPhaseQuerySize);
    m_broadPhase->reQuerySingleObject(phantomCollidable->getBroadPhaseHandle(), pairsOut);
    HK_MONITOR_TIMER("StUpdateOverlaps");
    for (int i = 0; i < pairsOut.getSize(); ++i)
    {
#line 526
        HK_ASSERT2(0xf043defd, pairsOut[i].m_b != phantomCollidable->getBroadPhaseHandle(), "Error in Broadphase: query object returned in query result");
        if (pairsOut[i].m_b == phantomCollidable->getBroadPhaseHandle())
        {
            continue;
        }
        hkpCollidable * collidable = static_cast<hkpCollidable *>(static_cast<hkpTypedBroadPhaseHandle *>(pairsOut[i].m_b)->getOwner());
        hkWorld_updateFilterOnSinglePhantom(phantom, collidable, m_collisionFilter);
    }
    if (updateCollectionFilterMode)
    {
        HK_MONITOR_TIMER("StcollectionFilter");
        phantom->updateShapeCollectionFilter();
    }
    unlockAndAttemptToExecutePendingOperations();
    HK_MONITOR_TIMER("lt");
}
#line 2220

/* ---------- Wave D Batch 7: updateCollisionFilterOnWorld */

void hkpWorld::updateCollisionFilterOnWorld(hkpUpdateCollisionFilterOnWorldMode updateMode, hkpUpdateCollectionFilterMode updateShapeCollectionFilter)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::UpdateFilterOnWorld op;
        op.m_collisionFilterUpdateMode = updateMode;
        op.m_updateShapeCollectionFilter = updateShapeCollectionFilter;
        queueOperation(op);
        return;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    blockExecutingPendingOperations(true);
    HK_MONITOR_TIMER("TtUpdateFilterOnWorld");
    if (updateMode == HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK)
    {
        hkArray<hkpSimulationIsland *> const & activeIslands = getActiveSimulationIslands();
        for (int i = 0; i < activeIslands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = activeIslands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkpEntity * entity = entities[j];
                updateCollisionFilterOnEntity(entity, static_cast<hkpUpdateCollisionFilterOnEntityMode>(0), updateShapeCollectionFilter);
            }
        }
        for (int i = 0; i < m_inactiveSimulationIslands.getSize(); ++i)
        {
            hkArray<hkpEntity *> const & entities = m_inactiveSimulationIslands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkpEntity * entity = entities[j];
                updateCollisionFilterOnEntity(entity, static_cast<hkpUpdateCollisionFilterOnEntityMode>(0), updateShapeCollectionFilter);
            }
        }
    }
    else
    {
        lockCriticalOperations();
        hkArray<hkpSimulationIsland *> const * islands[2];
        islands[0] = &getActiveSimulationIslands();
        islands[1] = &m_inactiveSimulationIslands;
        for (int l = 0; l < 2; ++l)
        {
            hkInplaceArray<hkpAgentNnEntry *, 32> entriesToRemove;
            for (int i = 0; i < islands[l]->getSize(); ++i)
            {
                hkpSimulationIsland * island = (*islands[l])[i];
                hkpAgentNnTrack * track = &island->m_agentNnTrack;
                entriesToRemove.clear();
                for (int s = 0; s < track->m_sectors.getSize(); )
                {
                    hkpAgentNnSector * sector = track->m_sectors[s];
                    hkpAgentNnEntry * cur = sector->getBegin();
                    ++s;
                    hkpAgentNnEntry * end = (s == track->m_sectors.getSize()) ? hkAddByteOffset(cur, track->m_bytesUsedInLastSector) : sector->getEnd();
                    for ( ; cur < end; cur = hkAddByteOffset(cur, cur->m_size))
                    {
                        if (!getCollisionFilter()->isCollisionEnabled(*cur->m_collidable[0], *cur->m_collidable[1]))
                        {
                            goto remove_entry;
                        }
                        {
                            hkpCollidableQualityType colA = cur->m_collidable[0]->getQualityType();
                            hkpCollidableQualityType colB = cur->m_collidable[1]->getQualityType();
                            int result = getCollisionDispatcher()->getCollisionQualityIndex(colA, colB);
                            if (result == 0)
                            {
                                goto remove_entry;
                            }
                            if (updateShapeCollectionFilter == HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS)
                            {
                                hkAgentNnMachine_UpdateShapeCollectionFilter(cur, *getCollisionInput(), *island);
                            }
                        }
                        continue;
                    remove_entry:
                        entriesToRemove.pushBack(cur);
                        island->m_splitCheckRequested = 1;
                    }
                }
                while (entriesToRemove.getSize() != 0)
                {
                    hkpAgentNnEntry * entry = entriesToRemove.back();
                    entriesToRemove.popBack();
                    hkpWorldAgentUtil::removeAgentAndItsToiEvents(entry);
                }
            }
        }
        unlockCriticalOperations();
    }
    if (updateMode == HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK)
    {
        for (int i = 0; i < m_phantoms.getSize(); ++i)
        {
            hkpPhantom * phantom = m_phantoms[i];
            updateCollisionFilterOnPhantom(phantom, updateShapeCollectionFilter);
        }
    }
    blockExecutingPendingOperations(false);
    attemptToExecutePendingOperations(true);
    HK_MONITOR_TIMER("Et");
}
#line 2325

/* ---------- Wave D Batch 8: updateCollisionFilterOnEntity */

void hkpWorld::updateCollisionFilterOnEntity(hkpEntity * entity, hkpUpdateCollisionFilterOnEntityMode updateMode, hkpUpdateCollectionFilterMode updateShapeCollectionFilter)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::UpdateFilterOnEntity op;
        op.m_entity = entity;
        op.m_collisionFilterUpdateMode = updateMode;
        op.m_updateShapeCollectionFilter = updateShapeCollectionFilter;
        queueOperation(op);
        return;
    }
#line 606
    HK_ASSERT2(0xad000103, entity->getWorld() == this, "Error: updatingCollisionFilter on a body not inserted into this world.");
    hkMultiThreadCheck::accessCheckWithParent(this ? &getMultiThreadCheck() : HK_NULL, hkMultiThreadCheck::HK_ACCESS_RW, entity->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    HK_MONITOR_TIMER_LIST("LtUpdateFilterOnEntity", "Stinit");
    lockCriticalOperations();
    if (entity->isFixed())
    {
        entity->getLinkedCollidable()->sortEntries();
    }
    {
        hkInplaceArray<hkpBroadPhaseHandlePair, 128> newPairs(0);
        if (updateMode == HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK)
        {
            HK_MONITOR_TIMER("Stbroadphase");
            m_broadPhase->reQuerySingleObject(entity->getCollidable()->getBroadPhaseHandle(), newPairs);
            HK_MONITOR_TIMER("Stphantom");
            for (int i = 0; i < newPairs.getSize(); ++i)
            {
                void * col = static_cast<hkpTypedBroadPhaseHandle *>(newPairs[i].m_b)->getOwner();
                hkpPhantom * phantom = hkGetPhantom(static_cast<hkpCollidable *>(col));
                if (phantom != HK_NULL)
                {
                    hkWorld_updateFilterOnSinglePhantom(phantom, entity->getCollidableRw(), m_collisionFilter);
                    if (updateShapeCollectionFilter != HK_UPDATE_COLLECTION_FILTER_IGNORE_SHAPE_COLLECTIONS)
                    {
                        phantom->updateShapeCollectionFilter();
                    }
                    newPairs.removeAt(i--);
                }
            }
            hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = entity->getLinkedCollidable()->getCollisionEntriesDeterministicUnchecked();
            hkInplaceArray<hkpBroadPhaseHandlePair, 128> presentPairs(0);
            for (int i = 0; i < entries.getSize(); ++i)
            {
                hkpBroadPhaseHandlePair & pair = presentPairs.expandOne();
                pair.m_a = entries[i].m_agentEntry->getCollidableA()->getBroadPhaseHandle();
                pair.m_b = entries[i].m_agentEntry->getCollidableB()->getBroadPhaseHandle();
            }
            hkpTypedBroadPhaseDispatcher::removeDuplicates(presentPairs, newPairs);
#line 676
            HK_ASSERT(0xf0764312, presentPairs.getSize() == 0);
        }
        {
            HK_MONITOR_TIMER("StcheckAgts");
            hkpCollidableQualityType type = entity->getLinkedCollidable()->getQualityType();
            hkArray<hkpLinkedCollidable::CollisionEntry> & collisionEntries = entity->getLinkedCollidable()->getCollisionEntriesDeterministicUnchecked();
            for (int i = 0; i < collisionEntries.getSize(); ++i)
            {
                hkpLinkedCollidable::CollisionEntry & entry = collisionEntries[i];
                if (!getCollisionFilter()->isCollisionEnabled(*entity->getCollidable(), *entry.m_partner))
                {
                    goto remove_entry;
                }
                {
                    hkpCollidableQualityType result = entry.m_partner->getQualityType();
                    int typeB = getCollisionDispatcher()->getCollisionQualityIndex(type, result);
                    if (typeB == 0)
                    {
                        goto remove_entry;
                    }
                    if (updateShapeCollectionFilter == HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS)
                    {
                        hkpEntity * entityA = entity;
                        hkpEntity * entityB = static_cast<hkpEntity *>(entry.m_partner->getOwner());
                        hkpSimulationIsland * island = entityA->isFixed() ? entityB->getSimulationIsland() : entityA->getSimulationIsland();
                        hkAgentNnMachine_UpdateShapeCollectionFilter(entry.m_agentEntry, *getCollisionInput(), *island);
                    }
                }
                continue;
            remove_entry:
                {
                    int oldSize = collisionEntries.getSize();
                    hkpWorldAgentUtil::removeAgentAndItsToiEvents(entry.m_agentEntry);
#line 727
                    HK_ASSERT(0xf0ff002a, oldSize - 1 == collisionEntries.getSize());
                    --i;
                    entity->getSimulationIsland()->m_splitCheckRequested = 1;
                }
            }
        }
        if (newPairs.getSize() > 0)
        {
            HK_MONITOR_TIMER("StaddAgts");
            m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(&newPairs[0]), newPairs.getSize(), getCollisionFilter());
        }
        unlockAndAttemptToExecutePendingOperations();
    }
    HK_MONITOR_TIMER("lt");
}
#line 2420

/* ---------- Wave D Batch 9: addEntity, addEntityBatch, removeEntity, removeEntityBatch */

hkpEntity * hkpWorld::addEntity(hkpEntity * entity, hkpEntityActivation initialActivationState)
{
#line 788
    HK_ASSERT2(0x7f090345, entity, "You can not add a null entity to a world.");
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::AddEntity op;
        op.m_entity = entity;
        op.m_activation = initialActivationState;
        queueOperation(op);
        return HK_NULL;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 809
    HK_ASSERT2(0x3f9eb209, entity->getWorld() == HK_NULL, "You are trying to add an entity to a world, which has already been added to a world");
#line 810
    HK_ASSERT2(0xf0ff0030, entity->m_actions.isEmpty(), "Entity to add has already actions attached, this is wrong");
    hkpShape const * shape = entity->m_collidable.getShape();
    entity->setCachedShapeData(this, shape);
    if (entity->m_collidable.getMotionState() == HK_NULL)
    {
        hkMotionState * ms = entity->getMotionState();
        entity->m_collidable.setMotionState(ms);
    }
    hkMotionState * motionState = static_cast<hkpRigidBody *>(entity)->getRigidMotion()->getMotionState();
    hkSweptTransformUtil::setTimeInformation(0.0f, 0.0f, *motionState);
    entity->m_motion.m_deactivationNumInactiveFrames[0] = 0;
    entity->m_motion.m_deactivationNumInactiveFrames[1] = 0;
    allowCriticalOperations(false);
    m_lastEntityUid++;
    entity->m_uid = m_lastEntityUid;
    entity->addReference();
    hkpWorldOperationUtil::addEntitySI(this, entity, initialActivationState);
    {
        hkUint8 const * flags = m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag;
        entity->getMotion()->setWorldSelectFlagsNeg(
            flags[0],
            flags[1],
            m_dynamicsStepInfo.m_solverInfo.m_deactivationIntegrateCounter);
    }
    allowCriticalOperations(true);
    lockCriticalOperations();
    hkpWorldOperationUtil::addEntityBP(this, entity);
    hkpWorldCallbackUtil::fireEntityAdded(this, entity);
    hkpEntityCallbackUtil::fireEntityAdded(entity);
    unlockCriticalOperations();
    attemptToExecutePendingOperations(true);
    if (entity->m_numShapeKeysInContactPointProperties > 3)
    {
#line 888
        HK_WARN(0xac8755aa, "A body request more extended user datas, than half of what can be stored for ToiEvents for both bodies.");
    }
    return entity;
}
#line 2480

void hkpWorld::addEntityBatch(hkpEntity * const * entityBatch, int numEntities, hkpEntityActivation initialActivationState)
{
    if (numEntities == 0)
    {
        return;
    }
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::AddEntityBatch op;
        op.m_entities = const_cast<hkpEntity **>(entityBatch);
#line 906
        HK_ASSERT(0xf0ff0040, numEntities < HK_INVALID_OBJECT_INDEX);
        op.m_numEntities = static_cast<hkUint16>(numEntities);
        op.m_activation = initialActivationState;
        queueOperation(op);
        return;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
    HK_MONITOR_TIMER_LIST("LtAddEntities", "Stinit");
    lockCriticalOperations();
    hkLocalArray<hkpBroadPhaseHandle *> entityHandles(numEntities);
    hkLocalArray<hkAabb> aabbs(numEntities);
    bool hasMovable = false;
    hkpSimulationIsland * activeIsland;
    if (m_wantSimulationIslands)
    {
        activeIsland = new hkpSimulationIsland(this);
        activeIsland->m_splitCheckRequested = 1;
        if (initialActivationState == HK_ENTITY_ACTIVATION_ACTIVATE)
        {
            activeIsland->m_storageIndex = static_cast<hkUint16>(getActiveSimulationIslands().getSize());
            activeIsland->m_isInActiveIslandsArray = 1;
            activeIsland->m_activeMark = 1;
        }
        else
        {
            activeIsland->m_storageIndex = static_cast<hkUint16>(m_inactiveSimulationIslands.getSize());
            activeIsland->m_isInActiveIslandsArray = 0;
            activeIsland->m_activeMark = 0;
        }
    }
    else
    {
        activeIsland = getActiveSimulationIslands()[0];
        activeIsland->m_entities.reserve(activeIsland->m_entities.getSize() + numEntities);
    }
    {
        float hTol = getCollisionInput()->getTolerance() * 0.5f;
        for (int i = 0; i < numEntities; ++i)
        {
            hkpEntity * entity = entityBatch[i];
#line 961
            HK_ASSERT2(0xad5fbd63, entity, "You can not batch with a null entity to a world.");
#line 962
            HK_ASSERT2(0xad5fbd64, entity->getWorld() == HK_NULL, "You are trying to add an entity, which already belongs to an hkpWorld.");
            m_lastEntityUid++;
            entity->m_uid = m_lastEntityUid;
            entity->addReference();
            if (entity->getCollidable()->getMotionState() == HK_NULL)
            {
                entity->m_collidable.setMotionState(entity->getMotionState());
            }
            hkMotionState * motionState = static_cast<hkpRigidBody *>(entity)->getRigidMotion()->getMotionState();
            hkSweptTransformUtil::setTimeInformation(0.0f, 0.0f, *motionState);
            entity->m_motion.m_deactivationNumInactiveFrames[0] = 0;
            entity->m_motion.m_deactivationNumInactiveFrames[1] = 0;
            entity->setWorld(this);
            hkUint8 const * deactFlags = m_dynamicsStepInfo.m_solverInfo.m_deactivationNumInactiveFramesSelectFlag;
            entity->getMotion()->setWorldSelectFlagsNeg(
                deactFlags[0],
                deactFlags[1],
                m_dynamicsStepInfo.m_solverInfo.m_deactivationIntegrateCounter);
            if (entity->isFixed())
            {
                m_fixedIsland->internalAddEntity(entity);
            }
            else
            {
                hasMovable = true;
                activeIsland->internalAddEntity(entity);
            }
            hkpCollidable * colA = entity->getCollidableRw();
            hkpShape const * shape = colA->getShape();
            colA->m_boundingVolumeData.invalidate();
            if (shape != HK_NULL)
            {
                hkAabb * aabb = aabbs.expandByUnchecked(1);
                colA->getShape()->getAabb(colA->getTransform(), hTol, *aabb);
                entityHandles.pushBackUnchecked(colA->getBroadPhaseHandle());
                entity->setCachedShapeData(this, shape);
            }
        }
    }
    if (m_wantSimulationIslands)
    {
        if (hasMovable)
        {
            activeIsland->m_splitCheckFrameCounter = static_cast<hkUint8>(activeIsland->m_entities[0]->m_uid);
            hkArray<hkpSimulationIsland *> & islands = (initialActivationState == HK_ENTITY_ACTIVATION_ACTIVATE)
                ? const_cast<hkArray<hkpSimulationIsland *> &>(getActiveSimulationIslands())
                : m_inactiveSimulationIslands;
            islands.pushBack(activeIsland);
        }
        else
        {
            delete activeIsland;
        }
    }
    hkLocalArray<hkpBroadPhaseHandlePair> bpHandles(m_broadPhaseQuerySize);
    HK_MONITOR_TIMER("StBroadphase");
    m_broadPhase->addObjectBatch(entityHandles, aabbs, bpHandles);
    HK_MONITOR_TIMER("StCreateAgents");
    m_broadPhaseDispatcher->addPairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(bpHandles.begin()), bpHandles.getSize(), getCollisionFilter());
    HK_MONITOR_TIMER("StAddedCb");
    for (int i = 0; i < numEntities; ++i)
    {
        hkpEntity * entity = entityBatch[i];
        hkpWorldCallbackUtil::fireEntityAdded(this, entity);
        hkpEntityCallbackUtil::fireEntityAdded(entity);
    }
    unlockAndAttemptToExecutePendingOperations();
    HK_MONITOR_TIMER("lt");
}
#line 2600

hkBool hkpWorld::removeEntity(hkpEntity * entity)
{
#line 1057
    HK_ASSERT(0x72576e5f, entity);
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::RemoveEntity op;
        op.m_entity = entity;
        queueOperation(op);
        return false;
    }
#line 1068
    HK_ASSERT2(0x72576e5e, entity->getWorld() == this, "You are trying to remove an entity from a world to which it is not added");
    lockCriticalOperations();
    hkpWorldOperationUtil::removeEntityBP(this, entity);
#line 1079
    HK_ASSERT(0xad000095, 0 == entity->getLinkedCollidable()->getCollisionEntriesNonDeterministic().getSize());
    hkpWorldCallbackUtil::fireEntityRemoved(this, entity);
    hkpEntityCallbackUtil::fireEntityRemoved(entity);
#line 1089
    HK_ASSERT(0xad000210, entity->m_actions.isEmpty());
#line 1090
    HK_ASSERT(0xad000211, entity->m_constraintsMaster.isEmpty());
#line 1091
    HK_ASSERT(0xad000212, entity->m_constraintsSlave.isEmpty());
    allowCriticalOperations(false);
#line 1101
    HK_ASSERT(0xf0ff0041, entity->getWorld());
    hkpWorldOperationUtil::removeEntitySI(this, entity);
    if (entity->m_collidable.m_boundingVolumeData.hasAllocations())
    {
        entity->m_collidable.m_boundingVolumeData.deallocate();
    }
    if (entity->m_memSizeAndFlags == 0)
    {
        entity->deallocateInternalArrays();
    }
    entity->removeReference();
    allowCriticalOperations(true);
    unlockAndAttemptToExecutePendingOperations();
    return true;
}
#line 2645

void hkpWorld::removeEntityBatch(hkpEntity * const * entityBatch, int numEntities)
{
    if (numEntities < 1)
    {
        return;
    }
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::RemoveEntityBatch op;
        op.m_entities = const_cast<hkpEntity **>(entityBatch);
#line 1147
        HK_ASSERT(0xf0ff0043, numEntities < HK_INVALID_OBJECT_INDEX);
        op.m_numEntities = static_cast<hkUint16>(numEntities);
        queueOperation(op);
        return;
    }
    lockCriticalOperations();
    HK_MONITOR_TIMER_LIST("LtRemEntities", "StInit+CallBck");
    m_simulation->resetCollisionInformationForEntities(const_cast<hkpEntity **>(entityBatch), numEntities, this, hkpSimulation::RESET_TOI);
    {
        hkLocalArray<hkpBroadPhaseHandle *> handles(numEntities);
        {
            hkpEntity * const * entity = entityBatch;
            hkpEntity * const * end = entityBatch + numEntities;
            while (entity != end)
            {
#line 1169
                HK_ASSERT2(0xadb7d62a, *entity, "An HK_NULL found in the entity list for hkpWorld::removeEntityBatch");
#line 1170
                HK_ASSERT2(0xadb7d62b, (*entity)->getWorld() == this, "Trying to remove an entity which does not belong to this hkpWorld.");
                hkpCollidable * collidable = (*entity)->getCollidableRw();
                if (collidable->getShape() != HK_NULL)
                {
                    handles.pushBackUnchecked(collidable->getBroadPhaseHandle());
                }
                ++entity;
            }
        }
        if (handles.getSize() != 0)
        {
            HK_MONITOR_TIMER("StBroadPhase");
            hkLocalArray<hkpBroadPhaseHandlePair> deletedPairs(m_broadPhaseQuerySize);
            m_broadPhase->removeObjectBatch(handles, deletedPairs);
            HK_MONITOR_TIMER("StDelAgents");
            m_broadPhaseDispatcher->removePairs(reinterpret_cast<hkpTypedBroadPhaseHandlePair *>(deletedPairs.begin()), deletedPairs.getSize());
        }
    }
    HK_MONITOR_TIMER("StRemoveCb");
    {
        hkpEntity * const * entity = entityBatch;
        hkpEntity * const * end = entityBatch + numEntities;
        while (entity != end)
        {
            hkpWorldCallbackUtil::fireEntityRemoved(this, *entity);
            hkpEntityCallbackUtil::fireEntityRemoved(*entity);
            hkpWorldOperationUtil::removeEntitySI(this, *entity);
            if ((*entity)->m_collidable.m_boundingVolumeData.hasAllocations())
            {
                (*entity)->m_collidable.m_boundingVolumeData.deallocate();
            }
            if ((*entity)->m_memSizeAndFlags == 0)
            {
                (*entity)->deallocateInternalArrays();
            }
            (*entity)->removeReference();
            ++entity;
        }
    }
    HK_MONITOR_TIMER("lt");
    unlockAndAttemptToExecutePendingOperations();
}
#line 2710

/* ---------- Wave D Batch 10: addConstraint, ~hkpWorld */

hkpConstraintInstance * hkpWorld::addConstraint(hkpConstraintInstance * constraint)
{
#line 1358
    HK_ASSERT2(0x3c77f996, constraint->getData()->isValid(), "ConstraintInstance " << constraint << " with name: " << constraint->getName() << " is invalid!");
#line 1359
    HK_ASSERT2(0xad675544, (constraint->getData()->getType() < hkpConstraintData::BEGIN_CONSTRAINT_CHAIN_TYPES) ^ (constraint->getType() == hkpConstraintInstance::TYPE_CHAIN), "You're adding an inconsistent constraint which uses hkpConstraintChainData+hkpConstraintInstance or vice versa.");
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::AddConstraint op;
        op.m_constraint = constraint;
        queueOperation(op);
        return HK_NULL;
    }
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 1372
    HK_ASSERT2(0xad000103, constraint->getOwner() == HK_NULL, "Error: you are trying to add a constraint, that has already been added to some world");
    if (constraint->getData()->getType() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE)
    {
        hkpBreakableConstraintData * data = static_cast<hkpBreakableConstraintData *>(constraint->getDataRw());
        if (data->m_childRuntimeSize == 0)
        {
            hkpConstraintData::RuntimeInfo info;
            data->m_constraintData->getRuntimeInfo(true, info);
            data->m_childRuntimeSize = static_cast<hkUint16>(info.m_sizeOfExternalRuntime);
            data->m_childNumSolverResults = static_cast<hkUint16>(info.m_numSolverResults);
        }
    }
    hkpConstraintInstance * ret;
    lockCriticalOperations();
    hkBool warnAfter = constrainedDynamicBodiesCanCollide(this, constraint);
    unlockCriticalOperations();
    blockExecutingPendingOperations(true);
    constraint->pointNullsToFixedRigidBody();
    m_lastConstraintUid++;
    constraint->m_uid = m_lastConstraintUid;
    {
        ret = hkpWorldOperationUtil::addConstraintImmediately(this, constraint, hkpWorldOperationUtil::FIRE_CALLBACKS);
    }
    if (constraint->getType() == hkpConstraintInstance::TYPE_CHAIN)
    {
        hkpConstraintChainInstance * chain = static_cast<hkpConstraintChainInstance *>(constraint);
        if (chain->m_action->getWorld() == HK_NULL)
        {
            addAction(chain->m_action);
        }
#line 1450
        HK_ASSERT2(0xad7877dd, chain->m_chainedEntities.getSize() - 1 <= chain->getData()->getNumConstraintInfos(), "hkpConstraintChainInstance requires more constraintInfos than it has in its hkpConstraintChainData (it has too many hkEntities).");
#line 1451
        HK_ASSERT2(0xad7877de, chain->m_chainedEntities.getSize() >= 2, "hkpConstraintChainInstance has less than 2 chained bodies.");
        if (chain->m_chainedEntities.getSize() - 1 < chain->getData()->getNumConstraintInfos())
        {
#line 1454
            HK_WARN(0xad7877de, "hkpConstraintChainInstance does not use all ConstraintInfos supplied in its hkConstralintChainData.");
        }
    }
    blockExecutingPendingOperations(false);
    attemptToExecutePendingOperations(false);
    lockCriticalOperations();
    hkBool before = constrainedDynamicBodiesCanCollide(this, constraint);
    warnIfConstrainedDynamicBodiesCanCollide(constraint, warnAfter, before);
    unlockAndAttemptToExecutePendingOperations();
    return ret;
}
#line 2775

hkpWorld::~hkpWorld()
{
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW); }
#line 209
    HK_ASSERT2(0xf0df2321, m_isLocked == 0, "You cannot delete the world when its locked, use markForWrite instead");
#line 212
    HK_ASSERT(0xad000086, !areCriticalOperationsLocked() && !m_pendingOperationsCount);
    delete reinterpret_cast<hkpMtThreadStructure *>(m_multithreadedSimulationJobData);
    m_maintenanceMgr->removeReference();
    m_maintenanceMgr = HK_NULL;
    if (m_modifyConstraintCriticalSection)
    {
        delete m_modifyConstraintCriticalSection;
        m_modifyConstraintCriticalSection = HK_NULL;
    }
    if (m_propertyMasterLock)
    {
        delete m_propertyMasterLock;
        m_propertyMasterLock = HK_NULL;
    }
    if (m_islandDirtyListCriticalSection)
    {
        delete m_islandDirtyListCriticalSection;
        m_islandDirtyListCriticalSection = HK_NULL;
    }
    m_memoryWatchDog = HK_NULL;
    removeAll();
    removeEntity(m_fixedRigidBody);
    m_fixedRigidBody = HK_NULL;
    hkpWorldOperationUtil::removeIslandFromDirtyList(this, m_fixedIsland);
    delete m_fixedIsland;
    m_fixedIsland = HK_NULL;
    hkpWorldCallbackUtil::fireWorldDeleted(this);
    m_broadPhase->removeReference();
    m_broadPhase = HK_NULL;
    m_collisionDispatcher->removeReference();
    m_collisionDispatcher = HK_NULL;
    delete m_broadPhaseDispatcher;
    if (m_broadPhaseBorder)
    {
        m_broadPhaseBorder->removeReference();
    }
    delete m_phantomBroadPhaseListener;
    delete m_entityEntityBroadPhaseListener;
    delete m_broadPhaseBorderListener;
    m_collisionFilter->removeReference();
    m_convexListFilter->removeReference();
    delete m_collisionInput->m_config;
    delete m_collisionInput;
    m_simulation->removeReference();
    hkpDebugInfoOnPendingOperationQueues::cleanup(this);
    delete m_pendingOperations;
    if (m_kdTreeManager)
    {
        m_kdTreeManager->removeReference();
    }
}
#line 2835

hkpConstraintAtom * hkpWorldConstraintUtil::getTerminalAtom(hkConstraintInternal const * ci)
{
    hkpConstraintAtom * atom = const_cast<hkpConstraintAtom *>(ci->m_atoms);
    while (true)
    {
        if (!atom->isModifierType())
        {
            break;
        }
        hkpModifierConstraintAtom * modifier = static_cast<hkpModifierConstraintAtom *>(atom);
        atom = modifier->m_child;
    }
    return atom;
}

/* ---------- Wave D Batch 11: calcContentStatistics */

void hkpWorld::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->m_currentObject = getCollisionInput();
    if (this) { m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO); }
    hkArray<hkpSimulationIsland *> const & activeIslands = getActiveSimulationIslands();
    collector->addArray("activeIslands", activeIslands);
    for (int i = activeIslands.getSize() - 1; i >= 0; --i)
    {
        hkpSimulationIsland * island = activeIslands[i];
        collector->addReferencedObject("Active", island, 0);
    }
    collector->addArray("inactiveIslands", m_inactiveSimulationIslands);
    for (int i = m_inactiveSimulationIslands.getSize() - 1; i >= 0; --i)
    {
        hkpSimulationIsland * island = m_inactiveSimulationIslands[i];
        collector->addReferencedObject("Inactive", island, 0);
    }
    collector->addReferencedObject("Fixed", m_fixedIsland, 0);
    collector->addArray("PhantomPtrs", m_phantoms);
    for (int i = 0; i < m_phantoms.getSize(); ++i)
    {
        collector->addReferencedObject("Phantoms", m_phantoms[i], 0);
    }
    collector->addNormalChunk("modifyConstraintCriticalSection", m_modifyConstraintCriticalSection, sizeof(hkCriticalSection), 0);
    collector->addNormalChunk("islandDirtyListCriticalSection", m_islandDirtyListCriticalSection, sizeof(hkCriticalSection), 0);
    collector->addNormalChunk("propertyMasterLock", m_propertyMasterLock, sizeof(hkCriticalSection), 0);
    collector->addNormalChunk("multithreadedSimulationJobData", m_multithreadedSimulationJobData, sizeof(hkpMtThreadStructure), 0);
    if (m_pendingOperationQueues != HK_NULL)
    {
        hkpDebugInfoOnPendingOperationQueues * q = m_pendingOperationQueues;
        while (q != HK_NULL)
        {
            collector->addNormalChunk("pendingOperationQueues", m_pendingOperationQueues, sizeof(hkpDebugInfoOnPendingOperationQueues), 0);
            if (m_pendingOperationQueues->m_pending != HK_NULL)
            {
                collector->addArray("pendingOperationQueuesArray", *m_pendingOperationQueues->m_pending);
            }
            q = q->m_nextQueue;
        }
    }
    collector->pushDir("Internal");
    collector->addReferencedObject("Simulation", m_simulation, 0);
    collector->addArray("DirtyIslPtr", m_dirtySimulationIslands);
    collector->addReferencedObject("MaintnceMgr", m_maintenanceMgr, 0);
    collector->addNormalChunk("OpQueue", m_pendingOperations, sizeof(hkpWorldOperationQueue), 0);
    collector->pushDir("OpQueue");
    collector->addArray("IslandMerges", m_pendingOperations->m_islandMerges);
    collector->addArray("BodyOperations", m_pendingOperations->m_pendingBodyOperations);
    collector->popDir();
    collector->addReferencedObject("broadPhaseBorder", m_broadPhaseBorder, 0);
    collector->pushDir("Collide");
    collector->addReferencedObject("Broadphase", getBroadPhase(), 0);
    collector->addNormalChunk("BpDispatch", m_broadPhaseDispatcher, sizeof(hkpTypedBroadPhaseDispatcher), 0);
    collector->addNormalChunk("BpDispatch", m_entityEntityBroadPhaseListener, sizeof(hkpEntityEntityBroadPhaseListener), 0);
    collector->addNormalChunk("BpDispatch", m_phantomBroadPhaseListener, sizeof(hkpPhantomBroadPhaseListener), 0);
    collector->addNormalChunk("BpDispatch", m_broadPhaseBorderListener, sizeof(hkpBroadPhaseBorderListener), 0);
    collector->addNormalChunk("CollInput", m_collisionInput, sizeof(hkpProcessCollisionInput), 0);
    if (m_collisionInput != HK_NULL)
    {
        collector->addNormalChunk("collisionAgentConfig", m_collisionInput->m_config, sizeof(hkpCollisionAgentConfig), 0);
    }
    collector->addReferencedObject("Filter", m_collisionFilter, 0);
    collector->addReferencedObject("convexListFilter", m_convexListFilter, 0);
    collector->addReferencedObject("Dispatcher", m_collisionDispatcher, 0);
    collector->popDir();
    collector->popDir();
    collector->pushDir("Listeners");
    collector->addArray("EntLisPtr", m_entityListeners);
    collector->addArray("PhantLisPtr", m_phantomListeners);
    collector->addArray("ConstrLisPtr", m_constraintListeners);
    collector->addArray("WldDelLisPtr", m_worldDeletionListeners);
    collector->addArray("IslActLisPtr", m_islandActivationListeners);
    collector->addArray("PstSimLisPtr", m_worldPostSimulationListeners);
    collector->addArray("PstIntLisPtr", m_worldPostIntegrateListeners);
    collector->addArray("PstColLisPtr", m_worldPostCollideListeners);
    collector->addArray("PstIntLisPtr", m_islandPostIntegrateListeners);
    collector->addArray("CollLisPtr", m_contactListeners);
    collector->popDir();
    collector->m_currentObject = HK_NULL;
}
#line 2915

/* ---------- Wave D Batch 12: hkpWorld::hkpWorld */

hkpWorld::hkpWorld(hkpWorldCinfo const & info, unsigned int sdkVersion)
{
    m_lastEntityUid = 0xffffffff;
    m_lastConstraintUid = 0xffffffff;
    m_isLocked = 0;
    m_assertOnRunningOutOfSolverMemory = true;
    m_compressedMeshShapeOnSpu = false;
    {
        float unitScale = 0.016f;
        float gravityLen = info.m_gravity.length3();
        if (gravityLen > 0.0f)
        {
            float minTolThresh;
            float maxTol;
            float minRest;
            minTolThresh = 0.5f * gravityLen * unitScale * unitScale;
            if (minTolThresh > info.m_collisionTolerance * 2.0f)
            {
#line 2962
                HK_WARN(0xf0de4354, "Your m_collisionTolerance seems to be very small");
            }
            maxTol = 0.5f * gravityLen * 10.0f * unitScale * 10.0f * unitScale;
            if (maxTol < info.m_collisionTolerance)
            {
#line 2967
                HK_WARN(0xf0de4355, "Your m_collisionTolerance seems to be very big");
            }
            minRest = 1.0f * unitScale * gravityLen;
            if (minRest > info.m_contactRestingVelocity)
            {
#line 2973
                HK_WARN(0xf0de4356, "Your m_contactRestingVelocity seems to be too small");
            }
        }
    }
    m_pendingOperations = new hkpWorldOperationQueue(this);
    m_pendingOperationQueues = HK_NULL;
    hkpDebugInfoOnPendingOperationQueues::init(this);
    m_pendingOperationsCount = 0;
    m_pendingBodyOperationsCount = 0;
    m_criticalOperationsLockCount = 0;
    m_criticalOperationsLockCountForPhantoms = 0;
    m_blockExecutingPendingOperations = false;
    m_criticalOperationsAllowed = true;
    m_modifyConstraintCriticalSection = HK_NULL;
    m_propertyMasterLock = HK_NULL;
    m_islandDirtyListCriticalSection = HK_NULL;
    m_pendingOperationQueueCount = 1;
    m_destructionWorld = HK_NULL;
    m_broadPhaseExtents[0] = info.m_broadPhaseWorldAabb.m_min;
    m_broadPhaseExtents[1] = info.m_broadPhaseWorldAabb.m_max;
#line 3005
    HK_ASSERT2(0x465fe452, info.m_broadPhaseNumMarkers == 0, "There is currently an issue with markers that can cause a crash. You should disable markers until this is fixed");
    m_broadPhaseNumMarkers = info.m_broadPhaseNumMarkers;
#line 3008
    HK_ASSERT2(0x1570b067, m_broadPhaseExtents[0].allLessThan3(m_broadPhaseExtents[1]), "Each axis of world size MUST be > 0.0 !");
    m_broadPhase = hkpBroadPhase::m_defaultCreationFunction(m_broadPhaseExtents[0], m_broadPhaseExtents[1], info.m_broadPhaseNumMarkers);
    m_broadPhaseQuerySize = info.m_broadPhaseQuerySize;
    m_broadPhaseUpdateSize = m_broadPhaseQuerySize / 2;
    m_sizeOfToiEventQueue = info.m_sizeOfToiEventQueue;
    markForWrite();
    if (sdkVersion != 0x11170)
    {
#line 3023
        HK_ERROR(0x53c94b42, "** Havok libs built with version [" << 0x11170 << "], used with code built with [" << sdkVersion << "]. **");
    }
    m_gravity = info.m_gravity;
    hkpWeldingUtility::initWeldingTable(info.m_snapCollisionToConvexEdgeThreshold, info.m_snapCollisionToConcaveEdgeThreshold);
    m_snapCollisionToConvexEdgeThreshold = info.m_snapCollisionToConvexEdgeThreshold;
    m_snapCollisionToConcaveEdgeThreshold = info.m_snapCollisionToConvexEdgeThreshold;
    m_enableToiWeldRejection = info.m_enableToiWeldRejection;
    m_shouldActivateOnRigidBodyTransformChange = info.m_shouldActivateOnRigidBodyTransformChange;
    m_toiCollisionResponseRotateNormal = info.m_toiCollisionResponseRotateNormal;
    m_maxSectorsPerCollideTask = info.m_maxSectorsPerCollideTask;
    m_processToisMultithreaded = info.m_processToisMultithreaded;
    m_maxEntriesPerToiCollideTask = info.m_maxEntriesPerToiCollideTask;
    m_maxNumToiCollisionPairsSinglethreaded = info.m_maxNumToiCollisionPairsSinglethreaded;
    m_deactivationReferenceDistance = info.m_deactivationReferenceDistance;
    {
        hkpSolverInfo & si = m_dynamicsStepInfo.m_solverInfo;
        si.m_one = 1.0f;
        si.setTauAndDamping(info.m_solverTau, info.m_solverDamp);
        si.m_contactRestingVelocity = info.m_contactRestingVelocity;
        si.m_numSteps = info.m_solverIterations;
        si.m_invNumSteps = 1.0f / static_cast<float>(info.m_solverIterations);
        si.m_numMicroSteps = info.m_solverMicrosteps;
        si.m_invNumMicroSteps = 1.0f / static_cast<float>(info.m_solverMicrosteps);
        si.m_forceCoherentConstraintOrderingInSolver = info.m_forceCoherentConstraintOrderingInSolver;
        si.m_deactivationNumInactiveFramesSelectFlag[0] = info.m_deactivationNumInactiveFramesSelectFlag0;
        si.m_deactivationNumInactiveFramesSelectFlag[1] = info.m_deactivationNumInactiveFramesSelectFlag1;
        si.m_deactivationIntegrateCounter = info.m_deactivationIntegrateCounter;
        si.m_deltaTime = 0.0f;
        si.m_invDeltaTime = 0.0f;
        float fixedDt = 0.016f;
        float gravLen = info.m_gravity.length3();
        if (gravLen == 0.0f)
        {
            gravLen = 9.81f;
        }
        float gravScaled = gravLen * 0.1f;
        for (int i = 0; i < 6; ++i)
        {
            float linFactor;
            float angF;
            switch (i)
            {
            case 0:
            case 1:
                linFactor = 1.1920929e-7f;
                angF = 0.0f;
                break;
            case 2:
                linFactor = 0.01f;
                angF = 0.08f;
                break;
            case 3:
                linFactor = 0.017f;
                angF = 0.2f;
                break;
            case 4:
                linFactor = 0.02f;
                angF = 0.3f;
                break;
            default:
                linFactor = 0.025f;
                angF = 0.4f;
                break;
            }
            hkpSolverInfo::DeactivationInfo & di = si.m_deactivationInfo[i];
            float vLin = gravLen * linFactor;
            float angVelRatio = (gravLen * angF) / vLin;
            di.m_slowObjectVelocityMultiplier = 1.0f - fixedDt * si.m_invNumSteps * angVelRatio;
            di.m_invVelocityThreshold = 1.0f / vLin;
            di.m_invAngularVelocityThreshold = 1.0f / (gravScaled * vLin);
            if (angF > 0.0f)
            {
                di.m_relativeSleepVelocityThreshold = (fixedDt * si.m_invNumSteps) / angF;
            }
            else
            {
                di.m_relativeSleepVelocityThreshold = 2.1267625e37f;
            }
            float refDist = info.m_deactivationReferenceDistance;
            di.m_maxDistSqrd[0] = refDist * refDist;
            di.m_maxDistSqrd[1] = (refDist * 4.0f) * (refDist * 4.0f);
            refDist = 0.03f;
            di.m_maxRotSqrd[0] = hkHalf((refDist * 2.0f) * (refDist * 2.0f));
            di.m_maxRotSqrd[1] = hkHalf((refDist * 8.0f) * (refDist * 8.0f));
        }
    }
    m_memoryWatchDog = info.m_memoryWatchDog;
    m_wantSimulationIslands = info.m_enableSimulationIslands;
    m_wantDeactivation = info.m_enableDeactivation;
    if (!m_wantSimulationIslands && m_wantDeactivation)
    {
        m_wantDeactivation = false;
#line 3160
        HK_WARN(0xad678954, "Cannot use deactivation when not using simulation islands. Deactivation disabled.");
    }
    m_processActionsInSingleThread = info.m_processActionsInSingleThread;
    m_broadPhaseDispatcher = new hkpTypedBroadPhaseDispatcher();
    m_phantomBroadPhaseListener = new hkpPhantomBroadPhaseListener();
    m_entityEntityBroadPhaseListener = new hkpEntityEntityBroadPhaseListener(this);
    m_broadPhaseBorderListener = new hkpBroadPhaseBorderListener();
    m_broadPhaseDispatcher->setBroadPhaseListener(m_phantomBroadPhaseListener, 1, 2);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_phantomBroadPhaseListener, 2, 1);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_phantomBroadPhaseListener, 2, 2);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_entityEntityBroadPhaseListener, 1, 1);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_broadPhaseBorderListener, 1, 3);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_broadPhaseBorderListener, 3, 1);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_broadPhaseBorderListener, 2, 3);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_broadPhaseBorderListener, 3, 2);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_broadPhaseBorderListener, 3, 3);
    {
        hkpContactMgrFactory * defaultFactory = new hkpSimpleConstraintContactMgr::Factory(this);
        m_collisionDispatcher = new hkpCollisionDispatcher(hkpNullAgent::createNullAgent, defaultFactory);
        defaultFactory->removeReference();
        if (info.m_collisionFilter == HK_NULL)
        {
            m_collisionFilter = new hkpNullCollisionFilter();
        }
        else
        {
            m_collisionFilter = info.m_collisionFilter;
            m_collisionFilter->addReference();
        }
        if (info.m_convexListFilter == HK_NULL)
        {
            m_convexListFilter = new hkpDefaultConvexListFilter();
        }
        else
        {
            m_convexListFilter = info.m_convexListFilter;
            m_convexListFilter->addReference();
        }
        m_collisionInput = new hkpProcessCollisionInput();
        hkpProcessCollisionInput * ci = m_collisionInput;
        ci->m_weldClosestPoints = false;
        ci->m_dispatcher = m_collisionDispatcher;
        ci->m_tolerance = info.m_collisionTolerance;
        ci->m_filter = m_collisionFilter;
        ci->m_convexListFilter = m_convexListFilter;
        m_contactPointGeneration = info.m_contactPointGeneration;
        ci->m_processingFlagB = info.m_allowToSkipConfirmedCallbacks;
        ci->m_config = new hkpCollisionAgentConfig();
        ci->m_config->m_iterativeLinearCastEarlyOutDistance = info.m_iterativeLinearCastEarlyOutDistance;
        ci->m_config->m_iterativeLinearCastMaxIterations = info.m_iterativeLinearCastMaxIterations;
        ci->m_processingFlagA = info.m_enableDeprecatedWelding;
        ci->m_createPredictiveAgents = 0;
        ci->m_collisionQualityInfo = ci->m_dispatcher->getCollisionQualityInfo(1);
        ci->m_stepInfo.set(0.0f, 0.0f);
        hkVector4 extentSize;
        extentSize.setSub4(info.m_broadPhaseWorldAabb.m_max, info.m_broadPhaseWorldAabb.m_min);
        hkVector4 invWorldExt;
        invWorldExt.set(1.0f / extentSize(0), 1.0f / extentSize(1), 1.0f / extentSize(2), 0.0f);
        ci->m_aabb32Info.m_bitScale.setMul4(2147352576.0f, invWorldExt);
        ci->m_aabb32Info.m_bitOffsetLow.setNeg4(info.m_broadPhaseWorldAabb.m_min);
        hkVector4 halfStep;
        halfStep.setMul4(4.6568971e-10f, extentSize);
        ci->m_aabb32Info.m_bitOffsetHigh.setAdd4(ci->m_aabb32Info.m_bitOffsetLow, halfStep);
        hkVector4 zero;
        zero.setZero4();
        ci->m_aabb32Info.m_bitScale.setW(zero);
        ci->m_aabb32Info.m_bitOffsetLow.setW(zero);
        ci->m_aabb32Info.m_bitOffsetHigh.setW(zero);
        m_broadPhase->set32BitOffsetAndScale(ci->m_aabb32Info.m_bitOffsetLow, ci->m_aabb32Info.m_bitOffsetHigh, ci->m_aabb32Info.m_bitScale);
    }
    hkWorld_setupContactMgrFactories(this, getCollisionDispatcher());
    if (m_forceMultithreadedSimulation)
    {
        hkpWorldCinfo & cinfo = const_cast<hkpWorldCinfo &>(info);
        cinfo.m_simulationType = hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED;
    }
    m_minDesiredIslandSize = 0;
    m_simulationType = info.m_simulationType;
    switch (m_simulationType)
    {
    case hkpWorldCinfo::SIMULATION_TYPE_DISCRETE:
        m_simulation = new hkpSimulation(this);
        break;
    case hkpWorldCinfo::SIMULATION_TYPE_CONTINUOUS:
        m_simulation = new hkpContinuousSimulation(this);
        break;
    case hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED:
        m_modifyConstraintCriticalSection = new hkCriticalSection(4000);
        m_propertyMasterLock = new hkCriticalSection(4000);
        m_simulation = new hkpMultiThreadedSimulation(this);
        m_minDesiredIslandSize = info.m_minDesiredIslandSize;
        break;
    default:
#line 3307
        HK_ASSERT2(0xf032ed54, 0, "Invalid simulation type. Please select a valid type.");
        break;
    }
    m_islandDirtyListCriticalSection = new hkCriticalSection(4000);
    m_simulation->m_frameMarkerPsiSnap = info.m_frameMarkerPsiSnap;
    {
        float gravLength = m_gravity.length3();
        if (gravLength == 0.0f)
        {
            gravLength = 9.81f;
        }
#line 3326
        HK_ASSERT2(0xaf2141e0, info.m_numToisTillAllowedPenetrationSimplifiedToi > 1.0f, "m_numToisTillAllowedPenetrationSimplifiedToi has to be > 1.0");
#line 3327
        HK_ASSERT2(0xaf2141e1, info.m_numToisTillAllowedPenetrationToi > 1.0f, "m_numToisTillAllowedPenetrationToi has to be > 1.0");
#line 3328
        HK_ASSERT2(0xaf2141e2, info.m_numToisTillAllowedPenetrationToiHigher > 1.0f, "m_numToisTillAllowedPenetrationToiHigher has to be > 1.0");
#line 3329
        HK_ASSERT2(0xaf2141e3, info.m_numToisTillAllowedPenetrationToiForced > 1.0f, "m_numToisTillAllowedPenetrationToiForced has to be > 1.0");
        m_numToisTillAllowedPenetrationSimplifiedToi = info.m_numToisTillAllowedPenetrationSimplifiedToi;
        m_numToisTillAllowedPenetrationToi = info.m_numToisTillAllowedPenetrationToi;
        m_numToisTillAllowedPenetrationToiHigher = info.m_numToisTillAllowedPenetrationToiHigher;
        m_numToisTillAllowedPenetrationToiForced = info.m_numToisTillAllowedPenetrationToiForced;
        hkpCollisionDispatcher::InitCollisionQualityInfo qinfo;
        qinfo.m_gravityLength = gravLength;
        qinfo.m_collisionTolerance = m_collisionInput->m_tolerance;
        qinfo.m_minDeltaTime = info.m_expectedMinPsiDeltaTime;
        qinfo.m_maxLinearVelocity = info.m_expectedMaxLinearVelocity;
        qinfo.m_numToisTillAllowedPenetrationSimplifiedToi = info.m_numToisTillAllowedPenetrationSimplifiedToi;
        qinfo.m_numToisTillAllowedPenetrationToi = info.m_numToisTillAllowedPenetrationToi;
        qinfo.m_numToisTillAllowedPenetrationToiHigher = info.m_numToisTillAllowedPenetrationToiHigher;
        qinfo.m_numToisTillAllowedPenetrationToiForced = info.m_numToisTillAllowedPenetrationToiForced;
        qinfo.m_enableContinuousPhysics = (info.m_simulationType >= hkpWorldCinfo::SIMULATION_TYPE_CONTINUOUS);
        qinfo.m_enableNegativeManifoldTimDistance = (info.m_contactPointGeneration == hkpWorldCinfo::CONTACT_POINT_REJECT_MANY);
        qinfo.m_enableNegativeCreateContact = (info.m_contactPointGeneration >= hkpWorldCinfo::CONTACT_POINT_REJECT_DUBIOUS);
        qinfo.m_defaultConstraintPriority = hkpConstraintInstance::PRIORITY_PSI;
        qinfo.m_toiConstraintPriority = hkpConstraintInstance::PRIORITY_TOI;
        qinfo.m_toiHigherConstraintPriority = hkpConstraintInstance::PRIORITY_TOI_HIGHER;
        qinfo.m_toiForcedConstraintPriority = hkpConstraintInstance::PRIORITY_TOI_FORCED;
        qinfo.m_enableToiWeld = info.m_enableToiWeldRejection;
        m_collisionDispatcher->initCollisionQualityInfo(qinfo);
        hkpCollisionDispatcher * colDisp = m_collisionDispatcher;
        m_collisionInput->m_collisionQualityInfo = colDisp->getCollisionQualityInfo(1);
    }
    m_fixedIsland = new hkpSimulationIsland(this);
    m_fixedIsland->m_storageIndex = 0xffff;
    m_fixedIsland->m_activeMark = 0;
    m_fixedIsland->m_isInActiveIslandsArray = 0;
    m_fixedIsland->m_allowIslandLocking = 1;
    if (!m_wantSimulationIslands)
    {
        hkpSimulationIsland * island = new hkpSimulationIsland(this);
        m_activeSimulationIslands.pushBack(island);
        island->m_storageIndex = 0;
    }
    {
        hkpRigidBodyCinfo bodyInfo;
        bodyInfo.m_motionType = hkpMotion::MOTION_FIXED;
        bodyInfo.m_mass = 0.0f;
        m_fixedRigidBody = new hkpRigidBody(bodyInfo);
    }
    addEntity(m_fixedRigidBody, HK_ENTITY_ACTIVATION_ACTIVATE);
    m_fixedRigidBody->removeReference();
    m_dynamicsStepInfo.m_stepInfo.set(0.0f, 1.0f / 60.0f);
    m_collisionInput->m_dynamicsStepInfo = &m_dynamicsStepInfo;
    m_broadPhase->markForWrite();
    if (info.m_broadPhaseBorderBehaviour != hkpWorldCinfo::BROADPHASE_BORDER_DO_NOTHING)
    {
        m_broadPhaseBorder = new hkpBroadPhaseBorder(this, info.m_broadPhaseBorderBehaviour, info.m_mtPostponeAndSortBroadPhaseBorderCallbacks);
    }
    else
    {
        m_broadPhaseBorder = HK_NULL;
    }
    m_maintenanceMgr = new hkpDefaultWorldMaintenanceMgr();
    m_maintenanceMgr->init(this);
    m_collisionCallbackUtil = HK_NULL;
    if (info.m_fireCollisionCallbacks)
    {
        hkpCollisionCallbackUtil::addCollisionCallbackUtil(this);
    }
    if (info.m_useKdTree)
    {
        m_kdTreeManager = new hkpKdTreeWorldManager(this, hkpKdTreeWorldManager::BEHAVIOR_SET_OUT_OF_DATE);
        m_autoUpdateTree = info.m_autoUpdateKdTree;
    }
    else if (info.m_useMultipleTree)
    {
        m_kdTreeManager = reinterpret_cast<hkpKdTreeWorldManager *>(new hkpAabbTreeWorldManager(this, info.m_treeUpdateType, 0.0f));
        m_autoUpdateTree = info.m_autoUpdateKdTree;
    }
    else
    {
        m_kdTreeManager = HK_NULL;
    }
    unmarkForWrite();
    if (info.m_simulationType != hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED)
    {
        m_multiThreadCheck.disableChecks();
    }
    m_multithreadedSimulationJobData = reinterpret_cast<hkpMultithreadedSimulationJobData *>(new hkpMtThreadStructure());
    hkpJacobianSchema::verifySchemaInfoArrays();
}
#line 3220
