#pragma once
#ifndef __HKBUFFEREDSTREAMWRITER_H__
#define __HKBUFFEREDSTREAMWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStreamWriter.h"

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(hkStreamWriter * stream, int bufSize);
    hkBufferedStreamWriter(void * buffer, int size, hkBool string);
    virtual ~hkBufferedStreamWriter();
    virtual int write(void const * buffer, int bytes);
    virtual void flush();
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkClass const * getClassType() const;

protected:
    int flushBuffer();
    hkStreamWriter * m_stream;
    char * m_buffer;
    int m_position;
    int m_size;
    hkBool m_ownsBuffer;
};

extern hkClass const hkBufferedStreamWriterClass;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKBUFFEREDSTREAMWRITER_H__

