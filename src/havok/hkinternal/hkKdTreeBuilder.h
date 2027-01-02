#pragma once
#ifndef __HKKDTREEBUILDER_H__
#define __HKKDTREEBUILDER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkinternal/hkKdTreeBuildingUtils.h"

class hkKdTreeBuilderSparseWriter
{
public:
    hkKdTreeBuilderSparseWriter();
    ~hkKdTreeBuilderSparseWriter();
protected:
    void flush();
public:

    hkKdTreeProjectedEntry m_cache[16];
    int m_numCached;
};

template<typename EntryConstPtr, typename EntryPtr, int UseSpu>
class hkKdTreeBuilder
{
public:
    static void checkBuildRecursiveInput(hkKdTreeBuildInput::BuildRecursiveInput const & input);
    static int buildTreeRecursive(hkKdTreeBuildInput::BuildRecursiveInput const & input, hkKdTreeBuildInput::TreeStream * treeStream, hkKdTreeProjectedEntry * projEntOut, int & numNodes, int & numPrims);
    static void splitTreeBuilding(hkKdTreeBuildInput::WorkingSet const & buffers, hkKdTreeNode * nodesOut, int numPrimitives, int numAvailableEmptyNodes, hkKdTreeBuildInput::BuildRecursiveInput * subJobInputs, int subJobSizes[4], hkKdTreeProjectedEntry const & rootBounds);
};

/* ---------- prototypes */

/* ---------- globals */

inline hkKdTreeBuilderSparseWriter::~hkKdTreeBuilderSparseWriter()
{
    flush();
}

/* ---------- public code */

#endif // __HKKDTREEBUILDER_H__

