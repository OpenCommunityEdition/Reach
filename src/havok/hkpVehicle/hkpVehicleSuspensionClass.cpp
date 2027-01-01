/* ---------- headers */

#define HK_SOURCE_ROOT "d:\\build\\20090926_024535\\Source\\"

#include "havok\hkpVehicle\hkpVehicleSuspensionClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember hkpVehicleSuspensionSuspensionWheelParametersClass_Members[] =
{
    { "hardpointChassisSpace", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleSuspension::SuspensionWheelParameters, m_hardpointChassisSpace), 0 },
    { "directionChassisSpace", 0, 0, 12, 0, 0, 0, offsetof(hkpVehicleSuspension::SuspensionWheelParameters, m_directionChassisSpace), 0 },
    { "length", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleSuspension::SuspensionWheelParameters, m_length), 0 },
};

hkClass const hkpVehicleSuspensionSuspensionWheelParametersClass(
    "hkpVehicleSuspensionSuspensionWheelParameters", 0, sizeof(hkpVehicleSuspension::SuspensionWheelParameters), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleSuspensionSuspensionWheelParametersClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpVehicleSuspension::SuspensionWheelParameters::staticClass()
{
    return hkpVehicleSuspensionSuspensionWheelParametersClass;
}

void cleanupLoadedObjecthkpVehicleSuspensionSuspensionWheelParameters(void * object)
{
    static_cast<hkpVehicleSuspension::SuspensionWheelParameters *>(object)->~SuspensionWheelParameters();
}

hkTypeInfo const hkpVehicleSuspensionSuspensionWheelParametersTypeInfo(
    "hkpVehicleSuspensionSuspensionWheelParameters", 0,
    cleanupLoadedObjecthkpVehicleSuspensionSuspensionWheelParameters, 0);

static hkInternalClassMember hkpVehicleSuspensionClass_Members[] =
{
    { "wheelParams", &hkpVehicleSuspensionSuspensionWheelParametersClass, 0, 22, 25, 0, 0, offsetof(hkpVehicleSuspension, m_wheelParams), 0 },
};

hkClass const hkpVehicleSuspensionClass(
    "hkpVehicleSuspension", &hkReferencedObjectClass, sizeof(hkpVehicleSuspension), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleSuspensionClass_Members), 1, 0, 0, 0, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpVehicleSuspensionSuspensionWheelParametersClass; // "?hkpVehicleSuspensionSuspensionWheelParametersClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleSuspensionSuspensionWheelParametersTypeInfo; // "?hkpVehicleSuspensionSuspensionWheelParametersTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleSuspensionClass; // "?hkpVehicleSuspensionClass@@3VhkClass@@B"

// public: static class hkClass const & hkpVehicleSuspension::SuspensionWheelParameters::staticClass(void);
// void cleanupLoadedObjecthkpVehicleSuspensionSuspensionWheelParameters(void *);

//public: static class hkClass const & hkpVehicleSuspension::SuspensionWheelParameters::staticClass(void)
//{
//    mangled_ppc("?staticClass@SuspensionWheelParameters@hkpVehicleSuspension@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpVehicleSuspensionSuspensionWheelParameters(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleSuspensionSuspensionWheelParameters@@YAXPAX@Z");
//};

