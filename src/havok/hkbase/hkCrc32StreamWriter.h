#pragma once
#ifndef __HKCRC32STREAMWRITER_H__
#define __HKCRC32STREAMWRITER_H__

/* ---------- headers */

/* ---------- constants */

#include "havok/hkbase/hkStreamWriter.h"

/* ---------- definitions */

class hkCrc32StreamWriter : public hkStreamWriter
{
public:
    explicit hkCrc32StreamWriter(unsigned int initial = 0);
    virtual hkBool isOk() const;
    virtual int write(void const * buffer, int bytes);
    unsigned int getCrc32() const;

private:
    unsigned int m_crc;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCRC32STREAMWRITER_H__

