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
enum { HK_SHAPE_BUFFER_SIZE = 512 };
typedef char hkpShapeBuffer[512];
static hkpShapeKey const HK_INVALID_SHAPE_KEY = 0xffffffff;

class hkpShapeContainer
{
public:
    enum ReferencePolicy
    {
        REFERENCE_POLICY_IGNORE,
        REFERENCE_POLICY_INCREMENT
    };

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
    hkpSingleShapeContainer(hkpShape const * child, ReferencePolicy policy);
    virtual ~hkpSingleShapeContainer();
    virtual int getNumChildShapes() const;
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;

    hkpShape const * operator->() const;
    hkpShape const * getChild() const;
    hkpShape const * m_childShape;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPECONTAINER_H__

