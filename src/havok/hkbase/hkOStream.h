#pragma once
#ifndef __HKOSTREAM_H__
#define __HKOSTREAM_H__

/* ---------- headers */

#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkStreamWriter;

class hkOstream : public hkReferencedObject
{
public:
    hkOstream(hkStreamWriter * sw);
    virtual ~hkOstream();
    hkOstream & operator<<(char const * s);

protected:
    hkStreamWriter * m_writer;
    hkBool m_isOk;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKOSTREAM_H__

