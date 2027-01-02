#pragma section(".data$zz", read, write)
/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkpdynamics/hkpConstraintAtomClass.h"
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const hkpConstraintAtomAtomTypeEnumItems[] =
{
    { 0, "TYPE_INVALID" },
    { 1, "TYPE_BRIDGE" },
    { 2, "TYPE_SET_LOCAL_TRANSFORMS" },
    { 3, "TYPE_SET_LOCAL_TRANSLATIONS" },
    { 4, "TYPE_SET_LOCAL_ROTATIONS" },
    { 5, "TYPE_BALL_SOCKET" },
    { 6, "TYPE_STIFF_SPRING" },
    { 7, "TYPE_LIN" },
    { 8, "TYPE_LIN_SOFT" },
    { 9, "TYPE_LIN_LIMIT" },
    { 10, "TYPE_LIN_FRICTION" },
    { 11, "TYPE_LIN_MOTOR" },
    { 12, "TYPE_2D_ANG" },
    { 13, "TYPE_ANG" },
    { 14, "TYPE_ANG_LIMIT" },
    { 15, "TYPE_TWIST_LIMIT" },
    { 16, "TYPE_CONE_LIMIT" },
    { 17, "TYPE_ANG_FRICTION" },
    { 18, "TYPE_ANG_MOTOR" },
    { 19, "TYPE_RAGDOLL_MOTOR" },
    { 20, "TYPE_PULLEY" },
    { 21, "TYPE_OVERWRITE_PIVOT" },
    { 22, "TYPE_CONTACT" },
    { 23, "TYPE_MODIFIER_SOFT_CONTACT" },
    { 24, "TYPE_MODIFIER_MASS_CHANGER" },
    { 25, "TYPE_MODIFIER_VISCOUS_SURFACE" },
    { 26, "TYPE_MODIFIER_MOVING_SURFACE" },
    { 27, "TYPE_MODIFIER_IGNORE_CONSTRAINT" },
    { 28, "TYPE_MODIFIER_CENTER_OF_MASS_CHANGER" },
    { 29, "TYPE_MAX" }
};

static hkInternalClassEnumItem const hkpConstraintAtomCallbackRequestEnumItems[] =
{
    { 0, "CALLBACK_REQUEST_NONE" },
    { 1, "CALLBACK_REQUEST_NEW_CONTACT_POINT" },
    { 2, "CALLBACK_REQUEST_SETUP_PPU_ONLY" },
    { 4, "CALLBACK_REQUEST_SETUP_CALLBACK" },
    { 8, "CALLBACK_REQUEST_CONTACT_POINT_CALLBACK" }
};

static hkInternalClassEnum const hkpConstraintAtomEnums[] =
{
    { "AtomType", hkpConstraintAtomAtomTypeEnumItems, 30, 0, 0 },
    { "CallbackRequest", hkpConstraintAtomCallbackRequestEnumItems, 5, 0, 0 }
};

hkClassEnum const * hkpConstraintAtomAtomTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpConstraintAtomEnums[0]);
hkClassEnum const * hkpConstraintAtomCallbackRequestEnum = reinterpret_cast<hkClassEnum const *>(&hkpConstraintAtomEnums[1]);

static hkInternalClassMember const hkpConstraintAtomClass_Members[] =
{
    { "type", 0, hkpConstraintAtomAtomTypeEnum, 24, 6, 0, 0, offsetof(hkpConstraintAtom, m_type), 0 }
};

hkClass const hkpConstraintAtomClass(
    "hkpConstraintAtom", 0, sizeof(hkpConstraintAtom), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpConstraintAtomEnums), 2,
    reinterpret_cast<hkClassMember const *>(hkpConstraintAtomClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpConstraintAtom::staticClass()
{
    return hkpConstraintAtomClass;
}

void finishLoadedObjecthkpConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConstraintAtom(flag);
}

void cleanupLoadedObjecthkpConstraintAtom(void * object)
{
}

hkTypeInfo const hkpConstraintAtomTypeInfo("hkpConstraintAtom", finishLoadedObjecthkpConstraintAtom, cleanupLoadedObjecthkpConstraintAtom, 0);

static hkInternalClassMember const hkpBridgeConstraintAtomClass_Members[] =
{
    { "buildJacobianFunc", 0, 0, 20, 0, 0, 1024, offsetof(hkpBridgeConstraintAtom, m_buildJacobianFunc), 0 },
    { "constraintData", &hkpConstraintDataClass, 0, 20, 25, 0, 512, offsetof(hkpBridgeConstraintAtom, m_constraintData), 0 }
};

hkClass const hkpBridgeConstraintAtomClass(
    "hkpBridgeConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpBridgeConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBridgeConstraintAtomClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpBridgeConstraintAtom::staticClass()
{
    return hkpBridgeConstraintAtomClass;
}

void finishLoadedObjecthkpBridgeConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBridgeConstraintAtom(flag);
}

void cleanupLoadedObjecthkpBridgeConstraintAtom(void * object)
{
}

hkTypeInfo const hkpBridgeConstraintAtomTypeInfo("hkpBridgeConstraintAtom", finishLoadedObjecthkpBridgeConstraintAtom, cleanupLoadedObjecthkpBridgeConstraintAtom, 0);

static hkInternalClassMember const hkpBridgeAtomsClass_Members[] =
{
    { "bridgeAtom", &hkpBridgeConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpBridgeAtoms, m_bridgeAtom), 0 }
};

hkClass const hkpBridgeAtomsClass(
    "hkpBridgeAtoms", 0, sizeof(hkpBridgeAtoms), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBridgeAtomsClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpBridgeAtoms::staticClass()
{
    return hkpBridgeAtomsClass;
}

void finishLoadedObjecthkpBridgeAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBridgeAtoms(flag);
}

void cleanupLoadedObjecthkpBridgeAtoms(void * object)
{
}

hkTypeInfo const hkpBridgeAtomsTypeInfo("hkpBridgeAtoms", finishLoadedObjecthkpBridgeAtoms, cleanupLoadedObjecthkpBridgeAtoms, 0);

static hkInternalClassMember const hkpSimpleContactConstraintAtomClass_Members[] =
{
    { "sizeOfAllAtoms", 0, 0, 6, 0, 0, 0, offsetof(hkpSimpleContactConstraintAtom, m_sizeOfAllAtoms), 0 },
    { "numContactPoints", 0, 0, 6, 0, 0, 0, offsetof(hkpSimpleContactConstraintAtom, m_numContactPoints), 0 },
    { "numReservedContactPoints", 0, 0, 6, 0, 0, 0, offsetof(hkpSimpleContactConstraintAtom, m_numReservedContactPoints), 0 },
    { "numUserDatasForBodyA", 0, 0, 4, 0, 0, 0, offsetof(hkpSimpleContactConstraintAtom, m_numUserDatasForBodyA), 0 },
    { "numUserDatasForBodyB", 0, 0, 4, 0, 0, 0, offsetof(hkpSimpleContactConstraintAtom, m_numUserDatasForBodyB), 0 },
    { "contactPointPropertiesStriding", 0, 0, 4, 0, 0, 0, offsetof(hkpSimpleContactConstraintAtom, m_contactPointPropertiesStriding), 0 },
    { "maxNumContactPoints", 0, 0, 6, 0, 0, 0, offsetof(hkpSimpleContactConstraintAtom, m_maxNumContactPoints), 0 },
    { "info", &hkpSimpleContactConstraintDataInfoClass, 0, 25, 0, 0, 256, offsetof(hkpSimpleContactConstraintAtom, m_info), 0 }
};

hkClass const hkpSimpleContactConstraintAtomClass(
    "hkpSimpleContactConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpSimpleContactConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSimpleContactConstraintAtomClass_Members), 8,
    0, 0, 0, 0);

hkClass const & hkpSimpleContactConstraintAtom::staticClass()
{
    return hkpSimpleContactConstraintAtomClass;
}

void finishLoadedObjecthkpSimpleContactConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSimpleContactConstraintAtom(flag);
}

void cleanupLoadedObjecthkpSimpleContactConstraintAtom(void * object)
{
}

hkTypeInfo const hkpSimpleContactConstraintAtomTypeInfo("hkpSimpleContactConstraintAtom", finishLoadedObjecthkpSimpleContactConstraintAtom, cleanupLoadedObjecthkpSimpleContactConstraintAtom, 0);

namespace
{
    hkpBallSocketConstraintAtomDefaults const hkpBallSocketConstraintAtom_Default =
    {
        { -1, offsetof(hkpBallSocketConstraintAtomDefaults, stabilizationFactor), offsetof(hkpBallSocketConstraintAtomDefaults, maxImpulse) },
        hkUFloat8(1.0f),
        3.40282e38f
    };
}

static hkInternalClassMember const hkpBallSocketConstraintAtomClass_Members[] =
{
    { "bodiesToNotify", 0, 0, 4, 0, 0, 0, offsetof(hkpBallSocketConstraintAtom, m_bodiesToNotify), 0 },
    { "stabilizationFactor", 0, 0, 4, 0, 0, 0, offsetof(hkpBallSocketConstraintAtom, m_stabilizationFactor), 0 },
    { "maxImpulse", 0, 0, 11, 0, 0, 0, offsetof(hkpBallSocketConstraintAtom, m_maxImpulse), 0 }
};

hkClass const hkpBallSocketConstraintAtomClass(
    "hkpBallSocketConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpBallSocketConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpBallSocketConstraintAtomClass_Members), 3,
    &hkpBallSocketConstraintAtom_Default, 0, 0, 1);

hkClass const & hkpBallSocketConstraintAtom::staticClass()
{
    return hkpBallSocketConstraintAtomClass;
}

void finishLoadedObjecthkpBallSocketConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpBallSocketConstraintAtom(flag);
}

void cleanupLoadedObjecthkpBallSocketConstraintAtom(void * object)
{
}

hkTypeInfo const hkpBallSocketConstraintAtomTypeInfo("hkpBallSocketConstraintAtom", finishLoadedObjecthkpBallSocketConstraintAtom, cleanupLoadedObjecthkpBallSocketConstraintAtom, 0);

static hkInternalClassMember const hkpStiffSpringConstraintAtomClass_Members[] =
{
    { "length", 0, 0, 11, 0, 0, 0, offsetof(hkpStiffSpringConstraintAtom, m_length), 0 }
};

hkClass const hkpStiffSpringConstraintAtomClass(
    "hkpStiffSpringConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpStiffSpringConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpStiffSpringConstraintAtomClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpStiffSpringConstraintAtom::staticClass()
{
    return hkpStiffSpringConstraintAtomClass;
}

void finishLoadedObjecthkpStiffSpringConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpStiffSpringConstraintAtom(flag);
}

void cleanupLoadedObjecthkpStiffSpringConstraintAtom(void * object)
{
}

hkTypeInfo const hkpStiffSpringConstraintAtomTypeInfo("hkpStiffSpringConstraintAtom", finishLoadedObjecthkpStiffSpringConstraintAtom, cleanupLoadedObjecthkpStiffSpringConstraintAtom, 0);

static hkInternalClassMember const hkpSetLocalTransformsConstraintAtomClass_Members[] =
{
    { "transformA", 0, 0, 18, 0, 0, 0, offsetof(hkpSetLocalTransformsConstraintAtom, m_transformA), 0 },
    { "transformB", 0, 0, 18, 0, 0, 0, offsetof(hkpSetLocalTransformsConstraintAtom, m_transformB), 0 }
};

hkClass const hkpSetLocalTransformsConstraintAtomClass(
    "hkpSetLocalTransformsConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpSetLocalTransformsConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSetLocalTransformsConstraintAtomClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSetLocalTransformsConstraintAtom::staticClass()
{
    return hkpSetLocalTransformsConstraintAtomClass;
}

void finishLoadedObjecthkpSetLocalTransformsConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSetLocalTransformsConstraintAtom(flag);
}

void cleanupLoadedObjecthkpSetLocalTransformsConstraintAtom(void * object)
{
}

hkTypeInfo const hkpSetLocalTransformsConstraintAtomTypeInfo("hkpSetLocalTransformsConstraintAtom", finishLoadedObjecthkpSetLocalTransformsConstraintAtom, cleanupLoadedObjecthkpSetLocalTransformsConstraintAtom, 0);

static hkInternalClassMember const hkpSetLocalTranslationsConstraintAtomClass_Members[] =
{
    { "translationA", 0, 0, 12, 0, 0, 0, offsetof(hkpSetLocalTranslationsConstraintAtom, m_translationA), 0 },
    { "translationB", 0, 0, 12, 0, 0, 0, offsetof(hkpSetLocalTranslationsConstraintAtom, m_translationB), 0 }
};

hkClass const hkpSetLocalTranslationsConstraintAtomClass(
    "hkpSetLocalTranslationsConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpSetLocalTranslationsConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSetLocalTranslationsConstraintAtomClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSetLocalTranslationsConstraintAtom::staticClass()
{
    return hkpSetLocalTranslationsConstraintAtomClass;
}

void finishLoadedObjecthkpSetLocalTranslationsConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSetLocalTranslationsConstraintAtom(flag);
}

void cleanupLoadedObjecthkpSetLocalTranslationsConstraintAtom(void * object)
{
}

hkTypeInfo const hkpSetLocalTranslationsConstraintAtomTypeInfo("hkpSetLocalTranslationsConstraintAtom", finishLoadedObjecthkpSetLocalTranslationsConstraintAtom, cleanupLoadedObjecthkpSetLocalTranslationsConstraintAtom, 0);

static hkInternalClassMember const hkpSetLocalRotationsConstraintAtomClass_Members[] =
{
    { "rotationA", 0, 0, 15, 0, 0, 0, offsetof(hkpSetLocalRotationsConstraintAtom, m_rotationA), 0 },
    { "rotationB", 0, 0, 15, 0, 0, 0, offsetof(hkpSetLocalRotationsConstraintAtom, m_rotationB), 0 }
};

hkClass const hkpSetLocalRotationsConstraintAtomClass(
    "hkpSetLocalRotationsConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpSetLocalRotationsConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSetLocalRotationsConstraintAtomClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSetLocalRotationsConstraintAtom::staticClass()
{
    return hkpSetLocalRotationsConstraintAtomClass;
}

void finishLoadedObjecthkpSetLocalRotationsConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSetLocalRotationsConstraintAtom(flag);
}

void cleanupLoadedObjecthkpSetLocalRotationsConstraintAtom(void * object)
{
}

hkTypeInfo const hkpSetLocalRotationsConstraintAtomTypeInfo("hkpSetLocalRotationsConstraintAtom", finishLoadedObjecthkpSetLocalRotationsConstraintAtom, cleanupLoadedObjecthkpSetLocalRotationsConstraintAtom, 0);

static hkInternalClassMember const hkpOverwritePivotConstraintAtomClass_Members[] =
{
    { "copyToPivotBFromPivotA", 0, 0, 4, 0, 0, 0, offsetof(hkpOverwritePivotConstraintAtom, m_copyToPivotBFromPivotA), 0 }
};

hkClass const hkpOverwritePivotConstraintAtomClass(
    "hkpOverwritePivotConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpOverwritePivotConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpOverwritePivotConstraintAtomClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpOverwritePivotConstraintAtom::staticClass()
{
    return hkpOverwritePivotConstraintAtomClass;
}

void finishLoadedObjecthkpOverwritePivotConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpOverwritePivotConstraintAtom(flag);
}

void cleanupLoadedObjecthkpOverwritePivotConstraintAtom(void * object)
{
}

hkTypeInfo const hkpOverwritePivotConstraintAtomTypeInfo("hkpOverwritePivotConstraintAtom", finishLoadedObjecthkpOverwritePivotConstraintAtom, cleanupLoadedObjecthkpOverwritePivotConstraintAtom, 0);

static hkInternalClassMember const hkpLinConstraintAtomClass_Members[] =
{
    { "axisIndex", 0, 0, 4, 0, 0, 0, offsetof(hkpLinConstraintAtom, m_axisIndex), 0 }
};

hkClass const hkpLinConstraintAtomClass(
    "hkpLinConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpLinConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpLinConstraintAtomClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpLinConstraintAtom::staticClass()
{
    return hkpLinConstraintAtomClass;
}

void finishLoadedObjecthkpLinConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLinConstraintAtom(flag);
}

void cleanupLoadedObjecthkpLinConstraintAtom(void * object)
{
}

hkTypeInfo const hkpLinConstraintAtomTypeInfo("hkpLinConstraintAtom", finishLoadedObjecthkpLinConstraintAtom, cleanupLoadedObjecthkpLinConstraintAtom, 0);

static hkInternalClassMember const hkpLinSoftConstraintAtomClass_Members[] =
{
    { "axisIndex", 0, 0, 4, 0, 0, 0, offsetof(hkpLinSoftConstraintAtom, m_axisIndex), 0 },
    { "tau", 0, 0, 11, 0, 0, 0, offsetof(hkpLinSoftConstraintAtom, m_tau), 0 },
    { "damping", 0, 0, 11, 0, 0, 0, offsetof(hkpLinSoftConstraintAtom, m_damping), 0 }
};

hkClass const hkpLinSoftConstraintAtomClass(
    "hkpLinSoftConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpLinSoftConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpLinSoftConstraintAtomClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpLinSoftConstraintAtom::staticClass()
{
    return hkpLinSoftConstraintAtomClass;
}

void finishLoadedObjecthkpLinSoftConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLinSoftConstraintAtom(flag);
}

void cleanupLoadedObjecthkpLinSoftConstraintAtom(void * object)
{
}

hkTypeInfo const hkpLinSoftConstraintAtomTypeInfo("hkpLinSoftConstraintAtom", finishLoadedObjecthkpLinSoftConstraintAtom, cleanupLoadedObjecthkpLinSoftConstraintAtom, 0);

static hkInternalClassMember const hkpLinLimitConstraintAtomClass_Members[] =
{
    { "axisIndex", 0, 0, 4, 0, 0, 0, offsetof(hkpLinLimitConstraintAtom, m_axisIndex), 0 },
    { "min", 0, 0, 11, 0, 0, 0, offsetof(hkpLinLimitConstraintAtom, m_min), 0 },
    { "max", 0, 0, 11, 0, 0, 0, offsetof(hkpLinLimitConstraintAtom, m_max), 0 }
};

hkClass const hkpLinLimitConstraintAtomClass(
    "hkpLinLimitConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpLinLimitConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpLinLimitConstraintAtomClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpLinLimitConstraintAtom::staticClass()
{
    return hkpLinLimitConstraintAtomClass;
}

void finishLoadedObjecthkpLinLimitConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLinLimitConstraintAtom(flag);
}

void cleanupLoadedObjecthkpLinLimitConstraintAtom(void * object)
{
}

hkTypeInfo const hkpLinLimitConstraintAtomTypeInfo("hkpLinLimitConstraintAtom", finishLoadedObjecthkpLinLimitConstraintAtom, cleanupLoadedObjecthkpLinLimitConstraintAtom, 0);

static hkInternalClassMember const hkp2dAngConstraintAtomClass_Members[] =
{
    { "freeRotationAxis", 0, 0, 4, 0, 0, 0, offsetof(hkp2dAngConstraintAtom, m_freeRotationAxis), 0 }
};

hkClass const hkp2dAngConstraintAtomClass(
    "hkp2dAngConstraintAtom", &hkpConstraintAtomClass, sizeof(hkp2dAngConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkp2dAngConstraintAtomClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkp2dAngConstraintAtom::staticClass()
{
    return hkp2dAngConstraintAtomClass;
}

void finishLoadedObjecthkp2dAngConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkp2dAngConstraintAtom(flag);
}

void cleanupLoadedObjecthkp2dAngConstraintAtom(void * object)
{
}

hkTypeInfo const hkp2dAngConstraintAtomTypeInfo("hkp2dAngConstraintAtom", finishLoadedObjecthkp2dAngConstraintAtom, cleanupLoadedObjecthkp2dAngConstraintAtom, 0);

static hkInternalClassMember const hkpAngConstraintAtomClass_Members[] =
{
    { "firstConstrainedAxis", 0, 0, 4, 0, 0, 0, offsetof(hkpAngConstraintAtom, m_firstConstrainedAxis), 0 },
    { "numConstrainedAxes", 0, 0, 4, 0, 0, 0, offsetof(hkpAngConstraintAtom, m_numConstrainedAxes), 0 }
};

hkClass const hkpAngConstraintAtomClass(
    "hkpAngConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpAngConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpAngConstraintAtomClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpAngConstraintAtom::staticClass()
{
    return hkpAngConstraintAtomClass;
}

void finishLoadedObjecthkpAngConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpAngConstraintAtom(flag);
}

void cleanupLoadedObjecthkpAngConstraintAtom(void * object)
{
}

hkTypeInfo const hkpAngConstraintAtomTypeInfo("hkpAngConstraintAtom", finishLoadedObjecthkpAngConstraintAtom, cleanupLoadedObjecthkpAngConstraintAtom, 0);

static hkpAngLimitConstraintAtomDefaults const hkpAngLimitConstraintAtom_Default =
{
    { -1, -1, -1, -1, offsetof(hkpAngLimitConstraintAtomDefaults, angularLimitsTauFactor) },
    1.0f
};

static hkInternalClassMember const hkpAngLimitConstraintAtomClass_Members[] =
{
    { "isEnabled", 0, 0, 4, 0, 0, 0, offsetof(hkpAngLimitConstraintAtom, m_isEnabled), 0 },
    { "limitAxis", 0, 0, 4, 0, 0, 0, offsetof(hkpAngLimitConstraintAtom, m_limitAxis), 0 },
    { "minAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpAngLimitConstraintAtom, m_minAngle), 0 },
    { "maxAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpAngLimitConstraintAtom, m_maxAngle), 0 },
    { "angularLimitsTauFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpAngLimitConstraintAtom, m_angularLimitsTauFactor), 0 }
};

hkClass const hkpAngLimitConstraintAtomClass(
    "hkpAngLimitConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpAngLimitConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpAngLimitConstraintAtomClass_Members), 5,
    &hkpAngLimitConstraintAtom_Default, 0, 0, 0);

hkClass const & hkpAngLimitConstraintAtom::staticClass()
{
    return hkpAngLimitConstraintAtomClass;
}

void finishLoadedObjecthkpAngLimitConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpAngLimitConstraintAtom(flag);
}

void cleanupLoadedObjecthkpAngLimitConstraintAtom(void * object)
{
}

hkTypeInfo const hkpAngLimitConstraintAtomTypeInfo("hkpAngLimitConstraintAtom", finishLoadedObjecthkpAngLimitConstraintAtom, cleanupLoadedObjecthkpAngLimitConstraintAtom, 0);

static hkpTwistLimitConstraintAtomDefaults const hkpTwistLimitConstraintAtom_Default =
{
    { -1, -1, -1, -1, -1, offsetof(hkpTwistLimitConstraintAtomDefaults, angularLimitsTauFactor) },
    1.0f
};

static hkInternalClassMember const hkpTwistLimitConstraintAtomClass_Members[] =
{
    { "isEnabled", 0, 0, 4, 0, 0, 0, offsetof(hkpTwistLimitConstraintAtom, m_isEnabled), 0 },
    { "twistAxis", 0, 0, 4, 0, 0, 0, offsetof(hkpTwistLimitConstraintAtom, m_twistAxis), 0 },
    { "refAxis", 0, 0, 4, 0, 0, 0, offsetof(hkpTwistLimitConstraintAtom, m_refAxis), 0 },
    { "minAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpTwistLimitConstraintAtom, m_minAngle), 0 },
    { "maxAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpTwistLimitConstraintAtom, m_maxAngle), 0 },
    { "angularLimitsTauFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpTwistLimitConstraintAtom, m_angularLimitsTauFactor), 0 }
};

hkClass const hkpTwistLimitConstraintAtomClass(
    "hkpTwistLimitConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpTwistLimitConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpTwistLimitConstraintAtomClass_Members), 6,
    &hkpTwistLimitConstraintAtom_Default, 0, 0, 0);

hkClass const & hkpTwistLimitConstraintAtom::staticClass()
{
    return hkpTwistLimitConstraintAtomClass;
}

void finishLoadedObjecthkpTwistLimitConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpTwistLimitConstraintAtom(flag);
}

void cleanupLoadedObjecthkpTwistLimitConstraintAtom(void * object)
{
}

hkTypeInfo const hkpTwistLimitConstraintAtomTypeInfo("hkpTwistLimitConstraintAtom", finishLoadedObjecthkpTwistLimitConstraintAtom, cleanupLoadedObjecthkpTwistLimitConstraintAtom, 0);

static hkInternalClassEnumItem const hkpConeLimitConstraintAtomMeasurementModeEnumItems[] =
{
    { 0, "ZERO_WHEN_VECTORS_ALIGNED" },
    { 1, "ZERO_WHEN_VECTORS_PERPENDICULAR" }
};

static hkInternalClassEnum const hkpConeLimitConstraintAtomEnums[] =
{
    { "MeasurementMode", hkpConeLimitConstraintAtomMeasurementModeEnumItems, 2, 0, 0 }
};

hkClassEnum const * hkpConeLimitConstraintAtomMeasurementModeEnum = reinterpret_cast<hkClassEnum const *>(&hkpConeLimitConstraintAtomEnums[0]);

static hkpConeLimitConstraintAtomDefaults const hkpConeLimitConstraintAtom_Default =
{
    { -1, -1, -1, -1, offsetof(hkpConeLimitConstraintAtomDefaults, memOffsetToAngleOffset), -1, -1, offsetof(hkpConeLimitConstraintAtomDefaults, angularLimitsTauFactor) },
    1,
    1.0f
};

__declspec(allocate(".data$zz")) static hkInternalClassMember const hkpConeLimitConstraintAtomClass_Members[] =
{
    { "isEnabled", 0, 0, 4, 0, 0, 0, offsetof(hkpConeLimitConstraintAtom, m_isEnabled), 0 },
    { "twistAxisInA", 0, 0, 4, 0, 0, 0, offsetof(hkpConeLimitConstraintAtom, m_twistAxisInA), 0 },
    { "refAxisInB", 0, 0, 4, 0, 0, 0, offsetof(hkpConeLimitConstraintAtom, m_refAxisInB), 0 },
    { "angleMeasurementMode", 0, hkpConeLimitConstraintAtomMeasurementModeEnum, 24, 4, 0, 0, offsetof(hkpConeLimitConstraintAtom, m_angleMeasurementMode), 0 },
    { "memOffsetToAngleOffset", 0, 0, 4, 0, 0, 0, offsetof(hkpConeLimitConstraintAtom, m_memOffsetToAngleOffset), 0 },
    { "minAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpConeLimitConstraintAtom, m_minAngle), 0 },
    { "maxAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpConeLimitConstraintAtom, m_maxAngle), 0 },
    { "angularLimitsTauFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpConeLimitConstraintAtom, m_angularLimitsTauFactor), 0 }
};

hkClass const hkpConeLimitConstraintAtomClass(
    "hkpConeLimitConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpConeLimitConstraintAtom), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpConeLimitConstraintAtomEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpConeLimitConstraintAtomClass_Members), 8,
    &hkpConeLimitConstraintAtom_Default, 0, 0, 0);

hkClass const & hkpConeLimitConstraintAtom::staticClass()
{
    return hkpConeLimitConstraintAtomClass;
}

void finishLoadedObjecthkpConeLimitConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpConeLimitConstraintAtom(flag);
}

void cleanupLoadedObjecthkpConeLimitConstraintAtom(void * object)
{
}

hkTypeInfo const hkpConeLimitConstraintAtomTypeInfo("hkpConeLimitConstraintAtom", finishLoadedObjecthkpConeLimitConstraintAtom, cleanupLoadedObjecthkpConeLimitConstraintAtom, 0);

static hkInternalClassMember const hkpAngFrictionConstraintAtomClass_Members[] =
{
    { "isEnabled", 0, 0, 4, 0, 0, 0, offsetof(hkpAngFrictionConstraintAtom, m_isEnabled), 0 },
    { "firstFrictionAxis", 0, 0, 4, 0, 0, 0, offsetof(hkpAngFrictionConstraintAtom, m_firstFrictionAxis), 0 },
    { "numFrictionAxes", 0, 0, 4, 0, 0, 0, offsetof(hkpAngFrictionConstraintAtom, m_numFrictionAxes), 0 },
    { "maxFrictionTorque", 0, 0, 11, 0, 0, 0, offsetof(hkpAngFrictionConstraintAtom, m_maxFrictionTorque), 0 }
};

hkClass const hkpAngFrictionConstraintAtomClass(
    "hkpAngFrictionConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpAngFrictionConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpAngFrictionConstraintAtomClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpAngFrictionConstraintAtom::staticClass()
{
    return hkpAngFrictionConstraintAtomClass;
}

void finishLoadedObjecthkpAngFrictionConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpAngFrictionConstraintAtom(flag);
}

void cleanupLoadedObjecthkpAngFrictionConstraintAtom(void * object)
{
}

hkTypeInfo const hkpAngFrictionConstraintAtomTypeInfo("hkpAngFrictionConstraintAtom", finishLoadedObjecthkpAngFrictionConstraintAtom, cleanupLoadedObjecthkpAngFrictionConstraintAtom, 0);

static hkInternalClassMember const hkpAngMotorConstraintAtomClass_Members[] =
{
    { "isEnabled", 0, 0, 1, 0, 0, 0, offsetof(hkpAngMotorConstraintAtom, m_isEnabled), 0 },
    { "motorAxis", 0, 0, 4, 0, 0, 0, offsetof(hkpAngMotorConstraintAtom, m_motorAxis), 0 },
    { "initializedOffset", 0, 0, 5, 0, 0, 0, offsetof(hkpAngMotorConstraintAtom, m_initializedOffset), 0 },
    { "previousTargetAngleOffset", 0, 0, 5, 0, 0, 0, offsetof(hkpAngMotorConstraintAtom, m_previousTargetAngleOffset), 0 },
    { "correspondingAngLimitSolverResultOffset", 0, 0, 5, 0, 0, 0, offsetof(hkpAngMotorConstraintAtom, m_correspondingAngLimitSolverResultOffset), 0 },
    { "targetAngle", 0, 0, 11, 0, 0, 0, offsetof(hkpAngMotorConstraintAtom, m_targetAngle), 0 },
    { "motor", &hkpConstraintMotorClass, 0, 20, 25, 0, 0, offsetof(hkpAngMotorConstraintAtom, m_motor), 0 }
};

hkClass const hkpAngMotorConstraintAtomClass(
    "hkpAngMotorConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpAngMotorConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpAngMotorConstraintAtomClass_Members), 7,
    0, 0, 0, 0);

hkClass const & hkpAngMotorConstraintAtom::staticClass()
{
    return hkpAngMotorConstraintAtomClass;
}

void finishLoadedObjecthkpAngMotorConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpAngMotorConstraintAtom(flag);
}

void cleanupLoadedObjecthkpAngMotorConstraintAtom(void * object)
{
}

hkTypeInfo const hkpAngMotorConstraintAtomTypeInfo("hkpAngMotorConstraintAtom", finishLoadedObjecthkpAngMotorConstraintAtom, cleanupLoadedObjecthkpAngMotorConstraintAtom, 0);

static hkInternalClassMember const hkpRagdollMotorConstraintAtomClass_Members[] =
{
    { "isEnabled", 0, 0, 1, 0, 0, 0, offsetof(hkpRagdollMotorConstraintAtom, m_isEnabled), 0 },
    { "initializedOffset", 0, 0, 5, 0, 0, 0, offsetof(hkpRagdollMotorConstraintAtom, m_initializedOffset), 0 },
    { "previousTargetAnglesOffset", 0, 0, 5, 0, 0, 0, offsetof(hkpRagdollMotorConstraintAtom, m_previousTargetAnglesOffset), 0 },
    { "target_bRca", 0, 0, 14, 0, 0, 0, offsetof(hkpRagdollMotorConstraintAtom, m_target_bRca), 0 },
    { "motors", &hkpConstraintMotorClass, 0, 20, 25, 3, 0, offsetof(hkpRagdollMotorConstraintAtom, m_motors), 0 }
};

hkClass const hkpRagdollMotorConstraintAtomClass(
    "hkpRagdollMotorConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpRagdollMotorConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpRagdollMotorConstraintAtomClass_Members), 5,
    0, 0, 0, 0);

hkClass const & hkpRagdollMotorConstraintAtom::staticClass()
{
    return hkpRagdollMotorConstraintAtomClass;
}

void finishLoadedObjecthkpRagdollMotorConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpRagdollMotorConstraintAtom(flag);
}

void cleanupLoadedObjecthkpRagdollMotorConstraintAtom(void * object)
{
}

hkTypeInfo const hkpRagdollMotorConstraintAtomTypeInfo("hkpRagdollMotorConstraintAtom", finishLoadedObjecthkpRagdollMotorConstraintAtom, cleanupLoadedObjecthkpRagdollMotorConstraintAtom, 0);

static hkInternalClassMember const hkpLinFrictionConstraintAtomClass_Members[] =
{
    { "isEnabled", 0, 0, 4, 0, 0, 0, offsetof(hkpLinFrictionConstraintAtom, m_isEnabled), 0 },
    { "frictionAxis", 0, 0, 4, 0, 0, 0, offsetof(hkpLinFrictionConstraintAtom, m_frictionAxis), 0 },
    { "maxFrictionForce", 0, 0, 11, 0, 0, 0, offsetof(hkpLinFrictionConstraintAtom, m_maxFrictionForce), 0 }
};

hkClass const hkpLinFrictionConstraintAtomClass(
    "hkpLinFrictionConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpLinFrictionConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpLinFrictionConstraintAtomClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpLinFrictionConstraintAtom::staticClass()
{
    return hkpLinFrictionConstraintAtomClass;
}

void finishLoadedObjecthkpLinFrictionConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLinFrictionConstraintAtom(flag);
}

void cleanupLoadedObjecthkpLinFrictionConstraintAtom(void * object)
{
}

hkTypeInfo const hkpLinFrictionConstraintAtomTypeInfo("hkpLinFrictionConstraintAtom", finishLoadedObjecthkpLinFrictionConstraintAtom, cleanupLoadedObjecthkpLinFrictionConstraintAtom, 0);

static hkInternalClassMember const hkpLinMotorConstraintAtomClass_Members[] =
{
    { "isEnabled", 0, 0, 1, 0, 0, 0, offsetof(hkpLinMotorConstraintAtom, m_isEnabled), 0 },
    { "motorAxis", 0, 0, 4, 0, 0, 0, offsetof(hkpLinMotorConstraintAtom, m_motorAxis), 0 },
    { "initializedOffset", 0, 0, 5, 0, 0, 0, offsetof(hkpLinMotorConstraintAtom, m_initializedOffset), 0 },
    { "previousTargetPositionOffset", 0, 0, 5, 0, 0, 0, offsetof(hkpLinMotorConstraintAtom, m_previousTargetPositionOffset), 0 },
    { "targetPosition", 0, 0, 11, 0, 0, 0, offsetof(hkpLinMotorConstraintAtom, m_targetPosition), 0 },
    { "motor", &hkpConstraintMotorClass, 0, 20, 25, 0, 0, offsetof(hkpLinMotorConstraintAtom, m_motor), 0 }
};

hkClass const hkpLinMotorConstraintAtomClass(
    "hkpLinMotorConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpLinMotorConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpLinMotorConstraintAtomClass_Members), 6,
    0, 0, 0, 0);

hkClass const & hkpLinMotorConstraintAtom::staticClass()
{
    return hkpLinMotorConstraintAtomClass;
}

void finishLoadedObjecthkpLinMotorConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpLinMotorConstraintAtom(flag);
}

void cleanupLoadedObjecthkpLinMotorConstraintAtom(void * object)
{
}

hkTypeInfo const hkpLinMotorConstraintAtomTypeInfo("hkpLinMotorConstraintAtom", finishLoadedObjecthkpLinMotorConstraintAtom, cleanupLoadedObjecthkpLinMotorConstraintAtom, 0);

static hkInternalClassMember const hkpPulleyConstraintAtomClass_Members[] =
{
    { "fixedPivotAinWorld", 0, 0, 12, 0, 0, 0, offsetof(hkpPulleyConstraintAtom, m_fixedPivotAinWorld), 0 },
    { "fixedPivotBinWorld", 0, 0, 12, 0, 0, 0, offsetof(hkpPulleyConstraintAtom, m_fixedPivotBinWorld), 0 },
    { "ropeLength", 0, 0, 11, 0, 0, 0, offsetof(hkpPulleyConstraintAtom, m_ropeLength), 0 },
    { "leverageOnBodyB", 0, 0, 11, 0, 0, 0, offsetof(hkpPulleyConstraintAtom, m_leverageOnBodyB), 0 }
};

hkClass const hkpPulleyConstraintAtomClass(
    "hkpPulleyConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpPulleyConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPulleyConstraintAtomClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpPulleyConstraintAtom::staticClass()
{
    return hkpPulleyConstraintAtomClass;
}

void finishLoadedObjecthkpPulleyConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpPulleyConstraintAtom(flag);
}

void cleanupLoadedObjecthkpPulleyConstraintAtom(void * object)
{
}

hkTypeInfo const hkpPulleyConstraintAtomTypeInfo("hkpPulleyConstraintAtom", finishLoadedObjecthkpPulleyConstraintAtom, cleanupLoadedObjecthkpPulleyConstraintAtom, 0);

static hkInternalClassMember const hkpModifierConstraintAtomClass_Members[] =
{
    { "modifierAtomSize", 0, 0, 6, 0, 0, 256, offsetof(hkpModifierConstraintAtom, m_modifierAtomSize), 0 },
    { "childSize", 0, 0, 6, 0, 0, 0, offsetof(hkpModifierConstraintAtom, m_childSize), 0 },
    { "child", &hkpConstraintAtomClass, 0, 20, 25, 0, 0, offsetof(hkpModifierConstraintAtom, m_child), 0 },
    { "pad", 0, 0, 8, 0, 2, 0, offsetof(hkpModifierConstraintAtom, m_pad), 0 }
};

hkClass const hkpModifierConstraintAtomClass(
    "hkpModifierConstraintAtom", &hkpConstraintAtomClass, sizeof(hkpModifierConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpModifierConstraintAtomClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpModifierConstraintAtom::staticClass()
{
    return hkpModifierConstraintAtomClass;
}

void finishLoadedObjecthkpModifierConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpModifierConstraintAtom(flag);
}

void cleanupLoadedObjecthkpModifierConstraintAtom(void * object)
{
}

hkTypeInfo const hkpModifierConstraintAtomTypeInfo("hkpModifierConstraintAtom", finishLoadedObjecthkpModifierConstraintAtom, cleanupLoadedObjecthkpModifierConstraintAtom, 0);

static hkInternalClassMember const hkpSoftContactModifierConstraintAtomClass_Members[] =
{
    { "tau", 0, 0, 11, 0, 0, 0, offsetof(hkpSoftContactModifierConstraintAtom, m_tau), 0 },
    { "maxAcceleration", 0, 0, 11, 0, 0, 0, offsetof(hkpSoftContactModifierConstraintAtom, m_maxAcceleration), 0 }
};

hkClass const hkpSoftContactModifierConstraintAtomClass(
    "hkpSoftContactModifierConstraintAtom", &hkpModifierConstraintAtomClass, sizeof(hkpSoftContactModifierConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpSoftContactModifierConstraintAtomClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpSoftContactModifierConstraintAtom::staticClass()
{
    return hkpSoftContactModifierConstraintAtomClass;
}

void finishLoadedObjecthkpSoftContactModifierConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpSoftContactModifierConstraintAtom(flag);
}

void cleanupLoadedObjecthkpSoftContactModifierConstraintAtom(void * object)
{
}

hkTypeInfo const hkpSoftContactModifierConstraintAtomTypeInfo("hkpSoftContactModifierConstraintAtom", finishLoadedObjecthkpSoftContactModifierConstraintAtom, cleanupLoadedObjecthkpSoftContactModifierConstraintAtom, 0);

static hkInternalClassMember const hkpMassChangerModifierConstraintAtomClass_Members[] =
{
    { "factorA", 0, 0, 12, 0, 0, 0, offsetof(hkpMassChangerModifierConstraintAtom, m_factorA), 0 },
    { "factorB", 0, 0, 12, 0, 0, 0, offsetof(hkpMassChangerModifierConstraintAtom, m_factorB), 0 }
};

hkClass const hkpMassChangerModifierConstraintAtomClass(
    "hkpMassChangerModifierConstraintAtom", &hkpModifierConstraintAtomClass, sizeof(hkpMassChangerModifierConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMassChangerModifierConstraintAtomClass_Members), 2,
    0, 0, 0, 1);

hkClass const & hkpMassChangerModifierConstraintAtom::staticClass()
{
    return hkpMassChangerModifierConstraintAtomClass;
}

void finishLoadedObjecthkpMassChangerModifierConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMassChangerModifierConstraintAtom(flag);
}

void cleanupLoadedObjecthkpMassChangerModifierConstraintAtom(void * object)
{
}

hkTypeInfo const hkpMassChangerModifierConstraintAtomTypeInfo("hkpMassChangerModifierConstraintAtom", finishLoadedObjecthkpMassChangerModifierConstraintAtom, cleanupLoadedObjecthkpMassChangerModifierConstraintAtom, 0);

static hkInternalClassMember const hkpCenterOfMassChangerModifierConstraintAtomClass_Members[] =
{
    { "displacementA", 0, 0, 12, 0, 0, 0, offsetof(hkpCenterOfMassChangerModifierConstraintAtom, m_displacementA), 0 },
    { "displacementB", 0, 0, 12, 0, 0, 0, offsetof(hkpCenterOfMassChangerModifierConstraintAtom, m_displacementB), 0 }
};

hkClass const hkpCenterOfMassChangerModifierConstraintAtomClass(
    "hkpCenterOfMassChangerModifierConstraintAtom", &hkpModifierConstraintAtomClass, sizeof(hkpCenterOfMassChangerModifierConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpCenterOfMassChangerModifierConstraintAtomClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkpCenterOfMassChangerModifierConstraintAtom::staticClass()
{
    return hkpCenterOfMassChangerModifierConstraintAtomClass;
}

void finishLoadedObjecthkpCenterOfMassChangerModifierConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpCenterOfMassChangerModifierConstraintAtom(flag);
}

void cleanupLoadedObjecthkpCenterOfMassChangerModifierConstraintAtom(void * object)
{
}

hkTypeInfo const hkpCenterOfMassChangerModifierConstraintAtomTypeInfo("hkpCenterOfMassChangerModifierConstraintAtom", finishLoadedObjecthkpCenterOfMassChangerModifierConstraintAtom, cleanupLoadedObjecthkpCenterOfMassChangerModifierConstraintAtom, 0);

hkClass const hkpViscousSurfaceModifierConstraintAtomClass(
    "hkpViscousSurfaceModifierConstraintAtom", &hkpModifierConstraintAtomClass, sizeof(hkpViscousSurfaceModifierConstraintAtom), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

hkClass const & hkpViscousSurfaceModifierConstraintAtom::staticClass()
{
    return hkpViscousSurfaceModifierConstraintAtomClass;
}

void finishLoadedObjecthkpViscousSurfaceModifierConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpViscousSurfaceModifierConstraintAtom(flag);
}

void cleanupLoadedObjecthkpViscousSurfaceModifierConstraintAtom(void * object)
{
}

hkTypeInfo const hkpViscousSurfaceModifierConstraintAtomTypeInfo("hkpViscousSurfaceModifierConstraintAtom", finishLoadedObjecthkpViscousSurfaceModifierConstraintAtom, cleanupLoadedObjecthkpViscousSurfaceModifierConstraintAtom, 0);

static hkInternalClassMember const hkpMovingSurfaceModifierConstraintAtomClass_Members[] =
{
    { "velocity", 0, 0, 12, 0, 0, 0, offsetof(hkpMovingSurfaceModifierConstraintAtom, m_velocity), 0 }
};

hkClass const hkpMovingSurfaceModifierConstraintAtomClass(
    "hkpMovingSurfaceModifierConstraintAtom", &hkpModifierConstraintAtomClass, sizeof(hkpMovingSurfaceModifierConstraintAtom), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpMovingSurfaceModifierConstraintAtomClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpMovingSurfaceModifierConstraintAtom::staticClass()
{
    return hkpMovingSurfaceModifierConstraintAtomClass;
}

void finishLoadedObjecthkpMovingSurfaceModifierConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMovingSurfaceModifierConstraintAtom(flag);
}

void cleanupLoadedObjecthkpMovingSurfaceModifierConstraintAtom(void * object)
{
}

hkTypeInfo const hkpMovingSurfaceModifierConstraintAtomTypeInfo("hkpMovingSurfaceModifierConstraintAtom", finishLoadedObjecthkpMovingSurfaceModifierConstraintAtom, cleanupLoadedObjecthkpMovingSurfaceModifierConstraintAtom, 0);

hkClass const hkpIgnoreModifierConstraintAtomClass(
    "hkpIgnoreModifierConstraintAtom", &hkpModifierConstraintAtomClass, sizeof(hkpIgnoreModifierConstraintAtom), 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0);

hkClass const & hkpIgnoreModifierConstraintAtom::staticClass()
{
    return hkpIgnoreModifierConstraintAtomClass;
}

void finishLoadedObjecthkpIgnoreModifierConstraintAtom(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpIgnoreModifierConstraintAtom(flag);
}

void cleanupLoadedObjecthkpIgnoreModifierConstraintAtom(void * object)
{
}

hkTypeInfo const hkpIgnoreModifierConstraintAtomTypeInfo("hkpIgnoreModifierConstraintAtom", finishLoadedObjecthkpIgnoreModifierConstraintAtom, cleanupLoadedObjecthkpIgnoreModifierConstraintAtom, 0);

/* ---------- private code */
