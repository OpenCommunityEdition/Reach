#pragma once

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

template<typename T, typename Allocator> class hkArray;
struct hkContainerHeapAllocator;

class hkpParametricCurve : public hkReferencedObject
{
protected:
    hkpParametricCurve();

public:
    static void * operator new(unsigned int size);

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpParametricCurve * object = static_cast<hkpParametricCurve *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpParametricCurve(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    virtual void getPoint(float t, class hkVector4 & pointOnCurve) const = 0;
    virtual float getNearestPoint(float t, class hkVector4 const & nearPoint, class hkVector4 & pointOnCurve) const = 0;
    virtual void getTangent(float t, class hkVector4 & tangent) const = 0;
    virtual float getStart() const = 0;
    virtual float getEnd() const = 0;
    virtual float getLengthFromStart(float t) const = 0;
    virtual void getBinormal(float t, class hkVector4 & binormal) const = 0;
    virtual hkBool isClosedLoop() const = 0;
    virtual void getPointsToDraw(class hkArray<class hkVector4, struct hkContainerHeapAllocator> & pointsOnCurve) const = 0;
    virtual void transformPoints(class hkTransform const & transformation) = 0;
    virtual hkpParametricCurve * clone() = 0;
};
