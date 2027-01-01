#pragma once
#ifndef __HKSTREAMWRITER_H__
#define __HKSTREAMWRITER_H__

/* ---------- headers */

#ifdef HK_LIBRARY_BUILD
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkResult.h"
#else
#include "omaha\physics\havok_base.h"
#endif

/* ---------- constants */

/* ---------- definitions */

#ifndef HK_LIBRARY_BUILD
enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};
#endif

class hkStreamWriter : public hkReferencedObject
{
public:
    enum SeekWhence
    {
        STREAM_SET,
        STREAM_CUR,
        STREAM_END
    };

    hkStreamWriter();
#ifndef HK_LIBRARY_BUILD
    virtual ~hkStreamWriter();
#endif
#ifdef HK_LIBRARY_BUILD
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int, void * storage) { return storage; }
    static void operator delete(void * pointer);
#endif
    virtual hkBool isOk() const = 0;
    virtual int write(void const * buffer, int bytes) = 0;
    virtual void flush();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTREAMWRITER_H__

