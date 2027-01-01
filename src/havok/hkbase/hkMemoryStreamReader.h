#pragma once
#ifndef __HKMEMORYSTREAMREADER_H__
#define __HKMEMORYSTREAMREADER_H__

/* ---------- headers */

#include "havok\hkbase\hkStreamReader.h"

/* ---------- constants */

/* ---------- definitions */

class hkMemoryStreamReader : public hkStreamReader
{
public:
    enum MemoryType
    {
        MEMORY_COPY,
        MEMORY_TAKE,
        MEMORY_INPLACE
    };

    hkMemoryStreamReader(void const * memory, int size, MemoryType memoryType);
    virtual ~hkMemoryStreamReader();

    virtual int read(void * buffer, int bytes);
    virtual int skip(int bytes);
    virtual hkBool isOk() const;
    virtual hkBool markSupported() const;
    virtual hkResult setMark(int markLimit);
    virtual hkResult rewindToMark();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

private:
    char * m_buffer;
    int m_position;
    int m_size;
    int m_mark;
    MemoryType m_memoryType;
};

/* ---------- prototypes */

template<typename T> T * hkAllocate(int count, int memoryClass);
template<typename T> void hkDeallocate(T * memory);

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYSTREAMREADER_H__

