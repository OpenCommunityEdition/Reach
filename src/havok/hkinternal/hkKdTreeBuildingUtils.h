#pragma once
#ifndef __HKKDTREEBUILDINGUTILS_H__
#define __HKKDTREEBUILDINGUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

class hkKdTree;
struct hkKdTreeProjectedEntry;

struct hkKdTreeBuildInput
{
    class Mediator : public hkReferencedObject
    {
    public:
        Mediator();
        virtual ~Mediator();
        virtual int getNumPrimitives() const = 0;
    };

    struct WorkingSet
    {
        hkKdTreeProjectedEntry * m_left;
        hkKdTreeProjectedEntry * m_right;
    };
};

class hkKdTreeBuildingUtils
{
public:
    static void allocateBuffers(hkKdTreeBuildInput::WorkingSet & buffers, int numPrimitives);
    static void deallocateBuffers(hkKdTreeBuildInput::WorkingSet & buffers, int numPrimitives);
    static void projectPrimitives(hkKdTreeBuildInput::Mediator * __restrict mediator, int startPrim, int endPrim, hkKdTreeProjectedEntry * __restrict projectedEntries);
    static void buildTree(hkKdTreeBuildInput::WorkingSet & buffers, hkKdTree * treeOut);
    static void completeDistributedBuild(hkKdTree * tree, int numPrimitives, int * numNodes, int * numEntries);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKKDTREEBUILDINGUTILS_H__

