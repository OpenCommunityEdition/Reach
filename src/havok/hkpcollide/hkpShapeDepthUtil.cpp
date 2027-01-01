/* ---------- headers */

#include "havok/hkpcollide/hkpShapeDepthUtil.h"
#include "havok/hkbase/hkMath.h"

/* ---------- constants */

#define HK_FILE ".\\Util\\ShapeDepth\\hkpShapeDepthUtil.cpp"

/* ---------- public code */

unsigned char hkpShapeDepthUtil::getShapeDepth(hkpShape const * shape)
{
    hkpShapeContainer const * container = shape->getContainer();
    if (container)
    {
        unsigned char maxChildDepth = 0;
        hkpShapeContainer::ShapeBuffer buffer;

        for (hkpShapeKey key = container->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = container->getNextKey(key))
        {
            hkpShape const * childShape = container->getChildShape(key, buffer);
            maxChildDepth = hkMath::max2(getShapeDepth(childShape), maxChildDepth);
        }

        // One level is added for this container.
        HK_ASSERT2(0x95bd1a2e, maxChildDepth != 255, "Shape is too deep.");
        return maxChildDepth + 1;
    }
    else
    {
        return 0;
    }
}
