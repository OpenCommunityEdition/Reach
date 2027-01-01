#pragma once
#ifndef __HKBUFFEREDSTREAMREADER_H__
#define __HKBUFFEREDSTREAMREADER_H__

/* ---------- headers */

#include "havok\hkbase\hkStreamReader.h"

/* ---------- constants */

/* ---------- definitions */

class hkBufferedStreamReader : public hkStreamReader
{
public:
    hkBufferedStreamReader(hkStreamReader * stream, int capacity);
    virtual ~hkBufferedStreamReader();

    virtual int read(void * buffer, int bytes);
    virtual int skip(int bytes);
    virtual hkBool isOk() const;
    virtual hkBool markSupported() const;
    virtual hkResult setMark(int markLimit);
    virtual hkResult rewindToMark();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

protected:
    struct Buffer
    {
        Buffer(int cap);
        ~Buffer();

        char * data;
        int current;
        int size;
        int capacity;
        int mark;
        int markLimit;
    };

    void prepareBufferForRefill();
    virtual hkResult refillBuffer();

    hkStreamReader * m_stream;
    Buffer m_buf;
};

/* ---------- prototypes */

template<typename T> T * hkAlignedAllocate(int alignment, int count, int memoryClass);
template<typename T> void hkAlignedDeallocate(T * memory);

/* ---------- globals */

/* ---------- public code */

#endif // __HKBUFFEREDSTREAMREADER_H__

