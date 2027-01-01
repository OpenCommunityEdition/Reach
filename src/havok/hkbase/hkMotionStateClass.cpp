#include "havok/hkbase/hkMotionStateClass.h"
#include <stddef.h>

hkInternalClassMember const hkMotionState::Members[] =
{
    { "transform", 0, 0, 18, 0, 0, 0, offsetof(hkMotionState, m_transform), 0 },
    { "sweptTransform", &hkSweptTransformClass, 0, 25, 0, 0, 0, offsetof(hkMotionState, m_sweptTransform), 0 },
    { "deltaAngle", 0, 0, 12, 0, 0, 0, offsetof(hkMotionState, m_deltaAngle), 0 },
    { "objectRadius", 0, 0, 11, 0, 0, 0, offsetof(hkMotionState, m_objectRadius), 0 },
    { "linearDamping", 0, 0, 11, 0, 0, 0, offsetof(hkMotionState, m_linearDamping), 0 },
    { "angularDamping", 0, 0, 11, 0, 0, 0, offsetof(hkMotionState, m_angularDamping), 0 },
    { "maxLinearVelocity", 0, 0, 4, 0, 0, 0, offsetof(hkMotionState, m_maxLinearVelocity), 0 },
    { "maxAngularVelocity", 0, 0, 4, 0, 0, 0, offsetof(hkMotionState, m_maxAngularVelocity), 0 },
    { "deactivationClass", 0, 0, 4, 0, 0, 0, offsetof(hkMotionState, m_deactivationClass), 0 },
};

hkClass const hkMotionStateClass(
    "hkMotionState", 0, sizeof(hkMotionState), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMotionState::Members),
    sizeof(hkMotionState::Members) / sizeof(hkMotionState::Members[0]), 0, 0, 0, 0);

hkClass const & hkMotionState::staticClass()
{
    return hkMotionStateClass;
}

void cleanupLoadedObjecthkMotionState(void * object)
{
    static_cast<hkMotionState *>(object)->~hkMotionState();
}

hkTypeInfo const hkMotionStateTypeInfo("hkMotionState", 0, cleanupLoadedObjecthkMotionState, 0);
