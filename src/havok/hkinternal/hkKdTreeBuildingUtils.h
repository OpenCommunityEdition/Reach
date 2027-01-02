#pragma once
#ifndef __HKKDTREEBUILDINGUTILS_H__
#define __HKKDTREEBUILDINGUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkinternal/hkKdTree.h"

class hkKdTree;
struct hkKdTreeProjectedEntry;
class hkKdTreeBuilderSparseWriter;

struct hkKdTreeBuildInput
{
    class Mediator : public hkReferencedObject
    {
    public:
        static void operator delete(void * p)
        {
            hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
            hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
        }

        virtual int getNumPrimitives() const = 0;
        virtual unsigned long getPrimitiveId(int primitiveIdx) const = 0;
        virtual void projectPrimitive(unsigned long primitiveId, hkKdTreeProjectedEntry & bounds) = 0;
    };

    struct WorkingSet
    {
        hkKdTreeProjectedEntry * m_left;
        hkKdTreeProjectedEntry * m_right;
    };

    struct TreeStream;

    struct BuildRecursiveInput
    {
        BuildRecursiveInput();

        WorkingSet * m_buffers;
        int m_currentBuffer;
        int m_currentNodeIdx;
        int m_startPrimIdx;
        int m_endPrimIdx;
        int m_maxNodeIdx;
        int m_numAvailableEmptyNodes;
        int m_maxDepth;
        hkKdTreeProjectedEntry m_bounds;
        hkKdTreeBuilderSparseWriter * m_writer;
        hkVector4Comparison m_splitAxisMask;
    };
};

class hkKdTreeBuildingUtils
{
public:
    static void allocateBuffers(hkKdTreeBuildInput::WorkingSet & buffers, int numPrimitives);
    static void deallocateBuffers(hkKdTreeBuildInput::WorkingSet & buffers, int numPrimitives);
    static void projectPrimitives(hkKdTreeBuildInput::Mediator * __restrict mediator, int startPrim, int endPrim, hkKdTreeProjectedEntry * __restrict projectedEntries);
    static void buildTree(hkKdTreeBuildInput::WorkingSet & buffers, hkKdTree * treeOut);
    static void buildTree(hkKdTreeBuildInput::WorkingSet & buffers, hkKdTreeNode * nodesOut, hkKdTreeProjectedEntry * projEntOut, int numPrimitives, int maxNodeIdx, int numAvailableEmptyNodes, int & numNodesOut);
    static void completeDistributedBuild(hkKdTree * tree, int numPrimitives, int * numNodes, int * numEntries);
    static void buildTreeDistributed(hkKdTreeBuildInput::Mediator & mediator, hkKdTree * tree);
};

/* ---------- prototypes */

/* ---------- globals */

inline hkKdTreeBuildInput::BuildRecursiveInput::BuildRecursiveInput()
    : m_currentNodeIdx(-1)
{
    m_splitAxisMask.set(hkVector4Comparison::MASK_XYZ);
}

/* ---------- public code */

#endif // __HKKDTREEBUILDINGUTILS_H__

