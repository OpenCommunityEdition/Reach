#pragma once
#ifndef __HKOFFSETONLYSTREAMWRITER_H__
#define __HKOFFSETONLYSTREAMWRITER_H__

/* ---------- headers */

/* ---------- constants */

#include "havok/hkbase/hkStreamWriter.h"

/* ---------- definitions */

class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    hkOffsetOnlyStreamWriter();
    virtual hkBool isOk() const;
    virtual int write(void const * buffer, int bytes);
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

private:
    int m_offset;
    int m_end;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKOFFSETONLYSTREAMWRITER_H__

