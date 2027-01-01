/* ---------- headers */

#include "havok\hkpcollide\hkpShapeContainer.h"
#include "havok\hkbase\hkError.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Shape\\hkpShapeContainer.cpp"

/* ---------- public code */

unsigned int hkpShapeContainer::getCollisionFilterInfo(hkpShapeKey key) const
{
    return 0;
}

int hkpShapeContainer::getNumChildShapes() const
{
    int count = 0;
    for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
    {
        ++count;
    }

    return count;
}

hkpShape const * hkpSingleShapeContainer::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
    HK_ASSERT2(0xdb10e5f9, key == 0, "The shape key does not belong to this container");
    return m_childShape;
}
