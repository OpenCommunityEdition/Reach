#pragma once
#ifndef __HKIARCHIVE_H__
#define __HKIARCHIVE_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkIArchive : public hkReferencedObject
{
public:
    hkIArchive(class hkStreamReader * stream, hkBool byteSwap);
    hkIArchive(char const * name, hkBool byteSwap);
    hkIArchive(void const * memory, int size, hkBool byteSwap);
    virtual ~hkIArchive();
    static void operator delete(void * pointer);
    hkStreamReader * getStreamReader();
    void setStreamReader(hkStreamReader * stream);
    int readRaw(void * buffer, int size);
    signed char read8();
    float readFloat32();
    void readArray8u(unsigned char * values, int count);
    void readArrayFloat32(float * values, int count);
    int read32();
    unsigned char read8u();
    hkBool isOk() const;
    void readArrayGeneric(void * buffer, int elementSize, int count);

    unsigned short read16u()
    {
        unsigned short value;
        readArrayGeneric(&value, sizeof(value), 1);
        return value;
    }

    unsigned int read32u()
    {
        unsigned int value;
        readArrayGeneric(&value, sizeof(value), 1);
        return value;
    }

    unsigned __int64 read64u()
    {
        unsigned __int64 value;
        readArrayGeneric(&value, sizeof(value), 1);
        return value;
    }

protected:
    class hkStreamReader * m_stream;
    hkBool m_byteSwap;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKIARCHIVE_H__

