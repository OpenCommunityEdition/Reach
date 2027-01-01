/* ---------- headers */

#include "havok\hkbase\hkStreamWriter.h"

/* ---------- constants */

#define HK_FILE ".\\System\\Io\\Writer\\hkStreamWriter.cpp"

/* ---------- public code */

hkBool hkStreamWriter::seekTellSupported() const
{
    return false;
}

hkResult hkStreamWriter::seek(int offset, SeekWhence whence)
{
    HK_ASSERT(0x2f2d9d5c, 0);
    return HK_FAILURE;
}

int hkStreamWriter::tell() const
{
    HK_ASSERT(0x3e6eb54c, 0);
    return -1;
}
