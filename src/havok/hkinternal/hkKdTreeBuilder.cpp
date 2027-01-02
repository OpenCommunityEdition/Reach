#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_KDTREEBUILDER_INTERNAL
#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkIntVector.h"
#include "havok/hkinternal/hkKdTreeBuilder.h"

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\KdTree\\Build\\hkKdTreeBuilder.cpp"

// Helper for assertions referencing fields whose names differ from the frozen
// hkKdTreeBuildingUtils.h stub (published by hkpCpuKdTreeBuildJob):
//   WorkingSet::m_left / m_right         <-> m_entriesIn / m_entriesOut
//   BuildRecursiveInput::m_currentBuffer <-> m_currentNodeIdx (0x04)
//   BuildRecursiveInput::m_currentNodeIdx<-> m_maxNodeIdx     (0x08)
#define HK_KDB_ASSERT_FIELD(id, cond, text) \
    do { \
        if (!(cond) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, text, __FILE_HAVOK__, __LINE__)) \
        { \
            __debugbreak(); \
        } \
    } while (0)

hkKdTreeBuilderSparseWriter::hkKdTreeBuilderSparseWriter()
{
    m_numCached = 0;
}

void hkKdTreeBuilderSparseWriter::putProjEntToMainMemory(hkKdTreeProjectedEntry * base, int peIdx, hkKdTreeProjectedEntry const & peToWrite)
{
    base[peIdx] = peToWrite;
}

void hkKdTreeBuilderSparseWriter::putNodeToMainMemory(hkKdTreeNode * root, int currentNodeIdx, hkKdTreeNode & node)
{
    root[currentNodeIdx] = node;
}

void hkKdTreeBuilderSparseWriter::flush()
{
}

void initializeIterator(hkKdTreeProjectedEntry const *& iter, hkKdTreeProjectedEntry const * ptr)
{
    iter = ptr;
}

void reinitializeIterator(hkKdTreeProjectedEntry const *& iter, hkKdTreeProjectedEntry const * ptr)
{
    iter = ptr;
}

void initializeIterator(hkKdTreeProjectedEntry * __restrict & iter, hkKdTreeProjectedEntry * ptr)
{
    iter = ptr;
}

void hkGetExtentFromBounds(hkKdTreeProjectedEntry const & bounds, hkVector4 & vout)
{
    hkVector4 minFloat;
    hkVector4 boundsMaxF;
    hkIntVector boundsVec;
    hkIntVector zero;
    hkIntVector minI;
    hkIntVector maxIV;
    boundsVec.loadUnaligned4(reinterpret_cast<unsigned int const *>(&bounds));
    zero.setZero();
    if (true)
    {
        minI.setMergeHigh16(zero, boundsVec);
        maxIV.setMergeLow16(zero, boundsVec);
    }
    else
    {
        minI.setMergeHigh16(boundsVec, zero);
        maxIV.setMergeLow16(boundsVec, zero);
    }
    minI.convertToF32fromU32(minFloat);
    maxIV.convertToF32fromU32(boundsMaxF);
    vout.setSub4(boundsMaxF, minFloat);
#line 142
    HK_ASSERT(0x220bdf29, vout(0) >= 0.0f && vout(1) >= 0.0f && vout(2) >= 0.0f);
}

void hkString_memClear128Exactly(void * dst)
{
#line 871
    HK_ASSERT2(0xf021d445, (hkUlong(dst) & 0xf) == 0, "Unaligned address");
    hkVector4 zero;
    zero.setZero4();
    __vector4 * p = reinterpret_cast<__vector4 *>(dst);
    *p++ = zero.getQuad();
    *p++ = zero.getQuad();
    *p++ = zero.getQuad();
    *p++ = zero.getQuad();
    *p++ = zero.getQuad();
    *p++ = zero.getQuad();
    *p++ = zero.getQuad();
    *p++ = zero.getQuad();
}

void WRITE_NODE_WITH_MANAGER(hkKdTreeNode * root, int currentNodeIdx, hkKdTreeNode & node, hkKdTreeBuilderSparseWriter * writer)
{
    root[currentNodeIdx] = node;
}

void WRITE_PROJ_ENT_WITH_MANAGER(hkKdTreeProjectedEntry * base, int peIdx, hkKdTreeProjectedEntry const & peToWrite, hkKdTreeBuilderSparseWriter * writer)
{
#line 1502
    HK_ASSERT(0x78c547bc, peToWrite.m_min[0] <= peToWrite.m_max[0]);
#line 1503
    HK_ASSERT(0x78c547bd, peToWrite.m_min[1] <= peToWrite.m_max[1]);
#line 1504
    HK_ASSERT(0x78c547be, peToWrite.m_min[2] <= peToWrite.m_max[2]);
    base[peIdx] = peToWrite;
}

void hkGetDeltaSurfaceArea(hkVector4 const & extent, hkVector4 & deltaSA_xyz, hkVector4 & deltaSA_base)
{
    hkVector4 v1;
    hkVector4 v2;
    hkVector4 extScaled;
    v1.set(extent(1), extent(2), extent(0), 0.0f);
    v2.set(extent(2), extent(0), extent(1), 0.0f);
    deltaSA_xyz.setMul4(v1, v2);
    float eighth = 0.125f;
    hkSimdReal s(eighth);
    extScaled.setMul4(s, extent);
    deltaSA_base.setAdd4(v1, v2);
    deltaSA_base.mul4(extScaled);
}

unsigned int getMinIndexAndDoShuffle(hkVector4 const & _v, hkVector4 & a, hkVector4 & b, hkVector4 & c)
{
    hkVector4 vCur;
    reinterpret_cast<__vector4 &>(vCur) = reinterpret_cast<__vector4 const &>(_v);
    hkIntVector iZero, vec1, i21, splat3;
    iZero.splatImmediate32<0>();
    vec1.splatImmediate32<1>();
    i21.splatImmediate32<2>();
    splat3.splatImmediate32<3>();
    hkIntVector idx020, idx13In, indexRes;
    idx020.setMergeHigh32(iZero, i21);
    idx13In.setMergeHigh32(vec1, splat3);
    indexRes.setMergeHigh32(idx020, idx13In);

    hkVector4 indexV0;
    reinterpret_cast<__vector4 &>(indexV0) = reinterpret_cast<__vector4 const &>(indexRes);

    hkVector4 v_rot;
    v_rot.getQuad() = __vpermwi(vCur.getQuad(), 0xB1);
    hkVector4 indexRotVal;
    indexRotVal.getQuad() = __vpermwi(indexV0.getQuad(), 0xB1);
    hkVector4 a_rot;
    a_rot.getQuad() = __vpermwi(a.getQuad(), 0xB1);
    hkVector4 b_rotVec;
    b_rotVec.getQuad() = __vpermwi(b.getQuad(), 0xB1);
    hkVector4 c_rotIn;
    c_rotIn.getQuad() = __vpermwi(c.getQuad(), 0xB1);

    hkVector4Comparison cmpCur = vCur.compareLessThanEqual4(v_rot);
    vCur.select32(v_rot, vCur, cmpCur);
    indexV0.select32(indexRotVal, indexV0, cmpCur);
    a.select32(a_rot, a, cmpCur);
    b.select32(b_rotVec, b, cmpCur);
    c.select32(c_rotIn, c, cmpCur);

    hkVector4 rotV2;
    rotV2.getQuad() = __vpermwi(vCur.getQuad(), 0x4E);
    hkVector4 index_rot2Data;
    index_rot2Data.getQuad() = __vpermwi(indexV0.getQuad(), 0x4E);
    hkVector4 a_rot21;
    a_rot21.getQuad() = __vpermwi(a.getQuad(), 0x4E);
    hkVector4 b_rot2Copy;
    b_rot2Copy.getQuad() = __vpermwi(b.getQuad(), 0x4E);
    hkVector4 rotC2;
    rotC2.getQuad() = __vpermwi(c.getQuad(), 0x4E);

    hkVector4Comparison cmp2Out = vCur.compareLessThanEqual4(rotV2);
    vCur.select32(rotV2, vCur, cmp2Out);
    indexV0.select32(index_rot2Data, indexV0, cmp2Out);
    a.select32(a_rot21, a, cmp2Out);
    b.select32(b_rot2Copy, b, cmp2Out);
    c.select32(rotC2, c, cmp2Out);

    unsigned int * indexPtrLoc = reinterpret_cast<unsigned int *>(&indexV0);
    unsigned int minAxisWork = *indexPtrLoc;
#line 956
    HK_KDB_ASSERT_FIELD(0x5ab33651, _v(minAxisWork) <= _v(0), "_v(minIndex) <= _v(0)");
#line 957
    HK_KDB_ASSERT_FIELD(0x5ab33652, _v(minAxisWork) <= _v(1), "_v(minIndex) <= _v(1)");
#line 958
    HK_KDB_ASSERT_FIELD(0x5ab33653, _v(minAxisWork) <= _v(2), "_v(minIndex) <= _v(2)");
#line 959
    HK_KDB_ASSERT_FIELD(0x5ab33654, _v(minAxisWork) <= _v(3), "_v(minIndex) <= _v(3)");
    return minAxisWork;
}

int _nlz(hkUint16 x)
{
    int y, m, n;
    y = x - 256;
    n = (y >> 16) & 8;
    x = x << n;
    y = x - 4096;
    m = (y >> 16) & 4;
    n = n + m;
    x = x << m;
    y = x - 16384;
    m = (y >> 16) & 2;
    n = n + m;
    x = x << m;
    y = x >> 14;
    m = y & ~(y >> 1);
    return n + 2 - m;
}

void hkGetNumLeadingZero(hkIntVector & out, hkIntVector const in)
{
    __declspec(align(16)) unsigned int inBuf[4];
    __declspec(align(16)) unsigned int outBuf[4];
    *reinterpret_cast<__vector4 *>(inBuf) = in.getQuad();
    outBuf[0] = _nlz(static_cast<hkUint16>(inBuf[0]));
    outBuf[1] = _nlz(static_cast<hkUint16>(inBuf[1]));
    outBuf[2] = _nlz(static_cast<hkUint16>(inBuf[2]));
    out.getQuad() = *reinterpret_cast<__vector4 const *>(outBuf);
}

typedef hkKdTreeProjectedEntry const * ReadIter;
typedef hkKdTreeProjectedEntry * __restrict WriteIter;
typedef hkKdTreeBuilder<ReadIter, WriteIter, 0> DirectBuilder;

template<>
void DirectBuilder::writeEmptyLeaf(hkKdTreeNode * treeRoot, int nodeIdx, hkKdTreeBuilderSparseWriter * writer)
{
    hkKdTreeNode node;
    node.setEmpty();
    WRITE_NODE_WITH_MANAGER(treeRoot, nodeIdx, node, writer);
}

template<>
void DirectBuilder::writeSinglePrimitiveToLeaf(hkKdTreeNode * treeRoot, hkKdTreeProjectedEntry * entriesIn, hkKdTreeProjectedEntry * projEntOut, int nodeIdx, int primIdx, hkKdTreeBuilderSparseWriter * writer)
{
#line 1526
    HK_ASSERT(0x5d260adb, projEntOut);
    ReadIter entry;
    initializeIterator(entry, entriesIn + primIdx);
    hkKdTreeProjectedEntry projEnt = *entry;
    unsigned long primId = primIdx;
    hkKdTreeNode leaf;
    leaf.setPrimitiveId(primId);
    leaf.setNumPrimitivesInLeaf(1);
    WRITE_NODE_WITH_MANAGER(treeRoot, nodeIdx, leaf, writer);
    WRITE_PROJ_ENT_WITH_MANAGER(projEntOut, primIdx, projEnt, writer);
}

template<>
int DirectBuilder::writeMultiplePrimitivesToLeaf(hkKdTreeNode * __restrict treeRoot, hkKdTreeProjectedEntry const * entriesIn, hkKdTreeProjectedEntry * __restrict projEntOut, int nodeIdx, int primIdx, int numPrims, hkKdTreeBuilderSparseWriter * writer)
{
#line 1548
    HK_ASSERT(0x5d260adb, projEntOut);
    ReadIter entry;
    initializeIterator(entry, entriesIn + primIdx);
    unsigned long primId = primIdx;
    hkKdTreeNode leaf;
    leaf.setPrimitiveId(primId);
    leaf.setNumPrimitivesInLeaf(numPrims);
    WRITE_NODE_WITH_MANAGER(treeRoot, nodeIdx, leaf, writer);
    for (int i = 0; i < numPrims; ++i)
    {
        hkKdTreeProjectedEntry peToWrite = *entry;
        ++entry;
        WRITE_PROJ_ENT_WITH_MANAGER(projEntOut, primIdx + i, peToWrite, writer);
    }
    return hkKdTree::getSizeForFastBuild(numPrims) - 2;
}

template<>
void DirectBuilder::checkBuildRecursiveInput(hkKdTreeBuildInput::BuildRecursiveInput const & subJob)
{
    for (int d = 0; d < 3; ++d)
    {
        ReadIter entry;
        initializeIterator(entry, subJob.m_buffers->m_left + subJob.m_startPrimIdx);
        for (int i = subJob.m_startPrimIdx; i < subJob.m_endPrimIdx; ++i)
        {
#line 157
            HK_ASSERT(0x55ede3c3, subJob.m_bounds.m_min[d] <= entry->m_min[d]);
#line 158
            HK_ASSERT(0x7d094967, subJob.m_bounds.m_max[d] >= entry->m_max[d]);
#line 159
            HK_ASSERT(0x52c6dd86, entry->m_min[d] <= entry->m_max[d]);
            ++entry;
        }
    }
}

template<>
hkSplitPrimitivesStatus DirectBuilder::splitPrimitivesExactly(hkKdTreeBuildInput::WorkingSet const & buffersIn, int startPrimIdx, int endPrimIdx, SplitPrimitivesResults & results, hkKdTreeBuildInput::WorkingSet & buffersOut, hkKdTreeProjectedEntry const & bounds)
{
    hkKdTreeProjectedEntry const * startEntryB = buffersIn.m_left + startPrimIdx;
    int numPrimitivesTmp = endPrimIdx - startPrimIdx;

    hkUint16 lenX = bounds.m_max[0] - bounds.m_min[0];
    hkUint16 eyOut = bounds.m_max[1] - bounds.m_min[1];
    hkUint16 ezV = bounds.m_max[2] - bounds.m_min[2];
    int majorAxis = (lenX > eyOut) ? ((lenX > ezV) ? 0 : 2) : ((eyOut > ezV) ? 1 : 2);

    int leftCnt1 = 0;
    int rightCountV = 0;
    int pivot = 0;

    ReadIter entryIdx;
    initializeIterator(entryIdx, startEntryB);
    for (int i = 0; i < numPrimitivesTmp; ++i, ++entryIdx)
    {
        pivot += (entryIdx->m_max[static_cast<short>(majorAxis)] + entryIdx->m_min[static_cast<short>(majorAxis)]) >> 1;
    }
    pivot /= numPrimitivesTmp;

    reinitializeIterator(entryIdx, startEntryB);
    for (int i = 0; i < numPrimitivesTmp; ++i, ++entryIdx)
    {
        leftCnt1 += (entryIdx->m_min[static_cast<short>(majorAxis)] <= pivot) ? 1 : 0;
        rightCountV += (entryIdx->m_max[static_cast<short>(majorAxis)] >= pivot) ? 1 : 0;
    }

    hkBool isDegen0 = (leftCnt1 == 0 || rightCountV == 0);
    hkBool indistinguishableIn = (leftCnt1 == rightCountV && leftCnt1 == numPrimitivesTmp);
    if (indistinguishableIn)
    {
        return SPLIT_PRIMITIVES_INDISTINGUISHABLE;
    }

    hkUint16 splitMin0 = bounds.m_max[static_cast<short>(majorAxis)];
    hkUint16 sMax = bounds.m_min[static_cast<short>(majorAxis)];

    WriteIter outLeft;
    initializeIterator(outLeft, buffersIn.m_right + startPrimIdx);
    reinitializeIterator(entryIdx, startEntryB);

    int cutIdx;
    WriteIter leftOrRight11;
    if (isDegen0)
    {
        cutIdx = (numPrimitivesTmp >> 1) + startPrimIdx;
        initializeIterator(leftOrRight11, buffersIn.m_right + cutIdx);
        int i = 0;
        for (; i < (numPrimitivesTmp >> 1); ++i, ++entryIdx, ++outLeft)
        {
            *outLeft = *entryIdx;
            sMax = hkMath::max2(sMax, entryIdx->m_max[static_cast<short>(majorAxis)]);
        }
        for (; i < numPrimitivesTmp; ++i, ++entryIdx, ++outLeft)
        {
            *outLeft = *entryIdx;
            splitMin0 = hkMath::min2(splitMin0, entryIdx->m_min[static_cast<short>(majorAxis)]);
        }
#line 767
        HK_KDB_ASSERT_FIELD(0x4bfd9a15, entryIdx == startEntryB + numPrimitivesTmp, "entry == entriesStart + numPrimitives");
    }
    else if (leftCnt1 < rightCountV)
    {
        cutIdx = leftCnt1 + startPrimIdx;
        initializeIterator(leftOrRight11, buffersIn.m_right + cutIdx);
        for (int i = 0; i < numPrimitivesTmp; ++i, ++entryIdx)
        {
            hkUint16 entryMin = entryIdx->m_min[static_cast<short>(majorAxis)];
            hkUint16 entryMax = entryIdx->m_max[static_cast<short>(majorAxis)];
            if (entryMin > pivot)
            {
                *leftOrRight11 = *entryIdx;
                ++leftOrRight11;
                splitMin0 = hkMath::min2(splitMin0, entryMin);
            }
            else
            {
                *outLeft = *entryIdx;
                ++outLeft;
                sMax = hkMath::max2(sMax, entryMax);
            }
        }
#line 798
        HK_KDB_ASSERT_FIELD(0x4bfd9a15, entryIdx == startEntryB + numPrimitivesTmp, "entry == entriesStart + numPrimitives");
#line 800
        HK_KDB_ASSERT_FIELD(0x4bfd9a16, (const hkKdTreeProjectedEntry *)outLeft - buffersIn.m_right == cutIdx, "(const hkKdTreeProjectedEntry *)leftOrRight0 - buffersIn.m_entriesOut == splitIndex");
#line 801
        HK_KDB_ASSERT_FIELD(0x4bfd9a17, (const hkKdTreeProjectedEntry *)leftOrRight11 - buffersIn.m_right == endPrimIdx, "(const hkKdTreeProjectedEntry *)leftOrRight1 - buffersIn.m_entriesOut == endPrimIdx");
    }
    else
    {
        cutIdx = (numPrimitivesTmp - rightCountV) + startPrimIdx;
        initializeIterator(leftOrRight11, buffersIn.m_right + cutIdx);
        for (int i = 0; i < numPrimitivesTmp; ++i, ++entryIdx)
        {
            hkUint16 entryMin = entryIdx->m_min[static_cast<short>(majorAxis)];
            hkUint16 entryMax = entryIdx->m_max[static_cast<short>(majorAxis)];
            if (entryMax >= pivot)
            {
                *leftOrRight11 = *entryIdx;
                ++leftOrRight11;
                splitMin0 = hkMath::min2(splitMin0, entryMin);
            }
            else
            {
                *outLeft = *entryIdx;
                ++outLeft;
                sMax = hkMath::max2(sMax, entryMax);
            }
        }
#line 832
        HK_KDB_ASSERT_FIELD(0x4bfd9a18, entryIdx == startEntryB + numPrimitivesTmp, "entry == entriesStart + numPrimitives");
#line 834
        HK_KDB_ASSERT_FIELD(0x4bfd9a19, (const hkKdTreeProjectedEntry *)outLeft - buffersIn.m_right == cutIdx, "(const hkKdTreeProjectedEntry *)leftOrRight0 - buffersIn.m_entriesOut == splitIndex");
#line 835
        HK_KDB_ASSERT_FIELD(0x4bfd9a1a, (const hkKdTreeProjectedEntry *)leftOrRight11 - buffersIn.m_right == endPrimIdx, "(const hkKdTreeProjectedEntry *)leftOrRight1 - buffersIn.m_entriesOut == endPrimIdx");
    }

    results.m_splitMin = splitMin0;
    results.m_splitMax = sMax;
    results.m_splitAxis = majorAxis;
    results.m_splitIndex = cutIdx;

#line 845
    HK_KDB_ASSERT_FIELD(0x7837f210, results.m_splitMin >= bounds.m_min[majorAxis], "results.m_splitMin >= bounds.m_min[axis]");
#line 846
    HK_KDB_ASSERT_FIELD(0x7837f211, results.m_splitMin <= bounds.m_max[majorAxis], "results.m_splitMin <= bounds.m_max[axis]");
#line 848
    HK_KDB_ASSERT_FIELD(0x7837f212, results.m_splitMax >= bounds.m_min[majorAxis], "results.m_splitMax >= bounds.m_min[axis]");
#line 849
    HK_KDB_ASSERT_FIELD(0x7837f213, results.m_splitMax <= bounds.m_max[majorAxis], "results.m_splitMax <= bounds.m_max[axis]");
#line 851
    HK_KDB_ASSERT_FIELD(0x7837f214, (cutIdx > startPrimIdx) && (cutIdx < endPrimIdx), "(splitIndex > startPrimIdx) && (splitIndex < endPrimIdx)");

    buffersOut.m_right = buffersIn.m_left;
    buffersOut.m_left = buffersIn.m_right;
    return SPLIT_PRIMITIVES_OK;
}

template<>
hkSplitPrimitivesStatus DirectBuilder::splitPrimitives(hkKdTreeBuildInput::WorkingSet const & buffersIn, int startPrimIdx, int endPrimIdx, SplitPrimitivesResults & results, int & numAvailableEmptyNodes, hkKdTreeBuildInput::WorkingSet & buffersOut, hkKdTreeProjectedEntry const & bounds, hkVector4Comparison const & allowedEmptySplits)
{
    int numPrimitivesLoc = endPrimIdx - startPrimIdx;
    if (numPrimitivesLoc == 2)
    {
        ReadIter iter;
        initializeIterator(iter, buffersIn.m_left + startPrimIdx);
        WriteIter outTmp;
        initializeIterator(outTmp, buffersIn.m_right + startPrimIdx);
        hkKdTreeProjectedEntry e0Res = *iter;
        ++iter;
        hkKdTreeProjectedEntry e1Old = *iter;

        hkUint16 extXRes = bounds.m_max[0] - bounds.m_min[0];
        hkUint16 spanY = bounds.m_max[1] - bounds.m_min[1];
        hkUint16 extZ = bounds.m_max[2] - bounds.m_min[2];
        int axisPtr = (extXRes > spanY) ? ((extXRes > extZ) ? 0 : 2) : ((spanY > extZ) ? 1 : 2);
        int splitIndexV = startPrimIdx + 1;

        if (e0Res.m_min[axisPtr] > e1Old.m_min[axisPtr])
        {
            *outTmp = e1Old;
            ++outTmp;
            *outTmp = e0Res;
            ++outTmp;
            results.m_splitMax = e1Old.m_max[axisPtr];
            results.m_splitMin = e0Res.m_min[axisPtr];
        }
        else
        {
            *outTmp = e0Res;
            ++outTmp;
            *outTmp = e1Old;
            ++outTmp;
            results.m_splitMax = e0Res.m_max[axisPtr];
            results.m_splitMin = e1Old.m_min[axisPtr];
        }
        results.m_splitAxis = axisPtr;
        results.m_splitIndex = splitIndexV;
        buffersOut.m_right = buffersIn.m_left;
        buffersOut.m_left = buffersIn.m_right;
        return SPLIT_PRIMITIVES_OK;
    }

    if (numPrimitivesLoc < 8)
    {
        return splitPrimitivesExactly(buffersIn, startPrimIdx, endPrimIdx, results, buffersOut, bounds);
    }

    hkKdTreeProjectedEntry const * entriesInDat = buffersIn.m_left;
    hkVector4 extent0;
    hkGetExtentFromBounds(bounds, extent0);
    hkVector4 deltaSA_baseVal;
    hkVector4 areaXYZ;
    hkGetDeltaSurfaceArea(extent0, deltaSA_baseVal, areaXYZ);

    int bestPlaneIdx = 0;
    int bestAxisV = 0;

    enum { NUM_BUCKETS = 8 };
    __declspec(align(16)) hkUint32 minCounts0[NUM_BUCKETS][4];
    __declspec(align(16)) hkUint32 maxCounts0[NUM_BUCKETS][4];
    hkString_memClear128Exactly(minCounts0);
    hkString_memClear128Exactly(maxCounts0);

    hkIntVector maxV1;
    hkIntVector bMinCur;
    hkIntVector boundsExtentA;
    hkIntVector nlz0;
    hkIntVector shiftVecVec;
    int const * shiftVals;
    ReadIter iterLoc;
    int strideVal;
    {
        hkIntVector zero;
        zero.setZero();
        maxV1.loadAligned(reinterpret_cast<unsigned int const *>(&bounds));
        if (true)
        {
            bMinCur.setMergeLow16(zero, maxV1);
            maxV1.setMergeHigh16(zero, maxV1);
        }
        else
        {
            bMinCur.setMergeLow16(maxV1, zero);
            maxV1.setMergeHigh16(maxV1, zero);
        }
        boundsExtentA.setSubSaturateU32(bMinCur, maxV1);
        hkGetNumLeadingZero(nlz0, boundsExtentA);
        shiftVecVec.splatImmediate32<13>();
        shiftVecVec.setSubSaturateU32(shiftVecVec, nlz0);
        shiftVals = reinterpret_cast<int const *>(&shiftVecVec);

        initializeIterator(iterLoc, entriesInDat + startPrimIdx);

        strideVal = 1;
        if (numPrimitivesLoc > 10) strideVal = 2;
        if (numPrimitivesLoc > 100) strideVal = 3;
        if (numPrimitivesLoc > 1000) strideVal = 4;
        if (numPrimitivesLoc > 10000) strideVal = 5;

        hkIntVector zeroV;
        zeroV.setZero();
        for (int i = startPrimIdx; i < endPrimIdx; i += strideVal)
        {
            hkKdTreeProjectedEntry curE = *iterLoc;
            hkIntVector const * entryVec = reinterpret_cast<hkIntVector const *>(&curE);
            hkIntVector minE, maxE1;
            if (true)
            {
                minE.setMergeHigh16(zeroV, *entryVec);
                maxE1.setMergeLow16(zeroV, *entryVec);
            }
            else
            {
                minE.setMergeHigh16(*entryVec, zeroV);
                maxE1.setMergeLow16(*entryVec, zeroV);
            }
            hkIntVector minOffDat, maxOffset;
            minOffDat.setSubSaturateU32(minE, maxV1);
            maxOffset.setSubSaturateU32(maxE1, maxV1);
            minOffDat.setShiftRight32(minOffDat, shiftVecVec);
            maxOffset.setShiftRight32(maxOffset, shiftVecVec);
            __declspec(align(16)) hkUint32 minBucket1[4];
            __declspec(align(16)) hkUint32 maxBucket1[4];
            *reinterpret_cast<__vector4 *>(minBucket1) = minOffDat;
            *reinterpret_cast<__vector4 *>(maxBucket1) = maxOffset;
            minCounts0[minBucket1[0]][0]++;
            minCounts0[minBucket1[1]][1]++;
            minCounts0[minBucket1[2]][2]++;
            maxCounts0[maxBucket1[0]][0]++;
            maxCounts0[maxBucket1[1]][1]++;
            maxCounts0[maxBucket1[2]][2]++;
            iterLoc += strideVal;
        }
    }

    int numSampled = (numPrimitivesLoc + strideVal - 1) / strideVal;
    int bestLeft = numSampled;
    int optRight = numSampled;

    hkVector4 minCostCur;
    minCostCur.setAll(3.40282e38f);
    {
        hkVector4 leftCurTmp;
        leftCurTmp.setZero4();
        hkVector4 curRight;
        curRight.setAll(static_cast<float>(numSampled));
        hkVector4 saLeft0;
        saLeft0 = deltaSA_baseVal;
        hkVector4 rSA;
        rSA = deltaSA_baseVal;
        rSA.addMul4(8.0f, areaXYZ);
        hkVector4 bestLeftFTmp;
        bestLeftFTmp.setAll(static_cast<float>(numSampled));
        hkVector4 bestRightFVec;
        bestRightFVec.setAll(static_cast<float>(numSampled));
        hkIntVector bestPlaneCur;
        bestPlaneCur.setZero();
        hkIntVector curPlaneDat;
        curPlaneDat.setZero();

        hkIntVector const * minPtrLoc = reinterpret_cast<hkIntVector const *>(minCounts0);
        hkIntVector const * pMax = reinterpret_cast<hkIntVector const *>(maxCounts0);

        hkVector4Comparison emptyAllowedVec;
        emptyAllowedVec.set(numAvailableEmptyNodes > 1 ? hkVector4Comparison::MASK_XYZ : static_cast<hkVector4Comparison::Mask>(0));
        emptyAllowedVec.setAnd(emptyAllowedVec, allowedEmptySplits);

        for (int i = 0; i < NUM_BUCKETS - 1; ++i)
        {
            hkVector4 minCountFB;
            hkVector4 fMaxCount;
            minPtrLoc->convertToF32fromU32(minCountFB);
            pMax->convertToF32fromU32(fMaxCount);
            ++minPtrLoc;
            ++pMax;
            leftCurTmp.add4(minCountFB);
            curRight.sub4(fMaxCount);
            saLeft0.add4(areaXYZ);
            rSA.sub4(areaXYZ);
            hkVector4 valCost;
            valCost.setMul4(leftCurTmp, saLeft0);
            valCost.addMul4(curRight, rSA);
            hkVector4 vZero4;
            vZero4.setZero4();
            hkVector4Comparison lowerCost = valCost.compareLessThan4(minCostCur);
            hkVector4Comparison nonEmptyLeftV = leftCurTmp.compareGreaterThan4(vZero4);
            hkVector4Comparison nonEmptyRight1 = curRight.compareGreaterThan4(vZero4);
            hkVector4Comparison validSplitPtr;
            validSplitPtr.setAnd(nonEmptyLeftV, nonEmptyRight1);
            hkVector4Comparison allowedCur;
            allowedCur.setOr(emptyAllowedVec, validSplitPtr);
            hkVector4Comparison maskB;
            maskB.setAnd(lowerCost, allowedCur);
            minCostCur.select32(minCostCur, valCost, maskB);
            bestLeftFTmp.select32(bestLeftFTmp, leftCurTmp, maskB);
            bestRightFVec.select32(bestRightFVec, curRight, maskB);
            bestPlaneCur.select32(bestPlaneCur, curPlaneDat, maskB);
            hkIntVector oneVec0;
            oneVec0.splatImmediate32<1>();
            curPlaneDat.setAddSaturateU32(curPlaneDat, oneVec0);
        }

        {
        hkIntVector bestLeftIPtr;
        bestLeftIPtr.convertFromF32toU32(bestLeftFTmp);
        hkIntVector bestRightIV;
        bestRightIV.convertFromF32toU32(bestRightFVec);
        unsigned int rawAxis = getMinIndexAndDoShuffle(minCostCur, *reinterpret_cast<hkVector4 *>(&bestLeftIPtr), *reinterpret_cast<hkVector4 *>(&bestRightIV), *reinterpret_cast<hkVector4 *>(&bestPlaneCur));
        int bestLeft_simdB = reinterpret_cast<int const *>(&bestLeftIPtr)[0];
        int bestRight_simdOld = reinterpret_cast<int const *>(&bestRightIV)[0];
        int splitPlane_simdNum = reinterpret_cast<int const *>(&bestPlaneCur)[0];
        int splitAxis_simd1 = rawAxis;

#line 1336
        HK_KDB_ASSERT_FIELD(0x7501804c, bestLeft_simdB >=0 && bestLeft_simdB <= numPrimitivesLoc, "bestLeft_simd >=0 && bestLeft_simd <= numPrimitives");
#line 1337
        HK_KDB_ASSERT_FIELD(0x7501804d, bestRight_simdOld >=0 && bestRight_simdOld <= numPrimitivesLoc, "bestRight_simd >=0 && bestRight_simd <= numPrimitives");
#line 1338
        HK_KDB_ASSERT_FIELD(0x7501804e, splitAxis_simd1 >=0 && splitAxis_simd1 < 3, "splitAxis_simd >=0 && splitAxis_simd < 3");
#line 1339
        HK_KDB_ASSERT_FIELD(0x7501804f, splitPlane_simdNum >= 0 && splitPlane_simdNum <= NUM_BUCKETS-1, "splitPlane_simd >= 0 && splitPlane_simd <= NUM_BUCKETS-1");

        bestLeft = bestLeft_simdB;
        optRight = bestRight_simdOld;
        bestAxisV = splitAxis_simd1;
        bestPlaneIdx = splitPlane_simdNum;
         }
    }
    int cutPosIdx = (1 << shiftVals[static_cast<short>(bestAxisV)]) * (bestPlaneIdx + 1) + bounds.m_min[static_cast<short>(bestAxisV)];
    hkUint16 splitMinIdx = bounds.m_max[static_cast<short>(bestAxisV)];
    hkUint16 leftMax = bounds.m_min[static_cast<short>(bestAxisV)];

    WriteIter leftOrRight0Val;
    initializeIterator(leftOrRight0Val, buffersIn.m_right + startPrimIdx);
    WriteIter leftOrRight1Out;
    initializeIterator(leftOrRight1Out, buffersIn.m_right + (endPrimIdx - 1));
    reinitializeIterator(iterLoc, entriesInDat + startPrimIdx);
    hkKdTreeProjectedEntry const * entriesEndTmp = entriesInDat + endPrimIdx;

    int cutIdx;
    if (bestLeft >= numSampled && optRight >= numSampled)
    {
        cutIdx = (numPrimitivesLoc >> 1) + startPrimIdx;
        int i = startPrimIdx;
        for (; i < cutIdx; ++i)
        {
            hkUint16 maxE = iterLoc->m_max[static_cast<short>(bestAxisV)];
            *leftOrRight0Val = *iterLoc;
            ++leftOrRight0Val;
            leftMax = hkMath::max2(leftMax, maxE);
            ++iterLoc;
        }
        for (; i < endPrimIdx; ++i)
        {
            hkUint16 minE = iterLoc->m_min[static_cast<short>(bestAxisV)];
            *leftOrRight0Val = *iterLoc;
            ++leftOrRight0Val;
            splitMinIdx = hkMath::min2(splitMinIdx, minE);
            ++iterLoc;
        }
    }
    else if (bestLeft >= numSampled)
    {
        while (iterLoc < entriesEndTmp)
        {
            hkUint16 minE = iterLoc->m_min[static_cast<short>(bestAxisV)];
            hkUint16 maxE = iterLoc->m_max[static_cast<short>(bestAxisV)];
            if (maxE >= cutPosIdx)
            {
                *leftOrRight1Out = *iterLoc;
                --leftOrRight1Out;
                splitMinIdx = hkMath::min2(splitMinIdx, minE);
            }
            else
            {
                *leftOrRight0Val = *iterLoc;
                ++leftOrRight0Val;
                leftMax = hkMath::max2(leftMax, maxE);
            }
            ++iterLoc;
        }
#line 1423
        HK_KDB_ASSERT_FIELD(0x1047ba27, leftOrRight0Val == leftOrRight1Out+1, "leftOrRight0 == leftOrRight1+1");
        cutIdx = static_cast<int>(leftOrRight0Val - buffersIn.m_right);
    }
    else
    {
        while (iterLoc < entriesEndTmp)
        {
            hkKdTreeProjectedEntry curEntryOld;
            curEntryOld = *iterLoc;
            hkUint16 minETmp = iterLoc->m_min[static_cast<short>(bestAxisV)];
            hkUint16 maxE1 = iterLoc->m_max[static_cast<short>(bestAxisV)];
#line 1438
            HK_KDB_ASSERT_FIELD(0x6ad9fe75, maxE1 <= bounds.m_max[bestAxisV], "maxE <= bounds.m_max[axis]");
            if (minETmp >= cutPosIdx)
            {
                *leftOrRight1Out = *iterLoc;
                --leftOrRight1Out;
                splitMinIdx = hkMath::min2(splitMinIdx, minETmp);
            }
            else
            {
                *leftOrRight0Val = *iterLoc;
                ++leftOrRight0Val;
                leftMax = hkMath::max2(leftMax, maxE1);
            }
            ++iterLoc;
        }
#line 1459
        HK_KDB_ASSERT_FIELD(0x77f6c352, leftOrRight0Val == leftOrRight1Out+1, "leftOrRight0 == leftOrRight1+1");
        cutIdx = static_cast<int>(leftOrRight0Val - buffersIn.m_right);
    }

    if (cutIdx == startPrimIdx || cutIdx == endPrimIdx)
    {
        numAvailableEmptyNodes -= 2;
    }

    results.m_splitMin = splitMinIdx;
    results.m_splitMax = leftMax;
    results.m_splitIndex = cutIdx;
    results.m_splitAxis = bestAxisV;

#line 1478
    HK_KDB_ASSERT_FIELD(0x3d5fcf1d, (results.m_splitIndex >= startPrimIdx) && (results.m_splitIndex <= endPrimIdx), "(results.m_splitIndex >= startPrimIdx) && (results.m_splitIndex <= endPrimIdx)");
#line 1479
    HK_ASSERT(0x3d5fcf1e, results.m_splitAxis < 3);
#line 1480
    HK_ASSERT(0x3d5fcf1f, results.m_splitMax <= bounds.m_max[results.m_splitAxis]);

    buffersOut.m_right = buffersIn.m_left;
    buffersOut.m_left = buffersIn.m_right;
    return SPLIT_PRIMITIVES_OK;
}

template<>
int DirectBuilder::buildTreeRecursive(hkKdTreeBuildInput::BuildRecursiveInput const & input, hkKdTreeBuildInput::TreeStream * streamOut, hkKdTreeProjectedEntry * projEntOut, int & numAllocatedNodes, int & numAvailableEmptyNodes)
{
    checkBuildRecursiveInput(input);
#line 1584
    HK_ASSERT(0x5d260adc, input.m_endPrimIdx >= input.m_startPrimIdx);
#line 1585
    HK_ASSERT(0x5d260add, numAvailableEmptyNodes >= 0);

    int numPrimitives = input.m_endPrimIdx - input.m_startPrimIdx;
#line 1590
    HK_ASSERT(0x5d260adb, projEntOut);

    if (numPrimitives == 0)
    {
        writeEmptyLeaf(streamOut->m_root, input.m_currentBuffer, input.m_writer);
        return 1;
    }
    if (numPrimitives == 1)
    {
#line 1604
        HK_KDB_ASSERT_FIELD(0x2a6ad8df, input.m_currentBuffer < input.m_currentNodeIdx, "input.m_currentNodeIdx < input.m_maxNodeIdx");
        writeSinglePrimitiveToLeaf(streamOut->m_root, input.m_buffers->m_left, projEntOut, input.m_currentBuffer, input.m_startPrimIdx, input.m_writer);
        return 1;
    }
    if (numPrimitives <= 4)
    {
#line 1617
        HK_KDB_ASSERT_FIELD(0x2a6ad8df, input.m_currentBuffer < input.m_currentNodeIdx, "input.m_currentNodeIdx < input.m_maxNodeIdx");
        int savedNodes = writeMultiplePrimitivesToLeaf(streamOut->m_root, input.m_buffers->m_left, projEntOut, input.m_currentBuffer, input.m_startPrimIdx, numPrimitives, input.m_writer);
        numAvailableEmptyNodes += savedNodes;
        return 1;
    }

    int numAvailableEmptyNodes_saved = numAvailableEmptyNodes;
    SplitPrimitivesResults results;
    hkKdTreeBuildInput::WorkingSet splitBuffers;
    hkSplitPrimitivesStatus status = splitPrimitives(*input.m_buffers, input.m_startPrimIdx, input.m_endPrimIdx, results, numAvailableEmptyNodes, splitBuffers, input.m_bounds, input.m_splitAxisMask);

    if (status == SPLIT_PRIMITIVES_INDISTINGUISHABLE)
    {
#line 1638
        HK_ASSERT(0x3ff6ac8d, numAvailableEmptyNodes == numAvailableEmptyNodes_saved);
        int savedNodes = writeMultiplePrimitivesToLeaf(streamOut->m_root, input.m_buffers->m_left, projEntOut, input.m_currentBuffer, input.m_startPrimIdx, numPrimitives, input.m_writer);
        numAvailableEmptyNodes += savedNodes;
        return 1;
    }

    hkKdTreeNode parent;
    parent.setSplit(results.m_splitAxis, results.m_splitMin, results.m_splitMax);
    int leftIdx = numAllocatedNodes + 1;
    int rightIdx = leftIdx + 1;
    numAllocatedNodes += 2;

    unsigned long offset = (leftIdx - input.m_currentBuffer) * sizeof(hkKdTreeNode);
    parent.setLeftAndRightByteOffset(offset);
#line 1661
    HK_KDB_ASSERT_FIELD(0x11bd7d72, input.m_currentBuffer < input.m_currentNodeIdx, "input.m_currentNodeIdx < input.m_maxNodeIdx");
    WRITE_NODE_WITH_MANAGER(streamOut->m_root, input.m_currentBuffer, parent, input.m_writer);

#line 1664
    HK_ASSERT(0x44b22f3b, leftIdx%2 == 0);
#line 1665
    HK_ASSERT(0x44b22f3c, rightIdx%2 == 1);

#line 1668
    HK_KDB_ASSERT_FIELD(0x44b22f3d, splitBuffers.m_left == input.m_buffers->m_right, "splitBuffers.m_entriesIn == input.m_buffers->m_entriesOut");
#line 1669
    HK_KDB_ASSERT_FIELD(0x44b22f3e, splitBuffers.m_right == input.m_buffers->m_left, "splitBuffers.m_entriesOut == input.m_buffers->m_entriesIn");

    hkKdTreeBuildInput::WorkingSet leftBuffers = splitBuffers;
    hkKdTreeBuildInput::WorkingSet rightBuffers = splitBuffers;

    hkKdTreeBuildInput::BuildRecursiveInput leftInput;
    leftInput.m_buffers = &leftBuffers;
    leftInput.m_currentBuffer = leftIdx;
    leftInput.m_startPrimIdx = input.m_startPrimIdx;
    leftInput.m_endPrimIdx = results.m_splitIndex;
    leftInput.m_bounds = input.m_bounds;
    leftInput.m_bounds.m_max[results.m_splitAxis] = results.m_splitMax;
    leftInput.m_writer = input.m_writer;
    leftInput.m_currentNodeIdx = input.m_currentNodeIdx;
#line 1686
    HK_ASSERT(0x29cf3eb2, leftInput.m_bounds.m_max[results.m_splitAxis] <= input.m_bounds.m_max[results.m_splitAxis]);

    hkKdTreeBuildInput::BuildRecursiveInput rightInput;
    rightInput.m_buffers = &rightBuffers;
    rightInput.m_currentBuffer = rightIdx;
    rightInput.m_startPrimIdx = results.m_splitIndex;
    rightInput.m_endPrimIdx = input.m_endPrimIdx;
    rightInput.m_bounds = input.m_bounds;
    rightInput.m_bounds.m_min[results.m_splitAxis] = results.m_splitMin;
    rightInput.m_writer = input.m_writer;
    rightInput.m_currentNodeIdx = input.m_currentNodeIdx;

    if (results.m_splitIndex == input.m_endPrimIdx || results.m_splitIndex == input.m_startPrimIdx)
    {
        hkVector4Comparison::Mask maskArray[3] = {
            static_cast<hkVector4Comparison::Mask>(hkVector4Comparison::MASK_Y | hkVector4Comparison::MASK_Z),
            static_cast<hkVector4Comparison::Mask>(hkVector4Comparison::MASK_X | hkVector4Comparison::MASK_Z),
            static_cast<hkVector4Comparison::Mask>(hkVector4Comparison::MASK_X | hkVector4Comparison::MASK_Y)
        };
        hkVector4Comparison axisMask;
        axisMask.set(maskArray[results.m_splitAxis]);
        leftInput.m_splitAxisMask.setAnd(axisMask, input.m_splitAxisMask);
        rightInput.m_splitAxisMask.setAnd(axisMask, input.m_splitAxisMask);
    }
#line 1708
    HK_ASSERT(0x29cf3eb3, rightInput.m_bounds.m_min[results.m_splitAxis] >= input.m_bounds.m_min[results.m_splitAxis]);

    int leftDepth = 0;
    int rightDepth = 0;
    if (0)
    {
        if (numPrimitives <= 512)
        {
            leftDepth = buildTreeRecursive(leftInput, streamOut, projEntOut, numAllocatedNodes, numAvailableEmptyNodes);
            rightDepth = buildTreeRecursive(rightInput, streamOut, projEntOut, numAllocatedNodes, numAvailableEmptyNodes);
        }
        else
        {
            leftDepth = buildTreeRecursive(leftInput, streamOut, projEntOut, numAllocatedNodes, numAvailableEmptyNodes);
            rightDepth = buildTreeRecursive(rightInput, streamOut, projEntOut, numAllocatedNodes, numAvailableEmptyNodes);
        }
    }
    else
    {
        leftDepth = buildTreeRecursive(leftInput, streamOut, projEntOut, numAllocatedNodes, numAvailableEmptyNodes);
        rightDepth = buildTreeRecursive(rightInput, streamOut, projEntOut, numAllocatedNodes, numAvailableEmptyNodes);
    }

#line 1773
    HK_ASSERT(0x32074e19, numAvailableEmptyNodes >= 0);
    return hkMath::max2(leftDepth, rightDepth) + 1;
}

template<>
void DirectBuilder::splitTreeBuilding(hkKdTreeBuildInput::WorkingSet const & buffersIn, hkKdTreeNode * treeOut, int treeSize, int numPrimitives, hkKdTreeBuildInput::BuildRecursiveInput * subJobs, int subTreeSizes[4], hkKdTreeProjectedEntry const & bounds)
{
    enum { NUM_BUCKETS = 64 };
    __declspec(align(16)) hkUint32 minHist2[NUM_BUCKETS][4];
    __declspec(align(16)) hkUint32 maxHistIdx[NUM_BUCKETS][4];
    hkString::memClear16(minHist2, NUM_BUCKETS);
    hkString::memClear16(maxHistIdx, NUM_BUCKETS);

    ReadIter entryRes;
    initializeIterator(entryRes, buffersIn.m_left);

    int skipCur = 1;
    if (numPrimitives > 10) skipCur = 2;
    if (numPrimitives > 100) skipCur = 3;
    if (numPrimitives > 1000) skipCur = 4;
    if (numPrimitives > 10000) skipCur = 5;

    hkIntVector zero;
    zero.setZero();
    for (int i = 0; i < numPrimitives; i += skipCur)
    {
        hkKdTreeProjectedEntry eB = *entryRes;
        hkIntVector const * evVal = reinterpret_cast<hkIntVector const *>(&eB);
        hkIntVector eMinOut, eMaxBuf;
        if (true)
        {
            eMinOut.setMergeHigh16(zero, *evVal);
            eMaxBuf.setMergeLow16(zero, *evVal);
        }
        else
        {
            eMinOut.setMergeHigh16(*evVal, zero);
            eMaxBuf.setMergeLow16(*evVal, zero);
        }
        hkIntVector f1_minShift, maxShiftI1;
        f1_minShift.setShiftRight32<10>(eMinOut);
        maxShiftI1.setShiftRight32<10>(eMaxBuf);
        __declspec(align(16)) hkUint32 minBOut[4];
        __declspec(align(16)) hkUint32 maxBTmp[4];
        *reinterpret_cast<__vector4 *>(minBOut) = f1_minShift;
        *reinterpret_cast<__vector4 *>(maxBTmp) = maxShiftI1;
        minHist2[minBOut[0]][0]++;
        minHist2[minBOut[1]][1]++;
        minHist2[minBOut[2]][2]++;
        maxHistIdx[maxBTmp[0]][0]++;
        maxHistIdx[maxBTmp[1]][1]++;
        maxHistIdx[maxBTmp[2]][2]++;
        entryRes += skipCur;
    }

    int numSampledIn = numPrimitives / skipCur;
    float bScore = 3.40282e38f;
    int bestSizes[4] = { 0, 0, 0, 0 };
    int bestAxisBuf = -1;
    int sBest0 = -1;
    int bestSplit1 = -1;
    int bestSplit2Idx = -1;

    for (int axis = 0; axis < 3; ++axis)
    {
        int midIdxB = 0;
        int curLeftLoc = minHist2[0][axis];
        int curRight2 = numSampledIn - maxHistIdx[0][axis];
        int cur_midLeft = 0;
        int midRightB = 0;
        float midBestLoc = 3.40282e38f;
        for (int i = 1; i < NUM_BUCKETS - 2; ++i)
        {
            curLeftLoc += minHist2[i][axis];
            curRight2 -= maxHistIdx[i][axis];
            float diff = hkMath::fabs(static_cast<float>(curLeftLoc - curRight2));
            if (diff < midBestLoc)
            {
                midBestLoc = diff;
                cur_midLeft = curLeftLoc;
                midRightB = curRight2;
                midIdxB = i;
            }
        }

        curLeftLoc = 0;
        curRight2 = cur_midLeft;
        int split0Ax = 0;
        int ax_left0 = 0, left1V = 0;
        float leftBestVar = 3.40282e38f;
        for (int i = 0; i < midIdxB; ++i)
        {
            curLeftLoc += minHist2[i][axis];
            curRight2 -= maxHistIdx[i][axis];
            float diff = hkMath::fabs(static_cast<float>(curLeftLoc - curRight2));
            if (diff < leftBestVar)
            {
                leftBestVar = diff;
                ax_left0 = curLeftLoc;
                left1V = curRight2;
                split0Ax = i;
            }
        }

        curLeftLoc = 0;
        curRight2 = midRightB;
        int split2Y = 0;
        int right0Z = 0, right12 = 0;
        float rightBest1 = 3.40282e38f;
        for (int i = midIdxB + 1; i < NUM_BUCKETS - 1; ++i)
        {
            curLeftLoc += minHist2[i][axis];
            curRight2 -= maxHistIdx[i][axis];
            float diff = hkMath::fabs(static_cast<float>(curLeftLoc - curRight2));
            if (diff < rightBest1)
            {
                rightBest1 = diff;
                right0Z = curLeftLoc;
                right12 = curRight2;
                split2Y = i;
            }
        }

        int sizesCur[4] = { ax_left0, left1V, right0Z, right12 };
        float scoreVarIn = 0.0f;
        for (int a = 0; a < 3; ++a)
        {
            for (int b = a; b < 4; ++b)
            {
                scoreVarIn += hkMath::fabs(static_cast<float>(sizesCur[a] - sizesCur[b]));
            }
        }
        if (scoreVarIn < bScore)
        {
            bScore = scoreVarIn;
            bestAxisBuf = axis;
            sBest0 = split0Ax;
            bestSplit1 = midIdxB;
            bestSplit2Idx = split2Y;
            bestSizes[0] = sizesCur[0];
            bestSizes[1] = sizesCur[1];
            bestSizes[2] = sizesCur[2];
            bestSizes[3] = sizesCur[3];
        }
    }

    int subSize[4] = { 0, 0, 0, 0 };
    hkUint16 partMax[4];
    hkUint16 jobMinVal[4];
    jobMinVal[0] = bounds.m_max[bestAxisBuf];
    jobMinVal[1] = bounds.m_max[bestAxisBuf];
    jobMinVal[2] = bounds.m_max[bestAxisBuf];
    jobMinVal[3] = bounds.m_max[bestAxisBuf];
    partMax[0] = bounds.m_min[bestAxisBuf];
    partMax[1] = bounds.m_min[bestAxisBuf];
    partMax[2] = bounds.m_min[bestAxisBuf];
    partMax[3] = bounds.m_min[bestAxisBuf];

    int splitPos0Vec = (sBest0 + 1) << 10;
    int splitPos1 = (bestSplit1 + 1) << 10;
    int pos2Vec = (bestSplit2Idx + 1) << 10;

    initializeIterator(entryRes, buffersIn.m_left);
    hkKdTreeProjectedEntry const * entriesEndVal = buffersIn.m_left + numPrimitives;

    hkBool degenerate2 = (bestSizes[0] == 0 || bestSizes[1] == 0 || bestSizes[2] == 0 || bestSizes[3] == 0);
    if (degenerate2)
    {
fallback:
#line 402
        HK_WARN_ONCE(0x5010d60b, "Objects for hkKdTreeBuilder are very poorly distributed. Raycasts through resulting tree may be slow.");
        int quarter = numPrimitives / 4;
        if (treeSize < hkKdTree::getSizeForFastBuild(quarter) * 4 + 8)
        {
#line 408
            HK_ERROR(0x5010d60c, "Not enough memory allocated for balanced fallback");
        }
        hkKdTreeProjectedEntry const * limits1[4];
        limits1[0] = buffersIn.m_left + quarter;
        limits1[1] = buffersIn.m_left + 2 * quarter;
        limits1[2] = buffersIn.m_left + 3 * quarter;
        limits1[3] = entriesEndVal;
        for (int j = 0; j < 4; ++j)
        {
            while (entryRes < limits1[j])
            {
                hkUint16 minE = entryRes->m_min[static_cast<short>(bestAxisBuf)];
                hkUint16 maxE = entryRes->m_max[static_cast<short>(bestAxisBuf)];
                subSize[j]++;
                jobMinVal[j] = hkMath::min2(jobMinVal[j], minE);
                partMax[j] = hkMath::max2(partMax[j], maxE);
                ++entryRes;
            }
        }
    }
    else
    {
        while (entryRes < entriesEndVal)
        {
            hkUint16 minE = entryRes->m_min[static_cast<short>(bestAxisBuf)];
            hkUint16 maxE = entryRes->m_max[static_cast<short>(bestAxisBuf)];
            if (minE < splitPos0Vec)
            {
                subSize[0]++;
                jobMinVal[0] = hkMath::min2(jobMinVal[0], minE);
                partMax[0] = hkMath::max2(partMax[0], maxE);
            }
            else if (minE < splitPos1)
            {
                subSize[1]++;
                jobMinVal[1] = hkMath::min2(jobMinVal[1], minE);
                partMax[1] = hkMath::max2(partMax[1], maxE);
            }
            else if (minE < pos2Vec)
            {
                subSize[2]++;
                jobMinVal[2] = hkMath::min2(jobMinVal[2], minE);
                partMax[2] = hkMath::max2(partMax[2], maxE);
            }
            else
            {
                subSize[3]++;
                jobMinVal[3] = hkMath::min2(jobMinVal[3], minE);
                partMax[3] = hkMath::max2(partMax[3], maxE);
            }
            ++entryRes;
        }
        if (subSize[0] == 0 || subSize[1] == 0 || subSize[2] == 0 || subSize[3] == 0)
        {
            degenerate2 = true;
            jobMinVal[0] = bounds.m_max[bestAxisBuf];
            jobMinVal[1] = bounds.m_max[bestAxisBuf];
            jobMinVal[2] = bounds.m_max[bestAxisBuf];
            jobMinVal[3] = bounds.m_max[bestAxisBuf];
            partMax[0] = bounds.m_min[bestAxisBuf];
            partMax[1] = bounds.m_min[bestAxisBuf];
            partMax[2] = bounds.m_min[bestAxisBuf];
            partMax[3] = bounds.m_min[bestAxisBuf];
            subSize[0] = 0;
            subSize[1] = 0;
            subSize[2] = 0;
            subSize[3] = 0;
            initializeIterator(entryRes, buffersIn.m_left);
            goto fallback;
        }
    }
#line 492
    HK_KDB_ASSERT_FIELD(0x7ca6eb02, subSize[0] > 0, "jobSize[0] > 0");
#line 493
    HK_KDB_ASSERT_FIELD(0x7ca6eb03, subSize[1] > 0, "jobSize[1] > 0");
#line 494
    HK_KDB_ASSERT_FIELD(0x7ca6eb04, subSize[2] > 0, "jobSize[2] > 0");
#line 495
    HK_KDB_ASSERT_FIELD(0x7ca6eb05, subSize[3] > 0, "jobSize[3] > 0");
#line 496
    HK_KDB_ASSERT_FIELD(0x7ca6eb06, subSize[0] + subSize[1] + subSize[2] + subSize[3] == numPrimitives, "jobSize[0] + jobSize[1] + jobSize[2] + jobSize[3] == numPrimitives");

    WriteIter dest0, w1, out2Dat, dest32;
    initializeIterator(dest0, buffersIn.m_right);
    initializeIterator(w1, buffersIn.m_right + subSize[0]);
    initializeIterator(out2Dat, buffersIn.m_right + subSize[0] + subSize[1]);
    initializeIterator(dest32, buffersIn.m_right + subSize[0] + subSize[1] + subSize[2]);
    initializeIterator(entryRes, buffersIn.m_left);

    if (degenerate2)
    {
        int quarter = numPrimitives / 4;
        hkKdTreeProjectedEntry const * limitsD2[4];
        limitsD2[0] = buffersIn.m_left + quarter;
        limitsD2[1] = buffersIn.m_left + 2 * quarter;
        limitsD2[2] = buffersIn.m_left + 3 * quarter;
        limitsD2[3] = entriesEndVal;
        while (entryRes < limitsD2[0]) { *dest0 = *entryRes; ++dest0; ++entryRes; }
        while (entryRes < limitsD2[1]) { *w1 = *entryRes; ++w1; ++entryRes; }
        while (entryRes < limitsD2[2]) { *out2Dat = *entryRes; ++out2Dat; ++entryRes; }
        while (entryRes < limitsD2[3]) { *dest32 = *entryRes; ++dest32; ++entryRes; }
    }
    else
    {
        while (entryRes < entriesEndVal)
        {
            hkUint16 minE = entryRes->m_min[static_cast<short>(bestAxisBuf)];
            if (minE < splitPos0Vec) { *dest0 = *entryRes; ++dest0; }
            else if (minE < splitPos1) { *w1 = *entryRes; ++w1; }
            else if (minE < pos2Vec) { *out2Dat = *entryRes; ++out2Dat; }
            else { *dest32 = *entryRes; ++dest32; }
            ++entryRes;
        }
    }

#line 567
    HK_KDB_ASSERT_FIELD(0x48c59983, dest0 == buffersIn.m_right + subSize[0], "dest0 == buffersIn.m_entriesOut + jobSize[0]");
#line 568
    HK_KDB_ASSERT_FIELD(0x48c59984, w1 == buffersIn.m_right + subSize[0] + subSize[1], "dest1 == buffersIn.m_entriesOut + jobSize[0] + jobSize[1]");
#line 569
    HK_KDB_ASSERT_FIELD(0x48c59985, out2Dat == buffersIn.m_right + subSize[0] + subSize[1] + subSize[2], "dest2 == buffersIn.m_entriesOut + jobSize[0] + jobSize[1] + jobSize[2]");
#line 570
    HK_KDB_ASSERT_FIELD(0x48c59986, dest32 == buffersIn.m_right + subSize[0] + subSize[1] + subSize[2] + subSize[3], "dest3 == buffersIn.m_entriesOut + jobSize[0] + jobSize[1] + jobSize[2] + jobSize[3]");

    hkKdTreeBuilderSparseWriter writer1;
    {
        hkKdTreeNode n0;
        n0.setSplit(bestAxisBuf, hkMath::min2(jobMinVal[2], jobMinVal[3]), hkMath::max2(partMax[1], partMax[0]));
        n0.setLeftAndRightByteOffset(16);
        WRITE_NODE_WITH_MANAGER(treeOut, 0, n0, &writer1);
    }
    {
        hkKdTreeNode n2;
        n2.setSplit(bestAxisBuf, jobMinVal[1], partMax[0]);
        n2.setLeftAndRightByteOffset(16);
        WRITE_NODE_WITH_MANAGER(treeOut, 2, n2, &writer1);
    }
    {
        hkKdTreeNode n3;
        n3.setSplit(bestAxisBuf, jobMinVal[3], partMax[2]);
        n3.setLeftAndRightByteOffset(24);
        WRITE_NODE_WITH_MANAGER(treeOut, 3, n3, &writer1);
    }

    hkKdTreeBuildInput::WorkingSet buffersOut;
    buffersOut.m_right = buffersIn.m_left;
    buffersOut.m_left = buffersIn.m_right;
    int count = 0;
    for (int i = 0; i < 4; ++i)
    {
        *subJobs[i].m_buffers = buffersOut;
        subJobs[i].m_startPrimIdx = count;
        count += subSize[i];
        subJobs[i].m_endPrimIdx = count;
        subJobs[i].m_currentBuffer = 0;
        subJobs[i].m_bounds = bounds;
        subJobs[i].m_bounds.m_min[bestAxisBuf] = jobMinVal[i];
        subJobs[i].m_bounds.m_max[bestAxisBuf] = partMax[i];
        subJobs[i].m_currentNodeIdx = treeSize;
        subTreeSizes[i] = hkKdTree::getSizeForFastBuild(subSize[i]);
    }
#line 623
    HK_KDB_ASSERT_FIELD(0x5ce83729, count == numPrimitives, "count == numPrimitives");
}

#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")
