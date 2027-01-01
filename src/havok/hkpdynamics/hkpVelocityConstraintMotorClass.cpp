/* ---------- headers */

#include "havok\hkpdynamics\hkpVelocityConstraintMotorClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

#include "havok/hkbase/hkMemoryRouter.h"

hkpConstraintMotor::hkpConstraintMotor(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag)
{
}

hkpLimitedForceConstraintMotor::hkpLimitedForceConstraintMotor(hkFinishLoadedObjectFlag flag)
    : hkpConstraintMotor(flag)
{
}

hkpVelocityConstraintMotor::hkpVelocityConstraintMotor(hkFinishLoadedObjectFlag flag)
    : hkpLimitedForceConstraintMotor(flag)
{
}

void * hkpLimitedForceConstraintMotor::operator new(unsigned int, void * storage)
{
    return storage;
}

void hkpConstraintMotor::operator delete(void * p)
{
    hkpConstraintMotor * object = static_cast<hkpConstraintMotor *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

void hkpLimitedForceConstraintMotor::operator delete(void * p)
{
    hkpLimitedForceConstraintMotor * object = static_cast<hkpLimitedForceConstraintMotor *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

static hkInternalClassMember const hkpVelocityConstraintMotorClass_Members[] =
{
    { "tau", 0, 0, 11, 0, 0, 0, offsetof(hkpVelocityConstraintMotor, m_tau), 0 },
    { "velocityTarget", 0, 0, 11, 0, 0, 0, offsetof(hkpVelocityConstraintMotor, m_velocityTarget), 0 },
    { "useVelocityTargetFromConstraintTargets", 0, 0, 1, 0, 0, 0, offsetof(hkpVelocityConstraintMotor, m_useVelocityTargetFromConstraintTargets), 0 }
};

hkClass const hkpVelocityConstraintMotorClass(
    "hkpVelocityConstraintMotor", &hkpLimitedForceConstraintMotorClass, sizeof(hkpVelocityConstraintMotor), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVelocityConstraintMotorClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpVelocityConstraintMotor::staticClass()
{
    return hkpVelocityConstraintMotorClass;
}

void finishLoadedObjecthkpVelocityConstraintMotor(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVelocityConstraintMotor(flag);
}

void cleanupLoadedObjecthkpVelocityConstraintMotor(void * object)
{
    static_cast<hkpVelocityConstraintMotor *>(object)->~hkpVelocityConstraintMotor();
}

void const * getVtablehkpVelocityConstraintMotor()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVelocityConstraintMotor)];
    } storage;
    new (storage.bytes) hkpVelocityConstraintMotor(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVelocityConstraintMotorTypeInfo("hkpVelocityConstraintMotor", finishLoadedObjecthkpVelocityConstraintMotor, cleanupLoadedObjecthkpVelocityConstraintMotor, getVtablehkpVelocityConstraintMotor());


