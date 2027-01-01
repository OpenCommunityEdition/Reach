#define HK_LIBRARY_BUILD

#include "havok/hkvisualize/hkObjectSerialize.h"
#include "havok/hkbase/hkArrayStreamWriter.h"
#include "havok/hkbase/hkOArchive.h"
#include "havok/hkserialize/hkPlatformObjectWriter.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Serialize\\hkObjectSerialize.cpp"

unsigned __int64 hkObjectSerialize::readObject(hkStreamReader * reader, void * & data, unsigned int & dataSize,
    hkArray<GlobalFixup> & globalFixups, unsigned __int64 & classID)
{
    unsigned __int64 dataID;
    reader->read(&dataID, sizeof(dataID));
    if (!reader->isOk())
        return 0;
    reader->read(&classID, sizeof(classID));
    if (!reader->isOk())
        return 0;

    hkArray<LocalFixup> localFixups;
    unsigned int numLocal;
    reader->read(&numLocal, sizeof(numLocal));
    if (!reader->isOk())
        return 0;
    localFixups.setSize(numLocal);
    for (unsigned int i = 0; i < numLocal; ++i)
    {
        LocalFixup & fixup = localFixups[i];
        reader->read(&fixup.m_fromOffset, sizeof(fixup.m_fromOffset));
        reader->read(&fixup.m_toOffset, sizeof(fixup.m_toOffset));
        if (!reader->isOk())
            return 0;
    }

    unsigned int numGlobal;
    reader->read(&numGlobal, sizeof(numGlobal));
    if (!reader->isOk())
        return 0;
    globalFixups.setSize(numGlobal);
    for (unsigned int i = 0; i < numGlobal; ++i)
    {
        GlobalFixup & fixup = globalFixups[i];
        reader->read(&fixup.m_fromOffset, sizeof(fixup.m_fromOffset));
        reader->read(&fixup.m_toID, sizeof(fixup.m_toID));
        reader->read(&fixup.m_toClassID, sizeof(fixup.m_toClassID));
        if (!reader->isOk())
            return 0;
    }

    reader->read(&dataSize, sizeof(dataSize));
    if (!reader->isOk())
        return 0;
    char * dataPtr = hkAllocate<char>(dataSize, 53);
    reader->read(dataPtr, dataSize);
    if (!reader->isOk())
    {
        hkDeallocate(dataPtr);
        return 0;
    }
    for (unsigned int i = 0; i < numLocal; ++i)
    {
        int offset = localFixups[i].m_fromOffset;
        if (offset < 0)
            continue;
        int destination = localFixups[i].m_toOffset;
        *reinterpret_cast<char **>(dataPtr + offset) = dataPtr + destination;
    }
    data = dataPtr;
    return dataID;
}

int _writeData(hkStreamWriter * writer, unsigned __int64 dataID, unsigned __int64 classID,
    void * data, unsigned int dataSize, hkRelocationInfo const & relocations, hkBool byteSwap)
{
#line 100
    HK_ASSERT2(0x6ce419a2, dataID && data && (dataSize > 0), "Invalid data packet to write (has no size)");
    hkOArchive stream(writer, byteSwap);
    int numBytes = 0;
    stream.write64u(dataID);
    if (!writer->isOk())
        return -1;
    numBytes += sizeof(dataID);
    stream.write64u(classID);
    if (!writer->isOk())
        return -1;
    numBytes += sizeof(classID);

    unsigned int localCount = relocations.m_local.getSize();
    stream.write32u(localCount);
    numBytes += sizeof(localCount);
    for (unsigned int i = 0; i < localCount; ++i)
    {
        stream.write32(relocations.m_local[i].m_fromOffset);
        stream.write32(relocations.m_local[i].m_toOffset);
        if (!writer->isOk())
            return -1;
        numBytes += 2 * sizeof(int);
    }

    unsigned int globalCount = relocations.m_global.getSize();
    stream.write32u(globalCount);
    numBytes += sizeof(globalCount);
    for (unsigned int i = 0; i < globalCount; ++i)
    {
        stream.write32(relocations.m_global[i].m_fromOffset);
        stream.write64u(reinterpret_cast<hkUlong>(relocations.m_global[i].m_toAddress));
        stream.write64u(reinterpret_cast<hkUlong>(relocations.m_global[i].m_toClass));
        if (!writer->isOk())
            return -1;
        numBytes += sizeof(int) + 2 * sizeof(unsigned __int64);
    }

    stream.write32u(dataSize);
    if (!writer->isOk())
        return -1;
    numBytes += sizeof(dataSize);
    writer->write(data, dataSize);
    if (!writer->isOk())
        return -1;
    numBytes += dataSize;
    return numBytes;
}

int hkObjectSerialize::writeObject(hkStreamWriter * writer, hkStructureLayout const & layout, unsigned __int64 dataID,
    void const * data, hkClass const & klass, hkArray<GlobalFixup> & globalFixups)
{
    hkPlatformObjectWriter pw(layout);
    hkArray<char> dataBuffer;
    hkArrayStreamWriter stream(&dataBuffer, hkArrayStreamWriter::ARRAY_INPLACE);
    hkRelocationInfo relocations;
    pw.writeObject(&stream, data, klass, relocations);

    globalFixups.reserve(globalFixups.getSize() + relocations.m_global.getSize());
    for (int i = 0; i < relocations.m_global.getSize(); ++i)
    {
        GlobalFixup & fixup = globalFixups.expandOne();
        fixup.m_fromOffset = relocations.m_global[i].m_fromOffset;
        fixup.m_toID = reinterpret_cast<hkUlong>(relocations.m_global[i].m_toAddress);
        fixup.m_toClassID = reinterpret_cast<hkUlong>(relocations.m_global[i].m_toClass);
    }

    return _writeData(writer, dataID, reinterpret_cast<hkUlong>(&klass), dataBuffer.begin(), dataBuffer.getSize(),
        relocations, layout.getRules().m_littleEndian != hkStructureLayout::HostLayoutRules.m_littleEndian);
}
