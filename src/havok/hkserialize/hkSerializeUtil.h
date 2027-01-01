#pragma once
#ifndef __HKSERIALIZEUTIL_H__
#define __HKSERIALIZEUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkStringPtr.h"

class hkResource;
class hkClassNameRegistry;
class hkStreamReader;

namespace hkSerializeUtil
{
    struct ErrorDetails
    {
        enum ErrorID
        {
            ERRORID_NONE = 0
        };

        ErrorDetails() : m_id(ERRORID_NONE)
        {
        }

        hkEnum<ErrorID, int> m_id;
        hkStringPtr m_defaultMessage;
    };

    hkResource * loadWithDetails(hkStreamReader * reader, ErrorDetails & details, hkClassNameRegistry const * registry);
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSERIALIZEUTIL_H__

