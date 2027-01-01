#include "havok/hkpcollide/hkpCdBodyClass.h"
#include <stddef.h>

hkInternalClassMember const hkpCdBody::Members[] =
{
    { "shape", &hkpShapeClass, 0, 20, 25, 0, 0, offsetof(hkpCdBody, m_shape), 0 },
    { "shapeKey", 0, 0, 8, 0, 0, 0, offsetof(hkpCdBody, m_shapeKey), 0 },
    { "motion", 0, 0, 20, 0, 0, 1024, offsetof(hkpCdBody, m_motion), 0 },
    { "parent", &hkpCdBodyClass, 0, 20, 25, 0, 1024, offsetof(hkpCdBody, m_parent), 0 },
};

hkClass const hkpCdBodyClass(
    "hkpCdBody", 0, sizeof(hkpCdBody), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpCdBody::Members),
    sizeof(hkpCdBody::Members) / sizeof(hkpCdBody::Members[0]), 0, 0, 0, 1);

hkClass const & hkpCdBody::staticClass()
{
    return hkpCdBodyClass;
}

void cleanupLoadedObjecthkpCdBody(void * object)
{
    static_cast<hkpCdBody *>(object)->~hkpCdBody();
}

hkTypeInfo const hkpCdBodyTypeInfo("hkpCdBody", 0, cleanupLoadedObjecthkpCdBody, 0);
