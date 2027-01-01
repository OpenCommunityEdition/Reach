#include "havok/hkpdynamics/hkpMotionClass.h"
#include <stddef.h>

static hkInternalClassEnumItem const MotionTypeItems[] =
{
    { hkpMotion::MOTION_INVALID, "MOTION_INVALID" },
    { hkpMotion::MOTION_DYNAMIC, "MOTION_DYNAMIC" },
    { hkpMotion::MOTION_SPHERE_INERTIA, "MOTION_SPHERE_INERTIA" },
    { hkpMotion::MOTION_BOX_INERTIA, "MOTION_BOX_INERTIA" },
    { hkpMotion::MOTION_KEYFRAMED, "MOTION_KEYFRAMED" },
    { hkpMotion::MOTION_FIXED, "MOTION_FIXED" },
    { hkpMotion::MOTION_THIN_BOX_INERTIA, "MOTION_THIN_BOX_INERTIA" },
    { hkpMotion::MOTION_CHARACTER, "MOTION_CHARACTER" },
    { hkpMotion::MOTION_MAX_ID, "MOTION_MAX_ID" },
};

static hkInternalClassEnum const hkpMotionEnums[] =
{
    { "MotionType", MotionTypeItems, 9, 0, 0 }
};

hkClassEnum const * const hkpMotionMotionTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpMotionEnums[0]);

static hkDataObjectTypeAttribute const savedMotionType = { "hkpMotion" };
static hkCustomAttributes::Attribute const savedMotionAttributes[] =
{
    { "hk.DataObjectType", &savedMotionType, &hkDataObjectTypeAttributeClass }
};
static hkCustomAttributes const savedMotionAttributeList = { savedMotionAttributes, 1 };

static hkInternalClassMember hkpMotionClass_Members[] =
{
    { "type", 0, hkpMotionMotionTypeEnum, 24, 4, 0, 0, offsetof(hkpMotion, m_type), 0 },
    { "deactivationIntegrateCounter", 0, 0, 4, 0, 0, 0, offsetof(hkpMotion, m_deactivationIntegrateCounter), 0 },
    { "deactivationNumInactiveFrames", 0, 0, 6, 0, 2, 0, offsetof(hkpMotion, m_deactivationNumInactiveFrames), 0 },
    { "motionState", &hkMotionStateClass, 0, 25, 0, 0, 0, offsetof(hkpMotion, m_motionState), 0 },
    { "inertiaAndMassInv", 0, 0, 12, 0, 0, 0, offsetof(hkpMotion, m_inertiaAndMassInv), 0 },
    { "linearVelocity", 0, 0, 12, 0, 0, 0, offsetof(hkpMotion, m_linearVelocity), 0 },
    { "angularVelocity", 0, 0, 12, 0, 0, 0, offsetof(hkpMotion, m_angularVelocity), 0 },
    { "deactivationRefPosition", 0, 0, 12, 0, 2, 0, offsetof(hkpMotion, m_deactivationRefPosition), 0 },
    { "deactivationRefOrientation", 0, 0, 8, 0, 2, 0, offsetof(hkpMotion, m_deactivationRefOrientation), 0 },
    { "savedMotion", &hkpMaxSizeMotionClass, 0, 20, 25, 0, 0, offsetof(hkpMotion, m_savedMotion), &savedMotionAttributeList },
    { "savedQualityTypeIndex", 0, 0, 6, 0, 0, 0, offsetof(hkpMotion, m_savedQualityTypeIndex), 0 },
    { "gravityFactor", 0, 0, 32, 0, 0, 0, offsetof(hkpMotion, m_gravityFactor), 0 },
};

hkClass const hkpMotionClass(
    "hkpMotion", &hkReferencedObjectClass, sizeof(hkpMotion), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpMotionEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpMotionClass_Members), 12,
    0, 0, 0, 3);
