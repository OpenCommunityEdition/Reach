#pragma once

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"

struct hkpCdPoint
{
    hkContactPoint m_contact;
    hkpCdBody const & m_cdBodyA;
    hkpCdBody const & m_cdBodyB;
};

struct hkpRootCdPoint
{
    hkContactPoint m_contact;
    hkpCollidable const * m_rootCollidableA;
    unsigned int m_shapeKeyA;
    hkpCollidable const * m_rootCollidableB;
    unsigned int m_shapeKeyB;

    hkBool operator<(hkpRootCdPoint const & other) const
    {
        return m_contact.getDistance() < other.m_contact.getDistance();
    }
};

class hkpCdPointCollector
{
public:
    virtual ~hkpCdPointCollector();
    virtual void addCdPoint(hkpCdPoint const & point) = 0;
    virtual void reset();

    float m_earlyOutDistance;
};
