#pragma once
#ifndef __HKDISPLAYSERIALIZEISTREAM_H__
#define __HKDISPLAYSERIALIZEISTREAM_H__

/* ---------- headers */

#include "havok/hkbase/hkIArchive.h"

/* ---------- constants */

/* ---------- definitions */

class hkVector4;

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    void readQuadVector4(hkVector4 & value);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYSERIALIZEISTREAM_H__

