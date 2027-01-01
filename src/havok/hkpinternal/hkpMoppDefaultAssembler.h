#pragma once
#ifndef __HKPMOPPDEFAULTASSEMBLER_H__
#define __HKPMOPPDEFAULTASSEMBLER_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpinternal/hkpMoppCode.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppCodeGenerator;
class hkpMoppMediator;
class hkpMoppNodeMgr;
class hkpMoppTreeNode;
struct hkpMoppCompilerChunkInfo;
struct hkpMoppSplittingPlaneDirection;

class hkpMoppAssembler : public hkReferencedObject
{
public:
    struct hkpMoppAssemblerParams
    {
        hkpMoppAssemblerParams();

        float m_relativeFitToleranceOfInternalNodes;
        float m_absoluteFitToleranceOfInternalNodes;
        float m_absoluteFitToleranceOfTriangles;
        hkVector4 m_absoluteFitToleranceOfAxisAlignedTriangles;
        int m_maxBitOffset;
        hkBool m_interleavedBuilding;
    };

    hkpMoppAssembler();
    virtual ~hkpMoppAssembler();

    virtual int getNumSplittingPlaneDirections() const = 0;
    virtual hkpMoppSplittingPlaneDirection const * getSplittingPlaneDirections() const = 0;
    virtual void assemble(hkpMoppTreeNode * root, hkpMoppNodeMgr * nodeMgr, int numPrimitives) = 0;
    virtual void getScaleInfo(hkpMoppTreeNode * root, hkpMoppCode::CodeInfo * info) = 0;

    hkpMoppMediator * m_mediator;
    hkpMoppNodeMgr * m_nodeMgr;
    hkpMoppCodeGenerator * m_codeGenerator;
    hkpMoppCompilerChunkInfo * m_chunkInfo;
    int m_numBits;
    int m_maxBitOffset;
    int m_useReindexing;
    int m_numChunks;
    int m_currentOffset;
    int m_numPrimitives;
    hkpMoppCode::CodeInfo m_codeInfo;
};

class hkpMoppDefaultAssembler : public hkpMoppAssembler
{
public:
    hkpMoppDefaultAssembler(
        hkpMoppAssemblerParams const & params,
        hkpMoppCodeGenerator * codeGenerator,
        hkpMoppMediator * mediator);
    virtual ~hkpMoppDefaultAssembler();

    virtual int getNumSplittingPlaneDirections() const;
    virtual hkpMoppSplittingPlaneDirection const * getSplittingPlaneDirections() const;
    virtual void assemble(hkpMoppTreeNode * root, hkpMoppNodeMgr * nodeMgr, int numPrimitives);
    virtual void getScaleInfo(hkpMoppTreeNode * root, hkpMoppCode::CodeInfo * info);

protected:
    hkArray<hkpMoppSplittingPlaneDirection> m_splittingPlaneDirections;
    hkpMoppAssemblerParams m_params;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPDEFAULTASSEMBLER_H__

