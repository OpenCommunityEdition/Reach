#pragma once
#ifndef __HKPMOPPCOMPILER_H__
#define __HKPMOPPCOMPILER_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpinternal/hkpMoppCostFunction.h"
#include "havok/hkpinternal/hkpMoppDefaultAssembler.h"
#include "havok/hkpinternal/hkpMoppSplitter.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMoppCodeReindexedTerminal;

struct hkpMoppCompilerChunkInfo
{
    struct Chunk
    {
        hkpMoppCodeGenerator * m_codeGenerator;
        int m_chunkOffset;
    };

    hkpMoppCompilerChunkInfo(int maxChunkSize);
    ~hkpMoppCompilerChunkInfo();

    int m_maxChunkSize;
    hkArray<hkpMoppCodeReindexedTerminal> m_reindexedTerminals;
    hkArray<Chunk> m_chunks;
    unsigned int m_interleaved;
    int m_numPrimitivesInChunk;
};

class hkpMoppCompiler
{
public:
    hkpMoppCompiler(hkpMoppMeshType meshType = HK_MOPP_MESH_TYPE_DEFAULT);
    ~hkpMoppCompiler();

    void setSplitParams(hkpMoppSplitter::hkpMoppSplitParams const & params);
    void setCostParams(hkpMoppCostFunction::hkpMoppSplitCostParams const & params);
    void setAssemblerParams(hkpMoppAssembler::hkpMoppAssemblerParams const & params);
    void enableInterleavedBuilding(bool enable);
    int calculateRequiredBufferSize(hkpMoppMediator * mediator);
    hkpMoppCode * compile(hkpMoppMediator * mediator, char * buffer = HK_NULL, int bufferSize = 0);

    hkpMoppTreeNode * m_root;
    hkpMoppCompilerChunkInfo * m_chunkInfo;
    hkpMoppSplitter::hkpMoppSplitParams m_splitParams;
    hkpMoppCostFunction::hkpMoppSplitCostParams m_costParams;
    hkpMoppAssembler::hkpMoppAssemblerParams m_assemblerParams;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPCOMPILER_H__

