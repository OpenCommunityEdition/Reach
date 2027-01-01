/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleFrictionClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember hkpVehicleFrictionDescriptionAxisDescriptionClass_Members[] =
{
    { "frictionCircleYtab", 0, 0, 11, 0, 16, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_frictionCircleYtab), 0 },
    { "xStep", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_xStep), 0 },
    { "xStart", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_xStart), 0 },
    { "wheelSurfaceInertia", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_wheelSurfaceInertia), 0 },
    { "wheelSurfaceInertiaInv", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_wheelSurfaceInertiaInv), 0 },
    { "wheelChassisMassRatio", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_wheelChassisMassRatio), 0 },
    { "wheelRadius", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_wheelRadius), 0 },
    { "wheelRadiusInv", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_wheelRadiusInv), 0 },
    { "wheelDownForceFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_wheelDownForceFactor), 0 },
    { "wheelDownForceSumFactor", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription::AxisDescription, m_wheelDownForceSumFactor), 0 },
};

hkClass const hkpVehicleFrictionDescriptionAxisDescriptionClass(
    "hkpVehicleFrictionDescriptionAxisDescription", 0, sizeof(hkpVehicleFrictionDescription::AxisDescription), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleFrictionDescriptionAxisDescriptionClass_Members), 10, 0, 0, 0, 0);

hkClass const & hkpVehicleFrictionDescription::AxisDescription::staticClass()
{
    return hkpVehicleFrictionDescriptionAxisDescriptionClass;
}

void cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription(void * object)
{
    static_cast<hkpVehicleFrictionDescription::AxisDescription *>(object)->~AxisDescription();
}

hkTypeInfo const hkpVehicleFrictionDescriptionAxisDescriptionTypeInfo(
    "hkpVehicleFrictionDescriptionAxisDescription", 0,
    cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription, 0);

static hkInternalClassMember hkpVehicleFrictionDescriptionClass_Members[] =
{
    { "wheelDistance", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription, m_wheelDistance), 0 },
    { "chassisMassInv", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionDescription, m_chassisMassInv), 0 },
    { "axleDescr", &hkpVehicleFrictionDescriptionAxisDescriptionClass, 0, 25, 0, 2, 0, offsetof(hkpVehicleFrictionDescription, m_axleDescr), 0 },
};

hkClass const hkpVehicleFrictionDescriptionClass(
    "hkpVehicleFrictionDescription", 0, sizeof(hkpVehicleFrictionDescription), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleFrictionDescriptionClass_Members), 3, 0, 0, 0, 0);

hkClass const & hkpVehicleFrictionDescription::staticClass()
{
    return hkpVehicleFrictionDescriptionClass;
}

void cleanupLoadedObjecthkpVehicleFrictionDescription(void * object)
{
    static_cast<hkpVehicleFrictionDescription *>(object)->~hkpVehicleFrictionDescription();
}

hkTypeInfo const hkpVehicleFrictionDescriptionTypeInfo(
    "hkpVehicleFrictionDescription", 0,
    cleanupLoadedObjecthkpVehicleFrictionDescription, 0);

static hkInternalClassMember hkpVehicleFrictionStatusAxisStatusClass_Members[] =
{
    { "forward_slip_velocity", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_forward_slip_velocity), 0 },
    { "side_slip_velocity", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_side_slip_velocity), 0 },
    { "skid_energy_density", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_skid_energy_density), 0 },
    { "side_force", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_side_force), 0 },
    { "delayed_forward_impulse", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_delayed_forward_impulse), 0 },
    { "sideRhs", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_sideRhs), 0 },
    { "forwardRhs", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_forwardRhs), 0 },
    { "relativeSideForce", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_relativeSideForce), 0 },
    { "relativeForwardForce", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleFrictionStatus::AxisStatus, m_relativeForwardForce), 0 },
};

hkClass const hkpVehicleFrictionStatusAxisStatusClass(
    "hkpVehicleFrictionStatusAxisStatus", 0, sizeof(hkpVehicleFrictionStatus::AxisStatus), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleFrictionStatusAxisStatusClass_Members), 9, 0, 0, 0, 0);

hkClass const & hkpVehicleFrictionStatus::AxisStatus::staticClass()
{
    return hkpVehicleFrictionStatusAxisStatusClass;
}

void cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus(void * object)
{
    static_cast<hkpVehicleFrictionStatus::AxisStatus *>(object)->~AxisStatus();
}

hkTypeInfo const hkpVehicleFrictionStatusAxisStatusTypeInfo(
    "hkpVehicleFrictionStatusAxisStatus", 0,
    cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus, 0);

static hkInternalClassMember hkpVehicleFrictionStatusClass_Members[] =
{
    { "axis", &hkpVehicleFrictionStatusAxisStatusClass, 0, 25, 0, 2, 0, offsetof(hkpVehicleFrictionStatus, m_axis), 0 },
};

hkClass const hkpVehicleFrictionStatusClass(
    "hkpVehicleFrictionStatus", 0, sizeof(hkpVehicleFrictionStatus), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleFrictionStatusClass_Members), 1, 0, 0, 0, 0);

hkClass const & hkpVehicleFrictionStatus::staticClass()
{
    return hkpVehicleFrictionStatusClass;
}

void finishLoadedObjecthkpVehicleFrictionStatus(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleFrictionStatus(flag);
}

void cleanupLoadedObjecthkpVehicleFrictionStatus(void * object)
{
    static_cast<hkpVehicleFrictionStatus *>(object)->~hkpVehicleFrictionStatus();
}

hkTypeInfo const hkpVehicleFrictionStatusTypeInfo(
    "hkpVehicleFrictionStatus", finishLoadedObjecthkpVehicleFrictionStatus,
    cleanupLoadedObjecthkpVehicleFrictionStatus, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpVehicleFrictionDescriptionAxisDescriptionClass; // "?hkpVehicleFrictionDescriptionAxisDescriptionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleFrictionDescriptionAxisDescriptionTypeInfo; // "?hkpVehicleFrictionDescriptionAxisDescriptionTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleFrictionDescriptionClass; // "?hkpVehicleFrictionDescriptionClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleFrictionDescriptionTypeInfo; // "?hkpVehicleFrictionDescriptionTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleFrictionStatusAxisStatusClass; // "?hkpVehicleFrictionStatusAxisStatusClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleFrictionStatusAxisStatusTypeInfo; // "?hkpVehicleFrictionStatusAxisStatusTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleFrictionStatusClass; // "?hkpVehicleFrictionStatusClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleFrictionStatusTypeInfo; // "?hkpVehicleFrictionStatusTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleFrictionDescription::AxisDescription::staticClass(void);
// public: static class hkClass const & hkpVehicleFrictionDescription::staticClass(void);
// public: static class hkClass const & hkpVehicleFrictionStatus::AxisStatus::staticClass(void);
// public: static class hkClass const & hkpVehicleFrictionStatus::staticClass(void);
// void cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription(void *);
// void cleanupLoadedObjecthkpVehicleFrictionDescription(void *);
// void cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus(void *);
// void finishLoadedObjecthkpVehicleFrictionStatus(void *, int);
// void cleanupLoadedObjecthkpVehicleFrictionStatus(void *);
// public: static void * hkpVehicleFrictionStatus::operator new(unsigned int, void *);

//public: static class hkClass const & hkpVehicleFrictionDescription::AxisDescription::staticClass(void)
//{
//    mangled_ppc("?staticClass@AxisDescription@hkpVehicleFrictionDescription@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpVehicleFrictionDescription::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleFrictionDescription@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpVehicleFrictionStatus::AxisStatus::staticClass(void)
//{
//    mangled_ppc("?staticClass@AxisStatus@hkpVehicleFrictionStatus@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpVehicleFrictionStatus::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleFrictionStatus@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription@@YAXPAX@Z");
//};

//void cleanupLoadedObjecthkpVehicleFrictionDescription(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleFrictionDescription@@YAXPAX@Z");
//};

//void cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpVehicleFrictionStatus(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleFrictionStatus@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleFrictionStatus(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleFrictionStatus@@YAXPAX@Z");
//};

//public: static void * hkpVehicleFrictionStatus::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleFrictionStatus@@SAPAXIPAX@Z");
//};

