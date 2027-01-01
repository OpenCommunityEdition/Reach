#pragma once
#ifndef __HKPMOPPDEFAULTSPLITTER_H__
#define __HKPMOPPDEFAULTSPLITTER_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppSplitter.h"

/* ---------- constants */

/* ---------- definitions */

template<typename T>
class hkpFreeList
{
public:
    hkpFreeList() : m_first(HK_NULL), m_numFree(0) {}
    T m_first;
    int m_numFree;
};

class hkpMoppDefaultSplitter : public hkpMoppSplitter
{
public:
    hkpMoppDefaultSplitter();
    virtual ~hkpMoppDefaultSplitter();

protected:
    virtual void releaseNode(hkpMoppTreeNode * node);
    virtual int getFreeNodes();

public:
    virtual hkpMoppTreeNode * buildTree(
        hkpMoppMediator * mediator,
        hkpMoppCostFunction * costFunction,
        hkpMoppAssembler * assembler,
        hkpMoppSplitParams const & splitParams,
        hkpMoppScratchArea & scratchArea);

protected:
    hkpMoppSplitParams const * m_splitParams;
    int m_numAllocatedNodes;
    hkpFreeList<hkpMoppTreeInternalNode *> m_freeInternalNodes;
    hkpFreeList<hkpMoppTreeTerminal *> m_freeTerminals;
    hkpMoppCostFunction * m_costFunction;
    hkpMoppAssembler * m_assembler;
    hkpMoppMediator * m_mediator;
    int m_numPrimitives;
    int m_maxNodes;
    int m_curDepth;
    int m_maxDepth;
    int m_numLevels;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPDEFAULTSPLITTER_H__

