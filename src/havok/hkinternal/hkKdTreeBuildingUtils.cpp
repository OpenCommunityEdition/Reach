/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkinternal/hkKdTree.h"
#include "havok/hkinternal/hkKdTreeBuilder.h"
#include "havok/hkinternal/hkKdTreeBuildingUtils.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\KdTree\\Build\\hkKdTreeBuildingUtils.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkKdTreeBuildingUtils::allocateBuffers(hkKdTreeBuildInput::WorkingSet & buffersOut, int numPrimitives)
{
    buffersOut.m_left = hkAllocateChunk<hkKdTreeProjectedEntry>(numPrimitives, 2);
    buffersOut.m_right = hkAllocateChunk<hkKdTreeProjectedEntry>(numPrimitives, 2);
}

void hkKdTreeBuildingUtils::deallocateBuffers(hkKdTreeBuildInput::WorkingSet & buffers, int numPrimitives)
{
    if (numPrimitives > 0)
    {
        hkDeallocateChunk(buffers.m_right, numPrimitives, 2);
        hkDeallocateChunk(buffers.m_left, numPrimitives, 2);
    }
}

void hkKdTreeBuildingUtils::buildTree(hkKdTreeBuildInput::WorkingSet & buffers, hkKdTree * treeOut)
{
    if (treeOut->getNumPrimitives() > 0)
    {
        buildTree(
            buffers,
            treeOut->getRoot(),
            treeOut->getProjectedEntries(),
            treeOut->m_nodes.getSize(),
            treeOut->getNumPrimitives(),
            treeOut->getNumReservedEmptyNodes(),
            treeOut->m_treeFlags);
    }
}

void hkKdTreeBuildingUtils::buildTree(
    hkKdTreeBuildInput::WorkingSet & buffers,
    hkKdTreeNode * treeOut,
    hkKdTreeProjectedEntry * projEntOut,
    int treeOutSize,
    int numPrims,
    int numAvailableEmptyNodes,
    int & maxDepthOut)
{
    hkKdTreeProjectedEntry bounds;
    bounds.reset();

    int numNodes = 1;
    hkKdTreeNode * nodePtr = treeOut;
    hkKdTreeBuildInput::BuildRecursiveInput input;
    input.m_buffers = &buffers;
    input.m_currentBuffer = 0;
    input.m_startPrimIdx = 0;
    input.m_endPrimIdx = numPrims;
    input.m_bounds = bounds;
    input.m_currentNodeIdx = treeOutSize;

    hkKdTreeBuilderSparseWriter sparseWriter;
    input.m_writer = &sparseWriter;

    int numEmptyNodes = numAvailableEmptyNodes;
    maxDepthOut = hkKdTreeBuilder<hkKdTreeProjectedEntry const *, hkKdTreeProjectedEntry * __restrict, 0>::buildTreeRecursive(
        input,
        reinterpret_cast<hkKdTreeBuildInput::TreeStream *>(&nodePtr),
        projEntOut,
        numNodes,
        numEmptyNodes);
}

void hkKdTreeBuildingUtils::completeDistributedBuild(hkKdTree * tree, int numPrimitives, int * depths, int * subJobSizes)
{
    if (numPrimitives >= 8)
    {
        hkKdTreeNode * nodePtr = tree->m_nodes.begin();
        int subRootIdx = 8;
        for (int i = 0; i < 4; i++)
        {
            if (nodePtr[subRootIdx].isLeaf())
            {
                nodePtr[4 + i] = nodePtr[subRootIdx];
            }
            else
            {
                int offset = static_cast<int>(nodePtr[subRootIdx].getLeft() - &nodePtr[4 + i]) * sizeof(hkKdTreeNode);
                nodePtr[4 + i] = nodePtr[subRootIdx];
                nodePtr[4 + i].setLeftAndRightByteOffset(offset);
#line 110
                HK_ASSERT(0x2a95d152, nodePtr[4 + i].getLeft() == nodePtr[subRootIdx].getLeft());
            }
            subRootIdx += subJobSizes[i];
        }
    }

    if (depths)
    {
        tree->m_treeFlags = hkMath::max2(
            hkMath::max2(depths[0], depths[1]),
            hkMath::max2(depths[2], depths[3]));
    }
}

void hkKdTreeBuildingUtils::projectPrimitives(
    hkKdTreeBuildInput::Mediator * __restrict mediator,
    int startIdx,
    int endIdx,
    hkKdTreeProjectedEntry * __restrict output)
{
    hkKdTreeProjectedEntry * p = output + startIdx;
    for (int i = startIdx; i < endIdx; i++)
    {
        hkMath::prefetch128(p + 4);
        hkKdTreeProjectedEntry bounds;
        unsigned long primId = mediator->getPrimitiveId(i);
        mediator->projectPrimitive(primId, bounds);
        bounds.setPrimitiveId(primId);
#line 142
        HK_ASSERT(0x6ee054b1, primId == bounds.getPrimitiveId());
        *p = bounds;
        p++;
    }
}

void hkKdTreeBuildingUtils::buildTreeDistributed(hkKdTreeBuildInput::Mediator & mediator, hkKdTree * tree)
{
    hkKdTreeNode * treeRoot = tree->getRoot();

    hkArray<hkKdTreeProjectedEntry> entriesIn(mediator.getNumPrimitives());
    hkArray<hkKdTreeProjectedEntry> entriesOut(mediator.getNumPrimitives());

    hkKdTreeBuildInput::WorkingSet buffers;
    buffers.m_left = entriesIn.begin();
    buffers.m_right = entriesOut.begin();

    projectPrimitives(&mediator, 0, mediator.getNumPrimitives(), entriesIn.begin());

    hkKdTreeProjectedEntry initialBounds;
    initialBounds.reset();

#line 167
    HK_ASSERT(0x477494cb, tree->getNumPrimitives() == mediator.getNumPrimitives());

    if (mediator.getNumPrimitives() < 8)
    {
        int reservedEmptyNodes = tree->getNumReservedEmptyNodes();
        buildTree(
            buffers,
            tree->m_nodes.begin(),
            tree->getProjectedEntries(),
            tree->m_nodes.getSize(),
            mediator.getNumPrimitives(),
            reservedEmptyNodes,
            tree->m_treeFlags);
        return;
    }

    hkKdTreeBuildInput::BuildRecursiveInput subJobInputs[4];
    hkKdTreeBuildInput::WorkingSet subWorkSets[4];
    subJobInputs[0].m_buffers = &subWorkSets[0];
    subJobInputs[1].m_buffers = &subWorkSets[1];
    subJobInputs[2].m_buffers = &subWorkSets[2];
    subJobInputs[3].m_buffers = &subWorkSets[3];

    int subTreeSizes[4];
#line 186
    HK_ASSERT(0x37b6ed69, tree->getNodes().getSize() >= 4);

    hkKdTreeBuilder<hkKdTreeProjectedEntry const *, hkKdTreeProjectedEntry * __restrict, 0>::splitTreeBuilding(
        buffers,
        treeRoot,
        tree->m_nodes.getSize(),
        mediator.getNumPrimitives(),
        subJobInputs,
        subTreeSizes,
        initialBounds);

    int reservedEmptyNodes = tree->getNumReservedEmptyNodes();
    int emptyNodesPerSubJob[4];
    emptyNodesPerSubJob[0] = reservedEmptyNodes / 4;
    emptyNodesPerSubJob[1] = reservedEmptyNodes / 4;
    emptyNodesPerSubJob[2] = reservedEmptyNodes / 4;
    emptyNodesPerSubJob[3] = reservedEmptyNodes - emptyNodesPerSubJob[0] - emptyNodesPerSubJob[1] - emptyNodesPerSubJob[2];

    int depths[4];
    int curNodeIdx = 8;

    for (int i = 0; i < 4; i++)
    {
        hkKdTreeBuildInput::WorkingSet curBuffers;
        curBuffers.m_left = subJobInputs[i].m_buffers->m_left;
        curBuffers.m_right = subJobInputs[i].m_buffers->m_right;

        hkKdTreeBuildInput::BuildRecursiveInput input;
        input.m_buffers = &curBuffers;
        input.m_currentBuffer = subJobInputs[i].m_currentBuffer;
        input.m_startPrimIdx = subJobInputs[i].m_startPrimIdx;
        input.m_endPrimIdx = subJobInputs[i].m_endPrimIdx;
        input.m_bounds = subJobInputs[i].m_bounds;
        input.m_currentNodeIdx = tree->m_nodes.getSize();

        hkKdTreeBuilderSparseWriter sparseWriter;
        input.m_writer = &sparseWriter;

        hkKdTreeBuilder<hkKdTreeProjectedEntry const *, hkKdTreeProjectedEntry * __restrict, 0>::checkBuildRecursiveInput(input);

        int numAllocatedNodes = 1;
        hkKdTreeNode * subRoot = treeRoot + curNodeIdx;
        subTreeSizes[i] += emptyNodesPerSubJob[i] + (emptyNodesPerSubJob[i] & 1);
        curNodeIdx += subTreeSizes[i];

        depths[i] = hkKdTreeBuilder<hkKdTreeProjectedEntry const *, hkKdTreeProjectedEntry * __restrict, 0>::buildTreeRecursive(
            input,
            reinterpret_cast<hkKdTreeBuildInput::TreeStream *>(&subRoot),
            tree->getProjectedEntries(),
            numAllocatedNodes,
            emptyNodesPerSubJob[i]);
        depths[i] += 2;
    }

    completeDistributedBuild(tree, mediator.getNumPrimitives(), depths, subTreeSizes);
}

/* ---------- private code */

/* ---------- reverse engineering */
