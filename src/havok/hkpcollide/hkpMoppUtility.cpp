/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpMoppUtility.h"
#include "havok/hkpinternal/hkpMoppCachedShapeMediator.h"
#include "havok/hkpinternal/hkpMoppCompiler.h"
#include "havok/hkpinternal/hkpMoppShapeMediator.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Shape\\Compound\\Tree\\Mopp\\hkpMoppUtility.cpp"

/* ---------- definitions */

template<typename T>
inline T * hkMemTempBlockAlloc(int numBytes)
{
    return static_cast<T *>(hkMemoryRouter::getInstance().temp().blockAlloc(numBytes * sizeof(T)));
}

template<typename T>
inline void hkMemTempBlockFree(T * ptr, int numBytes)
{
    hkMemoryRouter::getInstance().temp().blockFree(ptr, numBytes * sizeof(T));
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpMoppCode * hkpMoppUtility::buildCode(
    hkpShapeContainer const * shapeContainer,
    hkpMoppCompilerInput const & req,
    hkArray<hkpMoppCodeReindexedTerminal> * reindexInfoOut)
{
    hkpMoppCode * code;
    if (req.m_cachePrimitiveExtents)
    {
        hkpMoppCachedShapeMediator mediator(shapeContainer);
        code = buildCodeInternal(mediator, shapeContainer, req, reindexInfoOut);
    }
    else
    {
        hkpMoppShapeMediator mediator(shapeContainer);
        code = buildCodeInternal(mediator, shapeContainer, req, reindexInfoOut);
    }

    if (req.m_enableChunkSubdivision)
    {
        code->m_buildType = hkpMoppCode::BUILT_WITH_CHUNK_SUBDIVISION;
    }
    else
    {
        code->m_buildType = hkpMoppCode::BUILT_WITHOUT_CHUNK_SUBDIVISION;
    }

    return code;
}

hkpMoppCode * hkpMoppUtility::buildCodeInternal(
    hkpMoppMediator & mediator,
    hkpShapeContainer const * shapeContainer,
    hkpMoppCompilerInput const & moppInput,
    hkArray<hkpMoppCodeReindexedTerminal> * reindexInfo)
{
#line 45
    HK_WARN(0x6e8d163b, "Building Mopp code at runtime can be slow. Mopp code \nis a platform independent byte code. It can be preprocessed \nand saved on PC and loaded on the required platform at runtime. \n");

    hkpMoppCompiler compiler(HK_MOPP_MESH_TYPE_DEFAULT);

    {
        hkpMoppCostFunction::hkpMoppSplitCostParams costParams(HK_MOPP_MESH_TYPE_DEFAULT);
        costParams.m_weightPrimitiveSplits = 1.0f;
        if (moppInput.m_useShapeKeys == false || moppInput.m_enableChunkSubdivision)
        {
            costParams.m_weightPrimitiveIdSpread = 0.0f;
        }
        compiler.setCostParams(costParams);
    }

    bool useInterleaved = moppInput.m_enableInterleavedBuilding;
    if (moppInput.m_enableChunkSubdivision)
    {
        useInterleaved = false;
    }

    {
        hkpMoppAssembler::hkpMoppAssemblerParams assemblerParams;
        assemblerParams.m_relativeFitToleranceOfInternalNodes = moppInput.getRelativeFitToleranceOfInternalNodes();
        assemblerParams.m_absoluteFitToleranceOfInternalNodes = moppInput.getAbsoluteFitToleranceOfInternalNodes();
        assemblerParams.m_absoluteFitToleranceOfTriangles = moppInput.getAbsoluteFitToleranceOfTriangles();
        assemblerParams.m_absoluteFitToleranceOfAxisAlignedTriangles = moppInput.getAbsoluteFitToleranceOfAxisAlignedTriangles();
        assemblerParams.m_interleavedBuilding = useInterleaved;
        compiler.setAssemblerParams(assemblerParams);
    }

    {
        hkpMoppSplitter::hkpMoppSplitParams splitParams(HK_MOPP_MESH_TYPE_DEFAULT);
        if (moppInput.m_enablePrimitiveSplitting)
        {
            splitParams.m_maxLeafPrimitives = 50;
        }
        else
        {
            splitParams.m_extraPrimitives = 0;
            splitParams.m_maxLeafPrimitives = 0;
        }
        splitParams.m_maxDepth = 5;
        splitParams.m_interleavedBuilding = useInterleaved;
        compiler.setSplitParams(splitParams);
    }

    int bufferSize = compiler.calculateRequiredBufferSize(&mediator);
    char * buffer = hkMemTempBlockAlloc<char>(bufferSize);

    hkpMoppCompilerChunkInfo chunkInfo(HK_MOPP_CHUNK_SIZE);
    if (moppInput.m_enableChunkSubdivision)
    {
        compiler.m_chunkInfo = &chunkInfo;
    }

    hkBool origEnabled = hkSingleton<hkError>::getInstance().isEnabled(0x7dd65995);
    hkSingleton<hkError>::getInstance().setEnabled(0x7dd65995, false);
    hkpMoppCode * code = compiler.compile(&mediator, buffer, bufferSize);
    hkSingleton<hkError>::getInstance().setEnabled(0x7dd65995, origEnabled);

    if (reindexInfo != HK_NULL)
    {
        reindexInfo->insertAt(0, chunkInfo.m_reindexedTerminals.begin(), chunkInfo.m_reindexedTerminals.getSize());
    }

    hkMemTempBlockFree(buffer, bufferSize);

    return code;
}

hkpMoppAssembler::hkpMoppAssemblerParams::hkpMoppAssemblerParams()
    : m_relativeFitToleranceOfInternalNodes(0.5f)
    , m_absoluteFitToleranceOfInternalNodes(0.2f)
    , m_absoluteFitToleranceOfTriangles(1.0f)
    , m_maxBitOffset(5)
{
    m_absoluteFitToleranceOfAxisAlignedTriangles.set(0.2f, 0.2f, 0.05f, 0.0f);
    m_interleavedBuilding = true;
}

hkpMoppCompilerChunkInfo::hkpMoppCompilerChunkInfo(int maxChunkSize)
    : m_maxChunkSize(maxChunkSize)
{
    m_interleaved = 0;
    m_numPrimitivesInChunk = 20;
}

hkpMoppCompilerChunkInfo::~hkpMoppCompilerChunkInfo()
{
}
