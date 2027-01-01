#pragma once
#ifndef __HKPSHAPE_H__
#define __HKPSHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

enum hkpShapeType;
class hkpShape : public hkReferencedObject
{
public:
    hkpShapeType getType() const;
    static void * operator new(unsigned int size, void * storage);

    unsigned long m_userData;
    hkpShapeType m_type;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPE_H__

