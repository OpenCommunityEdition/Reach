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

