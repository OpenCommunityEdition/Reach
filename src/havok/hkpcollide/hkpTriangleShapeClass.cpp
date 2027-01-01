#include "havok/hkpcollide/hkpTriangleShapeClass.h"
#include <stddef.h>

hkInternalClassMember const hkpTriangleShape::Members[] =
{
    { "weldingInfo", 0, 0, 6, 0, 0, 0, offsetof(hkpTriangleShape, m_weldingInfo), 0 },
    { "weldingType", 0, hkpWeldingUtilityWeldingTypeEnum, 24, 4, 0, 0, offsetof(hkpTriangleShape, m_weldingType), 0 },
    { "isExtruded", 0, 0, 4, 0, 0, 0, offsetof(hkpTriangleShape, m_isExtruded), 0 },
    { "vertexA", 0, 0, 12, 0, 0, 0, offsetof(hkpTriangleShape, m_vertexA), 0 },
    { "vertexB", 0, 0, 12, 0, 0, 0, offsetof(hkpTriangleShape, m_vertexB), 0 },
    { "vertexC", 0, 0, 12, 0, 0, 0, offsetof(hkpTriangleShape, m_vertexC), 0 },
    { "extrusion", 0, 0, 12, 0, 0, 0, offsetof(hkpTriangleShape, m_extrusion), 0 }
};

static hkpTriangleShapeDefaultValues const hkpTriangleShapeDefaults =
{
    { -1, offsetof(hkpTriangleShapeDefaultValues, weldingType), -1, -1, -1, -1, -1 },
    6
};

hkClass const hkpTriangleShapeClass(
    "hkpTriangleShape", &hkpConvexShapeClass, sizeof(hkpTriangleShape), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpTriangleShape::Members), 7,
    &hkpTriangleShapeDefaults, 0, 0, 0);

hkClass const & hkpTriangleShape::staticClass()
{
    return hkpTriangleShapeClass;
}

void finishLoadedObjecthkpTriangleShape(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTriangleShape(flag);
}

void cleanupLoadedObjecthkpTriangleShape(void * object)
{
    static_cast<hkpTriangleShape *>(object)->~hkpTriangleShape();
}

void const * getVtablehkpTriangleShape()
{
    hkFinishLoadedObjectFlag flag;
    union
    {
        void const * vtable;
        char bytes[sizeof(hkpTriangleShape)];
    } storage;
    new (storage.bytes) hkpTriangleShape(flag);
    return storage.vtable;
}

hkTypeInfo const hkpTriangleShapeTypeInfo("hkpTriangleShape", finishLoadedObjecthkpTriangleShape, cleanupLoadedObjecthkpTriangleShape, getVtablehkpTriangleShape());
