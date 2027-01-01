#pragma once
#ifndef __HKPTRISAMPLEDHEIGHTFIELDCOLLECTION_H__
#define __HKPTRISAMPLEDHEIGHTFIELDCOLLECTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpShapeCollection.h"

class hkpTriSampledHeightFieldCollection : public hkpShapeCollection
{
public:
    virtual ~hkpTriSampledHeightFieldCollection();
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    class hkpSampledHeightFieldShape const * getHeightFieldShape() const;
};



/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTRISAMPLEDHEIGHTFIELDCOLLECTION_H__

