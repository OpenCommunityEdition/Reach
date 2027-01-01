#pragma once
#ifndef __HKCONTACTPOINTCLASS_H__
#define __HKCONTACTPOINTCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkMathTypes.h"



class hkContactPoint
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    float getDistance() const;
    hkVector4 const & getNormal() const;
    void setFlipped(hkContactPoint const & other);
    hkVector4 & getPosition();
    hkVector4 const & getPosition() const;
    hkVector4 & getSeparatingNormal();
    hkVector4 const & getSeparatingNormal() const
    {
        return m_separatingNormal;
    }

    hkSimdReal getDistanceSimdReal() const
    {
        return m_separatingNormal.getSimdAt(3);
    }

    hkVector4 m_position;
    hkVector4 m_separatingNormal;
};

extern hkClass const hkContactPointClass;
extern hkTypeInfo const hkContactPointTypeInfo;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCONTACTPOINTCLASS_H__

