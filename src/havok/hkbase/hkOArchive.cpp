#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkOArchive.h"
#include "havok/hkbase/hkFileSystem.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkBufferedStreamWriter.h"
#include "havok/hkbase/hkArrayStreamWriter.h"

#define __FILE_HAVOK__ ".\\System\\Io\\OArchive\\hkOArchive.cpp"

hkOArchive::hkOArchive(hkStreamWriter * stream, hkBool byteSwap)
    : m_stream(stream), m_byteSwap(byteSwap)
{
    m_stream->addReference();
}

hkOArchive::hkOArchive(char const * name, hkBool byteSwap)
    : m_byteSwap(byteSwap)
{
    m_stream = hkFileSystem::getInstance().openWriter(name);
}

hkOArchive::hkOArchive(void * memory, int size, hkBool byteSwap)
    : m_byteSwap(byteSwap)
{
    m_stream = new hkBufferedStreamWriter(memory, size, false);
}

hkOArchive::hkOArchive(hkArray<char> & array, hkBool byteSwap)
    : m_byteSwap(byteSwap)
{
    m_stream = new hkArrayStreamWriter(&array, hkArrayStreamWriter::ARRAY_INPLACE);
}

hkOArchive::~hkOArchive()
{
    m_stream->removeReference();
}

void hkOArchive::write8(signed char value)
{
    m_stream->write(&value, 1);
}

void hkOArchive::write8u(unsigned char value)
{
    m_stream->write(&value, 1);
}

void hkOArchive::write16(short value)
{
    writeArrayGeneric(&value, sizeof(value), 1);
}

void hkOArchive::write16u(unsigned short value)
{
    writeArrayGeneric(&value, sizeof(value), 1);
}

void hkOArchive::write32(int value)
{
    writeArrayGeneric(&value, sizeof(value), 1);
}

void hkOArchive::write32u(unsigned int value)
{
    writeArrayGeneric(&value, sizeof(value), 1);
}

void hkOArchive::write64(__int64 value)
{
    writeArrayGeneric(&value, sizeof(value), 1);
}

void hkOArchive::write64u(unsigned __int64 value)
{
    writeArrayGeneric(&value, sizeof(value), 1);
}

void hkOArchive::writeFloat32(float value)
{
    writeArrayGeneric(&value, sizeof(value), 1);
}

void hkOArchive::writeDouble64(double value)
{
    writeArrayGeneric(&value, sizeof(value), 1);
}

void hkOArchive::writeArray8(signed char const * values, int count)
{
    writeArrayGeneric(values, sizeof(signed char), count);
}

void hkOArchive::writeArray8u(unsigned char const * values, int count)
{
    writeArrayGeneric(values, sizeof(unsigned char), count);
}

void hkOArchive::writeArray16(short const * values, int count)
{
    writeArrayGeneric(values, sizeof(short), count);
}

void hkOArchive::writeArray16u(unsigned short const * values, int count)
{
    writeArrayGeneric(values, sizeof(unsigned short), count);
}

void hkOArchive::writeArray32(int const * values, int count)
{
    writeArrayGeneric(values, sizeof(int), count);
}

void hkOArchive::writeArray32u(unsigned int const * values, int count)
{
    writeArrayGeneric(values, sizeof(unsigned int), count);
}

void hkOArchive::writeArray64(__int64 const * values, int count)
{
    writeArrayGeneric(values, sizeof(__int64), count);
}

void hkOArchive::writeArray64u(unsigned __int64 const * values, int count)
{
    writeArrayGeneric(values, sizeof(unsigned __int64), count);
}

void hkOArchive::writeArrayFloat32(float const * values, int count)
{
    writeArrayGeneric(values, sizeof(float), count);
}

void hkOArchive::writeArrayDouble64(double const * values, int count)
{
    writeArrayGeneric(values, sizeof(double), count);
}

void localbyteswap(char & a, char & b)
{
    char temp = a;
    a = b;
    b = temp;
}

void hkOArchive::writeArrayGeneric(void const * data, int elemSize, int count)
{
    if (m_byteSwap == false)
    {
        m_stream->write(data, count * elemSize);
        return;
    }

    const int BUFSIZE = 512;
    char buf[BUFSIZE];
    char const * src = static_cast<char const *>(data);
    int bytesLeft = elemSize * count;
    int chunkBytes = BUFSIZE;
    int numElements = BUFSIZE / elemSize;
#line 179
    HK_ASSERT(0x14a08fb1, BUFSIZE % elemSize == 0);

    int leftoverBytes = bytesLeft % BUFSIZE;
    int leftoverElems = leftoverBytes / elemSize;
#line 183
    HK_ASSERT(0x7405771d, leftoverBytes % elemSize == 0);

    while (bytesLeft > 0)
    {
        if (bytesLeft < BUFSIZE)
        {
            chunkBytes = leftoverBytes;
            numElements = leftoverElems;
        }
        hkString::memCpy(buf, src, chunkBytes);
        switch (elemSize)
        {
        case 1:
            break;
        case 2:
        {
            char * p = buf;
            for (int i = 0; i < numElements; ++i)
            {
                localbyteswap(p[0], p[1]);
                p += 2;
            }
            break;
        }
        case 4:
        {
            char * p = buf;
            for (int i = 0; i < numElements; ++i)
            {
                localbyteswap(p[0], p[3]);
                localbyteswap(p[1], p[2]);
                p += 4;
            }
            break;
        }
        case 8:
        {
            char * p = buf;
            for (int i = 0; i < numElements; ++i)
            {
                localbyteswap(p[0], p[7]);
                localbyteswap(p[1], p[6]);
                localbyteswap(p[2], p[5]);
                localbyteswap(p[3], p[4]);
                p += 8;
            }
            break;
        }
        default:
#line 238
            HK_ASSERT2(0x2cbaf98f, 0, "elemsize " << elemSize << " not handled.\nelemsize must be a power of two and no greater than 8 (64 bits)");
        }
        m_stream->write(buf, chunkBytes);
        bytesLeft -= chunkBytes;
        src += chunkBytes;
    }
}

int hkOArchive::writeRaw(void const * buffer, int size)
{
    return m_stream->write(buffer, size);
}

void hkOArchive::setByteSwap(hkBool byteSwap)
{
    m_byteSwap = byteSwap;
}

hkBool hkOArchive::getByteSwap() const
{
    return m_byteSwap;
}

hkBool hkOArchive::isOk() const
{
    return m_stream->isOk();
}

hkStreamWriter * hkOArchive::getStreamWriter()
{
    return m_stream;
}

void hkOArchive::setStreamWriter(hkStreamWriter * stream)
{
    stream->addReference();
    m_stream->removeReference();
    m_stream = stream;
}

void hkOArchive::operator delete(void * pointer)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(pointer);
    hkMemoryRouter::getInstance().heap().blockFree(pointer, object->m_memSizeAndFlags);
}
