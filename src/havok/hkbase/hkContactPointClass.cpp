#include "havok/hkbase/hkContactPointClass.h"
#include <stddef.h>

hkInternalClassMember const hkContactPoint::Members[] =
{
    { "position", 0, 0, 12, 0, 0, 0, offsetof(hkContactPoint, m_position), 0 },
    { "separatingNormal", 0, 0, 12, 0, 0, 0, offsetof(hkContactPoint, m_separatingNormal), 0 },
};

hkClass const hkContactPointClass(
    "hkContactPoint", 0, sizeof(hkContactPoint), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkContactPoint::Members),
    sizeof(hkContactPoint::Members) / sizeof(hkContactPoint::Members[0]), 0, 0, 0, 0);

hkClass const & hkContactPoint::staticClass()
{
    return hkContactPointClass;
}

void cleanupLoadedObjecthkContactPoint(void * object)
{
    static_cast<hkContactPoint *>(object)->~hkContactPoint();
}

hkTypeInfo const hkContactPointTypeInfo("hkContactPoint", 0, cleanupLoadedObjecthkContactPoint, 0);
