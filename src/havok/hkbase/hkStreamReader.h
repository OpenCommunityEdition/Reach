#pragma once
#ifndef __HKSTREAMREADER_H__
#define __HKSTREAMREADER_H__

/* ---------- headers */

#include "havok\hkbase\hkStreamWriter.h"

/* ---------- constants */

/* ---------- definitions */

class hkStreamReader : public hkReferencedObject
{
public:
    enum SeekWhence
    {
        STREAM_SET,
        STREAM_CUR,
        STREAM_END
    };

    hkStreamReader();
#ifndef HK_LIBRARY_BUILD
    virtual ~hkStreamReader();
#endif
#ifdef HK_LIBRARY_BUILD
    static void * operator new(unsigned int size);
#endif
    static void operator delete(void * pointer);

    virtual hkBool isOk() const = 0;
    virtual int read(void * buffer, int bytes) = 0;
    virtual int skip(int bytes);
    int readChar();
    virtual hkBool markSupported() const;
    virtual hkResult setMark(int markLimit);
    virtual hkResult rewindToMark();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTREAMREADER_H__

