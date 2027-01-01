#pragma once
#ifndef __HKSTDIOSTREAMWRITER_H__
#define __HKSTDIOSTREAMWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFileSystem.h"
#include "havok/hkbase/hkStreamWriter.h"
#include <stdio.h>

class hkStdioStreamWriter : public hkStreamWriter
{
public:
    explicit hkStdioStreamWriter(hkFileSystem::StdStream stream);
    explicit hkStdioStreamWriter(char const * name);
    virtual ~hkStdioStreamWriter();
    void open(char const * nameIn, char const * mode);
    void close();
    virtual int write(void const * buffer, int bytes);
    virtual void flush();
    virtual hkBool isOk() const;
    virtual hkBool markSupported() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

private:
    FILE * m_handle;
    hkBool m_closeOnDelete;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTDIOSTREAMWRITER_H__

