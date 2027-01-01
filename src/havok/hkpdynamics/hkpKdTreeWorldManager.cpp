/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkpdynamics\hkpKdTreeWorldManager.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkJobThreadPool.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkWin32Semaphore.h"
#include "havok/hkinternal/hkKdTree.h"
#include "havok/hkinternal/hkKdTreeBuildingUtils.h"
#include "havok/hkinternal/hkKdTreeUtils.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollidableMediator.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpKdTreeCollidableRaycaster.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Util\\KdTree\\hkpKdTreeWorldManager.cpp"

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpKdTreeWorldManager::hkpKdTreeWorldManager(hkpWorld * world, ObjectRemovedBehavior objectRemovedBehavior)
    : m_world(world)
    , m_mustUpdateTree(true)
    , m_objectRemovedBehavior(objectRemovedBehavior)
{
    m_type = MANAGER_KDTREE;
    m_world->addEntityListener(this);
    m_world->addPhantomListener(this);
}

hkpKdTreeWorldManager::~hkpKdTreeWorldManager()
{
    m_world->removeEntityListener(this);
    m_world->removePhantomListener(this);
    delete m_tree;
}

void hkpKdTreeWorldManager::removeObjectFromTree(hkpWorldObject const * object)
{
    hkUlong primitiveId = reinterpret_cast<hkUlong>(object->getCollidable());
    m_tree->invalidatePrimitive(primitiveId);
}

void hkpKdTreeWorldManager::entityAddedCallback(hkpEntity *)
{
    m_mustUpdateTree = true;
}

void hkpKdTreeWorldManager::entityRemovedCallback(hkpEntity * entity)
{
    if (m_objectRemovedBehavior == BEHAVIOR_SET_OUT_OF_DATE)
    {
        m_mustUpdateTree = true;
    }
    else
    {
        removeObjectFromTree(entity);
    }
}

void hkpKdTreeWorldManager::entitySetMotionTypeCallback(hkpEntity *)
{
}

void hkpKdTreeWorldManager::phantomAddedCallback(hkpPhantom * phantom)
{
    if (phantom->getCollidable()->getShape())
    {
        m_mustUpdateTree = true;
    }
}

void hkpKdTreeWorldManager::phantomRemovedCallback(hkpPhantom * phantom)
{
    if (phantom->getCollidable()->getShape())
    {
        if (m_objectRemovedBehavior == BEHAVIOR_SET_OUT_OF_DATE)
        {
            m_mustUpdateTree = true;
        }
        else
        {
            removeObjectFromTree(phantom);
        }
    }
}

void hkpKdTreeWorldManager::gatherCollidablesFromWorld(hkArray<hkpCollidable const *> & collidables)
{
    collidables.clear();
    int totalNumCollidables = static_cast<hkpWorld const *>(m_world)->getBroadPhase()->getNumObjects();
    collidables.reserve(totalNumCollidables);

    {
        hkArray<hkpSimulationIsland *> const & activeIslands = m_world->getActiveSimulationIslands();
        for (int i = 0; i < activeIslands.getSize(); ++i)
        {
            for (int j = 0; j < activeIslands[i]->getEntities().getSize(); ++j)
            {
                hkpCollidable const * col = activeIslands[i]->getEntities()[j]->getCollidable();
                collidables.pushBackUnchecked(col);
            }
        }
    }

    {
        hkArray<hkpSimulationIsland *> const & inactiveIslands = m_world->getInactiveSimulationIslands();
        for (int i = 0; i < inactiveIslands.getSize(); ++i)
        {
            for (int j = 0; j < inactiveIslands[i]->getEntities().getSize(); ++j)
            {
                hkpCollidable const * col = inactiveIslands[i]->getEntities()[j]->getCollidable();
                collidables.pushBackUnchecked(col);
            }
        }
    }

    {
        hkArray<hkpPhantom *> const & phantoms = m_world->getPhantoms();
        for (int i = 0; i < phantoms.getSize(); ++i)
        {
            if (phantoms[i]->getCollidable()->getShape())
            {
                hkpCollidable const * col = phantoms[i]->getCollidable();
                collidables.pushBackUnchecked(col);
            }
        }
    }

    {
        hkpSimulationIsland const * fixedIsland = m_world->getFixedIsland();
        hkpRigidBody const * fixedRigidBody = static_cast<hkpWorld const *>(m_world)->getFixedRigidBody();
        for (int i = 0; i < fixedIsland->getEntities().getSize(); ++i)
        {
            hkpEntity const * entity = fixedIsland->getEntities()[i];
            if (entity != fixedRigidBody)
            {
                hkpCollidable const * col = fixedIsland->getEntities()[i]->getCollidable();
                collidables.pushBackUnchecked(col);
            }
        }
    }
}

void hkpKdTreeWorldManager::updateFromWorld(hkJobQueue * jobQueue, hkJobThreadPool * jobThreadPool)
{
    HK_MONITOR_TIMER_LIST("LtkdTreeUpdate", "Stgather");

    hkArray<hkpCollidable const *> collidables;
    gatherCollidablesFromWorld(collidables);

    HK_MONITOR_TIMER("Strebuild");

    buildTree(m_tree, collidables, jobQueue, jobThreadPool);
    m_mustUpdateTree = false;

    HK_MONITOR_TIMER("lt");
}

void hkpKdTreeWorldManager::buildTree(hkKdTree * & tree, hkArray<hkpCollidable const *> & collidables, hkJobQueue * jobQueue, hkJobThreadPool * jobThreadPool)
{
    if (jobQueue && jobThreadPool)
    {
        buildTreeDistributed(tree, collidables, jobQueue, jobThreadPool);
    }
    else
    {
        buildTreeSingleThreaded(tree, collidables);
    }
}

void hkpKdTreeWorldManager::buildTreeSingleThreaded(hkKdTree * & tree, hkArray<hkpCollidable const *> & collidables)
{
    m_world->markForRead();

    hkpCollidableMediator med(collidables, m_world);
    if (tree)
    {
        delete tree;
    }

    int numPrims = med.getNumPrimitives();
    hkKdTreeBuildInput::WorkingSet workingSet;
    hkKdTreeCinfo treeCinfo;
    static_cast<hkpWorld const *>(m_world)->getBroadPhase()->getExtents(treeCinfo.m_aabb.m_min, treeCinfo.m_aabb.m_max);
    treeCinfo.m_numPrimitives = numPrims;
    treeCinfo.m_distributed = false;
    tree = new hkKdTree(treeCinfo);

    m_world->unmarkForRead();

    HK_MONITOR_TIMER("TtbuildTreeSingleThreaded");

    hkKdTreeBuildingUtils::allocateBuffers(workingSet, numPrims);
    hkKdTreeBuildingUtils::projectPrimitives(&med, 0, numPrims, workingSet.m_left);
    hkKdTreeBuildingUtils::buildTree(workingSet, tree);
    hkKdTreeBuildingUtils::deallocateBuffers(workingSet, numPrims);

    HK_MONITOR_TIMER("Et");
}

void hkpKdTreeWorldManager::buildTreeDistributed(hkKdTree * & tree, hkArray<hkpCollidable const *> & collidables, hkJobQueue * jobQueue, hkJobThreadPool * jobThreadPool)
{
#line 237
    HK_ASSERT(0x33293c83, jobThreadPool);
#line 238
    HK_ASSERT(0x33293c84, jobQueue);

    if (tree)
    {
        delete tree;
    }

    int numPrimitives = collidables.getSize();
    hkKdTreeCinfo treeCinfo;
    treeCinfo.m_numPrimitives = numPrimitives;
    treeCinfo.m_distributed = true;

    m_world->markForRead();
    static_cast<hkpWorld const *>(m_world)->getBroadPhase()->getExtents(treeCinfo.m_aabb.m_min, treeCinfo.m_aabb.m_max);
    tree = new hkKdTree(treeCinfo);
    m_world->unmarkForRead();

    hkKdTreeBuildInput::WorkingSet buffers;
    hkKdTreeBuildingUtils::allocateBuffers(buffers, numPrimitives);

    hkpCollisionQueryJobHeader * hdr = hkAllocateChunk<hkpCollisionQueryJobHeader>(1, 20);
    hdr->m_openJobs = 4;

    hkArray<int, hkContainerTempAllocator> numNodesPerJob(4);
    hkArray<int, hkContainerTempAllocator> numPrimitivesPerJob(4);

    hkSemaphore * jobSemaphore = new hkSemaphore(0, 1000);

    hkpKdTreeBuildCoordinatorJob buildJob(hdr, m_world);
    buildJob.m_semaphore = jobSemaphore;
    buildJob.m_collidables = collidables.begin();
    buildJob.m_tree = buffers.m_left;
    buildJob.m_nodes = buffers.m_right;
    buildJob.m_primIndices = numNodesPerJob.begin();
    buildJob.m_buildContext = numPrimitivesPerJob.begin();
    buildJob.m_numPrimitives = tree->getNumPrimitives();
    buildJob.m_primitives = tree->getRoot();
    buildJob.m_treeData = reinterpret_cast<void *>(static_cast<hkUlong>(tree->getTotalNumNodes()));
    buildJob.m_nodeIndices = tree->getProjectedEntries();
    buildJob.m_extraData = reinterpret_cast<void *>(static_cast<hkUlong>(tree->getNumReservedEmptyNodes()));

    HK_MONITOR_TIMER_LIST("LtbuildTreeDistributed", "Stqueue");

    jobQueue->addJob(reinterpret_cast<hkJobQueue::JobQueueEntry &>(buildJob), hkJobQueue::PRIORITY_HIGH);

    HK_MONITOR_TIMER("Ststart");

    jobThreadPool->processAllJobs(jobQueue, HK_JOB_TYPE_RAYCAST_QUERY);
    jobQueue->processAllJobs();

    HK_MONITOR_TIMER("StwaitForCompletion");

    jobThreadPool->waitForCompletion();

    HK_MONITOR_TIMER("StwaitSemaphore");

    jobSemaphore->acquire();

    HK_MONITOR_TIMER("StfinishPpu");

    hkKdTreeBuildingUtils::completeDistributedBuild(tree, numPrimitives, static_cast<int *>(buildJob.m_primIndices), static_cast<int *>(buildJob.m_buildContext));

    HK_MONITOR_TIMER("lt");

    hkKdTreeBuildingUtils::deallocateBuffers(buffers, numPrimitives);
    hkDeallocateChunk(hdr, 1, 20);
    delete jobSemaphore;
}

void hkpKdTreeWorldManager::castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpWorldRayCastOutput & output) const
{
    hkpKdTreeCollidableRaycaster raycaster;
    raycaster.m_result = &output;
    raycaster.m_input = &input;
    raycaster.m_collidableFilter = filter;
    raycaster.m_shapeCollectionFilter = filter;
    hkKdTreeUtils::castRayIterative(m_tree, input.m_from, input.m_to, &raycaster);
}

void hkpKdTreeWorldManager::castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpRayHitCollector & collector) const
{
    hkpKdTreeCollidableRaycaster raycaster;
    raycaster.m_input = &input;
    raycaster.m_collector = &collector;
    raycaster.m_collidableFilter = filter;
    raycaster.m_shapeCollectionFilter = filter;
    hkpWorldRayCastOutput output;
    raycaster.m_result = &output;
    hkKdTreeUtils::castRayIterative(m_tree, input.m_from, input.m_to, &raycaster);
}

void hkpKdTreeWorldManager::linearCast(hkpCollidable const * collA, hkpLinearCastInput const & input,
    hkpCollidableCollidableFilter const * filter, hkpCollisionInput const & collInput,
    hkpCollisionAgentConfig * config, hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector)
{
    hkpKdTreeWorldLinearCaster caster;
    caster.linearCast(m_tree, collA, input, filter, collInput, config, castCollector, startCollector);
}

bool hkpKdTreeWorldManager::isUpToDate() const
{
    return !m_mustUpdateTree;
}

void hkpKdTreeWorldManager::setUpToDate(bool upToDate)
{
    m_mustUpdateTree = !upToDate;
}

/* ---------- private code */
