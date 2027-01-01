#pragma once
#ifndef __HKXMLPACKFILEWRITER_H__
#define __HKXMLPACKFILEWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkserialize/hkPackfileWriter.h"

class hkXmlPackfileWriter : public hkPackfileWriter
{
public:
    hkXmlPackfileWriter();
    virtual ~hkXmlPackfileWriter();
    virtual hkResult save(hkStreamWriter * writer, Options const & options);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMLPACKFILEWRITER_H__

