#pragma once
#ifndef __HKPRESPONSEMODIFIER_H__
#define __HKPRESPONSEMODIFIER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkError.h"

class hkpResponseModifier
{
public:
    static unsigned short const tableOfAdditionalSchemaSizes[];

    static inline unsigned short getAdditionalSchemaSize(unsigned char flags)
    {
        unsigned short additionalSchemaSize = tableOfAdditionalSchemaSizes[flags & 7];
        unsigned short schemaSize = 0;
        if (flags & 1)
        {
            schemaSize += 80;
        }
        if (flags & 2)
        {
            schemaSize += 208;
        }
        if (flags & 4)
        {
            schemaSize += 80;
        }
        if (flags & 8)
        {
            schemaSize += 0;
        }
        if (flags & 16)
        {
            schemaSize += 0;
        }
        if (!(schemaSize == additionalSchemaSize))
        {
            char buf[512];
            hkErrStream ostr(buf, sizeof(buf));
            ostr << "schemaSize == additionalSchemaSize" << "\n";
            ostr << "The look-up table is out of date.";
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x45f518e3, buf,
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Collide/hkpResponseModifier.inl", 37))
            {
                __debugbreak();
            }
        }
        return additionalSchemaSize;
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRESPONSEMODIFIER_H__

