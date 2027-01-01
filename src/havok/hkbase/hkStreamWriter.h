#pragma once
#ifndef __HKSTREAMWRITER_H__
#define __HKSTREAMWRITER_H__

/* ---------- headers */

#include "omaha\physics\havok_base.h"

/* ---------- constants */

/* ---------- definitions */

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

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
    virtual ~hkStreamWriter();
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

