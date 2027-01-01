#pragma once
#ifndef __HKPPROPERTYCLASS_H__
#define __HKPPROPERTYCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkError.h"

struct hkpPropertyValue
{
public:
    static hkClass const & staticClass();

    hkpPropertyValue();
    void * getPtr() const;
    int getInt() const;

    unsigned __int64 m_data;
};

class hkpProperty
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpProperty) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkpProperty)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Common/hkpProperty.h", 43))
        {
            __debugbreak();
        }
        return storage;
    }

    hkpProperty();
    explicit hkpProperty(hkFinishLoadedObjectFlag)
    {
    }

    unsigned int m_key;
    unsigned int m_alignmentPadding;
    hkpPropertyValue m_value;
};

extern hkClass const hkpPropertyValueClass;
extern hkTypeInfo const hkpPropertyValueTypeInfo;
extern hkClass const hkpPropertyClass;
extern hkTypeInfo const hkpPropertyTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPROPERTYCLASS_H__

