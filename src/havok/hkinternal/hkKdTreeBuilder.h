#pragma once
#ifndef __HKKDTREEBUILDER_H__
#define __HKKDTREEBUILDER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkinternal/hkKdTreeBuildingUtils.h"

enum hkSplitPrimitivesStatus
{
    SPLIT_PRIMITIVES_OK,
    SPLIT_PRIMITIVES_INDISTINGUISHABLE
};

class hkKdTreeBuilderSparseWriter
{
public:
    hkKdTreeBuilderSparseWriter();
    ~hkKdTreeBuilderSparseWriter();

    void putNodeToMainMemory(hkKdTreeNode * root, int currentNodeIdx, hkKdTreeNode & node);
    void putProjEntToMainMemory(hkKdTreeProjectedEntry * base, int peIdx, hkKdTreeProjectedEntry const & peToWrite);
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
    struct SplitPrimitivesResults
    {
        int m_splitAxis;
        int m_splitIndex;
        hkUint16 m_splitMin;
        hkUint16 m_splitMax;
    };

    static hkSplitPrimitivesStatus splitPrimitives(hkKdTreeBuildInput::WorkingSet const & buffersIn, int startPrimIdx, int endPrimIdx, SplitPrimitivesResults & results, int & numAvailableEmptyNodes, hkKdTreeBuildInput::WorkingSet & buffersOut, hkKdTreeProjectedEntry const & bounds, hkVector4Comparison const & allowedEmptySplits);
    static void checkBuildRecursiveInput(hkKdTreeBuildInput::BuildRecursiveInput const & input);
    static int buildTreeRecursive(hkKdTreeBuildInput::BuildRecursiveInput const & input, hkKdTreeBuildInput::TreeStream * treeStream, hkKdTreeProjectedEntry * projEntOut, int & numNodes, int & numPrims);
    static hkSplitPrimitivesStatus splitPrimitivesExactly(hkKdTreeBuildInput::WorkingSet const & buffersIn, int startPrimIdx, int endPrimIdx, SplitPrimitivesResults & results, hkKdTreeBuildInput::WorkingSet & buffersOut, hkKdTreeProjectedEntry const & bounds);
    static void splitTreeBuilding(hkKdTreeBuildInput::WorkingSet const & buffers, hkKdTreeNode * nodesOut, int numPrimitives, int numAvailableEmptyNodes, hkKdTreeBuildInput::BuildRecursiveInput * subJobInputs, int subJobSizes[4], hkKdTreeProjectedEntry const & rootBounds);
    static void writeEmptyLeaf(hkKdTreeNode * treeRoot, int nodeIdx, hkKdTreeBuilderSparseWriter * writer);
    static void writeSinglePrimitiveToLeaf(hkKdTreeNode * treeRoot, hkKdTreeProjectedEntry * entriesIn, hkKdTreeProjectedEntry * projEntOut, int nodeIdx, int primIdx, hkKdTreeBuilderSparseWriter * writer);
    static int writeMultiplePrimitivesToLeaf(hkKdTreeNode * __restrict treeRoot, hkKdTreeProjectedEntry const * entriesIn, hkKdTreeProjectedEntry * __restrict projEntOut, int nodeIdx, int primIdx, int numPrims, hkKdTreeBuilderSparseWriter * writer);
};

/* ---------- prototypes */

/* ---------- globals */

inline hkKdTreeBuilderSparseWriter::~hkKdTreeBuilderSparseWriter()
{
    flush();
}

/* ---------- public code */

#ifdef HK_KDTREEBUILDER_INTERNAL
struct hkKdTreeBuildInput::TreeStream
{
    hkKdTreeNode * m_root;
};
#endif

#endif // __HKKDTREEBUILDER_H__

