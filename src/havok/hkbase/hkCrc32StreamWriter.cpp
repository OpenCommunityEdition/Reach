#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkCrc32StreamWriter.h"

unsigned int calcPermute(unsigned int value)
{
    for (int i = 0; i < 8; ++i)
    {
        if (value & 1)
            value = (value >> 1) ^ 0xedb88320;
        else
            value >>= 1;
    }
    return value;
}

hkCrc32StreamWriter::hkCrc32StreamWriter(unsigned int initial)
    : m_crc(initial ^ 0xffffffff)
{
}

hkBool hkCrc32StreamWriter::isOk() const
{
    return true;
}

int hkCrc32StreamWriter::write(void const * buffer, int bytes)
{
    hkUint8 const * data = static_cast<hkUint8 const *>(buffer);
    unsigned int crc = m_crc;
    for (int i = 0; i < bytes; ++i)
    {
        unsigned int permuted = calcPermute((crc ^ data[i]) & 0xff);
        crc = permuted ^ (crc >> 8);
    }
    m_crc = crc;
    return bytes;
}

unsigned int hkCrc32StreamWriter::getCrc32() const
{
    return m_crc ^ 0xffffffff;
}
