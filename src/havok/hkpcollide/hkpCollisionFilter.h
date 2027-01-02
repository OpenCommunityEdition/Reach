#pragma once
#ifndef __HKPCOLLISIONFILTER_H__
#define __HKPCOLLISIONFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpCollidable;
class hkpCdBody;
class hkpShapeContainer;
class hkpShape;
class hkpBvTreeShape;
class hkAabb;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;

class hkpCollidableCollidableFilter
{
public:
    hkpCollidableCollidableFilter();
    virtual ~hkpCollidableCollidableFilter();
    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const = 0;
};

class hkpShapeCollectionFilter
{
public:
    hkpShapeCollectionFilter();
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const = 0;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const = 0;
    virtual int numShapeKeyHitsLimitBreached(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpBvTreeShape const * tree, hkAabb & bounds, unsigned int * keys, int capacity) const = 0;
    virtual ~hkpShapeCollectionFilter();
};

class hkpRayShapeCollectionFilter
{
public:
    hkpRayShapeCollectionFilter();
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const = 0;
    virtual ~hkpRayShapeCollectionFilter();
};

class hkpRayCollidableFilter
{
public:
    hkpRayCollidableFilter();
    virtual ~hkpRayCollidableFilter();
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const = 0;
};

class hkpCollisionFilter : public hkReferencedObject, public hkpCollidableCollidableFilter,
    public hkpShapeCollectionFilter, public hkpRayShapeCollectionFilter, public hkpRayCollidableFilter
{
public:
    enum hkpFilterType
    {
        HK_FILTER_UNKNOWN,
        HK_FILTER_NULL,
        HK_FILTER_GROUP,
        HK_FILTER_LIST,
        HK_FILTER_CUSTOM,
        HK_FILTER_PAIR,
        HK_FILTER_CONSTRAINT
    };

    hkpCollisionFilter();
    explicit hkpCollisionFilter(hkFinishLoadedObjectFlag flag);
    virtual ~hkpCollisionFilter();
    static void * operator new(unsigned int size)
    {
        extern void HK_ASSERT_OBJECT_SIZE_OK_FUNC(unsigned int size);
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * obj = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)));
        obj->m_memSizeAndFlags = static_cast<unsigned short>(size);
        return obj;
    }
    static void operator delete(void * memory);
    using hkpCollidableCollidableFilter::isCollisionEnabled;
    using hkpShapeCollectionFilter::isCollisionEnabled;
    using hkpRayShapeCollectionFilter::isCollisionEnabled;
    using hkpRayCollidableFilter::isCollisionEnabled;
    static void * operator new(unsigned int size, void * storage);
    virtual int numShapeKeyHitsLimitBreached(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpBvTreeShape const * tree, hkAabb & bounds, unsigned int * keys, int capacity) const;

    // The serialized class stores these arrays on either side of the filter type.
    unsigned int m_prepad[2];
    hkEnum<hkpFilterType, unsigned int> m_type;
    unsigned int m_postpad[3];
};

#include "havok/hkbase/hkVector4.h"

struct hkpShapeRayCastInput
{
    hkpShapeRayCastInput();

    hkVector4 m_from;
    hkVector4 m_to;
    unsigned int m_filterInfo;
    hkpRayShapeCollectionFilter const * m_rayShapeCollectionFilter;
};

struct hkpWorldRayCastInput
{
    hkVector4 m_from;
    hkVector4 m_to;
    hkpWorldRayCastInput();
    hkBool m_enableShapeCollectionFilter;
    unsigned int m_filterInfo;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONFILTER_H__

