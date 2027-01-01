#pragma once
#ifndef __HKXATTRIBUTE_H__
#define __HKXATTRIBUTE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkRefVariant.h"

class hkxAttribute
{
public:
    hkxAttribute();
    explicit hkxAttribute(hkFinishLoadedObjectFlag flag);
    void setValue(hkReferencedObject * object, hkClass const * klass);

    hkStringPtr m_name;
    hkRefVariant m_value;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXATTRIBUTE_H__

