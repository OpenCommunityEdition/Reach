#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkBufferedStreamWriter.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStatisticsCollector.h"

#define __FILE_HAVOK__ ".\\System\\Io\\Writer\\Buffered\\hkBufferedStreamWriter.cpp"

enum { WRITE_BUFFER_BLOCK_SIZE = 512 };

hkClass const hkBufferedStreamWriterClass(
    "hkBufferedStreamWriter", HK_NULL, sizeof(hkBufferedStreamWriter),
    HK_NULL, 0, HK_NULL, 0, HK_NULL, 0, HK_NULL, HK_NULL, 0, 0);

hkBufferedStreamWriter::hkBufferedStreamWriter(hkStreamWriter * stream, int bufSize)
    : m_stream(stream), m_ownsBuffer(true)
{
    if (m_stream)
        m_stream->addReference();
#line 36
    HK_ASSERT2(0x68c094d2, bufSize % WRITE_BUFFER_BLOCK_SIZE == 0, "block size needs to be a multiple of " << WRITE_BUFFER_BLOCK_SIZE);
    m_buffer = hkAlignedAllocate<char>(64, bufSize, 27);
    m_position = 0;
    m_size = bufSize;
}

hkBufferedStreamWriter::hkBufferedStreamWriter(void * buffer, int size, hkBool string)
    : m_stream(HK_NULL), m_buffer(static_cast<char *>(buffer)), m_position(0),
      m_size(string ? size - 1 : size), m_ownsBuffer(false)
{
    if (string)
        hkString::memSet(buffer, 0, size);
}

hkBufferedStreamWriter::~hkBufferedStreamWriter()
{
    flush();
    if (m_stream)
        m_stream->removeReference();
    if (m_ownsBuffer)
        hkAlignedDeallocate(m_buffer);
}

int hkBufferedStreamWriter::flushBuffer()
{
    if (m_stream)
    {
        int size = m_position;
        int bytesWritten = 0;
        while (bytesWritten < size)
        {
            int count = m_stream->write(m_buffer + bytesWritten, size - bytesWritten);
            bytesWritten += count;
            if (!count)
                return bytesWritten;
        }
        m_position = 0;
        return bytesWritten;
    }
    else
    {
        return 0;
    }
}

int hkBufferedStreamWriter::write(void const * buffer, int bytes)
{
    int remaining = bytes;
    int available = m_size - m_position;
    char const * data = static_cast<char const *>(buffer);
    while (remaining > available)
    {
        hkString::memCpy(m_buffer + m_position, data, available);
        data += available;
        m_position += available;
        remaining -= available;
        int size = m_position;
        if (flushBuffer() != size)
            return bytes - remaining;
        available = m_size - m_position;
    }
    hkString::memCpy(m_buffer + m_position, data, remaining);
    m_position += remaining;
    return bytes;
}

void hkBufferedStreamWriter::flush()
{
    flushBuffer();
    if (m_stream)
        m_stream->flush();
}

hkBool hkBufferedStreamWriter::isOk() const
{
    return m_stream ? m_stream->isOk() : hkBool(m_position != m_size);
}

hkBool hkBufferedStreamWriter::seekTellSupported() const
{
    return m_stream ? m_stream->seekTellSupported() : hkBool(true);
}

hkResult hkBufferedStreamWriter::seek(int offset, SeekWhence whence)
{
    if (m_stream)
    {
        flushBuffer();
        return m_stream->seek(offset, whence);
    }
    else
    {
        int pos = -1;
        switch (whence)
        {
        case STREAM_SET:
            pos = offset;
            break;
        case STREAM_CUR:
            pos = m_position + offset;
            break;
        case STREAM_END:
            pos = m_position - offset;
            break;
        }
        hkResult result = HK_SUCCESS;
        if (pos < 0)
        {
            pos = 0;
            result = HK_FAILURE;
        }
        else if (pos > m_size)
        {
            pos = m_size;
            result = HK_FAILURE;
        }
        m_position = pos;
        return result;
    }
}

int hkBufferedStreamWriter::tell() const
{
    int position = m_stream ? m_stream->tell() : 0;
    if (position >= 0)
        return position + m_position;
    return -1;
}

void hkBufferedStreamWriter::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addChunk(hkStatisticsCollector::MEMORY_NORMAL, "Buffer", m_buffer, m_size, 0);
    collector->addReferencedObject("stream", m_stream, 0);
}

hkClass const * hkBufferedStreamWriter::getClassType() const
{
    return &hkBufferedStreamWriterClass;
}
