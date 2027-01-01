#pragma once

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkContactPointClass.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"

struct hkpCdPoint
{
    hkpCdPoint(hkpCdBody const & bodyA, hkpCdBody const & bodyB)
        : m_cdBodyA(bodyA), m_cdBodyB(bodyB)
    {
    }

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
    hkpCdPointCollector();
    virtual ~hkpCdPointCollector();
    virtual void addCdPoint(hkpCdPoint const & point) = 0;
    virtual void add_phantom_callback_shape(hkpCdBody const & body);
    virtual void reset();

    float getEarlyOutDistance() const
    {
        return m_earlyOutDistance;
    }

    float m_earlyOutDistance;
};

class hkpCdBodyPairCollector
{
public:
    hkpCdBodyPairCollector();
    virtual ~hkpCdBodyPairCollector();
    virtual void addCdBodyPair(hkpCdBody const & bodyA, hkpCdBody const & bodyB) = 0;
    virtual void reset();
    hkBool getEarlyOut() const;

protected:
    hkBool m_earlyOut;
};
