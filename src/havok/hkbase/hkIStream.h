#pragma once
#ifndef __HKISTREAM_H__
#define __HKISTREAM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"

class hkStreamReader;

class hkIstream : public hkReferencedObject
{
public:
    explicit hkIstream(hkStreamReader * reader);
    hkIstream(void const * memory, int size);
    explicit hkIstream(class hkMemoryTrack const * track);
    static void operator delete(void * p);
    hkIstream & operator>>(hkBool & value);
    hkIstream & operator>>(char & value);
    hkIstream & operator>>(short & value);
    hkIstream & operator>>(unsigned short & value);
    hkIstream & operator>>(int & value);
    hkIstream & operator>>(unsigned int & value);
    hkIstream & operator>>(float & value);
    hkIstream & operator>>(double & value);
    hkIstream & operator>>(__int64 & value);
    hkIstream & operator>>(unsigned __int64 & value);
    hkIstream & operator>>(class hkStringBuf & value);
    hkIstream & operator>>(class hkStringPtr & value);
    int getline(char * buffer, int maxlen, char delimiter);
    int read(void * buffer, int size);
    explicit hkIstream(char const * filename);
    virtual ~hkIstream();
    hkBool isOk() const;

    hkStreamReader * getStreamReader()
    {
        return m_stream;
    }

private:
    hkStreamReader * m_stream;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKISTREAM_H__

