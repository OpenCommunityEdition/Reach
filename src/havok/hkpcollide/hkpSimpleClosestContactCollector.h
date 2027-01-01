#pragma once
#ifndef __HKPSIMPLECLOSESTCONTACTCOLLECTOR_H__
#define __HKPSIMPLECLOSESTCONTACTCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCdPointCollector.h"

class hkpSimpleClosestContactCollector : public hkpCdPointCollector
{
public:
    virtual ~hkpSimpleClosestContactCollector() {}
    hkpSimpleClosestContactCollector();
    void operator delete(void * ptr);
    virtual void reset();
protected:
    virtual void addCdPoint(hkpCdPoint const & point);
public:
    hkBool hasHit() const;
    hkContactPoint const & getHitContact() const { return m_hitContact; }

private:
    hkBool m_hasHit;
    hkContactPoint m_hitContact;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSIMPLECLOSESTCONTACTCOLLECTOR_H__

