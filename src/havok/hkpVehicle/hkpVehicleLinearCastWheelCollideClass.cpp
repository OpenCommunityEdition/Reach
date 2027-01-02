/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleLinearCastWheelCollideClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember const hkpVehicleLinearCastWheelCollideWheelStateClass_Members[] =
{
    { "phantom", &hkpAabbPhantomClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide::WheelState, m_phantom), 0 },
    { "shape", &hkpShapeClass, 0, 20, 25, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide::WheelState, m_shape), 0 },
    { "transform", 0, 0, 18, 0, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide::WheelState, m_transform), 0 },
    { "to", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide::WheelState, m_to), 0 },
};

hkClass const hkpVehicleLinearCastWheelCollideWheelStateClass(
    "hkpVehicleLinearCastWheelCollideWheelState", 0, sizeof(hkpVehicleLinearCastWheelCollide::WheelState), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleLinearCastWheelCollideWheelStateClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpVehicleLinearCastWheelCollide::WheelState::staticClass()
{
    return hkpVehicleLinearCastWheelCollideWheelStateClass;
}

void cleanupLoadedObjecthkpVehicleLinearCastWheelCollideWheelState(void * object)
{
}

hkTypeInfo const hkpVehicleLinearCastWheelCollideWheelStateTypeInfo(
    "hkpVehicleLinearCastWheelCollideWheelState",
    0,
    cleanupLoadedObjecthkpVehicleLinearCastWheelCollideWheelState,
    0);

static hkInternalClassMember const hkpVehicleLinearCastWheelCollideClass_Members[] =
{
    { "wheelCollisionFilterInfo", 0, 0, 8, 0, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide, m_wheelCollisionFilterInfo), 0 },
    { "wheelStates", &hkpVehicleLinearCastWheelCollideWheelStateClass, 0, 22, 25, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide, m_wheelStates), 0 },
    { "rejectChassisListener", &hkpRejectChassisListenerClass, 0, 25, 0, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide, m_rejectChassisListener), 0 },
    { "maxExtraPenetration", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide, m_maxExtraPenetration), 0 },
    { "startPointTolerance", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleLinearCastWheelCollide, m_startPointTolerance), 0 },
};

hkClass const hkpVehicleLinearCastWheelCollideClass(
    "hkpVehicleLinearCastWheelCollide", &hkpVehicleWheelCollideClass, sizeof(hkpVehicleLinearCastWheelCollide), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleLinearCastWheelCollideClass_Members), 5,
    0, 0, 0, 0);

hkClass const & hkpVehicleLinearCastWheelCollide::staticClass()
{
    return hkpVehicleLinearCastWheelCollideClass;
}

void finishLoadedObjecthkpVehicleLinearCastWheelCollide(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleLinearCastWheelCollide(flag);
}

void cleanupLoadedObjecthkpVehicleLinearCastWheelCollide(void * object)
{
    static_cast<hkpVehicleLinearCastWheelCollide *>(object)->~hkpVehicleLinearCastWheelCollide();
}

void const * getVtablehkpVehicleLinearCastWheelCollide()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleLinearCastWheelCollide)];
    } storage;
    new (storage.bytes) hkpVehicleLinearCastWheelCollide(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleLinearCastWheelCollideTypeInfo(
    "hkpVehicleLinearCastWheelCollide",
    finishLoadedObjecthkpVehicleLinearCastWheelCollide,
    cleanupLoadedObjecthkpVehicleLinearCastWheelCollide,
    getVtablehkpVehicleLinearCastWheelCollide());

/* ---------- private code */
