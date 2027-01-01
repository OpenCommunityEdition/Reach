#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkStdioStreamReader.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\System\\Io\\Reader\\Stdio\\hkStdioStreamReader.cpp"

hkStdioStreamReader::hkStdioStreamReader(char const * name)
    : m_isOk(true)
{
    m_handle = fopen(name, "rb");
    m_isOk = m_handle != HK_NULL;
}

hkStdioStreamReader::~hkStdioStreamReader()
{
    if (m_handle)
        fclose(m_handle);
}

int hkStdioStreamReader::read(void * buffer, int bytes)
{
#line 38
    HK_ASSERT2(0x6400412c, m_handle != HK_NULL, "Read from closed file");
    int numRead = fread(buffer, 1, bytes, m_handle);
    if (numRead <= 0)
        m_isOk = false;
    return numRead;
}

hkBool hkStdioStreamReader::isOk() const
{
    return m_isOk;
}

hkBool hkStdioStreamReader::markSupported() const
{
    return true;
}

hkBool hkStdioStreamReader::seekTellSupported() const
{
    return true;
}

hkResult hkStdioStreamReader::seek(int offset, SeekWhence whence)
{
    return fseek(m_handle, offset, whence) == 0 ? HK_SUCCESS : HK_FAILURE;
}

int hkStdioStreamReader::tell() const
{
    return ftell(m_handle);
}

hkSeekableStreamReader::hkSeekableStreamReader()
    : m_mark(-1)
{
}

hkBool hkSeekableStreamReader::markSupported() const
{
    return true;
}

hkResult hkSeekableStreamReader::setMark(int markLimit)
{
    m_mark = tell();
    return m_mark == -1 ? HK_FAILURE : HK_SUCCESS;
}

hkResult hkSeekableStreamReader::rewindToMark()
{
    return seek(m_mark, STREAM_SET);
}

hkBool hkSeekableStreamReader::seekTellSupported() const
{
    return true;
}
