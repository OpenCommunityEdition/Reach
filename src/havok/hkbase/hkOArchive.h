#pragma once
#ifndef __HKOARCHIVE_H__
#define __HKOARCHIVE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

template<typename T, typename Allocator> class hkArray;
struct hkContainerHeapAllocator;

class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(class hkStreamWriter * stream, hkBool byteSwap);
    hkOArchive(char const * name, hkBool byteSwap);
    hkOArchive(void * memory, int size, hkBool byteSwap);
    hkOArchive(hkArray<char, hkContainerHeapAllocator> & array, hkBool byteSwap);
    virtual ~hkOArchive();
    static void operator delete(void * pointer);
    hkStreamWriter * getStreamWriter();
    void setStreamWriter(hkStreamWriter * stream);
    void setByteSwap(hkBool byteSwap);
    hkBool getByteSwap() const;
    void writeArrayGeneric(void const * buffer, int elementSize, int count);
    void write8(signed char value);
    void write16(short value);
    void write64(__int64 value);
    void writeDouble64(double value);
    void writeArray8(signed char const * values, int count);
    void writeArray8u(unsigned char const * values, int count);
    void writeArray16(short const * values, int count);
    void writeArray16u(unsigned short const * values, int count);
    void writeArray32(int const * values, int count);
    void writeArray32u(unsigned int const * values, int count);
    void writeArray64(__int64 const * values, int count);
    void writeArray64u(unsigned __int64 const * values, int count);
    void writeArrayFloat32(float const * values, int count);
    void writeArrayDouble64(double const * values, int count);
    hkBool isOk() const;
    void write8u(unsigned char value);
    void write16u(unsigned short value);
    void write32(int value);
    void write32u(unsigned int value);
    void write64u(unsigned __int64 value);
    void writeFloat32(float value);
    int writeRaw(void const * data, int size);

protected:
    class hkStreamWriter * m_stream;
    hkBool m_byteSwap;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKOARCHIVE_H__

