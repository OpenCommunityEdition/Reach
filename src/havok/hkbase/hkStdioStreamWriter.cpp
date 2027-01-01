#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkStdioStreamWriter.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\System\\Io\\Writer\\Stdio\\hkStdioStreamWriter.cpp"

hkStdioStreamWriter::hkStdioStreamWriter(hkFileSystem::StdStream stream)
    : m_closeOnDelete(false)
{
    m_handle = stream == hkFileSystem::STD_ERROR ? stderr : stdout;
}

hkStdioStreamWriter::hkStdioStreamWriter(char const * name)
    : m_handle(HK_NULL), m_closeOnDelete(true)
{
    if (name)
        open(name, "wb");
}

void hkStdioStreamWriter::open(char const * nameIn, char const * mode)
{
#line 31
    HK_ASSERT(0x95867432, nameIn != HK_NULL);
    m_handle = fopen(nameIn, mode);
}

void hkStdioStreamWriter::close()
{
    if (m_handle && m_closeOnDelete)
        fclose(m_handle);
    m_handle = HK_NULL;
}

hkStdioStreamWriter::~hkStdioStreamWriter()
{
    close();
}

int hkStdioStreamWriter::write(void const * buffer, int bytes)
{
    if (m_handle)
    {
        int numWritten = fwrite(buffer, 1, bytes, m_handle);
        if (numWritten <= 0)
            close();
        return numWritten;
    }
    return 0;
}

void hkStdioStreamWriter::flush()
{
    if (m_handle)
        fflush(m_handle);
}

hkBool hkStdioStreamWriter::isOk() const
{
    return m_handle != HK_NULL;
}

hkBool hkStdioStreamWriter::markSupported() const
{
    return true;
}

hkBool hkStdioStreamWriter::seekTellSupported() const
{
    return true;
}

hkResult hkStdioStreamWriter::seek(int offset, SeekWhence whence)
{
    return fseek(m_handle, offset, whence) == 0 ? HK_SUCCESS : HK_FAILURE;
}

int hkStdioStreamWriter::tell() const
{
    return ftell(m_handle);
}
