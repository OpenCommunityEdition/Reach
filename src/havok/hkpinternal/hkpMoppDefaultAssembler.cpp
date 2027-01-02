/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_HKPMOPPDEFAULTASSEMBLER_INTERNAL
#define HK_SOURCE_ROOT "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkpinternal/hkpMoppCodeGenerator.h"
#include "havok/hkpinternal/hkpMoppCompiler.h"
#include "havok/hkpinternal/hkpMoppDefaultAssembler.h"
#include "havok/hkpinternal/hkpMoppDefaultAssemblerInternal.h"
#include "havok/hkpinternal/hkpMoppSplitter.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Builder\\Assembler\\hkpMoppDefaultAssembler.cpp"

static const int DATA_OFFSET_COMMAND_SIZE = 5;
static const int COMPRESSED_DATA_ALIGNMENT = 4;

enum
{
    HK_MOPP_JUMP8 = 0x05,
    HK_MOPP_JUMP16 = 0x06,
    HK_MOPP_JUMP24 = 0x07,
    HK_MOPP_JUMP32 = 0x08,
    HK_MOPP_TERM_REOFFSET8 = 0x09,
    HK_MOPP_TERM_REOFFSET16 = 0x0a,
    HK_MOPP_TERM_REOFFSET32 = 0x0b,
    HK_MOPP_DATA_OFFSET = 0x0d,
    HK_MOPP_SPLIT_HALF_BASE = 0x10,
    HK_MOPP_SPLIT_SHORT_BASE = 0x20,
    HK_MOPP_SPLIT_OFFSET_BASE = 0x23,
    HK_MOPP_CUT8_BASE = 0x26,
    HK_MOPP_CUT24_BASE = 0x29,
    HK_MOPP_SINGLE_TERM_BASE = 0x30,
    HK_MOPP_TERM8 = 0x50,
    HK_MOPP_TERM16 = 0x51,
    HK_MOPP_TERM24 = 0x52,
    HK_MOPP_TERM32 = 0x53,
    HK_MOPP_PROPERTY8_BASE = 0x60,
    HK_MOPP_PROPERTY16_BASE = 0x64,
    HK_MOPP_PROPERTY32_BASE = 0x68,
    HK_MOPP_JUMP_CHUNK32 = 0x70
};

/* ---------- public code */

hkpMoppAssembler::hkpMoppAssembler()
{
}

hkpMoppAssembler::~hkpMoppAssembler()
{
}

void hkpMoppAssembler::operator delete(void * p)
{
    hkReferencedObject * b = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags);
}

void hkpMoppDefaultAssembler::updateParams(hkpMoppAssemblerParams const & ap)
{
    m_params = ap;
#line 31
    HK_ASSERT2(0x165afc34, ap.m_absoluteFitToleranceOfTriangles > 0.0f, "m_absoluteFitToleranceOfTriangles must be greater 0");
#line 32
    HK_ASSERT2(0x1ece9117, ap.m_absoluteFitToleranceOfInternalNodes > 0.0f, "m_absoluteFitToleranceOfInternalNodes must be > 0.0f");
#line 33
    HK_ASSERT2(0x214fcd6b, ap.m_relativeFitToleranceOfInternalNodes > 0.0f, "m_relativeFitToleranceOfInternalNodes must be within ]0.0f .. 1.0f ]");
#line 34
    HK_ASSERT2(0x125d9fcc, ap.m_relativeFitToleranceOfInternalNodes <= 1.0f, "m_relativeFitToleranceOfInternalNodes must be within ]0.0f .. 1.0f ]");
}

hkpMoppDefaultAssembler::hkpMoppDefaultAssembler(
    hkpMoppAssemblerParams const & params,
    hkpMoppCodeGenerator * codeGenerator,
    hkpMoppMediator * mediator)
    : m_splittingPlaneDirections(13)
{
    m_splittingPlaneDirections[0].m_direction.set(1.0f, 0.0f, 0.0f, 0.0f);
    m_splittingPlaneDirections[1].m_direction.set(0.0f, 1.0f, 0.0f, 0.0f);
    m_splittingPlaneDirections[2].m_direction.set(0.0f, 0.0f, 1.0f, 0.0f);
    m_splittingPlaneDirections[0].m_weight = 0.0f;
    m_splittingPlaneDirections[1].m_weight = 0.0f;
    m_splittingPlaneDirections[2].m_weight = 0.0f;

    m_splittingPlaneDirections[3].m_direction.set(0.0f, 1.0f, 1.0f, 0.0f);
    m_splittingPlaneDirections[4].m_direction.set(1.0f, 0.0f, 1.0f, 0.0f);
    m_splittingPlaneDirections[5].m_direction.set(1.0f, 1.0f, 0.0f, 0.0f);
    m_splittingPlaneDirections[3].m_weight = 0.2f;
    m_splittingPlaneDirections[4].m_weight = 0.2f;
    m_splittingPlaneDirections[5].m_weight = 0.2f;

    m_splittingPlaneDirections[6].m_direction.set(0.0f, 1.0f, -1.0f, 0.0f);
    m_splittingPlaneDirections[7].m_direction.set(1.0f, 0.0f, -1.0f, 0.0f);
    m_splittingPlaneDirections[8].m_direction.set(1.0f, -1.0f, 0.0f, 0.0f);
    m_splittingPlaneDirections[6].m_weight = 0.25f;
    m_splittingPlaneDirections[7].m_weight = 0.25f;
    m_splittingPlaneDirections[8].m_weight = 0.25f;

    m_splittingPlaneDirections[9].m_direction.set(1.0f, 1.0f, 1.0f, 0.0f);
    m_splittingPlaneDirections[10].m_direction.set(1.0f, 1.0f, -1.0f, 0.0f);
    m_splittingPlaneDirections[11].m_direction.set(1.0f, -1.0f, 1.0f, 0.0f);
    m_splittingPlaneDirections[12].m_direction.set(1.0f, -1.0f, -1.0f, 0.0f);
    m_splittingPlaneDirections[9].m_weight = 0.30f;
    m_splittingPlaneDirections[10].m_weight = 0.32f;
    m_splittingPlaneDirections[11].m_weight = 0.32f;
    m_splittingPlaneDirections[12].m_weight = 0.34f;

    for (int i = 0; i < 13; i++)
    {
        m_splittingPlaneDirections[i].m_direction.normalize3();
        m_splittingPlaneDirections[i].m_index = i;
    }

    updateParams(params);
    m_codeGenerator = codeGenerator;
    m_mediator = mediator;
    m_nodeMgr = HK_NULL;
}

hkpMoppDefaultAssembler::~hkpMoppDefaultAssembler()
{
}

int hkpMoppDefaultAssembler::getNumSplittingPlaneDirections() const
{
    return 13;
}

hkpMoppSplittingPlaneDirection const * hkpMoppDefaultAssembler::getSplittingPlaneDirections() const
{
    return &m_splittingPlaneDirections[0];
}

void hkpMoppDefaultAssembler::releaseNode(hkpMoppTreeNode * node)
{
    if (node->m_isTerminal)
    {
        return;
    }
    if (m_params.m_interleavedBuilding)
    {
        m_nodeMgr->releaseNode(node->toNode()->m_right);
        m_nodeMgr->releaseNode(node->toNode()->m_left);
        node->toNode()->m_right = HK_NULL;
        node->toNode()->m_left = HK_NULL;
    }
}

hkBool hkpMoppDefaultAssembler::shouldAssemble(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & info)
{
    if (node->m_unused < 22)
    {
        return true;
    }
    if (info.m_depth > m_numBits)
    {
        return true;
    }
    return false;
}

int hkpMoppDefaultAssembler::calcRescaleBits(hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info)
{
    int numBits;
    int bits;
    numBits = info.m_maxExtentsSignificantBits;
    numBits -= 8;
    numBits = hkMath::max2(numBits, 0);
    bits = parentInfo.m_currentBitsResolution - numBits;
    if (bits > parentInfo.m_currentBitsResolution)
    {
        bits = parentInfo.m_currentBitsResolution;
    }
#line 157
    HK_ASSERT(0x3db2616f, bits >= 0);
    return bits;
}

hkBool hkpMoppDefaultAssembler::shouldRescale(hkpMoppTreeNode * node, hkpMoppAssemblerNodeInfo const & parentInfo, hkpMoppAssemblerNodeInfo & info)
{
    int bits = calcRescaleBits(parentInfo, info);
    if (bits > 2)
    {
        return true;
    }
    return false;
}

void hkpMoppDefaultAssembler::recalcRescale(
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & info,
    hkpMoppAssemblerRescaleCommand & rescaleCmd)
{
    int bits = calcRescaleBits(parentInfo, info);
    rescaleCmd.m_valid = false;
    if (bits > 0)
    {
        bits = hkMath::min2(bits, 4);
    retry:
        info.m_currentBitsResolution = parentInfo.m_currentBitsResolution - bits;
#line 182
        HK_ASSERT(0x6e6da5c0, info.m_currentBitsResolution >=0);
        for (int i = 0; i < 3; i++)
        {
            int shift = parentInfo.m_currentBitsResolution;
            int moppOffset = (info.m_extents[i][0] - parentInfo.m_accumOffset[i]) >> shift;
            int offset = moppOffset << shift;
            info.m_accumOffset[i] = parentInfo.m_accumOffset[i] + offset;
            rescaleCmd.m_offset[i] = moppOffset;
#line 192
            HK_ASSERT(0x523d8ec0, moppOffset >= 0 && moppOffset < 0x100);
#line 193
            HK_ASSERT(0x4b440cdc, info.m_extents[i][0] >= info.m_accumOffset[i]);
            int maxPos = (info.m_extents[i][1] - info.m_accumOffset[i]) >> info.m_currentBitsResolution;
            if (maxPos >= 255)
            {
                bits--;
                goto retry;
            }
        }
        rescaleCmd.m_bits = bits;
        rescaleCmd.m_valid = true;
    }
    else
    {
        info.m_currentBitsResolution = parentInfo.m_currentBitsResolution;
        for (int i = 0; i < 3; i++)
        {
            info.m_accumOffset[i] = parentInfo.m_accumOffset[i];
        }
    }
}

int hkpMoppDefaultAssembler::preCalcScale(
    hkpMoppTreeNode * node,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & info)
{
    int bitsMax = info.m_maxExtentsSignificantBits;
    hkpMoppAssemblerData & asmData = node->m_assemblerData;
    if (node->m_isTerminal)
    {
        float tolS = m_params.m_absoluteFitToleranceOfTriangles;
        for (int iter = 0; iter < 3; iter++)
        {
            if (!asmData.m_isScaled)
            {
                asmData.m_cutCommand[iter] = hkpMoppAssemblerData::HK_CUT_8;
            }
            float maxIdx = static_cast<float>(node->m_extents[iter][1] - node->m_extents[iter][0]);
            float clMax = m_params.m_absoluteFitToleranceOfAxisAlignedTriangles(iter);
            if (maxIdx < clMax && clMax < tolS)
            {
                int intEps = hkMath::hkFloatToInt(clMax * m_codeInfo.getScale());
                int shVal = intEps << 7;
                if (shVal >= (1 << bitsMax))
                {
                    tolS = clMax;
                }
                else
                {
                    if (!asmData.m_isScaled)
                    {
                        asmData.m_cutCommand[iter] = hkpMoppAssemblerData::HK_CUT_24;
                    }
                }
            }
        }
        int tolInt = hkMath::hkFloatToInt(tolS * (0.9f * m_codeInfo.getScale()));
        int nSig = info.calcSignificantBits(static_cast<unsigned int>(tolInt));
        int wantBits = nSig + 6;
        int res = hkMath::max2(wantBits, bitsMax);
        return res;
    }

    if (!asmData.m_isScaled && info.m_depth < m_maxBitOffset)
    {
        if (shouldRescale(node, parentInfo, info))
        {
            asmData.m_rescaleCommand = hkpMoppAssemblerData::HK_RESCALE;
        }
    }
    if (asmData.m_rescaleCommand == hkpMoppAssemblerData::HK_RESCALE)
    {
        hkpMoppAssemblerRescaleCommand rescaleCmd;
        recalcRescale(parentInfo, info, rescaleCmd);
    }

    int subBits[2] = { -1, -1 };
    int axisNum = 0x7fffffff;
    hkpMoppTreeNode * branches[2];
    branches[0] = node->toNode()->m_right;
    branches[1] = node->toNode()->m_left;
    for (int i = 1; i >= 0; i--)
    {
        hkpMoppTreeNode * child = branches[i];
        if (child != HK_NULL)
        {
            hkpMoppAssemblerNodeInfo childInfo(info, child, m_codeInfo);
            subBits[i] = preCalcScale(child, info, childInfo);
            axisNum = hkMath::min2(axisNum, childInfo.m_maxExtentsSignificantBits);
        }
    }

    int maxBest = hkMath::min2(bitsMax + 2, axisNum + 2);
    for (int i = 0; i < 2; i++)
    {
        hkpMoppTreeNode * curSub = branches[i];
        int subVal = subBits[i];
        if (curSub == HK_NULL)
        {
            continue;
        }
        hkpMoppAssemblerData & cd = curSub->m_assemblerData;
        while (true)
        {
            if (asmData.m_isScaled)
            {
                if (!cd.m_isScaled && subVal < maxBest)
                {
                    cd.m_rescaleCommand = hkpMoppAssemblerData::HK_RESCALE;
                }
                break;
            }
            if (subVal < bitsMax)
            {
                cd.m_rescaleCommand = hkpMoppAssemblerData::HK_RESCALE;
            }
            break;
        }
        if (cd.m_rescaleCommand == hkpMoppAssemblerData::HK_NO_RESCALE)
        {
            maxBest = hkMath::min2(maxBest, subVal);
        }
    }
    return maxBest;
}

void hkpMoppDefaultAssembler::fixScale(hkpMoppTreeNode * node)
{
    while (node != HK_NULL)
    {
        hkpMoppAssemblerData & data = node->m_assemblerData;
        if (data.m_isScaled)
        {
            break;
        }
        data.m_isScaled = true;
        node = node->m_parent;
    }
}

void hkpMoppDefaultAssembler::calcTermCut(hkpMoppTreeNode * node, hkpMoppAssemblerCutInfo & info)
{
    hkpMoppAssemblerData & data = node->m_assemblerData;
    for (int i = 0; i < 3; i++)
    {
        int lo;
        float extent = node->m_extents[i][1] - node->m_extents[i][0];
        int maxExt;
        int absTol;
        float tol = static_cast<float>(1 << info.m_currentBitsResolution) / m_codeInfo.getScale();
        tol = hkMath::max2(tol, m_params.m_absoluteFitToleranceOfTriangles);
        float aaTol = m_params.m_absoluteFitToleranceOfAxisAlignedTriangles(i);
        if (extent < aaTol)
        {
            tol = hkMath::min2(tol, aaTol);
        }
        absTol = hkMath::hkFloatToInt(tol * m_codeInfo.getScale());
        lo = info.m_extents[i][0];
        maxExt = info.m_extents[i][1];
        data.m_minCutPlane[i] = lo - absTol;
        data.m_maxCutPlane[i] = maxExt + absTol + 1;
    }
}

void hkpMoppDefaultAssembler::updateMaxCutPlanePosition(hkpMoppTreeNode * node, HK_MOPP_SPLIT_DIRECTIONS splitCode, int pos)
{
    if (splitCode > 2)
    {
        return;
    }
    int axis = static_cast<int>(splitCode);
    hkpMoppAssemblerData & data = node->m_assemblerData;
    data.m_maxCutPlane[axis] = 0x7fffffff;
}

void hkpMoppDefaultAssembler::updateMinCutPlanePosition(hkpMoppTreeNode * node, HK_MOPP_SPLIT_DIRECTIONS splitCode, int pos)
{
    if (splitCode > 2)
    {
        return;
    }
    int axis = static_cast<int>(splitCode);
    hkpMoppAssemblerData & data = node->m_assemblerData;
    data.m_minCutPlane[axis] = 0;
}

void hkpMoppDefaultAssembler::preCalcCutPositions(
    hkpMoppTreeNode * node,
    hkpMoppAssemblerCutInfo const & parentInfo,
    hkpMoppAssemblerCutInfo & info)
{
    hkpMoppAssemblerData & index = node->m_assemblerData;
    if (index.m_isAssembled)
    {
        return;
    }
    if (node->m_isTerminal)
    {
        info.calcPossibleCutPlanes();
        calcTermCut(node, info);
        return;
    }

    hkpMoppAssemblerRescaleCommand rc;
    if (index.m_rescaleCommand == hkpMoppAssemblerData::HK_RESCALE)
    {
        recalcRescale(parentInfo, info, rc);
    }
    info.calcPossibleCutPlanes();
    hkVector4 const & normFactor = node->toNode()->getPlaneNormal();
    int minPos0;
    int maxPlane;
    HK_MOPP_SPLIT_DIRECTIONS code = getSplitCode(normFactor);
    findPlanes(node->toNode(), info, maxPlane, minPos0);
    hkpMoppTreeNode * lhs = node->toNode()->m_left;
    hkpMoppTreeNode * rTree = node->toNode()->m_right;
    hkpMoppTreeNode * childPair[2];
    childPair[0] = lhs;
    childPair[1] = rTree;

    for (int divFac = 0; divFac < 3; divFac++)
    {
        int relMin = info.m_extents[divFac][1] - info.m_extents[divFac][0];
        int diffMax = static_cast<int>(m_params.m_relativeFitToleranceOfInternalNodes * static_cast<float>(relMin));
        int thisData = hkMath::hkFloatToInt(m_params.m_absoluteFitToleranceOfInternalNodes * m_codeInfo.getScale());
        diffMax = hkMath::max2(diffMax, thisData);
        index.m_minCutPlane[divFac] = 0;
        index.m_maxCutPlane[divFac] = 0x7fffffff;
    }

    for (int i = 0; i < 2; i++)
    {
        hkpMoppTreeNode * child = childPair[i];
        hkpMoppAssemblerData & childData = child->m_assemblerData;
        if (child == HK_NULL)
        {
            continue;
        }
        hkpMoppAssemblerCutInfo childInfo(info, child, m_codeInfo);
        preCalcCutPositions(child, info, childInfo);
        if (child == lhs)
        {
            updateMinCutPlanePosition(child, code, minPos0);
        }
        else
        {
            updateMaxCutPlanePosition(child, code, maxPlane);
        }
        for (int axis = 0; axis < 3; axis++)
        {
            while (true)
            {
                hkpMoppAssemblerData::hkpCutCommandType cutType = childData.m_cutCommand[axis];
                if (cutType == hkpMoppAssemblerData::HK_CUT_8)
                {
                    if (childData.m_minCutPlane[axis] <= info.m_minCutPos[axis] &&
                        childData.m_maxCutPlane[axis] >= info.m_maxCutPos[axis])
                    {
                        index.m_cutCommand[axis] = static_cast<hkpMoppAssemblerData::hkpCutCommandType>(
                            hkMath::max2(static_cast<int>(cutType), static_cast<int>(index.m_cutCommand[axis])));
                        childData.m_cutCommand[axis] = hkpMoppAssemblerData::HK_NO_CUT;
                    }
                }
                if (cutType == hkpMoppAssemblerData::HK_CUT_24)
                {
                    if (childData.m_minCutPlane[axis] <= info.m_extents[axis][0] &&
                        childData.m_maxCutPlane[axis] >= info.m_extents[axis][1])
                    {
                        index.m_cutCommand[axis] = cutType;
                        childData.m_cutCommand[axis] = hkpMoppAssemblerData::HK_NO_CUT;
                    }
                }
                break;
            }
            if (childData.m_cutCommand[axis] == hkpMoppAssemblerData::HK_NO_CUT)
            {
                index.m_minCutPlane[axis] = hkMath::max2(index.m_minCutPlane[axis], childData.m_minCutPlane[axis]);
                index.m_maxCutPlane[axis] = hkMath::min2(index.m_maxCutPlane[axis], childData.m_maxCutPlane[axis]);
            }
        }
    }
}

void hkpMoppDefaultAssembler::initTopDown(
    hkpMoppTreeNode * node,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & info,
    hkpMoppAssemblerRescaleCommand & rescaleCmd)
{
    hkpMoppAssemblerData & data = node->m_assemblerData;
    if (data.m_rescaleCommand == hkpMoppAssemblerData::HK_RESCALE)
    {
        recalcRescale(parentInfo, info, rescaleCmd);
    }
    calcReoffset(node, parentInfo, info);
}

int hkpMoppDefaultAssembler::assemblesubNode(
    hkpMoppTreeNode * node,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & info)
{
    hkpMoppAssemblerData & data = node->m_assemblerData;
    if (data.m_isAssembled)
    {
        return 3;
    }

    if (info.m_depth <= m_numBits &&
        (info.m_depth % m_params.m_maxBitOffset) == 0 &&
        info.m_isChunkRoot == false)
    {
        info.m_isChunkRoot = true;
        int ret = -1;
        int oldNumBits = m_numBits;
        int pos;
        while (!data.m_isAssembled)
        {
            pos = m_codeGenerator->getPos();
            hkpMoppAssemblerNodeInfo infoCopy = info;
            ret = assemblesubNode(node, parentInfo, infoCopy);
            if (m_currentOffset > m_numChunks)
            {
                break;
            }
            if (pos == m_codeGenerator->getPos())
            {
                if (m_numBits < 0)
                {
                    break;
                }
                m_numBits -= m_params.m_maxBitOffset;
            }
        }
        m_numBits = oldNumBits;
        info.m_isChunkRoot = false;
        return ret;
    }

    if (node->m_isTerminal)
    {
        fixScale(node);
        if (!shouldAssemble(node, info))
        {
            return -1;
        }
        int result = assembleCutAndTerminalCommand(node, parentInfo, info);
        return result;
    }

    hkpMoppAssemblerRescaleCommand rc;
    rc.m_bits = -1;
    initTopDown(node, parentInfo, info, rc);

    int size = -1;
    int cmdLen = -1;
    if (node->toNode()->m_left != HK_NULL)
    {
        hkpMoppTreeNode * left = node->toNode()->m_left;
        hkpMoppAssemblerNodeInfo childInfo(info, left, m_codeInfo);
        size = assemblesubNode(left, info, childInfo);
        if (size >= 0)
        {
            releaseNode(left);
        }
    }
    if (node->toNode()->m_right != HK_NULL)
    {
        hkpMoppTreeNode * right = node->toNode()->m_right;
        hkpMoppAssemblerNodeInfo childInfo(info, right, m_codeInfo);
        cmdLen = assemblesubNode(right, info, childInfo);
        if (cmdLen >= 0)
        {
            releaseNode(right);
        }
    }

    if (cmdLen < 0 || size < 0)
    {
        return -1;
    }
    if (!shouldAssemble(node, info))
    {
        return -1;
    }

    m_currentOffset++;
    int total = assembleNonTerminalCommand(node, parentInfo, info, rc);
    total += cmdLen + size;
    return total;
}

int hkpMoppDefaultAssembler::calcChunkPoints(
    hkpMoppTreeNode * currentNode,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & currentInfo,
    hkArray<unsigned int> & terminalIds)
{
    if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
    {
        currentInfo.m_terminalOffset = parentInfo.m_terminalOffset;
    }
    if (currentNode->m_isTerminal)
    {
        if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
        {
            currentInfo.m_terminalOffset = currentNode->toTerminal()->m_primitive[0].m_id;
        }
        int startPos = m_codeGenerator->getPos();
        assembleCutAndTerminalCommand(currentNode, parentInfo, currentInfo);
        startPos = m_codeGenerator->getPos() - startPos;
        terminalIds.pushBack(currentNode->toTerminal()->m_primitive[0].m_id);
        unsigned int id = currentNode->toTerminal()->m_primitive[0].m_id;
        int terminalSize = startPos;
        if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
        {
            terminalSize += reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved)->calcCompressedSize(&id, 1);
        }
#line 821
        HK_ASSERT2(0x65434567, terminalSize <= m_chunkInfo->m_maxChunkSize - DATA_OFFSET_COMMAND_SIZE, "Chunk size too small for terminal");
        return terminalSize;
    }

    hkpMoppAssemblerRescaleCommand rc;
    rc.m_bits = -1;
    initTopDown(currentNode, parentInfo, currentInfo, rc);
    currentInfo.m_terminalOffset = parentInfo.m_terminalOffset;

    hkArray<unsigned int> idsLeft;
    int rawPos;
    int leftSize;
    {
        hkpMoppTreeNode * left = currentNode->toNode()->m_left;
        hkpMoppAssemblerNodeInfo cInfo(currentInfo, left, m_codeInfo);
        rawPos = m_codeGenerator->getPos();
        leftSize = calcChunkPoints(left, currentInfo, cInfo, idsLeft);
        rawPos = m_codeGenerator->getPos() - rawPos;
        int nSize = rawPos;
        if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL && idsLeft.getSize() != 0)
        {
            nSize += reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved)->calcCompressedSize(idsLeft.begin(), idsLeft.getSize());
        }
#line 857
        if (!(leftSize == nSize) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x02dcdba2, "rsize == computedSize", __FILE_HAVOK__, __LINE__))
        {
            __debugbreak();
        }
        leftSize = nSize;
    }

    hkArray<unsigned int> mergedIds;
    int nodePos;
    int termSize;
    {
        hkpMoppTreeNode * right = currentNode->toNode()->m_right;
        hkpMoppAssemblerNodeInfo cInfo(currentInfo, right, m_codeInfo);
        nodePos = m_codeGenerator->getPos();
        termSize = calcChunkPoints(right, currentInfo, cInfo, mergedIds);
        nodePos = m_codeGenerator->getPos() - nodePos;
        int nSize = nodePos;
        if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL && mergedIds.getSize() != 0)
        {
            nSize += reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved)->calcCompressedSize(mergedIds.begin(), mergedIds.getSize());
        }
#line 875
        if (!(termSize == nSize) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x4abb0ddf, "lsize == computedSize", __FILE_HAVOK__, __LINE__))
        {
            __debugbreak();
        }
        termSize = nSize;
    }

    int nLen = m_codeGenerator->getPos();
    assembleNonTerminalCommand(currentNode, parentInfo, currentInfo, rc);
    nLen = m_codeGenerator->getPos() - nLen;

    hkArray<unsigned int> rTerms;
    rTerms.insertAt(0, idsLeft.begin(), idsLeft.getSize());
    rTerms.insertAt(rTerms.getSize(), mergedIds.begin(), mergedIds.getSize());

    int estSize = nodePos + rawPos + nLen;
    int total = estSize;
    if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL && rTerms.getSize() != 0)
    {
        total += reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved)->calcCompressedSize(rTerms.begin(), rTerms.getSize());
    }
    if (!(total <= (nLen + termSize + leftSize)))
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "sumSize <= (nodeCodeSize + lsize + rsize)" << "\n";
        ostr << "Bad compression : It takes less space to store sub trees individually";
#line 898
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x54e54343, buf, __FILE_HAVOK__, __LINE__))
        {
            __debugbreak();
        }
    }

    bool splitLeft = false;
    bool rSub = false;

    while (total >= m_chunkInfo->m_maxChunkSize - m_chunkInfo->m_numPrimitivesInChunk)
    {
        int chunkId = m_chunkInfo->m_chunks.getSize();
        hkpMoppCompilerChunkInfo::Chunk & chunk = m_chunkInfo->m_chunks.expandOne();
        hkpMoppTreeNode * chunkNode;
        int totalSize;
        int chunkCodeSize;
        if (termSize > leftSize)
        {
            chunkNode = currentNode->toNode()->m_right;
            totalSize = termSize;
            termSize = 5;
            chunkCodeSize = nodePos;
            splitLeft = true;
            total = rSub ? (nLen + 10) : (leftSize + nLen + 5);
        }
        else
        {
            chunkNode = currentNode->toNode()->m_left;
            totalSize = leftSize;
            leftSize = 5;
            chunkCodeSize = rawPos;
            rSub = true;
            total = splitLeft ? (nLen + 10) : (termSize + nLen + 5);
        }
        chunk.m_chunkOffset = totalSize + 5 + m_chunkInfo->m_numPrimitivesInChunk;
        hkpMoppAssemblerData & nodeSize = chunkNode->m_assemblerData;
        nodeSize.m_chunkId = chunkId;
        m_codeGenerator->undo(chunkCodeSize - 5);
        hkpMoppTreeNode * curLeft = currentNode->toNode()->m_left;
        if (rSub)
        {
            curLeft->m_assemblerData.m_codeOffset -= (chunkCodeSize - 5);
        }
        hkpMoppTreeNode * cData = currentNode->toNode()->m_right;
        cData->m_assemblerData.m_codeOffset -= (chunkCodeSize - 5);
        currentNode->m_assemblerData.m_codeOffset -= (chunkCodeSize - 5);
    }

    terminalIds.clear();
    if (!rSub)
    {
        terminalIds.insertAt(terminalIds.getSize(), idsLeft.begin(), idsLeft.getSize());
    }
    if (!splitLeft)
    {
        terminalIds.insertAt(terminalIds.getSize(), mergedIds.begin(), mergedIds.getSize());
    }
    return total;
}

int hkpMoppDefaultAssembler::calcTerminalIdsForChunks(hkpMoppTreeNode * node, int chunkId, int terminalId)
{
    int origTermId = terminalId;
    hkpMoppAssemblerData & data = node->m_assemblerData;
    data.m_isAssembled = false;
    if (data.m_chunkId >= 0)
    {
        terminalId = 0;
        chunkId = data.m_chunkId;
    }
    if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
    {
        node->m_minPrimitiveId = terminalId;
    }
    if (node->m_isTerminal)
    {
        if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
        {
            node->toTerminal()->m_primitive[0].m_splittingIndex = node->toTerminal()->m_primitive[0].m_id;
            hkpMoppCodeReindexedTerminal & rt = m_chunkInfo->m_reindexedTerminals.expandOne();
            rt.m_reindexedShapeKey = (static_cast<unsigned int>(chunkId) << 8) | static_cast<unsigned int>(terminalId);
            rt.m_origShapeKey = node->toTerminal()->m_primitive[0].m_id;
            node->toTerminal()->m_primitive[0].m_id = static_cast<unsigned int>(terminalId);
            terminalId++;
        }
    }
    else
    {
        hkpMoppTreeNode * left = node->toNode()->m_left;
        terminalId = calcTerminalIdsForChunks(left, chunkId, terminalId);
        hkpMoppTreeNode * right = node->toNode()->m_right;
        terminalId = calcTerminalIdsForChunks(right, chunkId, terminalId);
    }
    if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
    {
        node->m_minPrimitiveId = 0;
        node->m_maxPrimitiveId = terminalId;
    }
    if (data.m_chunkId < 0)
    {
        return terminalId;
    }
    else
    {
        return origTermId;
    }
}

void hkpMoppDefaultAssembler::assembleSubNodeIntoChunks(
    hkpMoppTreeNode * currentNode,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & currentInfo,
    int chunkId,
    hkArray<unsigned int> & terminalIds)
{
    hkpMoppAssemblerData & nodeData = currentNode->m_assemblerData;
    if (nodeData.m_chunkId > 0 && !currentInfo.m_isChunkRoot)
    {
        hkpMoppCodeGenerator * genPtr = m_codeGenerator;
        chunkId = nodeData.m_chunkId;
        {
            hkpMoppCompilerChunkInfo::Chunk & ch = m_chunkInfo->m_chunks[chunkId];
            hkpMoppCodeGenerator subGen(ch.m_chunkOffset);
            m_codeGenerator = &subGen;
            currentInfo.m_isChunkRoot = true;
            hkArray<unsigned int> localIds;
            assembleSubNodeIntoChunks(currentNode, parentInfo, currentInfo, chunkId, localIds);
            if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
            {
                int dOff = m_codeGenerator->getPos() + DATA_OFFSET_COMMAND_SIZE;
                int rawLen = (COMPRESSED_DATA_ALIGNMENT - dOff) & (COMPRESSED_DATA_ALIGNMENT - 1);
                int offset = dOff + rawLen;
#line 1124
                HK_ASSERT2(0x43cc4568, (offset & (COMPRESSED_DATA_ALIGNMENT-1)) == 0, "Misaligned Data");
                addDataOffset(offset, localIds.getSize());
            }
            ch.m_codeGenerator = new hkpMoppCodeGenerator(ch.m_chunkOffset);
            int actualOffset = copyCodeAndEmbedTerminals(m_chunkInfo, ch.m_codeGenerator, m_codeGenerator, localIds);
#line 1133
            HK_ASSERT2(0x43cc4568, (actualOffset & (COMPRESSED_DATA_ALIGNMENT-1)) == 0, "Misaligned Data");
            m_codeGenerator->m_jumpCommands.clear();
        }
        m_codeGenerator = genPtr;
        assembleJumpChunkCommand(currentNode);
        return;
    }

    if (currentNode->m_isTerminal)
    {
        if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
        {
            if (!((currentNode->toTerminal()->m_primitive[0].m_id - currentInfo.m_terminalOffset) < 256))
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << "(m_chunkInfo->m_compressor == HK_NULL) || ((currentNode->toTerminal()->m_primitive[0].m_primitiveID - currentInfo.m_terminalOffset) < 256)" << "\n";
                ostr << "ID doesn't fit";
#line 1147
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x454e32e4, buf, __FILE_HAVOK__, __LINE__))
                {
                    __debugbreak();
                }
            }
        }
        assembleCutAndTerminalCommand(currentNode, parentInfo, currentInfo);
        terminalIds.pushBack(reinterpret_cast<unsigned int const &>(currentNode->toTerminal()->m_primitive[0].m_splittingIndex));
        return;
    }

    hkpMoppAssemblerRescaleCommand rc;
    rc.m_bits = -1;
    initTopDown(currentNode, parentInfo, currentInfo, rc);

    {
        hkpMoppTreeNode * lNode = currentNode->toNode()->m_left;
        hkpMoppAssemblerNodeInfo childInfo1(currentInfo, lNode, m_codeInfo);
        assembleSubNodeIntoChunks(lNode, currentInfo, childInfo1, chunkId, terminalIds);
    }

    {
        hkpMoppTreeNode * rhs = currentNode->toNode()->m_right;
        hkpMoppAssemblerNodeInfo childInfo2(currentInfo, rhs, m_codeInfo);
        assembleSubNodeIntoChunks(rhs, currentInfo, childInfo2, chunkId, terminalIds);
    }

    assembleNonTerminalCommand(currentNode, parentInfo, currentInfo, rc);
}

void copyJumpCommandInfo(
    hkArray<hkpMoppCodeGenerator::JumpCommandInfo> & dst,
    hkArray<hkpMoppCodeGenerator::JumpCommandInfo> & src,
    int offset);

int copyCodeAndEmbedTerminals(
    hkpMoppCompilerChunkInfo * chunkInfo,
    hkpMoppCodeGenerator * codeWithTerminals,
    hkpMoppCodeGenerator * codeWithoutTerminals,
    hkArray<unsigned int> & terminalIds)
{
    int pad = (COMPRESSED_DATA_ALIGNMENT - codeWithoutTerminals->getPos()) & (COMPRESSED_DATA_ALIGNMENT - 1);
    if (reinterpret_cast<hkpMoppTerminalCompressor *>(chunkInfo->m_interleaved) == HK_NULL)
    {
        terminalIds.clear();
    }
    if (terminalIds.getSize() != 0)
    {
        int packedSize = reinterpret_cast<hkpMoppTerminalCompressor *>(chunkInfo->m_interleaved)->calcCompressedSize(terminalIds.begin(), terminalIds.getSize());
        codeWithTerminals->pad(packedSize);
        hkLocalBuffer<hkUint8> buf(packedSize, HK_NULL);
        reinterpret_cast<hkpMoppTerminalCompressor *>(chunkInfo->m_interleaved)->compress(terminalIds.begin(), terminalIds.getSize(), buf.begin());
        hkUint8 * dstPtr = codeWithTerminals->m_code + (codeWithTerminals->getSize() - codeWithTerminals->getPos());
        hkString::memCpy(dstPtr, buf.begin(), packedSize);
    }
    int codePos = codeWithTerminals->getPos();
    codeWithTerminals->pad(codeWithoutTerminals->getPos() + pad);
    {
        hkUint8 * source = codeWithoutTerminals->m_code + (codeWithoutTerminals->getSize() - codeWithoutTerminals->getPos());
        hkUint8 * outPtr = codeWithTerminals->m_code + (codeWithTerminals->getSize() - codeWithTerminals->getPos());
        hkString::memCpy(outPtr, source, codeWithoutTerminals->getPos());
    }
#line 1083
    HK_ASSERT2(0x6e543e43, codeWithTerminals->getPos() <= chunkInfo->m_maxChunkSize, "Chunk Overflow");
    codeWithoutTerminals->validateJumpCommands();
    copyJumpCommandInfo(codeWithTerminals->m_jumpCommands, codeWithoutTerminals->m_jumpCommands, codeWithTerminals->getPos() - codeWithoutTerminals->getPos());
    codeWithTerminals->validateJumpCommands();
    return codeWithTerminals->getPos() - codePos;
}

void copyJumpCommandInfo(
    hkArray<hkpMoppCodeGenerator::JumpCommandInfo> & dst,
    hkArray<hkpMoppCodeGenerator::JumpCommandInfo> & src,
    int offset)
{
    for (int i = 0; i < src.getSize(); i++)
    {
        hkpMoppCodeGenerator::JumpCommandInfo & info = dst.expandOne();
        info.m_target = src[i].m_target;
        info.m_position = src[i].m_position + offset;
    }
}

void hkpMoppDefaultAssembler::calcReoffset(
    hkpMoppTreeNode * node,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & info)
{
    info.m_terminalOffset = parentInfo.m_terminalOffset;
    unsigned int relOffset = static_cast<unsigned int>(node->m_minPrimitiveId - parentInfo.m_terminalOffset);
    unsigned int maxId = relOffset + static_cast<unsigned int>(info.m_numTerminals);
    if (maxId < 32)
    {
        return;
    }
    if (static_cast<unsigned int>(info.m_numTerminals) <= 2 && maxId < 256)
    {
        return;
    }
    if ((static_cast<unsigned int>(info.m_numTerminals) < 32 && static_cast<unsigned int>(parentInfo.m_numTerminals) >= 32) ||
        (static_cast<unsigned int>(info.m_numTerminals) < 256 && static_cast<unsigned int>(parentInfo.m_numTerminals) >= 256) ||
        (static_cast<unsigned int>(info.m_numTerminals) < 65536 && static_cast<unsigned int>(parentInfo.m_numTerminals) >= 65536))
    {
        info.m_terminalOffset = node->m_minPrimitiveId;
    }
}

void hkpMoppDefaultAssembler::addProperty(int propIndex, int value)
{
    if (value < 0)
    {
        m_codeGenerator->addCommand32(HK_MOPP_PROPERTY32_BASE + propIndex, static_cast<unsigned int>(value));
    }
    else if (value < 0x100)
    {
        m_codeGenerator->addCommand8(HK_MOPP_PROPERTY8_BASE + propIndex, value);
    }
    else if (value < 0x10000)
    {
        m_codeGenerator->addCommand16(HK_MOPP_PROPERTY16_BASE + propIndex, value);
    }
    else
    {
        m_codeGenerator->addCommand32(HK_MOPP_PROPERTY32_BASE + propIndex, static_cast<unsigned int>(value));
    }
}

int hkpMoppDefaultAssembler::addJumpChunk(int chunkId)
{
    m_codeGenerator->addCommand32(HK_MOPP_JUMP_CHUNK32, static_cast<unsigned int>(chunkId));
    return 5;
}

int hkpMoppDefaultAssembler::addDataOffset(int offset, int size)
{
    m_codeGenerator->addCode(size & 0xff);
    m_codeGenerator->addCode((size & 0xff00) >> 8);
    m_codeGenerator->addCommand16(HK_MOPP_DATA_OFFSET, offset);
    return 5;
}

void hkpMoppDefaultAssembler::addRescale(hkpMoppAssemblerRescaleCommand const & cmd)
{
    m_codeGenerator->addCode(cmd.m_offset[2]);
    m_codeGenerator->addCode(cmd.m_offset[1]);
    m_codeGenerator->addCode(cmd.m_offset[0]);
    m_codeGenerator->addCode(cmd.m_bits);
}

void hkpMoppDefaultAssembler::addTermIdOffset(unsigned int offset)
{
    if (offset < 0x100)
    {
        m_codeGenerator->addCommand8(HK_MOPP_TERM_REOFFSET8, static_cast<int>(offset));
    }
    else if (offset < 0x10000)
    {
        m_codeGenerator->addCommand16(HK_MOPP_TERM_REOFFSET16, static_cast<int>(offset));
    }
    else
    {
        m_codeGenerator->addCommand32(HK_MOPP_TERM_REOFFSET32, offset);
    }
}

void hkpMoppDefaultAssembler::addCut(hkpMoppTreeNode const * node, hkpMoppAssemblerNodeInfo const & info)
{
    hkpMoppAssemblerData const & data = node->m_assemblerData;
    for (int i = 0; i < 3; i++)
    {
        if (data.m_cutCommand[i] == hkpMoppAssemblerData::HK_CUT_8)
        {
            int minPos = info.m_extents[i][0] - info.m_accumOffset[i];
            int maxPos = info.m_extents[i][1] - info.m_accumOffset[i];
            minPos >>= info.m_currentBitsResolution;
            maxPos >>= info.m_currentBitsResolution;
            maxPos += 1;
            m_codeGenerator->addCode(maxPos);
            m_codeGenerator->addCode(minPos);
            m_codeGenerator->addCode(HK_MOPP_CUT8_BASE + i);
        }
        if (data.m_cutCommand[i] == hkpMoppAssemblerData::HK_CUT_24)
        {
            int minPos = info.m_extents[i][0];
            int maxPos = info.m_extents[i][1];
            maxPos += 1;
            m_codeGenerator->addParam24(maxPos);
            m_codeGenerator->addParam24(minPos);
            m_codeGenerator->addCode(HK_MOPP_CUT24_BASE + i);
        }
    }
}

void hkpMoppDefaultAssembler::addSplit(int minPos, int maxPos, HK_MOPP_SPLIT_DIRECTIONS splitCode, int leftStart, int rightStart)
{
    int rightOffset = m_codeGenerator->getPos() - rightStart;
    if (splitCode < 3)
    {
        int leftOffset = m_codeGenerator->getPos() - leftStart;
        if ((leftOffset > 0 || rightOffset > 248) && leftOffset < 0x10000 && rightOffset < 0x10000)
        {
            m_codeGenerator->addCode(rightOffset & 0xff);
            m_codeGenerator->addCode((rightOffset >> 8) & 0xff);
            m_codeGenerator->addCode(leftOffset & 0xff);
            m_codeGenerator->addCode((leftOffset >> 8) & 0xff);
            m_codeGenerator->addCode(minPos);
            m_codeGenerator->addCode(maxPos);
            m_codeGenerator->addCode(HK_MOPP_SPLIT_OFFSET_BASE + static_cast<int>(splitCode));
            return;
        }
        if (maxPos - minPos == 1)
        {
            if (rightOffset > 251)
            {
                addJump(static_cast<unsigned int>(rightStart));
                rightStart = m_codeGenerator->getPos();
            }
            addJump(static_cast<unsigned int>(leftStart));
            rightStart = m_codeGenerator->getPos() - rightStart;
            m_codeGenerator->addCode(rightStart);
            m_codeGenerator->addCode(minPos);
            m_codeGenerator->addCode(HK_MOPP_SPLIT_SHORT_BASE + static_cast<int>(splitCode));
            return;
        }
    }
    if (rightOffset > 251)
    {
        addJump(static_cast<unsigned int>(rightStart));
        rightStart = m_codeGenerator->getPos();
    }
    addJump(static_cast<unsigned int>(leftStart));
    rightStart = m_codeGenerator->getPos() - rightStart;
    m_codeGenerator->addCode(rightStart);
    m_codeGenerator->addCode(minPos);
    m_codeGenerator->addCode(maxPos);
    m_codeGenerator->addCode(HK_MOPP_SPLIT_HALF_BASE + static_cast<int>(splitCode));
}

void hkpMoppDefaultAssembler::checkAndAddProperties(
    hkpMoppTreeNode * node,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & info)
{
    for (int i = 0; i < 1; i++)
    {
        if (node->m_parent != HK_NULL)
        {
            if (info.m_propertyRange[i] == 0 && parentInfo.m_propertyRange[i] != 0)
            {
                addProperty(i, info.m_propertyOffset[i]);
            }
        }
        else
        {
            if (info.m_propertyRange[i] == 0 && info.m_propertyOffset[i] != 0)
            {
                addProperty(i, info.m_propertyOffset[i]);
            }
        }
    }
}

int hkpMoppDefaultAssembler::addTerminals(
    hkpMoppTreeTerminal * terminal,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo const & info)
{
    int startPos = m_codeGenerator->getPos();
    unsigned int origId = terminal->m_primitive[0].m_id;
    origId -= static_cast<unsigned int>(info.m_terminalOffset);
    if (origId < 32)
    {
        m_codeGenerator->addCommand5(HK_MOPP_SINGLE_TERM_BASE, static_cast<int>(origId));
    }
    else if (origId < 256)
    {
        m_codeGenerator->addCommand8(HK_MOPP_TERM8, static_cast<int>(origId));
    }
    else if (origId < 0x10000)
    {
        m_codeGenerator->addCommand16(HK_MOPP_TERM16, static_cast<int>(origId));
    }
    else if (origId < 0x1000000)
    {
        m_codeGenerator->addCommand24(HK_MOPP_TERM24, static_cast<int>(origId));
    }
    else
    {
        m_codeGenerator->addCommand32(HK_MOPP_TERM32, origId);
    }
    for (int j = 0; j < terminal->m_numProperties; j++)
    {
        if (terminal->m_minProperty[j] != 0 && parentInfo.m_propertyRange[j] != 0)
        {
            addProperty(j, static_cast<int>(terminal->m_minProperty[j]));
        }
    }
    int length = m_codeGenerator->getPos() - startPos;
    return length;
}

void hkpMoppDefaultAssembler::addJump(unsigned int target)
{
    int jump = m_codeGenerator->getPos() - static_cast<int>(target);
#line 1460
    HK_ASSERT2(0x63e65d78, jump >= 0, "Negative jump calculated, should always be positive" << target);
    if (jump > 0)
    {
        if (jump < 0xff)
        {
            m_codeGenerator->addCommand8(HK_MOPP_JUMP8, jump);
        }
        else if (jump < 0xffff)
        {
            m_codeGenerator->addCommand16(HK_MOPP_JUMP16, jump);
        }
        else if (jump < 0xffffff)
        {
            m_codeGenerator->addCommand24(HK_MOPP_JUMP24, jump);
        }
        else
        {
            m_codeGenerator->addCommand32(HK_MOPP_JUMP32, static_cast<unsigned int>(jump));
        }
    }
}

HK_MOPP_SPLIT_DIRECTIONS hkpMoppDefaultAssembler::getSplitCode(hkVector4 const & normal)
{
    HK_MOPP_SPLIT_DIRECTIONS code;
    if (normal(0) > 0.1f)
    {
        code = HK_MOPP_SPLIT_X;
        if (normal(2) > 0.1f)
        {
            code = HK_MOPP_SPLIT_XZ;
            if (normal(1) > 0.1f)
            {
                code = HK_MOPP_SPLIT_XYZ;
            }
            else if (normal(1) < -0.1f)
            {
                code = HK_MOPP_SPLIT_X_MINUS_YZ;
            }
        }
        else if (normal(2) < -0.1f)
        {
            code = HK_MOPP_SPLIT_X_MINUS_Z;
            if (normal(1) > 0.1f)
            {
                code = HK_MOPP_SPLIT_XY_MINUS_Z;
            }
            else if (normal(1) < -0.1f)
            {
                code = HK_MOPP_SPLIT_X_MINUS_Y_MINUS_Z;
            }
        }
        else
        {
            if (normal(1) > 0.1f)
            {
                code = HK_MOPP_SPLIT_XY;
            }
            else if (normal(1) < -0.1f)
            {
                code = HK_MOPP_SPLIT_X_MINUS_Y;
            }
        }
    }
    else if (normal(1) > 0.1f)
    {
        code = HK_MOPP_SPLIT_Y;
        if (normal(2) > 0.1f)
        {
            code = HK_MOPP_SPLIT_YZ;
        }
        else if (normal(2) < -0.1f)
        {
            code = HK_MOPP_SPLIT_Y_MINUS_Z;
        }
    }
    else
    {
        code = HK_MOPP_SPLIT_Z;
    }
    return code;
}

void hkpMoppDefaultAssembler::findPlanes(
    hkpMoppTreeInternalNode const * node,
    hkpMoppAssemblerNodeInfo const & info,
    int & maxPlane,
    int & minPlane)
{
    int nAx = 0;
    int cntNeg = 0;
    int axis = 0;
    for (int k = 0; k < 3; k++)
    {
        float nv = node->getPlaneNormal()(k);
        if (nv == 0.0f)
        {
            continue;
        }
        axis = k;
        nAx++;
        if (nv < 0.0f)
        {
            cntNeg++;
        }
    }
    hkVector4 const & nVec = node->getPlaneNormal();
    double minD = node->m_minPlane;
    double maxD = node->m_maxPlane;
    if (nAx == 1)
    {
        int minInt = hkMath::hkFloatToInt(hkMath::hkFloor(static_cast<float>((minD - m_codeInfo.m_offset(axis)) * m_codeInfo.getScale())));
        int pm1 = hkMath::hkFloatToInt(hkMath::hkFloor(static_cast<float>((maxD - m_codeInfo.m_offset(axis)) * m_codeInfo.getScale())));
        int mMin = minInt - info.m_accumOffset[axis];
        int maxPos1 = pm1 - info.m_accumOffset[axis];
        int mnP = mMin >> info.m_currentBitsResolution;
        int mxP = (maxPos1 >> info.m_currentBitsResolution) + 1;
        mnP = hkMath::max2(mnP, 0);
        mnP = hkMath::min2(mnP, 255);
        mxP = hkMath::max2(mxP, 0);
        mxP = hkMath::min2(mxP, 255);
        minPlane = mnP;
        maxPlane = mxP;
        if (minPlane < 0)
        {
            minPlane = 0;
        }
        return;
    }

    float kScale = 1.0f / m_codeInfo.getScale();
    hkVector4 accumF;
    accumF.set(
        static_cast<float>(info.m_accumOffset[0]),
        static_cast<float>(info.m_accumOffset[1]),
        static_cast<float>(info.m_accumOffset[2]),
        0.0f);
    hkVector4 worldOrigin;
    reinterpret_cast<__vector4 &>(worldOrigin) = reinterpret_cast<__vector4 const &>(m_codeInfo.m_offset);
    worldOrigin.addMul4(kScale, accumF);
    double oDot = nVec.dot3(worldOrigin);
    minD -= oDot;
    maxD -= oDot;
    minD *= m_codeInfo.getScale();
    maxD *= m_codeInfo.getScale();
    minD /= static_cast<float>(1 << info.m_currentBitsResolution);
    maxD /= static_cast<float>(1 << info.m_currentBitsResolution);

    double scaleFactor = 1.0;
    double invCount = 1.0;
    if (nAx == 2)
    {
        scaleFactor = 1.4142135f;
        invCount = 0.5;
    }
    else if (nAx == 3)
    {
        scaleFactor = 1.7320508f;
        invCount = 1.0 / 3.0;
    }
    minD *= scaleFactor;
    maxD *= scaleFactor;
    if (cntNeg != 0)
    {
        minD += static_cast<double>(cntNeg * 255);
        maxD += static_cast<double>(cntNeg * 255);
    }
    minD *= invCount;
    maxD *= invCount;
    int minCl = hkMath::hkFloorToInt(static_cast<float>(minD));
    int pm0 = hkMath::hkFloorToInt(static_cast<float>(maxD)) + 1;
    minCl = hkMath::max2(minCl, 0);
    minCl = hkMath::min2(minCl, 255);
    pm0 = hkMath::max2(pm0, 0);
    pm0 = hkMath::min2(pm0, 255);
    minPlane = minCl;
    maxPlane = pm0;
}

void hkpMoppDefaultAssembler::getScaleInfo(hkpMoppTreeNode * root, hkpMoppCode::CodeInfo * info)
{
    info->m_offset.set(root->m_extents[0][0], root->m_extents[1][0], root->m_extents[2][0], 0.0f);
    float maxExtent = 0.0f;
    for (int i = 0; i < 3; i++)
    {
        maxExtent = hkMath::max2(maxExtent, root->m_extents[i][1] - root->m_extents[i][0]);
    }
    info->m_offset(3) = 0.0f;
    info->setScale(65536.0f * (254.0f / maxExtent));
}

int hkpMoppDefaultAssembler::assembleCutAndTerminalCommand(
    hkpMoppTreeNode * node,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & info)
{
    hkpMoppAssemblerData & data = node->m_assemblerData;
    fixScale(node);
    m_currentOffset++;
    hkpMoppTreeTerminal * term = node->toTerminal();
    int size;
    int start = m_codeGenerator->getPos();
    addTerminals(term, parentInfo, info);
    addCut(node, info);
    data.m_codeOffset = m_codeGenerator->getPos();
    size = m_codeGenerator->getPos() - start;
    data.m_isAssembled = true;
    return size;
}

int hkpMoppDefaultAssembler::assembleNonTerminalCommand(
    hkpMoppTreeNode * node,
    hkpMoppAssemblerNodeInfo const & parentInfo,
    hkpMoppAssemblerNodeInfo & info,
    hkpMoppAssemblerRescaleCommand & rescaleCmd)
{
    fixScale(node);
    int firstPos = m_codeGenerator->getPos();
    hkVector4 const & n = node->toNode()->getPlaneNormal();
    HK_MOPP_SPLIT_DIRECTIONS splitMode = getSplitCode(n);
    int pMax;
    int minCoord;
    findPlanes(node->toNode(), info, minCoord, pMax);
    hkpMoppTreeNode * left = node->toNode()->m_left;
    hkpMoppAssemblerData & leftEntry = left->m_assemblerData;
    int lCode = leftEntry.m_codeOffset;
    hkpMoppTreeNode * right = node->toNode()->m_right;
    hkpMoppAssemblerData & rightAsmData = right->m_assemblerData;
    int rOff = rightAsmData.m_codeOffset;
    addSplit(pMax, minCoord, splitMode, rOff, lCode);
    unsigned int relTermOffset = static_cast<unsigned int>(info.m_terminalOffset - parentInfo.m_terminalOffset);
    if (relTermOffset != 0)
    {
        addTermIdOffset(relTermOffset);
    }
    checkAndAddProperties(node, parentInfo, info);
    addCut(node, info);
    if (rescaleCmd.m_valid)
    {
        addRescale(rescaleCmd);
    }
    hkpMoppAssemblerData & myData = node->m_assemblerData;
    myData.m_codeOffset = m_codeGenerator->getPos();
    myData.m_isAssembled = true;
    int endOff = m_codeGenerator->getPos();
    return endOff - firstPos;
}

int hkpMoppDefaultAssembler::assembleJumpChunkCommand(hkpMoppTreeNode * node)
{
    int origPos = m_codeGenerator->getPos();
    hkpMoppAssemblerData & data = node->m_assemblerData;
    addJumpChunk(data.m_chunkId);
    int end = m_codeGenerator->getPos();
    data.m_codeOffset = end;
    data.m_isAssembled = true;
    hkpMoppCodeGenerator::JumpCommandInfo & jumpCmd = m_codeGenerator->m_jumpCommands.expandOne();
    jumpCmd.m_target = data.m_chunkId;
    jumpCmd.m_position = end;
    m_codeGenerator->validateJumpCommands();
    return end - origPos;
}

void hkpMoppDefaultAssembler::assemble(hkpMoppTreeNode * root, hkpMoppNodeMgr * nodeMgr, int numPrimitives)
{
    m_nodeMgr = nodeMgr;
    m_currentOffset = 0;
    m_numChunks = numPrimitives;
    getScaleInfo(root, &m_codeInfo);
    if (root == HK_NULL)
    {
        return;
    }

    m_numBits = 0;
    unsigned int bits = static_cast<unsigned int>(root->m_maxPrimitiveId);
    while (bits != 0)
    {
        bits >>= 1;
        m_numBits++;
    }
    m_maxBitOffset = m_numBits >> 1;
    m_numBits = (m_numBits / m_params.m_maxBitOffset) * m_params.m_maxBitOffset;
    m_numBits += m_params.m_maxBitOffset + m_params.m_maxBitOffset - 1;

    hkpMoppAssemblerNodeInfo curInfo(root, m_codeInfo);
    hkpMoppAssemblerNodeInfo scaleInfo(curInfo, root, m_codeInfo);
    preCalcScale(root, curInfo, scaleInfo);

    hkpMoppAssemblerCutInfo rootCutInfo(root, m_codeInfo);
    hkpMoppAssemblerCutInfo childCut(rootCutInfo, root, m_codeInfo);
    preCalcCutPositions(root, rootCutInfo, childCut);

    hkpMoppAssemblerNodeInfo infoB(curInfo, root, m_codeInfo);
    if (m_chunkInfo == HK_NULL)
    {
        assemblesubNode(root, curInfo, infoB);
        return;
    }

    root->m_assemblerData.m_chunkId = 0;
    m_chunkInfo->m_chunks.expandOne();
    hkpMoppCodeGenerator * oldGen = m_codeGenerator;
    {
        hkpMoppAssemblerNodeInfo chunkCalcInfo(curInfo, root, m_codeInfo);
        hkArray<unsigned int> termIds;
        hkpMoppCodeGenerator bufGen(0x100000);
        m_codeGenerator = &bufGen;
        calcChunkPoints(root, curInfo, chunkCalcInfo, termIds);
        calcTerminalIdsForChunks(root, root->m_assemblerData.m_chunkId, 0);
    }
    {
        hkArray<unsigned int> termIds;
        hkpMoppCodeGenerator bufGen(0x100000);
        m_codeGenerator = &bufGen;
        assembleSubNodeIntoChunks(root, curInfo, infoB, root->m_assemblerData.m_chunkId, termIds);
        if (reinterpret_cast<hkpMoppTerminalCompressor *>(m_chunkInfo->m_interleaved) != HK_NULL)
        {
            int dataSize = m_codeGenerator->getPos() + DATA_OFFSET_COMMAND_SIZE;
            int extraPad = (COMPRESSED_DATA_ALIGNMENT - dataSize) & (COMPRESSED_DATA_ALIGNMENT - 1);
            int dataOff = dataSize + extraPad;
            addDataOffset(dataOff, termIds.getSize());
        }
        m_codeGenerator = oldGen;
        copyCodeAndEmbedTerminals(m_chunkInfo, m_codeGenerator, &bufGen, termIds);
        hkpMoppCompilerChunkInfo::Chunk & ck = m_chunkInfo->m_chunks[root->m_assemblerData.m_chunkId];
        ck.m_codeGenerator = m_codeGenerator;
        ck.m_codeGenerator->addReference();
        ck.m_chunkOffset = m_codeGenerator->getPos();
    }
}
