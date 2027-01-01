#pragma once
#ifndef __HKPSHAPECOLLECTION_H__
#define __HKPSHAPECOLLECTION_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShapeCollection : public hkpShape, public hkpShapeContainer
{
public:
    enum CollectionType;

    bool m_disableWelding;
    hkEnum<CollectionType, unsigned char> m_collectionType;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPECOLLECTION_H__

