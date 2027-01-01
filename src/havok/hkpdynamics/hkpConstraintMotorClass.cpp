/* ---------- headers */

#include "havok\hkpdynamics\hkpConstraintMotorClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassEnumItem const MotorTypeItems[] =
{
    { hkpConstraintMotor::TYPE_INVALID, "TYPE_INVALID" },
    { hkpConstraintMotor::TYPE_POSITION, "TYPE_POSITION" },
    { hkpConstraintMotor::TYPE_VELOCITY, "TYPE_VELOCITY" },
    { hkpConstraintMotor::TYPE_SPRING_DAMPER, "TYPE_SPRING_DAMPER" },
    { hkpConstraintMotor::TYPE_CALLBACK, "TYPE_CALLBACK" },
    { hkpConstraintMotor::TYPE_MAX, "TYPE_MAX" }
};

static hkInternalClassEnum const hkpConstraintMotorEnums[] =
{
    { "MotorType", MotorTypeItems, 6, 0, 0 }
};

hkClassEnum const * hkpConstraintMotorMotorTypeEnum = reinterpret_cast<hkClassEnum const *>(hkpConstraintMotorEnums);

static hkInternalClassMember hkpConstraintMotorClass_Members[] =
{
    { "type", 0, hkpConstraintMotorMotorTypeEnum, 24, 3, 0, 0, offsetof(hkpConstraintMotor, m_type), 0 }
};

hkClass const hkpConstraintMotorClass(
    "hkpConstraintMotor", &hkReferencedObjectClass, sizeof(hkpConstraintMotor), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpConstraintMotorEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpConstraintMotorClass_Members), 1,
    0, 0, 0, 0);

/* ---------- reverse engineering */

// class hkClassEnum const *const hkpConstraintMotorMotorTypeEnum; // "?hkpConstraintMotorMotorTypeEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpConstraintMotorClass; // "?hkpConstraintMotorClass@@3VhkClass@@B"

