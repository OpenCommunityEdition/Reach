#pragma once
#ifndef __HKLINENUMBERSTREAMREADER_H__
#define __HKLINENUMBERSTREAMREADER_H__

/* ---------- headers */

/* ---------- constants */

#include "havok/hkbase/hkStreamReader.h"

/* ---------- definitions */

class hkLineNumberStreamReader : public hkStreamReader
{
public:
    explicit hkLineNumberStreamReader(hkStreamReader * s);
    virtual ~hkLineNumberStreamReader();
    virtual int read(void * buffer, int bytes);
    virtual hkBool isOk() const;
    virtual hkBool markSupported() const;
    virtual hkResult setMark(int markLimit);
    virtual hkResult rewindToMark();

private:
    hkStreamReader * m_stream;
    int m_lineNumber;
    int m_markedLine;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKLINENUMBERSTREAMREADER_H__

