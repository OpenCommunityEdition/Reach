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
class hkpMoppTreeInternalNode;
class hkpMoppTreeTerminal;
class hkpMoppAssemblerNodeInfo;
class hkpMoppAssemblerCutInfo;
class hkpMoppAssemblerRescaleCommand;
enum HK_MOPP_SPLIT_DIRECTIONS;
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
    static void operator delete(void * p);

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
    void updateParams(hkpMoppAssemblerParams const & params);
    int calcChunkPoints(hkpMoppTreeNode * currentNode, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & currentInfo, hkArray<unsigned int> & terminalIds);
    int calcTerminalIdsForChunks(hkpMoppTreeNode * node, int chunkId, int terminalId);
    void assembleSubNodeIntoChunks(hkpMoppTreeNode * currentNode, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & currentInfo, int chunkId, hkArray<unsigned int> & terminalIds);

protected:
    void releaseNode(hkpMoppTreeNode * node);
    hkBool shouldAssemble(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & info);
    int calcRescaleBits(hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info);
    void recalcRescale(hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info, hkpMoppAssemblerRescaleCommand & rescaleCmd);
    int preCalcScale(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info);
    void fixScale(hkpMoppTreeNode * node);
    void calcTermCut(hkpMoppTreeNode * node, hkpMoppAssemblerCutInfo & info);
    void preCalcCutPositions(hkpMoppTreeNode * node, hkpMoppAssemblerCutInfo const & parentInfo, hkpMoppAssemblerCutInfo & info);
    void initTopDown(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info, hkpMoppAssemblerRescaleCommand & rescaleCmd);
    int assemblesubNode(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info);
    void calcReoffset(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info);
    void addProperty(int propIndex, int value);
    int addJumpChunk(int chunkId);
    int addDataOffset(int offset, int size);
    void addRescale(hkpMoppAssemblerRescaleCommand const & cmd);
    void addTermIdOffset(unsigned int offset);
    void addCut(hkpMoppTreeNode const * node, hkpMoppAssemblerNodeInfo const & info);
    void addSplit(int minPos, int maxPos, HK_MOPP_SPLIT_DIRECTIONS splitCode, int leftStart, int rightStart);
    void checkAndAddProperties(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info);
    int addTerminals(hkpMoppTreeTerminal * terminal, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo const & info);
    void addJump(unsigned int target);
    HK_MOPP_SPLIT_DIRECTIONS getSplitCode(hkVector4 const & normal);
    void findPlanes(hkpMoppTreeInternalNode const * node, hkpMoppAssemblerNodeInfo const & info, int & maxPlane, int & minPlane);
    int assembleCutAndTerminalCommand(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info);
    int assembleNonTerminalCommand(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info, hkpMoppAssemblerRescaleCommand & rescaleCmd);
    int assembleJumpChunkCommand(hkpMoppTreeNode * node);
    hkBool shouldRescale(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info);
    void updateMaxCutPlanePosition(hkpMoppTreeNode * node, HK_MOPP_SPLIT_DIRECTIONS splitCode, int pos);
    void updateMinCutPlanePosition(hkpMoppTreeNode * node, HK_MOPP_SPLIT_DIRECTIONS splitCode, int pos);
    hkArray<hkpMoppSplittingPlaneDirection> m_splittingPlaneDirections;
    hkpMoppAssemblerParams m_params;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPDEFAULTASSEMBLER_H__

