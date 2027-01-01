#pragma once
#ifndef __HKCONTACTPOINTCLASS_H__
#define __HKCONTACTPOINTCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkVector4.h"



class hkContactPoint
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    float getDistance() const;

    hkVector4 m_position;
    hkVector4 m_separatingNormal;
};

extern hkClass const hkContactPointClass;
extern hkTypeInfo const hkContactPointTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCONTACTPOINTCLASS_H__

