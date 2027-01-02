#pragma once
#ifndef __HKPMOPPDEFAULTASSEMBLERINTERNAL_H__
#define __HKPMOPPDEFAULTASSEMBLERINTERNAL_H__

#ifdef HK_HKPMOPPDEFAULTASSEMBLER_INTERNAL

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkpinternal/hkpMoppCompiler.h"
#include "havok/hkpinternal/hkpMoppShapeMediator.h"

enum HK_MOPP_SPLIT_DIRECTIONS
{
    HK_MOPP_SPLIT_X = 0,
    HK_MOPP_SPLIT_Y = 1,
    HK_MOPP_SPLIT_Z = 2,
    HK_MOPP_SPLIT_YZ = 3,
    HK_MOPP_SPLIT_Y_MINUS_Z = 4,
    HK_MOPP_SPLIT_XZ = 5,
    HK_MOPP_SPLIT_X_MINUS_Z = 6,
    HK_MOPP_SPLIT_XY = 7,
    HK_MOPP_SPLIT_X_MINUS_Y = 8,
    HK_MOPP_SPLIT_XYZ = 9,
    HK_MOPP_SPLIT_XY_MINUS_Z = 10,
    HK_MOPP_SPLIT_X_MINUS_YZ = 11,
    HK_MOPP_SPLIT_X_MINUS_Y_MINUS_Z = 12,
    HK_MOPP_SPLIT_MAX = 13
};

struct hkpMoppSplittingPlaneDirection
{
    hkVector4 m_direction;
    float m_weight;
    int m_index;
};

class hkpMoppTerminalCompressor
{
public:
    virtual ~hkpMoppTerminalCompressor() {}
    virtual int calcCompressedSize(hkUint32 const * ids, int numIds) = 0;
    virtual void compress(hkUint32 const * ids, int numIds, hkUint8 * outBuf) = 0;
};

class hkpMoppAssemblerData
{
public:
    enum hkpRescaleCommandType
    {
        HK_NO_RESCALE = 0,
        HK_RESCALE = 1
    };

    enum hkpCutCommandType
    {
        HK_NO_CUT = 0,
        HK_CUT_8 = 1,
        HK_CUT_24 = 2
    };

    hkBool m_isAssembled;
    hkBool m_isScaled;
    hkEnum<hkpRescaleCommandType, signed char> m_rescaleCommand;
    hkEnum<hkpCutCommandType, signed char> m_cutCommand[3];
    int m_chunkId;
    int m_minCutPlane[3];
    int m_maxCutPlane[3];
    int m_codeOffset;
};

class hkpMoppTreeNode;
class hkpMoppTreeInternalNode;
class hkpMoppTreeTerminal;

class hkpMoppBasicNode
{
public:
    inline hkVector4 const & getPlaneNormal() const;

    hkpMoppTreeNode * m_parent;
    hkBool m_isTerminal;
    int m_unused;
    float m_extents[3][2];
    int m_minPrimitiveId;
    int m_maxPrimitiveId;
    int m_numProperties;
    unsigned int m_minProperty[1];
    unsigned int m_maxProperty[1];
};

class hkpMoppTreeNode : public hkpMoppBasicNode
{
public:
    inline hkpMoppTreeInternalNode * toNode();
    inline hkpMoppTreeTerminal * toTerminal();

    hkpMoppAssemblerData m_assemblerData;
};

class hkpMoppTreeInternalNode : public hkpMoppTreeNode
{
public:
    hkVector4 const * m_planeNormal;
    float m_minPlane;
    float m_maxPlane;
    int m_unusedInternal;
    hkpMoppTreeNode * m_right;
    hkpMoppTreeNode * m_left;
    int m_unusedEnd;
};

class hkpMoppTreeTerminal : public hkpMoppTreeNode
{
public:
    hkpMoppCompilerPrimitive * m_primitive;
};

inline hkVector4 const & hkpMoppBasicNode::getPlaneNormal() const
{
    return *static_cast<hkpMoppTreeInternalNode const *>(this)->m_planeNormal;
}

inline hkpMoppTreeInternalNode * hkpMoppTreeNode::toNode()
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Builder/Splitter/hkpMoppSplitTypes.h"
#line 162
    HK_ASSERT(0x72b4d18a, !m_isTerminal);
#pragma pop_macro("__FILE_HAVOK__")
    return static_cast<hkpMoppTreeInternalNode *>(this);
}

inline hkpMoppTreeTerminal * hkpMoppTreeNode::toTerminal()
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Builder/Splitter/hkpMoppSplitTypes.h"
#line 169
    HK_ASSERT(0x3f08f90a, m_isTerminal);
#pragma pop_macro("__FILE_HAVOK__")
    return static_cast<hkpMoppTreeTerminal *>(this);
}

class hkpMoppAssemblerRescaleCommand
{
public:
    inline hkpMoppAssemblerRescaleCommand()
    {
        m_valid = false;
    }

    hkBool m_valid;
    int m_bits;
    int m_offset[3];
};

class hkpMoppAssemblerNodeInfo
{
public:
    inline hkpMoppAssemblerNodeInfo(hkpMoppTreeNode const * node, hkpMoppCode::CodeInfo const & codeInfo)
    {
        updateExtents(node, codeInfo);
        m_currentBitsResolution = 16;
        m_accumOffset[2] = 0;
        m_accumOffset[1] = 0;
        m_accumOffset[0] = 0;
        m_depth = -1;
        m_terminalOffset = 0;
        m_isChunkRoot = false;
        updateOffsetAndSpread(node);
        calcMaxExtentsSignificantBits();
    }

    inline hkpMoppAssemblerNodeInfo(hkpMoppAssemblerNodeInfo const & parent, hkpMoppTreeNode const * node, hkpMoppCode::CodeInfo const & codeInfo)
    {
        *this = parent;
        updateOffsetAndSpread(node);
        updateExtents(node, codeInfo);
        m_depth = parent.m_depth + 1;
        m_isChunkRoot = false;
        calcMaxExtentsSignificantBits();
    }

    inline int calcSignificantBits(unsigned int val)
    {
        int bits = 0;
        while (val != 0)
        {
            val >>= 1;
            bits++;
        }
        return bits;
    }

    inline void calcMaxExtentsSignificantBits()
    {
        int maxBits;
        int maxExtent;
        int sigBits;
        maxExtent = getMaxExtentFixedPoint();
        sigBits = calcSignificantBits(static_cast<unsigned int>(maxExtent));
        maxBits = -1;
        for (int i = 0; i < 3; i++)
        {
            int round = 1 << (sigBits - 4);
            int numBits = calcSignificantBits(static_cast<unsigned int>(maxExtent + round));
            maxBits = hkMath::max2(numBits, maxBits);
        }
        m_maxExtentsSignificantBits = hkMath::min2(24, maxBits);
    }

    inline int getMaxExtentFixedPoint()
    {
        int maxExtent = m_extents[0][1] - m_extents[0][0];
        maxExtent = hkMath::max2(maxExtent, m_extents[1][1] - m_extents[1][0]);
        maxExtent = hkMath::max2(maxExtent, m_extents[2][1] - m_extents[2][0]);
        return maxExtent;
    }

protected:
    inline void updateOffsetAndSpread(hkpMoppTreeNode const * node)
    {
        m_numTerminals = node->m_maxPrimitiveId - node->m_minPrimitiveId;
        m_numProperties = node->m_numProperties;
        for (int i = 0; i < node->m_numProperties; i++)
        {
            m_propertyOffset[i] = node->m_minProperty[i];
            m_propertyRange[i] = node->m_maxProperty[i] - node->m_minProperty[i];
        }
    }

    inline void updateExtents(hkpMoppTreeNode const * node, hkpMoppCode::CodeInfo const & codeInfo)
    {
        int maxExtent = 0;
        for (int i = 0; i < 3; i++)
        {
            m_extents[i][0] = hkMath::hkFloorToInt((node->m_extents[i][0] - codeInfo.m_offset(i)) * codeInfo.getScale());
            m_extents[i][1] = hkMath::hkFloorToInt((node->m_extents[i][1] - codeInfo.m_offset(i)) * codeInfo.getScale()) + 1;
            int extent = m_extents[i][1] - m_extents[i][0];
            maxExtent = hkMath::max2(maxExtent, extent);
        }
    }

public:
    int m_depth;
    hkBool m_isChunkRoot;
    int m_maxExtentsSignificantBits;
    int m_extents[3][2];
    int m_currentBitsResolution;
    int m_accumOffset[3];
    int m_terminalOffset;
    int m_numTerminals;
    int m_numProperties;
    unsigned int m_propertyOffset[1];
    unsigned int m_propertyRange[1];
};

class hkpMoppAssemblerCutInfo : public hkpMoppAssemblerNodeInfo
{
public:
    inline hkpMoppAssemblerCutInfo(hkpMoppTreeNode const * node, hkpMoppCode::CodeInfo const & codeInfo)
        : hkpMoppAssemblerNodeInfo(node, codeInfo)
    {
    }

    inline hkpMoppAssemblerCutInfo(hkpMoppAssemblerCutInfo const & parent, hkpMoppTreeNode const * node, hkpMoppCode::CodeInfo const & codeInfo)
        : hkpMoppAssemblerNodeInfo(parent, node, codeInfo)
    {
    }

    inline void calcPossibleCutPlanes()
    {
        for (int i = 0; i < 3; i++)
        {
            int minE = m_extents[i][0];
            int maxE = m_extents[i][1];
            int bits = m_currentBitsResolution;
            m_minCutPos[i] = (minE >> bits) << bits;
            m_maxCutPos[i] = ((maxE >> bits) + 1) << bits;
        }
    }

    int m_minCutPos[3];
    int m_maxCutPos[3];
};

#endif // HK_HKPMOPPDEFAULTASSEMBLER_INTERNAL

#endif // __HKPMOPPDEFAULTASSEMBLERINTERNAL_H__
