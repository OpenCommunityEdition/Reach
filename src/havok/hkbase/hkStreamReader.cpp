#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkStreamReader.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\System\\Io\\Reader\\hkStreamReader.cpp"

int hkStreamReader::skip(int bytes)
{
    int remaining = bytes;
    while (remaining)
    {
        char buffer[512];
        int bytesRead = read(buffer, remaining > 512 ? 512 : remaining);
        if (!bytesRead)
            break;
        remaining -= bytesRead;
    }
    return bytes - remaining;
}

int hkStreamReader::readChar()
{
    char c;
    return read(&c, 1) ? c : -1;
}

hkBool hkStreamReader::markSupported() const
{
    return false;
}

hkResult hkStreamReader::setMark(int markLimit)
{
#line 41
    HK_ASSERT(0x37068014, 0);
    return HK_FAILURE;
}

hkResult hkStreamReader::rewindToMark()
{
#line 47
    HK_ASSERT(0x61d14f0a, 0);
    return HK_FAILURE;
}

hkBool hkStreamReader::seekTellSupported() const
{
    return false;
}

hkResult hkStreamReader::seek(int offset, SeekWhence whence)
{
#line 58
    HK_ASSERT(0x7a359c55, 0);
    return HK_FAILURE;
}

int hkStreamReader::tell() const
{
#line 64
    HK_ASSERT(0x612f894c, 0);
    return -1;
}
