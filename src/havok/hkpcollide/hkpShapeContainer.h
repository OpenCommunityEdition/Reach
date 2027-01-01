#pragma once
#ifndef __HKPSHAPECONTAINER_H__
#define __HKPSHAPECONTAINER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpShape;
typedef unsigned int hkpShapeKey;
typedef char hkpShapeBuffer[512];
static hkpShapeKey const HK_INVALID_SHAPE_KEY = 0xffffffff;

class hkpShapeContainer
{
public:
    hkpShapeContainer();
    virtual ~hkpShapeContainer();
    virtual int getNumChildShapes() const;
    virtual hkpShapeKey getFirstKey() const = 0;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const = 0;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const = 0;
    virtual bool isWeldingEnabled() const;
};

class hkpSingleShapeContainer : public hkpShapeContainer
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    static void * operator new(unsigned int size, void * storage);

    explicit hkpSingleShapeContainer(hkFinishLoadedObjectFlag flag);
    virtual ~hkpSingleShapeContainer();
    virtual int getNumChildShapes() const;
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;

    hkpShape const * getChild() const;
    hkpShape const * m_childShape;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPECONTAINER_H__

