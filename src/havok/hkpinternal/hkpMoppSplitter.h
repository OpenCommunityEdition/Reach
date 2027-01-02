#pragma once
#ifndef __HKPMOPPSPLITTER_H__
#define __HKPMOPPSPLITTER_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkpinternal/hkpMoppCostFunction.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppMediator;
class hkpMoppAssembler;
class hkpMoppTreeNode;
class hkpMoppTreeInternalNode;
class hkpMoppTreeTerminal;
struct hkpMoppCompilerPrimitive;

class hkpMoppNodeMgr : public hkReferencedObject
{
public:
    hkpMoppNodeMgr();
    virtual ~hkpMoppNodeMgr();

protected:
    friend class hkpMoppDefaultAssembler;
    virtual void releaseNode(hkpMoppTreeNode * node) = 0;
    virtual int getFreeNodes() = 0;
};

class hkpMoppSplitter : public hkpMoppNodeMgr
{
public:
    struct hkpMoppSplitParams
    {
        hkpMoppSplitParams(hkpMoppMeshType meshType = HK_MOPP_MESH_TYPE_DEFAULT);

        float m_weightPrimitiveSplits;
        int m_extraPrimitives;
        int m_maxLeafPrimitives;
        int m_maxDepth;
        int m_numLevels;
        hkBool m_interleavedBuilding;
    };

    struct hkpMoppScratchArea
    {
        hkpMoppCompilerPrimitive * m_primitives;
        hkpMoppTreeInternalNode * m_internalNodes;
        hkpMoppTreeTerminal * m_terminals;
    };

    hkpMoppSplitter();
    virtual ~hkpMoppSplitter();
    virtual hkpMoppTreeNode * buildTree(
        hkpMoppMediator * mediator,
        hkpMoppCostFunction * costFunction,
        hkpMoppAssembler * assembler,
        hkpMoppSplitParams const & splitParams,
        hkpMoppScratchArea & scratchArea) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPSPLITTER_H__

