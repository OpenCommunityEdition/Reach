#include "havok/hkbase/hkSweptTransformClass.h"
#include <stddef.h>

static hkInternalClassMember const hkSweptTransformMembers[] =
{
    { "centerOfMass0", 0, 0, 12, 0, 0, 0, offsetof(hkSweptTransform, m_centerOfMass0), 0 },
    { "centerOfMass1", 0, 0, 12, 0, 0, 0, offsetof(hkSweptTransform, m_centerOfMass1), 0 },
    { "rotation0", 0, 0, 13, 0, 0, 0, offsetof(hkSweptTransform, m_rotation0), 0 },
    { "rotation1", 0, 0, 13, 0, 0, 0, offsetof(hkSweptTransform, m_rotation1), 0 },
    { "centerOfMassLocal", 0, 0, 12, 0, 0, 0, offsetof(hkSweptTransform, m_centerOfMassLocal), 0 },
};

hkClass const hkSweptTransformClass(
    "hkSweptTransform", 0, sizeof(hkSweptTransform), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkSweptTransformMembers),
    sizeof(hkSweptTransformMembers) / sizeof(hkSweptTransformMembers[0]), 0, 0, 0, 0);

hkClass const & hkSweptTransform::staticClass()
{
    return hkSweptTransformClass;
}

void cleanupLoadedObjecthkSweptTransform(void * object)
{
    static_cast<hkSweptTransform *>(object)->~hkSweptTransform();
}

hkTypeInfo const hkSweptTransformTypeInfo("hkSweptTransform", 0, cleanupLoadedObjecthkSweptTransform, 0);
