/* ---------- headers */

#include "havok\hkbase\hkMemoryStreamReader.h"
#include "havok\hkbase\hkString.h"

/* ---------- public code */

hkMemoryStreamReader::hkMemoryStreamReader(void const * memory, int size, MemoryType memoryType) :
    m_position(0),
    m_size(size),
    m_mark(-1),
    m_memoryType(memoryType)
{
    if (m_memoryType == MEMORY_COPY)
    {
        m_buffer = hkAllocate<char>(size, 27);
        hkString::memCpy(m_buffer, memory, size);
    }
    else
    {
        m_buffer = static_cast<char *>(const_cast<void *>(memory));
    }
}

hkMemoryStreamReader::~hkMemoryStreamReader()
{
    if (m_memoryType == MEMORY_COPY || m_memoryType == MEMORY_TAKE)
    {
        hkDeallocate(m_buffer);
    }
}

int hkMemoryStreamReader::read(void * buffer, int bytes)
{
    if (isOk())
    {
        int available = m_size - m_position;
        int count = bytes < available ? bytes : available;
        hkString::memCpy(buffer, m_buffer + m_position, count);
        m_position += count;
        if (count == 0 && bytes != 0)
        {
            m_position = m_size + 1;
        }
        return count;
    }
    return 0;
}

int hkMemoryStreamReader::skip(int bytes)
{
    if (isOk())
    {
        int available = m_size - m_position;
        int count = bytes < available ? bytes : available;
        m_position += count;
        if (count == 0 && bytes != 0)
        {
            m_position = m_size + 1;
        }
        return count;
    }
    return 0;
}

hkBool hkMemoryStreamReader::isOk() const
{
    return m_position != m_size + 1;
}

hkBool hkMemoryStreamReader::markSupported() const
{
    return m_size != 0;
}

hkResult hkMemoryStreamReader::setMark(int markLimit)
{
    m_mark = m_position;
    return HK_SUCCESS;
}

hkResult hkMemoryStreamReader::rewindToMark()
{
    if (m_mark >= 0)
    {
        m_position = m_mark;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkBool hkMemoryStreamReader::seekTellSupported() const
{
    return true;
}

hkResult hkMemoryStreamReader::seek(int offset, SeekWhence whence)
{
    int newPos = -1;
    switch (whence)
    {
    case STREAM_SET:
        newPos = offset;
        break;
    case STREAM_CUR:
        newPos = m_position + offset;
        break;
    case STREAM_END:
        newPos = m_size - offset;
        break;
    }
    hkResult result = HK_SUCCESS;
    if (newPos < 0)
    {
        newPos = 0;
        result = HK_FAILURE;
    }
    else if (newPos > m_size)
    {
        newPos = m_size;
        result = HK_FAILURE;
    }
    m_position = newPos;
    return result;
}

int hkMemoryStreamReader::tell() const
{
    return m_position;
}
