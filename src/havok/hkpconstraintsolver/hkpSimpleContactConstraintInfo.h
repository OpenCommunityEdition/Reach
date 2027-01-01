#pragma once
#ifndef __HKPSIMPLECONTACTCONSTRAINTINFO_H__
#define __HKPSIMPLECONTACTCONSTRAINTINFO_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkError.h"

struct hkpSimpleContactConstraintDataInfo
{
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpSimpleContactConstraintDataInfo))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpSimpleContactConstraintDataInfo)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Contact/hkpSimpleContactConstraintInfo.h", 27))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    explicit hkpSimpleContactConstraintDataInfo(hkFinishLoadedObjectFlag flag)
    {
    }

    void init();

    __declspec(align(16))
    unsigned short m_flags;
    unsigned short m_index;
    unsigned int m_data[7];
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLECONTACTCONSTRAINTINFO_H__

