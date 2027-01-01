/* ---------- headers */

#include "havok\hkbase\hkBufferedStreamReader.h"
#include "havok\hkbase\hkString.h"

/* ---------- constants */

#define HK_FILE ".\\System\\Io\\Reader\\Buffered\\hkBufferedStreamReader.cpp"
#define HK_NULL 0

static const int READ_BUFFER_BLOCK_SIZE = 512;

/* ---------- public code */

hkBufferedStreamReader::Buffer::Buffer(int cap) :
    data(hkAlignedAllocate<char>(64, cap, 27)),
    current(0),
    size(0),
    capacity(cap),
    mark(-1),
    markLimit(-1)
{
#line 24
    HK_ASSERT2(0x3a82bd7f, cap % READ_BUFFER_BLOCK_SIZE == 0, "block size needs to be a multiple of " << READ_BUFFER_BLOCK_SIZE);
}

hkBufferedStreamReader::Buffer::~Buffer()
{
    hkAlignedDeallocate(data);
}

hkBufferedStreamReader::hkBufferedStreamReader(hkStreamReader * stream, int capacity) :
    m_stream(stream),
    m_buf(capacity)
{
#line 37
    HK_ASSERT(0x3a82bd80, m_stream != HK_NULL);
    m_stream->addReference();
}

hkBufferedStreamReader::~hkBufferedStreamReader()
{
    m_stream->removeReference();
}

void hkBufferedStreamReader::prepareBufferForRefill()
{
    if (m_buf.mark < 0)
    {
        m_buf.current = 0;
        m_buf.size = 0;
    }
    else if (m_buf.current - m_buf.mark > m_buf.markLimit)
    {
        m_buf.current = 0;
        m_buf.size = 0;
        m_buf.mark = -1;
        m_buf.markLimit = -1;
    }
    else if (m_buf.mark > 0)
    {
        int bytesPreserved = m_buf.current - m_buf.mark;
        int partial = bytesPreserved % READ_BUFFER_BLOCK_SIZE;
        int newMark = partial ? READ_BUFFER_BLOCK_SIZE - partial : 0;
        hkString::memMove(m_buf.data + newMark, m_buf.data + m_buf.mark, bytesPreserved);
        m_buf.mark = newMark;
        int numBlocks = bytesPreserved / READ_BUFFER_BLOCK_SIZE + (partial != 0);
        m_buf.current = numBlocks * READ_BUFFER_BLOCK_SIZE;
        m_buf.size = m_buf.current;
    }
}

hkResult hkBufferedStreamReader::refillBuffer()
{
    if (m_stream->isOk() == false)
    {
        return HK_FAILURE;
    }
    prepareBufferForRefill();
    int space = m_buf.capacity - m_buf.size;
    int accumulated = 0;
    while (accumulated < space)
    {
        int count = m_stream->read(m_buf.data + m_buf.current, space);
        accumulated += count;
        m_buf.size += count;
        if (count != space)
        {
            return accumulated ? HK_SUCCESS : HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}

int hkBufferedStreamReader::read(void * buffer, int bytes)
{
    int left = bytes;
    int available = m_buf.size - m_buf.current;
    char * destination = static_cast<char *>(buffer);
    while (left > available)
    {
        hkString::memCpy(destination, m_buf.data + m_buf.current, available);
        destination += available;
        left -= available;
        m_buf.current += available;
        if (refillBuffer() != HK_SUCCESS)
        {
            return bytes - left;
        }
        available = m_buf.size - m_buf.current;
    }
    hkString::memCpy(destination, m_buf.data + m_buf.current, left);
    m_buf.current += left;
    return bytes;
}

int hkBufferedStreamReader::skip(int bytes)
{
    int remaining = bytes;
    int available = m_buf.size - m_buf.current;
    while (remaining > available)
    {
        remaining -= available;
        if (refillBuffer() != HK_SUCCESS)
        {
            return bytes - remaining;
        }
        available = m_buf.size - m_buf.current;
    }
    m_buf.current += remaining;
    return bytes;
}

hkBool hkBufferedStreamReader::isOk() const
{
    return m_buf.current != m_buf.size || m_stream->isOk();
}

hkBool hkBufferedStreamReader::markSupported() const
{
    return m_buf.capacity != 0;
}

hkResult hkBufferedStreamReader::setMark(int markLimit)
{
#line 172
    HK_ASSERT2(0x6e85f2fe, markLimit <= m_buf.capacity, "setMark() was called with an limit greater than the buffer size.");
    m_buf.mark = m_buf.current;
    m_buf.markLimit = markLimit;
    return markLimit <= m_buf.capacity ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkBufferedStreamReader::rewindToMark()
{
    if (m_buf.mark >= 0)
    {
        m_buf.current = m_buf.mark;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkBool hkBufferedStreamReader::seekTellSupported() const
{
    return m_stream->seekTellSupported();
}

hkResult hkBufferedStreamReader::seek(int offset, SeekWhence whence)
{
    m_buf.mark = -1;
    m_buf.markLimit = -1;
    m_buf.current = 0;
    m_buf.size = 0;
    return m_stream->seek(offset, whence);
}

int hkBufferedStreamReader::tell() const
{
    int position = m_stream->tell();
    if (position >= 0)
    {
        int available = m_buf.size - m_buf.current;
        return position - available;
    }
    return -1;
}
