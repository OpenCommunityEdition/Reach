/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\"
#define HK_HKPMOPPCACHEDSHAPEMEDIATOR_INTERNAL

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkpcollide/hkpConvexShape.h"

#include "havok\hkpinternal\hkpMoppCachedShapeMediator.h"
#include "havok/hkpinternal/hkpMoppCachedShapeMediatorInternal.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Builder\\Mediator\\CachedShape\\hkpMoppCachedShapeMediator.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpMoppCachedShapeMediator::hkpMoppCachedShapeMediator(hkpShapeContainer const * container)
{
    m_container = container;
    m_numPrimitives = m_container->getNumChildShapes();
}

hkpMoppCachedShapeMediator::~hkpMoppCachedShapeMediator()
{
    m_container = HK_NULL;
}

void hkpMoppCachedShapeMediator::setSplittingPlaneDirections(
    hkpMoppSplittingPlaneDirection const * directions, int numDirections)
{
    int numShapes = m_container->getNumChildShapes();
    hkpShapeKey shapeKey = m_container->getFirstKey();
    for (int i = 0; i < numShapes; ++i)
    {
        __declspec(align(16)) hkpShapeBuffer buffer;
        hkpShape const * shape = m_container->getChildShape(shapeKey, buffer);
        if (shape->isConvex())
        {
            hkpConvexShape const * convexShape = static_cast<hkpConvexShape const *>(shape);
            addConvexShape(convexShape, shapeKey, directions, numDirections);
        }
        else
        {
#line 52
            HK_ASSERT2(0xaf2132ef, false,
                "This function requires a shape collection made of only convex objects. "
                "As a workaround you can disable hkpMoppCompilerInput::m_cachePrimitiveExtents");
        }
        shapeKey = m_container->getNextKey(shapeKey);
    }
}

void hkpMoppCachedShapeMediator::addConvexShape(
    hkpConvexShape const * shape,
    unsigned int key,
    hkpMoppSplittingPlaneDirection const * directions,
    int numDirections)
{
    int numSpheres = shape->getNumCollisionSpheres();
    hkSphere * buffer = hkAllocateStack<hkSphere>(numSpheres, HK_NULL);
    shape->getCollisionSpheres(buffer);
    hkpConvexShapeData & data = m_shapes.expandOne();
    data.m_key = key;
    {
        float minValue, maxValue;
        for (int i = 0; i < numDirections; ++i)
        {
            if (numSpheres > 0)
            {
                hkVector4 dir;
                reinterpret_cast<__vector4 &>(dir) = reinterpret_cast<__vector4 const &>(directions[i].m_direction);
                float radius = buffer[0].getRadius();
                float proj = buffer[0].getPosition().dot3(dir);
                {
                    float minVal = proj - radius;
                    float maxVal = proj + radius;
                    minValue = minVal;
                    maxValue = maxVal;
                    for (int j = 1; j < numSpheres; ++j)
                    {
                        proj = buffer[j].getPosition().dot3(dir);
                        radius = buffer[j].getRadius();
                        minVal = proj - radius;
                        maxVal = proj + radius;
                        if (minVal < minValue)
                            minValue = minVal;
                        if (maxVal > maxValue)
                            maxValue = maxVal;
                    }
                }
            }
            else
            {
                minValue = 0.0f;
                maxValue = 0.0f;
            }
            data.m_extents[i].m_min = minValue;
            data.m_extents[i].m_max = maxValue;
        }
    }
    hkDeallocateStack(buffer);
}

int hkpMoppCachedShapeMediator::getPrimitiveProperties(
    hkpMoppCompilerPrimitive const & primitive, unsigned int properties[])
{
    properties[0] = 0;
    return 1;
}

void hkpMoppCachedShapeMediator::projectPrimitives(
    hkVector4 const & direction, int index,
    hkpMoppCompilerPrimitive * primitives, int numPrimitives,
    float * minOut, float * maxOut)
{
#line 172
    HK_ASSERT(0xaf539457, numPrimitives > 0);

    float min, max;
    projectPrimitive(primitives[0], index, &min, &max);
    primitives[0].m_min = min;
    primitives[0].m_max = max;
    {
        float minValue = min;
        float maxValue = max;
        for (int i = 1; i < numPrimitives; ++i)
        {
            projectPrimitive(primitives[i], index, &min, &max);
            primitives[i].m_min = min;
            primitives[i].m_max = max;
            minValue = hkMath::min2(minValue, min);
            maxValue = hkMath::max2(maxValue, max);
        }
        *minOut = minValue;
        *maxOut = maxValue;
    }
}

void hkpMoppCachedShapeMediator::findExtents(
    hkVector4 const & direction, int index,
    hkpMoppCompilerPrimitive const * primitives, int numPrimitives,
    float * minOut, float * maxOut)
{
#line 210
    HK_ASSERT(0xaf539456, numPrimitives > 0);

    float min, max;
    projectPrimitive(primitives[0], index, &min, &max);
    {
        float minValue = min;
        float maxValue = max;
        for (int i = 1; i < numPrimitives; ++i)
        {
            projectPrimitive(primitives[i], index, &min, &max);
            minValue = hkMath::min2(minValue, min);
            maxValue = hkMath::max2(maxValue, max);
        }
        *minOut = minValue;
        *maxOut = maxValue;
    }
}

void hkpMoppCachedShapeMediator::getPrimitives(hkpMoppCompilerPrimitive * primitives)
{
    int numPrimitives = m_numPrimitives;
    hkpShapeKey key = m_container->getFirstKey();
    for (int i = 0; i < numPrimitives; ++i)
    {
        primitives->m_id = key;
        primitives->m_property = i;
        ++primitives;
        key = m_container->getNextKey(key);
    }
}

void hkpMoppCachedShapeMediator::splitPrimitive(
    hkpMoppCompilerPrimitive const & primitive, hkVector4 const &,
    float, int, hkpMoppCompilerPrimitive * output)
{
    *output = primitive;
}

int hkpMoppCachedShapeMediator::getNumPrimitives()
{
    return m_numPrimitives;
}

/* ---------- private code */

void hkpMoppCachedShapeMediator::projectPrimitive(
    hkpMoppCompilerPrimitive const & primitive, int dirIndex,
    float * minOut, float * maxOut)
{
    *minOut = m_shapes[primitive.m_property].m_extents[dirIndex].m_min;
    *maxOut = m_shapes[primitive.m_property].m_extents[dirIndex].m_max;
}
