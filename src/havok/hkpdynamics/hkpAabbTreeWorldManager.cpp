/* ---------- headers */

#ifndef HK_SOURCE_ROOT
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#endif
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkpdynamics/hkpAabbTreeWorldManager.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkJobThreadPool.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkWin32Semaphore.h"
#include "havok/hkinternal/hkKdTreeUtils.h"
#include "havok/hkpcollide/hkpAabbTreeCollidableRaycaster.h"
#include "havok/hkpcollide/hkpAabbTreeWorldLinearCaster.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollidableMediator.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpKdTreeCollidableRaycaster.h"
#include "havok/hkpcollide/hkpKdTreeWorldLinearCaster.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"

/* ---------- constants */

/* ---------- definitions */

inline hkpKdTreeBuildCoordinatorJob::hkpKdTreeBuildCoordinatorJob(hkpCollisionQueryJobHeader * jobHeader, hkpWorld const * world)
    : hkpKdTreeBuildDistributedJob(jobHeader)
{
    m_jobSubType = RAYCAST_QUERY_KD_TREE_BUILD_COORDINATOR_JOB;
    m_size = sizeof(hkpKdTreeBuildCoordinatorJob);
    m_collisionInput = world->getCollisionInput();
}

#define HK_MONITOR_ADD_VALUE_LOCAL(name, value) \
    do { \
        hkMonitorStream & stream = hkMonitorStream::getInstance(); \
        if (stream.memoryAvailable()) \
        { \
            hkMonitorStream::AddValueCommand * command = reinterpret_cast<hkMonitorStream::AddValueCommand *>(stream.getEnd()); \
            command->m_commandAndMonitor = name; \
            command->m_value = value; \
            stream.setEnd(reinterpret_cast<char *>(command + 1)); \
        } \
    } while (0)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpAabbTreeWorldManager::hkpAabbTreeWorldManager(hkpWorld * world, hkpWorldCinfo::TreeUpdateType updateType, float rebuildRate)
    : m_world(world)
{
    m_kdTreeWorkingSet.m_left = HK_NULL;
    m_kdTreeWorkingSet.m_right = HK_NULL;
    m_jobHeader = hkAllocateChunk<hkpCollisionQueryJobHeader>(1, 20);
    m_semaphore = new hkSemaphore(0, 1000);
    m_type = MANAGER_AABBTREE;
    m_rebuildRate = rebuildRate;
    m_tree = HK_NULL;
    m_aabbTree = HK_NULL;
    if (updateType == hkpWorldCinfo::REBUILD_ACTIVE)
    {
        m_useInactiveTree = true;
    }
    else if (updateType == hkpWorldCinfo::REBUILD_ALL)
    {
        m_useInactiveTree = false;
    }

    m_world->addEntityListener(this);
    m_world->addPhantomListener(this);
    m_world->addIslandActivationListener(this);
    m_world->addWorldPostSimulationListener(this);

    hkVector4 unusedScale;
    unusedScale.setAll(1.0f);
    if (m_useInactiveTree)
    {
        hkpCollisionInput::Aabb32Info const & info = m_world->getCollisionInput()->m_aabb32Info;
        m_aabbTree = new hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>(info.m_bitOffsetLow, info.m_bitOffsetHigh, info.m_bitScale);
    }

    m_checkAllActive = false;
    m_isUpToDate = false;
    m_activeListCheckIdx = 0;
    m_numObjectsToCheck = 30;
    reset();
}

hkpAabbTreeWorldManager::~hkpAabbTreeWorldManager()
{
    m_world->removeEntityListener(this);
    m_world->removePhantomListener(this);
    m_world->removeIslandActivationListener(this);
    m_world->removeWorldPostSimulationListener(this);

    if (m_aabbTree)
    {
        delete m_aabbTree;
    }
    if (m_tree)
    {
        delete m_tree;
    }
    hkDeallocateChunk<hkpCollisionQueryJobHeader>(m_jobHeader, 1, 20);
    delete m_semaphore;
}

void hkpAabbTreeWorldManager::reset()
{
    m_activeList.clear();
    m_initialized = false;
    m_isDirty = false;
}

void hkpAabbTreeWorldManager::entityAddedCallback(hkpEntity * entity)
{
    m_isDirty = true;
    m_isUpToDate = false;
    pushBackToActiveList(entity->getCollidable());
}

void hkpAabbTreeWorldManager::entityRemovedCallback(hkpEntity * entity)
{
    removeObjectFromTree(entity);
}

void hkpAabbTreeWorldManager::entitySetMotionTypeCallback(hkpEntity * entity)
{
}

void hkpAabbTreeWorldManager::entityDeletedCallback(hkpEntity * entity)
{
    removeObjectFromTree(entity);
}

void hkpAabbTreeWorldManager::phantomAddedCallback(hkpPhantom * phantom)
{
    m_isDirty = true;
    m_isUpToDate = false;
    pushBackToActiveList(phantom->getCollidable());
}

void hkpAabbTreeWorldManager::phantomRemovedCallback(hkpPhantom * phantom)
{
    removeObjectFromTree(phantom);
}

void hkpAabbTreeWorldManager::islandDeactivatedCallback(hkpSimulationIsland * island)
{
    if (!m_useInactiveTree)
    {
        return;
    }
    m_isDirty = true;
    m_isUpToDate = false;
    for (int i = 0; i < island->getEntities().getSize(); ++i)
    {
        hkpEntity * entity = island->getEntities()[i];
        hkpCollidable const * collidable = entity->getCollidable();
        if (collidable->getType() == hkpWorldObject::BROAD_PHASE_ENTITY)
        {
            queueInactivated(collidable);
        }
    }
}

void hkpAabbTreeWorldManager::islandActivatedCallback(hkpSimulationIsland * island)
{
    if (!m_useInactiveTree)
    {
        return;
    }
    m_isDirty = true;
    m_isUpToDate = false;
    for (int i = 0; i < island->getEntities().getSize(); ++i)
    {
        hkpEntity * entity = island->getEntities()[i];
        hkpCollidable const * collidable = entity->getCollidable();
        if (collidable->getType() == hkpWorldObject::BROAD_PHASE_ENTITY)
        {
            queueActivated(collidable);
        }
    }
}

void hkpAabbTreeWorldManager::postSimulationCallback(hkpWorld * world)
{
}

void hkpAabbTreeWorldManager::inactiveEntityMovedCallback(hkpEntity * entity)
{
    if (!m_useInactiveTree)
    {
        return;
    }
    m_isDirty = true;
    m_isUpToDate = false;
    hkpCollidable const * collidable = entity->getCollidable();
    queueActivated(collidable);
}

void hkpAabbTreeWorldManager::updateFromWorld(hkJobQueue * queue, hkJobThreadPool * threadPool)
{
    HK_MONITOR_TIMER("TtTreeBuild");
    m_isUpToDate = true;
    if (!m_initialized)
    {
        fullBuild(queue, threadPool);
        m_initialized = true;
        HK_MONITOR_TIMER("Et");
    }
    else
    {
        incrementalBuild(queue, threadPool);
        HK_MONITOR_TIMER("Et");
    }
}

void hkpAabbTreeWorldManager::removeObjectFromTree(hkpWorldObject const * object)
{
    hkpCollidable const * collidable = object->getCollidable();
    int activeIdx;
    if (m_useInactiveTree)
    {
        unsigned short idx = getNodeIdx(collidable);
        activeIdx = m_activeList.indexOf(collidable, 0, -1);
        if (activeIdx == -1)
        {
            if (idx == 0xffff)
            {
                return;
            }
            hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * tree = m_aabbTree;
            tree->remove(idx);
        }
        else
        {
            m_activeList.removeAt(activeIdx);
        }
    }
}

void hkpAabbTreeWorldManager::castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpWorldRayCastOutput & output) const
{
    hkpAabbTreeCollidableRaycaster raycaster;
    raycaster.m_output = &output;
    raycaster.m_input = &input;
    raycaster.m_filter = filter;
    raycaster.m_rayShapeCollectionFilter = filter;

    HK_MONITOR_TIMER_LIST("LtCastRay", "StActiveTree");
    if (m_tree)
    {
        hkpKdTreeCollidableRaycaster kdRaycaster;
        kdRaycaster.m_result = &output;
        kdRaycaster.m_input = &input;
        kdRaycaster.m_collidableFilter = filter;
        kdRaycaster.m_shapeCollectionFilter = filter;
        hkKdTreeUtils::castRayIterative(m_tree, input.m_from, input.m_to, &kdRaycaster);
    }

    HK_MONITOR_TIMER("StInactiveTree");
    if (m_useInactiveTree)
    {
        hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::castRay(m_aabbTree, input.m_from, input.m_to, raycaster, 1.0f);
    }
    HK_MONITOR_TIMER("lt");
}

void hkpAabbTreeWorldManager::castRay(hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpRayHitCollector & collector) const
{
    hkpAabbTreeCollidableRaycaster raycaster;
    raycaster.m_input = &input;
    raycaster.m_collector = &collector;
    raycaster.m_filter = filter;
    raycaster.m_rayShapeCollectionFilter = filter;
    hkpWorldRayCastOutput output;
    raycaster.m_output = &output;

    if (m_tree)
    {
        hkpKdTreeCollidableRaycaster kdRaycaster;
        kdRaycaster.m_input = &input;
        kdRaycaster.m_collector = &collector;
        kdRaycaster.m_collidableFilter = filter;
        kdRaycaster.m_shapeCollectionFilter = filter;
        hkpWorldRayCastOutput rayOut;
        kdRaycaster.m_result = &rayOut;
        hkKdTreeUtils::castRayIterative(m_tree, input.m_from, input.m_to, &kdRaycaster);
    }

    if (m_useInactiveTree)
    {
        hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::castRay(m_aabbTree, input.m_from, input.m_to, raycaster, 1.0f);
    }
}

void hkpAabbTreeWorldManager::linearCast(hkpCollidable const * collidable, hkpLinearCastInput const & input,
    hkpCollidableCollidableFilter const * filter, hkpCollisionInput const & collisionInput,
    hkpCollisionAgentConfig * config, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    if (m_tree)
    {
        hkpKdTreeWorldLinearCaster kdCaster;
        kdCaster.linearCast(m_tree, collidable, input, filter, collisionInput, config, collector, startCollector);
    }

    if (m_useInactiveTree)
    {
        hkpAabbTreeWorldLinearCaster<hkAabbTreeData::hkAabbTreeAabb16> aabbCaster;
        aabbCaster.linearCast(m_aabbTree, collidable, input, filter, collisionInput, config, collector, startCollector);
    }
}

int hkpAabbTreeWorldManager::calcWorkingBufferSize(int maxNumObjects)
{
    m_maxObjects = maxNumObjects;
    int size = maxNumObjects * sizeof(hkKdTreeProjectedEntry) * 2;
    return size;
}

void hkpAabbTreeWorldManager::setWorkingBuffer(void * buffer)
{
    m_kdTreeWorkingSet.m_left = reinterpret_cast<hkKdTreeProjectedEntry *>(buffer);
    m_kdTreeWorkingSet.m_right = reinterpret_cast<hkKdTreeProjectedEntry *>(buffer) + m_maxObjects;
}

void hkpAabbTreeWorldManager::buildActiveTree(hkArray<hkpCollidable const *> & collidables, hkJobQueue * queue, hkJobThreadPool * threadPool)
{
    if (m_activeList.getSize() == 0)
    {
        return;
    }
    buildKdTree(m_tree, collidables, m_world, queue, threadPool);
}

void hkpAabbTreeWorldManager::buildInactiveTree(hkArray<hkpCollidable const *> & collidables, hkJobQueue * queue, hkJobThreadPool * threadPool)
{
    hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * inactiveTree = m_aabbTree;
    int num = collidables.getSize();
    hkLocalArray<hkAabb> aabbArr(num);
    aabbArr.setSize(num);
    hkLocalArray<void *> datas(num);
    datas.setSize(num);

    HK_MONITOR_TIMER("Ttprepare");
    {
        hkpCollisionInput::Aabb32Info const & packing = m_world->getCollisionInput()->m_aabb32Info;
        for (int i = 0; i < num; ++i)
        {
            hkpCollidable::BoundingVolumeData const & bvd = collidables[i]->m_boundingVolumeData;
            if (bvd.isValid())
            {
                hkAabbUint32 const * bvdUint32 = reinterpret_cast<hkAabbUint32 const *>(&bvd);
                hkVector4Util::convertAabbFromUint32(*bvdUint32, packing.m_bitOffsetLow, packing.m_bitScale, aabbArr[i]);
            }
            else
            {
                collidables[i]->getShape()->getAabb(collidables[i]->getTransform(), 0.0f, aabbArr[i]);
            }
            datas[i] = const_cast<hkpCollidable *>(collidables[i]);
        }
    }
    HK_MONITOR_TIMER("Et");

    hkArray<unsigned short> leafIndices;
    HK_MONITOR_TIMER("Ttbuild");
    if (num > 0)
    {
        if (queue && threadPool)
        {
            inactiveTree->build(aabbArr.begin(), datas.begin(), num, leafIndices);
        }
        else
        {
            inactiveTree->build(aabbArr.begin(), datas.begin(), num, leafIndices);
        }
    }
    HK_MONITOR_TIMER("Et");

    for (int i = 0; i < num; ++i)
    {
        setNode(collidables[i], leafIndices[i]);
    }
}

void hkpAabbTreeWorldManager::buildKdTree(hkKdTree * & tree, hkArray<hkpCollidable const *> & collidables, hkpWorld * world, hkJobQueue * queue, hkJobThreadPool * threadPool)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Util\\AabbTree\\hkpAabbTreeWorldManager.cpp"
#line 420
    do {
        if (!(m_kdTreeWorkingSet.m_left != HK_NULL && m_kdTreeWorkingSet.m_right != HK_NULL))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "m_kdTreeWorkingSet.m_entriesIn != HK_NULL && m_kdTreeWorkingSet.m_entriesOut != HK_NULL" << "\n";
            ostr << "Have to set user memory by setWorkingBuffer()";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x5b2dd632, buf, __FILE_HAVOK__, 420))
            {
                __debugbreak();
            }
        }
    } while (0);
#line 421
    HK_ASSERT2(0x5662932d, collidables.getSize() <= m_maxObjects, "Num of inputs are bigger than m_maxObjects.");
#pragma pop_macro("__FILE_HAVOK__")

    if (!threadPool || !queue || collidables.getSize() < 32)
    {
        world->markForRead();
        hkpCollidableMediator collidableMediator(collidables, world);
        int numPrims = collidableMediator.getNumPrimitives();
        hkKdTreeCinfo kdInfo;
        kdInfo.m_numPrimitives = numPrims;
        kdInfo.m_distributed = false;
        static_cast<hkpWorld const *>(world)->getBroadPhase()->getExtents(kdInfo.m_aabb.m_min, kdInfo.m_aabb.m_max);
        if (tree)
        {
            tree->reset(kdInfo);
        }
        else
        {
            tree = new hkKdTree(kdInfo);
        }
        world->unmarkForRead();

        hkKdTreeBuildingUtils::projectPrimitives(&collidableMediator, 0, numPrims, m_kdTreeWorkingSet.m_left);
        hkKdTreeBuildingUtils::buildTree(m_kdTreeWorkingSet, tree);
    }
    else
    {
        HK_MONITOR_TIMER_LIST("LtBuildKdTreeMt", "StPrepare");
        int numPrimitives = collidables.getSize();
        hkKdTreeCinfo treeCinfo;
        treeCinfo.m_numPrimitives = numPrimitives;
        treeCinfo.m_distributed = true;
        world->markForRead();
        static_cast<hkpWorld const *>(world)->getBroadPhase()->getExtents(treeCinfo.m_aabb.m_min, treeCinfo.m_aabb.m_max);
        if (tree)
        {
            tree->reset(treeCinfo);
        }
        else
        {
            tree = new hkKdTree(treeCinfo);
        }
        world->unmarkForRead();

        m_jobHeader->m_openJobs = 4;
        hkArray<int> subNodeCounts(4);
        hkArray<int> primCounts(4);
        hkpKdTreeBuildCoordinatorJob coordinatorJob(m_jobHeader, world);
        coordinatorJob.m_semaphore = m_semaphore;
        coordinatorJob.m_collidables = collidables.begin();
        coordinatorJob.m_tree = m_kdTreeWorkingSet.m_left;
        coordinatorJob.m_nodes = m_kdTreeWorkingSet.m_right;
        coordinatorJob.m_primIndices = subNodeCounts.begin();
        coordinatorJob.m_buildContext = primCounts.begin();
        coordinatorJob.m_numPrimitives = tree->getNumPrimitives();
        coordinatorJob.m_primitives = tree->getRoot();
        coordinatorJob.m_treeData = reinterpret_cast<void *>(tree->getTotalNumNodes());
        coordinatorJob.m_nodeIndices = tree->getProjectedEntries();
        coordinatorJob.m_extraData = reinterpret_cast<void *>(tree->getNumReservedEmptyNodes());

        HK_MONITOR_TIMER("StBuild");
        HK_MONITOR_TIMER_LIST("LtbuildTreeDistributed", "Stqueue");
        queue->addJob(reinterpret_cast<hkJobQueue::JobQueueEntry &>(coordinatorJob), hkJobQueue::PRIORITY_HIGH);
        HK_MONITOR_TIMER("Ststart");
        threadPool->processAllJobs(queue, static_cast<hkJobType>(3));
        queue->processAllJobs();
        HK_MONITOR_TIMER("StwaitForCompletion");
        threadPool->waitForCompletion();
        HK_MONITOR_TIMER("StwaitSemaphore");
        m_semaphore->acquire();
        HK_MONITOR_TIMER("StfinishPpu");
        hkKdTreeBuildingUtils::completeDistributedBuild(tree, numPrimitives, static_cast<int *>(coordinatorJob.m_primIndices), static_cast<int *>(coordinatorJob.m_buildContext));
        HK_MONITOR_TIMER("lt");
        HK_MONITOR_TIMER("StFinalize");
        HK_MONITOR_TIMER("lt");
    }
}

void hkpAabbTreeWorldManager::gatherCollidablesFromWorld(hkArray<hkpCollidable const *> & collidables, hkpWorld const * world)
{
    collidables.clear();
    gatherActiveCollidablesFromWorld(collidables, world);
    gatherInactiveCollidablesFromWorld(collidables, world);
}

void hkpAabbTreeWorldManager::gatherActiveCollidablesFromWorld(hkArray<hkpCollidable const *> & collidables, hkpWorld const * world)
{
    hkArray<hkpSimulationIsland *> const & islands = world->getActiveSimulationIslands();
    for (int i = 0; i < islands.getSize(); ++i)
    {
        for (int j = 0; j < islands[i]->getEntities().getSize(); ++j)
        {
            hkpCollidable const * collidable = islands[i]->getEntities()[j]->getCollidable();
            collidables.pushBack(collidable);
        }
    }
    {
        hkArray<hkpPhantom *> const & phantoms = world->getPhantoms();
        for (int i = 0; i < phantoms.getSize(); ++i)
        {
            if (phantoms[i]->getCollidable()->getShape())
            {
                hkpCollidable const * collidable = phantoms[i]->getCollidable();
                collidables.pushBack(collidable);
            }
        }
    }
}

void hkpAabbTreeWorldManager::gatherInactiveCollidablesFromWorld(hkArray<hkpCollidable const *> & collidables, hkpWorld const * world)
{
    hkArray<hkpSimulationIsland *> const & islands = world->getInactiveSimulationIslands();
    for (int i = 0; i < islands.getSize(); ++i)
    {
        for (int j = 0; j < islands[i]->getEntities().getSize(); ++j)
        {
            hkpCollidable const * collidable = islands[i]->getEntities()[j]->getCollidable();
            collidables.pushBack(collidable);
        }
    }
    {
        hkpSimulationIsland const * fixedIsland = world->getFixedIsland();
        hkpRigidBody const * fixedBody = world->getFixedRigidBody();
        for (int i = 0; i < fixedIsland->getEntities().getSize(); ++i)
        {
            hkpEntity * entity = fixedIsland->getEntities()[i];
            if (entity != fixedBody)
            {
                hkpCollidable const * collidable = fixedIsland->getEntities()[i]->getCollidable();
                collidables.pushBack(collidable);
            }
        }
    }
}

void hkpAabbTreeWorldManager::setTreeIsClean()
{
    m_isDirty = false;
    m_activationMap.clear();
}

void hkpAabbTreeWorldManager::clearActiveTree()
{
}

void hkpAabbTreeWorldManager::checkConsistency()
{
    hkArray<hkpCollidable const *> objList;
    gatherCollidablesFromWorld(objList, m_world);
    for (int i = 0; i < m_activeList.getSize(); ++i)
    {
        int idx = objList.indexOf(m_activeList[i], 0, -1);
        if (idx == -1 && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x4e9aa280, "idx != -1",
            ".\\World\\Util\\AabbTree\\hkpAabbTreeWorldManager.cpp", 616))
        {
            __debugbreak();
        }
        objList.removeAt(idx);
    }

    if (m_useInactiveTree)
    {
        hkArray<unsigned short> leaves;
        m_aabbTree->collectLeaves(m_aabbTree->getRootNodeIdx(), leaves);
        for (int i = 0; i < leaves.getSize(); ++i)
        {
            hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * node = m_aabbTree->getNode(leaves[i]);
            int idx = objList.indexOf(node->getLeafData<hkpCollidable const *>(), 0, -1);
            if (idx == -1 && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x51999636, "idx != -1",
                ".\\World\\Util\\AabbTree\\hkpAabbTreeWorldManager.cpp", 630))
            {
                __debugbreak();
            }
            objList.removeAt(idx);
        }
    }

    if (objList.getSize() != 0 && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x784b6429, "objList.getSize() == 0",
        ".\\World\\Util\\AabbTree\\hkpAabbTreeWorldManager.cpp", 634))
    {
        __debugbreak();
    }

    if (m_aabbTree)
    {
        m_aabbTree->checkConsistency(m_aabbTree->getRootNode(), HK_NULL);
    }
}

hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node * hkpAabbTreeWorldManager::getNode(hkpCollidable const * collidable)
{
    unsigned short idx = getNodeIdx(collidable);
    return m_aabbTree->getNode(idx);
}

unsigned short hkpAabbTreeWorldManager::getNodeIdx(hkpCollidable const * collidable) const
{
    hkpWorldObject const * owner = static_cast<hkpWorldObject const *>(collidable->getOwner());
    return static_cast<unsigned short>(reinterpret_cast<hkUlong>(owner->getTreeData()));
}

void hkpAabbTreeWorldManager::setNode(hkpCollidable const * collidable, unsigned short idx)
{
    hkpWorldObject * owner = static_cast<hkpWorldObject *>(collidable->getOwner());
    owner->setTreeData(reinterpret_cast<void *>(static_cast<hkUlong>(idx)));
}

void hkpAabbTreeWorldManager::incrementalBuild(hkJobQueue * queue, hkJobThreadPool * threadPool)
{
    hkLocalArray<hkpCollidable const *> inactivated(m_activeList.getSize());
    bool activeEmpty = false;
    if (m_useInactiveTree)
    {
        HK_MONITOR_TIMER_LIST("LtIncrementalBuild", "StClear Tree");
        HK_MONITOR_TIMER("StFind Inactivated");
        if (m_isDirty)
        {
            activeEmpty = scanActiveListAndGetInactivated(inactivated);
            HK_MONITOR_TIMER("StUpdate Inactive Tree");
            {
                hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * tree = m_aabbTree;
                for (int i = 0; i < inactivated.getSize(); ++i)
                {
                    hkpCollidable const * collidable = inactivated[i];
                    hkAabb aabb;
                    collidable->getShape()->getAabb(collidable->getTransform(), 0.0f, aabb);
                    HK_MONITOR_ADD_VALUE_LOCAL("MiNum of Added Nodes", 1.0f);
                    setNode(inactivated[i], tree->add(aabb, const_cast<hkpCollidable *>(collidable)));
                }
            }
            m_isDirty = false;
        }

        HK_MONITOR_TIMER("StFind Activated");
        {
            hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> * tree = m_aabbTree;
            for (hkPointerMap<hkpCollidable const *, int>::Iterator it = m_activationMap.getIterator();
                 m_activationMap.isValid(it);
                 it = m_activationMap.getNext(it))
            {
                hkpCollidable const * coll = m_activationMap.getKey(it);
                int val = m_activationMap.getValue(it);
                if (objIsActive(val, coll) && coll->getType() == hkpWorldObject::BROAD_PHASE_ENTITY)
                {
                    HK_MONITOR_ADD_VALUE_LOCAL("MiNum of Removed Nodes", 1.0f);
                    tree->remove(getNodeIdx(coll));
                    pushBackToActiveList(coll);
                }
            }
        }

        HK_MONITOR_TIMER("StUpdate Active");
        clearActiveTree();
        buildActiveTree(m_activeList, queue, threadPool);
        HK_MONITOR_TIMER("lt");
    }
    else
    {
        HK_MONITOR_TIMER_LIST("LtDynamicBuild", "StGather");
        m_activeList.clear();
        gatherCollidablesFromWorld(m_activeList, m_world);
        HK_MONITOR_TIMER("StClear");
        clearActiveTree();
        HK_MONITOR_TIMER("StRebuild");
        buildKdTree(m_tree, m_activeList, m_world, queue, threadPool);
        HK_MONITOR_TIMER("lt");
    }

    setTreeIsClean();
    if (activeEmpty)
    {
        m_isDirty = true;
    }
}

void hkpAabbTreeWorldManager::fullBuild(hkJobQueue * queue, hkJobThreadPool * threadPool)
{
    hkArray<hkpCollidable const *> inactiveList;
    HK_MONITOR_TIMER_LIST("LtActiveTree", "StGather");
    m_activeList.clear();
    gatherActiveCollidablesFromWorld(m_activeList, m_world);
    if (!m_useInactiveTree)
    {
        gatherInactiveCollidablesFromWorld(m_activeList, m_world);
    }
    for (int i = 0; i < m_activeList.getSize(); ++i)
    {
        setNode(m_activeList[i], 0xffff);
    }
    HK_MONITOR_TIMER("StClear");
    clearActiveTree();
    HK_MONITOR_TIMER("StRebuild");
    buildActiveTree(m_activeList, queue, threadPool);
    HK_MONITOR_TIMER("lt");

    if (m_useInactiveTree)
    {
        HK_MONITOR_TIMER_LIST("LtInactiveTree", "StGather");
        inactiveList.clear();
        gatherInactiveCollidablesFromWorld(inactiveList, m_world);
        HK_MONITOR_TIMER("StClear");
        m_aabbTree->clear();
        HK_MONITOR_TIMER("StRebuild");
        buildInactiveTree(inactiveList, queue, threadPool);
        HK_MONITOR_TIMER("lt");
    }

    setTreeIsClean();
}

bool hkpAabbTreeWorldManager::scanActiveListAndGetInactivated(hkArray<hkpCollidable const *> & inactivated)
{
    if (m_checkAllActive)
    {
        for (int i = m_activeList.getSize() - 1; i >= 0; --i)
        {
            hkpRigidBody * body = hkGetRigidBody(m_activeList[i]);
            if (body)
            {
                bool isActive = body->isActive();
                if (!isActive)
                {
                    inactivated.pushBackUnchecked(m_activeList[i]);
                    m_activeList.removeAt(i);
                }
            }
        }
        return true;
    }
    else
    {
        m_activeListCheckIdx = hkMath::min2(m_activeListCheckIdx, m_activeList.getSize() - 1);
        int numRemaining = 0;
        for (int i = 0; i < m_numObjectsToCheck; ++i)
        {
            int idx = m_activeListCheckIdx;
            m_activeListCheckIdx--;
            if (idx < 0)
            {
                m_activeListCheckIdx = m_activeList.getSize();
                break;
            }
            hkpRigidBody * body = hkGetRigidBody(m_activeList[idx]);
            if (body)
            {
                bool isActive = body->isActive();
                if (!isActive)
                {
                    inactivated.pushBackUnchecked(m_activeList[idx]);
                    m_activeList.removeAt(idx);
                }
            }
            numRemaining++;
        }
        return (m_activeList.getSize() - numRemaining) == 0;
    }
}

void hkpAabbTreeWorldManager::pushBackToActiveList(hkpCollidable const * collidable)
{
    if (m_useInactiveTree)
    {
        setNode(collidable, 0xffff);
        m_activeList.pushBack(collidable);
    }
}

void hkpAabbTreeWorldManager::queueActivated(hkpCollidable const * collidable)
{
    int value;
    if (m_activationMap.get(collidable, &value) == HK_SUCCESS)
    {
        objActivated(value);
    }
    else
    {
        int newValue = 0;
        objActivated(newValue);
        m_activationMap.insert(collidable, newValue);
    }
}

void hkpAabbTreeWorldManager::queueInactivated(hkpCollidable const * collidable)
{
    int value;
    if (m_activationMap.get(collidable, &value) == HK_SUCCESS)
    {
        objInactivated(value);
    }
    else
    {
        int newValue = 0;
        objInactivated(newValue);
        m_activationMap.insert(collidable, newValue);
    }
}

/* ---------- private code */
