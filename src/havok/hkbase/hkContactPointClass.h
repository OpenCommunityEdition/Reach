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

    void setSeparatingNormal(hkVector4 const & normal);
    void setSeparatingNormal(hkVector4 const & normal, float distance);
    void set(hkVector4 const & position, hkVector4 const & normal, float distance);
    void setDistance(float distance);
    hkContactPoint & operator=(hkContactPoint const & other);
    float getDistance() const;
    hkVector4 const & getNormal() const;
    void setPosition(hkVector4 const & value);
    void setNormal(hkVector4 const & value);
    void flip();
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


inline void hkContactPoint::setDistance(float distance)
{
    m_separatingNormal(3) = distance;
}

inline void hkContactPoint::set(hkVector4 const & position, hkVector4 const & normal, float distance)
{
    m_position = position;
    m_separatingNormal = normal;
    m_separatingNormal(3) = distance;
}

#endif // __HKCONTACTPOINTCLASS_H__

