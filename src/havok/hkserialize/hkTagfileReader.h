#pragma once
#ifndef __HKTAGFILEREADER_H__
#define __HKTAGFILEREADER_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkDataObject;
class hkDataWorld;
class hkStreamReader;

class hkTagfileReader : public hkReferencedObject
{
public:
    enum FormatType
    {
        FORMAT_ERROR,
        FORMAT_UNKNOWN,
        FORMAT_BINARY
    };

    static hkEnum<FormatType, int> detectFormat(hkStreamReader * stream);
    virtual hkDataObject load(hkStreamReader * stream, hkDataWorld & world) = 0;
};

/* ---------- prototypes */


/* ---------- globals */


/* ---------- public code */

#endif // __HKTAGFILEREADER_H__

