#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkIArchive.h"
#include "havok/hkbase/hkFileSystem.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryStreamReader.h"

#define __FILE_HAVOK__ ".\\System\\Io\\IArchive\\hkIArchive.cpp"

hkIArchive::hkIArchive(hkStreamReader * stream, hkBool byteSwap)
    : m_stream(stream), m_byteSwap(byteSwap)
{
    m_stream->addReference();
}

hkIArchive::hkIArchive(char const * name, hkBool byteSwap)
    : m_byteSwap(byteSwap)
{
    m_stream = hkFileSystem::getInstance().openReader(name);
}

hkIArchive::hkIArchive(void const * memory, int size, hkBool byteSwap)
    : m_byteSwap(byteSwap)
{
    m_stream = new hkMemoryStreamReader(memory, size, hkMemoryStreamReader::MEMORY_INPLACE);
}

hkIArchive::~hkIArchive()
{
    if (m_stream)
        m_stream->removeReference();
}

void byteswap(char & a, char & b)
{
    char temp = a;
    a = b;
    b = temp;
}

void hkIArchive::readArrayGeneric(void * buffer, int elemSize, int count)
{
    m_stream->read(buffer, elemSize * count);
    if (m_byteSwap)
    {
        char * p = static_cast<char *>(buffer);
        switch (elemSize)
        {
        case 1:
            break;
        case 2:
            for (int i = 0; i < count; ++i)
            {
                byteswap(p[0], p[1]);
                p += 2;
            }
            break;
        case 4:
            for (int i = 0; i < count; ++i)
            {
                byteswap(p[0], p[3]);
                byteswap(p[1], p[2]);
                p += 4;
            }
            break;
        case 8:
            for (int i = 0; i < count; ++i)
            {
                byteswap(p[0], p[7]);
                byteswap(p[1], p[6]);
                byteswap(p[2], p[5]);
                byteswap(p[3], p[4]);
                p += 8;
            }
            break;
        default:
#line 94
            HK_ASSERT2(0x3d71710d, 0, "elemsize " << elemSize << " not handled.\nelemsize must be a power of two and no greater than 8 (64 bits)");
        }
    }
}

int hkIArchive::readRaw(void * buffer, int size)
{
    return m_stream->read(buffer, size);
}

hkBool hkIArchive::isOk() const
{
    return m_stream->isOk();
}

hkStreamReader * hkIArchive::getStreamReader()
{
    return m_stream;
}

void hkIArchive::setStreamReader(hkStreamReader * stream)
{
    stream->addReference();
    m_stream->removeReference();
    m_stream = stream;
}

void hkIArchive::operator delete(void * pointer)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(pointer);
    hkMemoryRouter::getInstance().heap().blockFree(pointer, object->m_memSizeAndFlags);
}
