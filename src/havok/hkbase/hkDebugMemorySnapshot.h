#pragma once
#ifndef __HKDEBUGMEMORYSNAPSHOT_H__
#define __HKDEBUGMEMORYSNAPSHOT_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

class hkDebugMemorySnapshot
{
public:
    struct PointerInfo
    {
        int m_size;
        unsigned long m_stackTrace[16];
        int m_numStackTrace;
    };

    void reset();
    void ascendingOrder();
    void subtract(hkDebugMemorySnapshot & other);

    void ** m_pointers;
    union
    {
    PointerInfo * m_infos;
        PointerInfo * m_info;
    };
    int m_numPointers;

protected:
    static hkBool _comparePointers(void ** a, void ** b);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDEBUGMEMORYSNAPSHOT_H__

