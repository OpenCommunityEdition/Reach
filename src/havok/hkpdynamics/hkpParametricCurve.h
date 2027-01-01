#pragma once

#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkVector4;
class hkTransform;
struct hkContainerHeapAllocator;
template<typename T, typename Allocator> class hkArray;

class hkpParametricCurve : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    virtual void getPoint(float t, hkVector4 & point) const = 0;
    virtual float getNearestPoint(float t, hkVector4 const & query, hkVector4 & point) const = 0;
    virtual void getTangent(float t, hkVector4 & tangent) const = 0;
    virtual float getStart() const = 0;
    virtual float getEnd() const = 0;
    virtual float getLengthFromStart(float t) const = 0;
    virtual void getBinormal(float t, hkVector4 & binormal) const = 0;
    virtual hkBool isClosedLoop() const = 0;
    virtual void getPointsToDraw(hkArray<hkVector4, hkContainerHeapAllocator> & points) const = 0;
    virtual void transformPoints(hkTransform const & transform) = 0;
    virtual hkpParametricCurve * clone() = 0;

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
};
