#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkOffsetOnlyStreamWriter.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\System\\Io\\Writer\\OffsetOnly\\hkOffsetOnlyStreamWriter.cpp"

hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter()
    : m_offset(0), m_end(0)
{
}

hkBool hkOffsetOnlyStreamWriter::isOk() const
{
    return true;
}

int hkOffsetOnlyStreamWriter::write(void const * buffer, int bytes)
{
    m_offset += bytes;
    m_end = m_offset > m_end ? m_offset : m_end;
    return bytes;
}

hkBool hkOffsetOnlyStreamWriter::seekTellSupported() const
{
    return true;
}

hkResult hkOffsetOnlyStreamWriter::seek(int offset, SeekWhence whence)
{
    switch (whence)
    {
    case STREAM_SET:
        m_offset = offset;
        break;
    case STREAM_CUR:
        m_offset += offset;
        break;
    case STREAM_END:
        m_offset = m_end - offset;
        break;
    default:
#line 48
        HK_ASSERT2(0x783b0cbf, 0, "Unknown seek type given to fake stream writer.");
    }
    m_end = m_offset > m_end ? m_offset : m_end;
    HK_ASSERT2(0x50df405e, m_offset >= 0, "Underflow in seek() on fake stream writer.");
    return HK_SUCCESS;
}

int hkOffsetOnlyStreamWriter::tell() const
{
    return m_offset;
}
