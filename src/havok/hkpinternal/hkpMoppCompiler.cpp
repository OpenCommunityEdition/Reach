/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkString.h"

#include "havok/hkpinternal/hkpMoppCodeGenerator.h"
#include "havok/hkpinternal/hkpMoppCompiler.h"
#include "havok/hkpinternal/hkpMoppDefaultSplitter.h"
#include "havok/hkpinternal/hkpMoppShapeMediator.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Builder\\Compiler\\hkpMoppCompiler.cpp"
static const int HK_MEMORY_CLASS_MOPP = 41;
static const int HK_MOPP_JUMP_CHUNK32 = 0x70;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpMoppCompiler::hkpMoppCompiler(hkpMoppMeshType meshType)
    : m_splitParams(meshType)
    , m_costParams(meshType)
    , m_assemblerParams()
{
    m_chunkInfo = HK_NULL;
}

hkpMoppCompiler::~hkpMoppCompiler()
{
}

void hkpMoppCompiler::setSplitParams(hkpMoppSplitter::hkpMoppSplitParams const & params)
{
    m_splitParams = params;
}

void hkpMoppCompiler::setCostParams(hkpMoppCostFunction::hkpMoppSplitCostParams const & params)
{
    m_costParams = params;
}

void hkpMoppCompiler::setAssemblerParams(hkpMoppAssembler::hkpMoppAssemblerParams const & params)
{
    m_assemblerParams = params;
}

void hkpMoppCompiler::enableInterleavedBuilding(bool enable)
{
    m_splitParams.m_interleavedBuilding = enable;
    m_assemblerParams.m_interleavedBuilding = enable;
}

int readChunkIdFromCode(hkUint8 const * PC)
{
#line 86
    HK_ASSERT(0x4b3d01b7, PC[0] == HK_MOPP_JUMP_CHUNK32);
    int id = (PC[1] << 24) + (PC[2] << 16) + (PC[3] << 8) + PC[4];
    return id;
}

void writeChunkOffsetIntoCode(hkUint8 * PC, unsigned int offset)
{
#line 93
    HK_ASSERT(0x37fc1fb1, PC[0] == HK_MOPP_JUMP_CHUNK32);
    PC[1] = static_cast<hkUint8>((offset & 0xff000000u) >> 24);
    PC[2] = static_cast<hkUint8>((offset & 0x00ff0000u) >> 16);
    PC[3] = static_cast<hkUint8>((offset & 0x0000ff00u) >> 8);
    PC[4] = static_cast<hkUint8>(offset & 0x000000ffu);
}

int hkpMoppCompiler::calculateRequiredBufferSize(hkpMoppMediator * mediator)
{
    int primitiveCount = m_splitParams.m_extraPrimitives + mediator->getNumPrimitives();
    const int primMemSize = sizeof(hkpMoppCompilerPrimitive);
    const int nodeMemSize = 124 + 100;
    int nodeCount;
    if (m_splitParams.m_interleavedBuilding)
    {
        nodeCount = 4096;
    }
    else
    {
        nodeCount = primitiveCount;
    }
    return primitiveCount * primMemSize + nodeCount * nodeMemSize;
}

hkpMoppCode * hkpMoppCompiler::compile(hkpMoppMediator * mediator, char * buffer, int bufferSize)
{
    int maxPrimitives = m_splitParams.m_extraPrimitives + mediator->getNumPrimitives();
    const int primSize = 12;
    int codeSize = maxPrimitives * primSize;

    hkpMoppCodeGenerator theCodeGen(codeSize);
    hkpMoppCostFunction costFunction(m_costParams);
    hkpMoppDefaultAssembler assemblerImpl(m_assemblerParams, &theCodeGen, mediator);
    hkpMoppAssembler * assembler = &assemblerImpl;
    assemblerImpl.m_chunkInfo = m_chunkInfo;

    mediator->setSplittingPlaneDirections(
        assembler->getSplittingPlaneDirections(),
        assembler->getNumSplittingPlaneDirections());

    int memSize = calculateRequiredBufferSize(mediator);
    char * memory;
    if (buffer != HK_NULL && bufferSize >= memSize)
    {
        memory = buffer;
    }
    else
    {
        memory = hkAllocate<char>(memSize, HK_MEMORY_CLASS_MOPP);
    }

    int numMaxNodes;
    hkpMoppSplitter::hkpMoppScratchArea scratchSpace;
    scratchSpace.m_primitives = reinterpret_cast<hkpMoppCompilerPrimitive *>(memory);
    scratchSpace.m_internalNodes = reinterpret_cast<hkpMoppTreeInternalNode *>(scratchSpace.m_primitives + maxPrimitives);
    if (m_splitParams.m_interleavedBuilding)
    {
        numMaxNodes = 4096;
    }
    else
    {
        numMaxNodes = maxPrimitives;
    }
    scratchSpace.m_terminals = reinterpret_cast<hkpMoppTreeTerminal *>(
        reinterpret_cast<char *>(scratchSpace.m_internalNodes) + numMaxNodes * 124);

    mediator->getPrimitives(scratchSpace.m_primitives);

    hkpMoppTreeNode * rootNode;
    {
        hkpMoppDefaultSplitter splitter;
        rootNode = splitter.buildTree(mediator, &costFunction, assembler, m_splitParams, scratchSpace);
    }

    if (memory != buffer)
    {
        hkDeallocate(memory);
    }

    m_root = rootNode;
    hkpMoppCode * outCode = HK_NULL;
    if (m_chunkInfo == HK_NULL)
    {
        outCode = theCodeGen.compileCode();
    }
    else
    {
        hkArray<int> chunkOffsets;
        chunkOffsets.setSize(m_chunkInfo->m_chunks.getSize() + 1);
        chunkOffsets[0] = 0;

        for (int i = 0; i < m_chunkInfo->m_chunks.getSize(); i++)
        {
            int codeSize = m_chunkInfo->m_chunks[i].m_codeGenerator->getPos();
            int chunkStride = m_chunkInfo->m_interleaved ? m_chunkInfo->m_maxChunkSize : ((codeSize + 15) & ~15);
            chunkOffsets[i + 1] = chunkOffsets[i] + chunkStride;
        }

        for (int i = 0; i < m_chunkInfo->m_chunks.getSize(); i++)
        {
            hkpMoppCompilerChunkInfo::Chunk & curChunk = m_chunkInfo->m_chunks[i];
            hkArray<hkpMoppCodeGenerator::JumpCommandInfo> & jumpArray = m_chunkInfo->m_chunks[i].m_codeGenerator->m_jumpCommands;
            for (int jumpId = 0; jumpId < jumpArray.getSize(); jumpId++)
            {
                hkUint8 * jumpCommand = curChunk.m_codeGenerator->m_code + curChunk.m_codeGenerator->getSize() - jumpArray[jumpId].m_position;
                int chunkIdToJump = readChunkIdFromCode(jumpCommand);
#line 202
                if (!(chunkIdToJump == jumpArray[jumpId].m_target))
                {
                    char buf[512];
                    hkErrStream ostr(buf, sizeof(buf));
                    ostr << "chunkIdToJump == jumps[jumpId].m_chunkId" << "\n";
                    ostr << "Mismatched chunk indices!";
                    if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x795fdb22, buf, __FILE_HAVOK__, 202))
                    {
                        __debugbreak();
                    }
                }
                writeChunkOffsetIntoCode(jumpCommand, static_cast<unsigned int>(chunkOffsets[chunkIdToJump]));
            }
        }

        int finalSize = chunkOffsets[chunkOffsets.getSize() - 1];
        outCode = new hkpMoppCode();
        outCode->m_data.reserveExactly(finalSize);
        outCode->m_data.setSize(finalSize, 0xcd);

        for (int i = 0; i < m_chunkInfo->m_chunks.getSize(); i++)
        {
            hkUint8 * dest = outCode->m_data.begin() + chunkOffsets[i];
            hkpMoppCode * compiledChunkCode = m_chunkInfo->m_chunks[i].m_codeGenerator->compileCode();
#line 222
            HK_ASSERT2(0x54e345e4, compiledChunkCode->getCodeSize() <= m_chunkInfo->m_maxChunkSize, "Chunk exceeds max chunk size");
            hkString::memCpy(dest, compiledChunkCode->m_data.begin(), compiledChunkCode->getCodeSize());
            delete compiledChunkCode;
            m_chunkInfo->m_chunks[i].m_codeGenerator->removeReference();
        }
    }

    assembler->getScaleInfo(rootNode, &outCode->m_info);
    return outCode;
}
