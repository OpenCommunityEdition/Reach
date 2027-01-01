#pragma once
#ifndef __HKOARCHIVE_H__
#define __HKOARCHIVE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

class hkOArchive : public hkReferencedObject
{
public:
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

