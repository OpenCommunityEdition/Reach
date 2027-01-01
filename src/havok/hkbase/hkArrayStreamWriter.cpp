#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkbase/hkArrayStreamWriter.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkString.h"

#define __FILE_HAVOK__ ".\\System\\Io\\Writer\\Array\\hkArrayStreamWriter.cpp"

hkClass const hkArrayStreamWriterClass(
    "hkArrayStreamWriter", HK_NULL, sizeof(hkArrayStreamWriter),
    HK_NULL, 0, HK_NULL, 0, HK_NULL, 0, HK_NULL, HK_NULL, 0, 0);

hkMemoryTrack::hkMemoryTrack(int sectorSize)
{
    m_numBytesLastSector = sectorSize;
    m_sectorSize = sectorSize;
}

hkMemoryTrack::~hkMemoryTrack()
{
    clear();
}

void hkMemoryTrack::clear()
{
    for (int i = 0; i < m_sectors.getSize(); ++i)
        hkDeallocateChunk(m_sectors[i], m_sectorSize, 1);
    m_sectors.clearAndDeallocate();
    m_numBytesLastSector = m_sectorSize;
}

void hkMemoryTrack::write(void const * data, int bytes)
{
    int sector = m_sectors.getSize() - 1;
    while (bytes > 0)
    {
        int available = m_sectorSize - m_numBytesLastSector;
        if (available == 0)
        {
            m_sectors.pushBack(hkAllocateChunk<hkUint8>(m_sectorSize, 1));
            m_numBytesLastSector = 0;
            ++sector;
            available = m_sectorSize;
        }
        hkUint8 * dst = m_sectors[sector] + m_numBytesLastSector;
        if (bytes <= available)
        {
            hkString::memCpy(dst, data, bytes);
            m_numBytesLastSector += bytes;
            bytes = 0;
            break;
        }
        hkString::memCpy(dst, data, available);
        data = hkAddByteOffsetConst(data, available);
        bytes -= available;
        m_numBytesLastSector = m_sectorSize;
    }
}

void hkMemoryTrack::appendByMove(hkMemoryTrack * other)
{
    int numSectors = other->m_sectors.getSize();
    for (int i = 0; i < numSectors - 1; ++i)
    {
        hkUint8 * sector = other->m_sectors[i];
        write(sector, other->m_sectorSize);
        hkDeallocateChunk(sector, other->m_sectorSize, 1);
    }
    if (numSectors)
    {
        hkUint8 * sector = other->m_sectors[numSectors - 1];
        write(sector, other->m_numBytesLastSector);
        hkDeallocateChunk(sector, other->m_sectorSize, 1);
    }
    other->m_sectors.clearAndDeallocate();
    other->clear();
}

void hkMemoryTrack::read(void * data, int numBytes, int offset) const
{
#line 96
    HK_ASSERT2(0xf023defd, offset + numBytes <= getSize(), "Cannot read data");
    int sector = offset / m_sectorSize;
    int sectorOffset = offset - sector * m_sectorSize;
    while (numBytes > 0)
    {
        int available = sector < m_sectors.getSize() - 1 ? m_sectorSize : m_numBytesLastSector;
        available -= sectorOffset;
        hkUint8 const * src = m_sectors[sector] + sectorOffset;
        if (numBytes <= available)
        {
            hkString::memCpy(data, src, numBytes);
            numBytes = 0;
            break;
        }
        hkString::memCpy(data, src, available);
        numBytes -= available;
        data = hkAddByteOffset(data, available);
        ++sector;
        sectorOffset = 0;
    }
}

void hkMemoryTrackStreamWriter::clear()
{
    m_track->clear();
}

int hkMemoryTrackStreamWriter::write(void const * data, int bytes)
{
    m_track->write(data, bytes);
    return bytes;
}

void hkArrayStreamWriter::clear()
{
    m_arr->clear();
    m_offset = 0;
    nullTerminate();
}

int hkArrayStreamWriter::write(void const * buffer, int bytes)
{
#line 149
    HK_ASSERT2(0x170ce358, m_offset <= m_arr->getSize(), "Array size has changed without a call to seek");
    int available = m_arr->getSize() - m_offset;
    if (bytes > available)
    {
        int newSize = bytes + m_arr->getSize() - available;
        m_arr->reserve(newSize + 1);
        m_arr->setSizeUnchecked(newSize);
        m_arr->begin()[newSize] = 0;
    }
    else if (m_arr->getCapacity() > m_arr->getSize())
    {
        m_arr->begin()[m_arr->getSize()] = 0;
    }
    char * dst = m_arr->begin() + m_offset;
    hkString::memCpy(dst, buffer, bytes);
    m_offset += bytes;
    return bytes;
}

hkMemoryTrackStreamReader::hkMemoryTrackStreamReader(hkMemoryTrack const * track, MemoryType type)
    : m_memoryType(type)
{
    m_track = track;
    m_position = 0;
}

hkMemoryTrackStreamReader::~hkMemoryTrackStreamReader()
{
    if (m_memoryType == MEMORY_TAKE)
        delete m_track;
}

int hkMemoryTrackStreamReader::read(void * buffer, int bytes)
{
    if (isOk())
    {
        int available = m_track->getSize() - m_position;
        int numRead = hkMath::min2(bytes, available);
        m_track->read(buffer, numRead, m_position);
        m_position += bytes;
        return numRead;
    }
    return 0;
}

hkResult hkArrayStreamWriter::seek(int offset, SeekWhence whence)
{
    int position = m_offset;
    switch (whence)
    {
    case STREAM_SET:
        position = offset;
        break;
    case STREAM_CUR:
        position = m_offset + offset;
        break;
    case STREAM_END:
        position = m_arr->getSize() - offset;
        break;
    default:
#line 214
        HK_ASSERT2(0x55f1b803, 0, "Bad 'whence' passed to seek()");
    }
    if (position >= 0)
    {
        if (position > m_arr->getSize())
        {
            m_arr->setSize(position + 1, '\0');
            m_arr->setSizeUnchecked(position);
        }
        m_offset = position;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

void hkArrayStreamWriter::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    if (m_arr)
        collector->addArray("array", *m_arr);
}

hkStreamReader::hkStreamReader()
{
}

void hkStreamReader::operator delete(void * pointer)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(pointer);
    hkMemoryRouter::getInstance().heap().blockFree(pointer, object->m_memSizeAndFlags);
}

int hkMemoryTrackStreamReader::skip(int bytes)
{
    m_position += bytes;
    return bytes;
}

hkBool hkMemoryTrackStreamReader::isOk() const
{
    return m_position <= m_track->getSize() ? true : false;
}

hkBool hkMemoryTrackStreamReader::markSupported() const
{
    return false;
}

hkResult hkMemoryTrackStreamReader::setMark(int markLimit)
{
    return HK_FAILURE;
}

hkResult hkMemoryTrackStreamReader::rewindToMark()
{
    return HK_FAILURE;
}

hkBool hkMemoryTrackStreamReader::seekTellSupported() const
{
    return false;
}

hkResult hkMemoryTrackStreamReader::seek(int offset, SeekWhence whence)
{
    return HK_FAILURE;
}

int hkMemoryTrackStreamReader::tell() const
{
    return m_position;
}
