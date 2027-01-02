/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_AABB_TREE_RAYCAST_UTIL_INTERNAL

#include "havok/hkpcollide/hkAabbTreeRaycastUtil.h"
#include "havok/hkpcollide/hkAabbTreeRaycastUtilInternal.h"
#include "havok/hkinternal/hkAabbTreeQueryUtils.h"
#include "havok/hkpcollide/hkpCpuWorldRaycastJob.h"
#include "havok/hkpcollide/hkpFixedBufferRayHitCollector.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayCastQueryJobs.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMath.h"

/* ---------- private helpers */

#define HK_TRANSPOSE4(v0, v1, v2, v3)                \
    do {                                             \
        __vector4 tmp0 = __vmrghw((v0), (v2));       \
        __vector4 tmp1 = __vmrghw((v1), (v3));       \
        __vector4 tmp2 = __vmrglw((v0), (v2));       \
        __vector4 tmp3 = __vmrglw((v1), (v3));       \
        (v0) = __vmrghw(tmp0, tmp1);                 \
        (v1) = __vmrglw(tmp0, tmp1);                 \
        (v2) = __vmrghw(tmp2, tmp3);                 \
        (v3) = __vmrglw(tmp2, tmp3);                 \
    } while (0)

hkAabbTreeData::RayBundle bundleRaysWithInvDir(
    hkVector4 const & from0, hkVector4 const & invDir0,
    hkVector4 const & from1, hkVector4 const & invDir1,
    hkVector4 const & from2, hkVector4 const & invDir2,
    hkVector4 const & from3, hkVector4 const & invDir3,
    hkVector4Comparison::Mask mask)
{
    hkAabbTreeData::Bundle from;
    hkVector4 fromW;
    from.m_data[0] = from0;
    from.m_data[1] = from1;
    from.m_data[2] = from2;
    fromW = from3;

    hkAabbTreeData::Bundle inv;
    hkVector4 invW;
    inv.m_data[0] = invDir0;
    inv.m_data[1] = invDir1;
    inv.m_data[2] = invDir2;
    invW = invDir3;

    HK_TRANSPOSE4(from.m_data[0], from.m_data[1], from.m_data[2], fromW);
    HK_TRANSPOSE4(inv.m_data[0], inv.m_data[1], inv.m_data[2], invW);

    hkAabbTreeData::RayBundle rayBundle;
    rayBundle.m_from = from;
    rayBundle.m_invDir = inv;
    rayBundle.m_mask = mask;
    return rayBundle;
}

void setCollector(hkCpuWorldRayCastCollector * collector, hkpWorldRayCastCommand * command, hkpCollisionFilter const * filter)
{
    collector->resetHitInfo();
    collector->m_result = command->m_results;
    collector->m_nextFreeResult = command->m_results;
    collector->m_input = &command->m_rayInput;
    collector->m_shapeInput.m_filterInfo = command->m_rayInput.m_filterInfo;
    collector->m_command = command;
    collector->m_shapeInput.m_rayShapeCollectionFilter = command->m_rayInput.m_enableShapeCollectionFilter ? filter : HK_NULL;
}

/* ---------- template definitions */

template<class Aabb, class hkIdxType>
void hkAabbTreeRayCastUtil<Aabb, hkIdxType>::castRayFiltering(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    hkAabbTreeData::Ray const * rays,
    hkpWorldRayCastCommand * commandArray,
    hkpCollisionFilter const * filter,
    hkCpuWorldRayCastCollector * const collectors,
    hkpFixedBufferRayHitCollector * fixedBufferCollectors,
    int numRays)
{
    if (!tree)
    {
        return;
    }

    int raysIdxStack[2][ACTIVESTACK_MAX];
    hkLocalArray<float> earlyHitFractionArray(numRays);
    for (int i = 0; i < numRays; i++)
    {
        earlyHitFractionArray.pushBackUnchecked(1.0f);
    }

    int maxTaskNum = hkStackMemory::getInstance().getFreeStackSize();
    int numActiveRays[2];
    numActiveRays[0] = 0;
    numActiveRays[1] = 0;
    maxTaskNum = hkStackMemory::getInstance().getFreeStackSize();

    hkLocalArray<Task<Aabb, hkIdxType> > taskArray(TASK_MAX);
    int freeMem = 0;

    {
    Task<Aabb, hkIdxType> * rootTask = taskArray.expandByUnchecked(1);
    rootTask->m_node = *hkAabbTreeUtil::getNode<Aabb, hkIdxType>(tree->getRootNode(), 0, true);
    rootTask->m_skipNode = HK_NULL;
    rootTask->m_activeStackIdx = 0;
    rootTask->m_numRays = numRays;
    }

    for (int i = 0; i < numRays; i++)
    {
        raysIdxStack[0][numActiveRays[0]++] = i;
    }

    int iterations = 0;
    while (taskArray.getSize())
    {
        iterations++;
        Task<Aabb, hkIdxType> curTask = taskArray.back();
        taskArray.popBack(1);

        typename hkAabbTree<Aabb, hkIdxType>::Node curNode = curTask.m_node;
        typename hkAabbTree<Aabb, hkIdxType>::Node childNodes[2];
        int numRaysOut0;
        int raysOut1;

        numActiveRays[curTask.m_activeStackIdx] -= curTask.m_numRays;
        int rayIdxTop = numActiveRays[curTask.m_activeStackIdx];

        filterRays(
            tree,
            &curNode,
            curTask.m_skipNode,
            rays,
            collectors,
            fixedBufferCollectors,
            commandArray,
            filter,
            earlyHitFractionArray.begin(),
            &raysIdxStack[curTask.m_activeStackIdx][rayIdxTop],
            curTask.m_numRays,
            TASK_MAX - taskArray.getSize(),
            ACTIVESTACK_MAX - numActiveRays[0],
            ACTIVESTACK_MAX - numActiveRays[1],
            &raysIdxStack[0][numActiveRays[0]],
            numRaysOut0,
            &raysIdxStack[1][numActiveRays[1]],
            raysOut1,
            childNodes[0],
            childNodes[1]);

        numActiveRays[0] += numRaysOut0;
        numActiveRays[1] += raysOut1;

        if (numRaysOut0)
        {
            Task<Aabb, hkIdxType> * task0 = taskArray.expandByUnchecked(1);
            task0->m_node = childNodes[0];
            task0->m_skipNode = tree->getChild(&curNode, 1);
            task0->m_activeStackIdx = 0;
            task0->m_numRays = numRaysOut0;
        }
        if (raysOut1)
        {
            Task<Aabb, hkIdxType> * task1 = taskArray.expandByUnchecked(1);
            task1->m_node = childNodes[1];
            task1->m_skipNode = tree->getSkipNode(&curNode);
            task1->m_activeStackIdx = 1;
            task1->m_numRays = raysOut1;
        }
        freeMem = hkMath::max2(freeMem, taskArray.getSize());
    }
    freeMem++;
}

template<class Aabb, class hkIdxType>
void hkAabbTreeRayCastUtil<Aabb, hkIdxType>::filterRays(
    hkAabbTree<Aabb, hkIdxType> const * tree,
    typename hkAabbTree<Aabb, hkIdxType>::Node const * node,
    typename hkAabbTree<Aabb, hkIdxType>::Node const * skipNode,
    hkAabbTreeData::Ray const * rays,
    hkCpuWorldRayCastCollector * const collectors,
    hkpFixedBufferRayHitCollector * fixedBufferCollectors,
    hkpWorldRayCastCommand * commandArray,
    hkpCollisionFilter const * filter,
    float * earlyHitFractionArray,
    int * raysIdx,
    int numRays,
    int taskCap,
    int raysIdxOutCap0,
    int raysIdxOutCap1,
    int * raysIdxOut0,
    int & numRaysOut0,
    int * raysIdxOut1,
    int & numRaysOut1,
    typename hkAabbTree<Aabb, hkIdxType>::Node & child0Out,
    typename hkAabbTree<Aabb, hkIdxType>::Node & child1Out)
{
    numRaysOut1 = 0;
    numRaysOut0 = 0;
    hkVector4 const & bitScaleInv = tree->m_invScale;
    hkVector4 const & bitOffsetLow = tree->m_offsetLow;
    typename hkAabbTree<Aabb, hkIdxType>::Node const * child0;
    typename hkAabbTree<Aabb, hkIdxType>::Node const * child1;

    if (node->isLeaf())
    {
        hkAabbTreeData::hkAabbTreeAabb volume;
        Aabb::restoreAabb(node->m_volume, bitScaleInv, bitOffsetLow, volume);
        for (int i = 0; i < numRays; i++)
        {
            int rayIdx = raysIdx[i];
            hkCpuWorldRayCastCollector * collector = collectors;
            hkVector4 earlyOut;
            earlyOut.setAll(1.0f);
            if (volume.overlaps(rays[rayIdx], earlyOut))
            {
                setCollector(collector, &commandArray[rayIdx], filter);
                collector->addLeaf(node);
            }
        }
    }
    else if (raysIdxOutCap0 < numRays || raysIdxOutCap1 < numRays || taskCap < 2 || numRays <= 4)
    {
        int numBundles = (numRays + 3) >> 2;
        int idx[4] = { 0, 0, 0, 0 };
        for (int i = 0; i < numBundles; i++)
        {
            int numActiveRays = hkMath::min2(numRays - i * 4, 4);
            float earlyHitFractions[4];
            for (int j = 0; j < numActiveRays; j++)
            {
                idx[j] = raysIdx[i * 4 + j];
                hkpWorldRayCastCommand * command = &commandArray[idx[j]];
                setCollector(&collectors[j], command, filter);
                collectors[j].m_earlyOutHitFraction.setAll(earlyHitFractionArray[idx[j]]);
                earlyHitFractions[j] = earlyHitFractionArray[idx[j]];

                if (command->m_useCollector)
                {
                    collectors[j].m_fixedBufferCollector = new (&fixedBufferCollectors[j]) hkpFixedBufferRayHitCollector(command->m_results, command->m_resultsCapacity);
                    registerFixedBufferRayHitCollectorAddRayHitCallbackFunction(hkpFixedBufferRayHitCollector::addRayHitImplementation);
                }
                else
                {
                    collectors[j].m_fixedBufferCollector = HK_NULL;
                }
            }

            hkAabbTreeData::RayBundle rayBundle = bundleRaysWithInvDir(
                rays[idx[0]].m_origin, rays[idx[0]].m_invDirection,
                rays[idx[1]].m_origin, rays[idx[1]].m_invDirection,
                rays[idx[2]].m_origin, rays[idx[2]].m_invDirection,
                rays[idx[3]].m_origin, rays[idx[3]].m_invDirection,
                hkAabbTreeQueryUtilsData::s_numRaysToMask[numActiveRays]);

            typename hkAabbTreeQueryUtils<Aabb, hkIdxType>::Collector * bundleCollectors[4];
            bundleCollectors[0] = &collectors[0];
            bundleCollectors[1] = &collectors[1];
            bundleCollectors[2] = &collectors[2];
            bundleCollectors[3] = &collectors[3];

            hkAabbTreeQueryUtils<Aabb, hkIdxType>::castRayBundleSpu(tree, node, skipNode, rayBundle, bundleCollectors, earlyHitFractions);

            for (int j = 0; j < numActiveRays; j++)
            {
                earlyHitFractionArray[idx[j]] = collectors[j].m_earlyOutHitFraction(0);
            }
        }
    }
    else
    {
    child0 = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(tree->getChild(node, 0), 0, false);
    child1 = hkAabbTreeUtil::getNode<Aabb, hkIdxType>(tree->getChild(node, 1), 1, false);
    child0Out = *child0;
    child1Out = *child1;

    hkAabbTreeData::hkAabbTreeAabb aabb0;
    hkAabbTreeData::hkAabbTreeAabb aabb1;
    Aabb::restoreAabb(child0Out.m_volume, bitScaleInv, bitOffsetLow, aabb0);
    Aabb::restoreAabb(child1Out.m_volume, bitScaleInv, bitOffsetLow, aabb1);

    hkVector4 earlyOut;
    earlyOut.setAll(1.0f);

    for (int i = 0; i < numRays; i++)
    {
        int rayIdx = raysIdx[i];
        if (aabb0.overlaps(rays[rayIdx], earlyOut))
        {
            *raysIdxOut0++ = rayIdx;
            numRaysOut0++;
        }
        if (aabb1.overlaps(rays[rayIdx], earlyOut))
        {
            *raysIdxOut1++ = rayIdx;
            numRaysOut1++;
        }
    }
    }
}

/* ---------- explicit instantiations */

template struct hkAabbTreeRayCastUtil<hkAabbTreeData::hkAabbTreeAabb, unsigned short>;
template struct hkAabbTreeRayCastUtil<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>;
template struct hkAabbTreeRayCastUtil<hkAabbTreeData::hkAabbTreeAabb, unsigned int>;
template struct hkAabbTreeRayCastUtil<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>;
