#pragma once
#ifndef __HKBINARYPACKFILEWRITER_H__
#define __HKBINARYPACKFILEWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkserialize/hkPackfileWriter.h"

class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
    hkBinaryPackfileWriter();
    virtual ~hkBinaryPackfileWriter();
    virtual hkResult save(hkStreamWriter * writer, Options const & options);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKBINARYPACKFILEWRITER_H__

