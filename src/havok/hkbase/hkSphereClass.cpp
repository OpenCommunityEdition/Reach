#include "havok/hkbase/hkSphereClass.h"
#include <stddef.h>

hkInternalClassMember const hkSphere::Members[] =
{
    { "pos", 0, 0, 12, 0, 0, 0, offsetof(hkSphere, m_pos), 0 },
};

hkClass const hkSphereClass(
    "hkSphere", 0, sizeof(hkSphere), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkSphere::Members),
    sizeof(hkSphere::Members) / sizeof(hkSphere::Members[0]), 0, 0, 0, 0);

hkClass const & hkSphere::staticClass()
{
    return hkSphereClass;
}

void cleanupLoadedObjecthkSphere(void * object)
{
    static_cast<hkSphere *>(object)->~hkSphere();
}

hkTypeInfo const hkSphereTypeInfo("hkSphere", 0, cleanupLoadedObjecthkSphere, 0);
