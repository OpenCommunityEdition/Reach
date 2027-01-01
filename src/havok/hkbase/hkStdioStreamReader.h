#pragma once
#ifndef __HKSTDIOSTREAMREADER_H__
#define __HKSTDIOSTREAMREADER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStreamReader.h"
#include <stdio.h>

class hkSeekableStreamReader : public hkStreamReader
{
public:
    hkSeekableStreamReader();
    virtual hkBool markSupported() const;
    virtual hkResult setMark(int markLimit);
    virtual hkResult rewindToMark();
    virtual hkBool seekTellSupported() const;

private:
    int m_mark;
};

class hkStdioStreamReader : public hkSeekableStreamReader
{
public:
    explicit hkStdioStreamReader(char const * name);
    virtual ~hkStdioStreamReader();
    virtual int read(void * buffer, int bytes);
    virtual hkBool isOk() const;
    virtual hkBool markSupported() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

private:
    FILE * m_handle;
    hkBool m_isOk;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTDIOSTREAMREADER_H__

