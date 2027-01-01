/* ---------- headers */

#include "havok\hkpdynamics\hkpWheelConstraintDataClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

#include "havok/hkbase/hkMemoryRouter.h"

void * hkpConstraintData::operator new(unsigned int, void * storage)
{
    return storage;
}

void hkpConstraintData::operator delete(void * object)
{
    hkReferencedObject * referenced = static_cast<hkReferencedObject *>(object);
    hkMemoryRouter::getInstance().heap().blockFree(object, referenced->m_memSizeAndFlags);
}

hkpConstraintData::hkpConstraintData(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag)
{
}

hkpConstraintData::~hkpConstraintData()
{
}

#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/hkpConstraintData.h"

void hkpConstraintData::setMaxLinearImpulse(float)
{
#line 91
    HK_WARN_ONCE(0xad809031, "setMaxLinearImpulse() called on a constraint that doesn't support it.");
}

float hkpConstraintData::getMaxLinearImpulse() const
{
    return 3.40282e38f;
}

void hkpConstraintData::setBodyToNotify(int)
{
    // Constraints without a maximum impulse do not issue notifications.
}

unsigned char hkpConstraintData::getNotifiedBodyIndex() const
{
#line 109
    HK_ASSERT2(0xad809033, false, "getNotifiedBodyIndex() called on a constaint that doesn't support max impulse.");
    return 0xff;
}

void hkpConstraintData::buildJacobian(hkpConstraintQueryIn const &, hkpConstraintQueryOut &)
{
#line 163
    HK_ASSERT2(0xad567bbd, false, "Function deprecated");
}

hkBool hkpConstraintData::isBuildJacobianCallbackRequired() const
{
    return false;
}

void hkpConstraintData::buildJacobianCallback(hkpConstraintQueryIn const &)
{
#line 169
    HK_ASSERT2(0xad567bbd, false, "This function must be overwritten, if the constraint requires a callback.");
}

#undef __FILE_HAVOK__

static hkInternalClassEnumItem const AxisItems[] =
{
    { hkpWheelConstraintData::Atoms::AXIS_SUSPENSION, "AXIS_SUSPENSION" },
    { hkpWheelConstraintData::Atoms::AXIS_PERP_SUSPENSION, "AXIS_PERP_SUSPENSION" },
    { hkpWheelConstraintData::Atoms::AXIS_AXLE, "AXIS_AXLE" },
    { hkpWheelConstraintData::Atoms::AXIS_STEERING, "AXIS_STEERING" }
};

static hkInternalClassEnum const hkpWheelConstraintDataAtomsEnums[] =
{
    { "Axis", AxisItems, 4, 0, 0 }
};

hkClassEnum const * hkpWheelConstraintDataAtomsAxisEnum = reinterpret_cast<hkClassEnum const *>(hkpWheelConstraintDataAtomsEnums);

static hkInternalClassMember const hkpWheelConstraintDataAtomsClass_Members[] =
{
    { "suspensionBase", &hkpSetLocalTransformsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpWheelConstraintData::Atoms, m_suspensionBase), 0 },
    { "lin0Limit", &hkpLinLimitConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpWheelConstraintData::Atoms, m_lin0Limit), 0 },
    { "lin0Soft", &hkpLinSoftConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpWheelConstraintData::Atoms, m_lin0Soft), 0 },
    { "lin1", &hkpLinConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpWheelConstraintData::Atoms, m_lin1), 0 },
    { "lin2", &hkpLinConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpWheelConstraintData::Atoms, m_lin2), 0 },
    { "steeringBase", &hkpSetLocalRotationsConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpWheelConstraintData::Atoms, m_steeringBase), 0 },
    { "2dAng", &hkp2dAngConstraintAtomClass, 0, 25, 0, 0, 0, offsetof(hkpWheelConstraintData::Atoms, m_2dAng), 0 }
};

hkClass const hkpWheelConstraintDataAtomsClass(
    "hkpWheelConstraintDataAtoms", 0, sizeof(hkpWheelConstraintData::Atoms), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpWheelConstraintDataAtomsEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpWheelConstraintDataAtomsClass_Members), 7,
    0, 0, 0, 0);

hkClass const & hkpWheelConstraintData::Atoms::staticClass()
{
    return hkpWheelConstraintDataAtomsClass;
}

void finishLoadedObjecthkpWheelConstraintDataAtoms(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpWheelConstraintData::Atoms(flag);
}

void cleanupLoadedObjecthkpWheelConstraintDataAtoms(void * object)
{
    static_cast<hkpWheelConstraintData::Atoms *>(object)->~Atoms();
}

hkTypeInfo const hkpWheelConstraintDataAtomsTypeInfo("hkpWheelConstraintDataAtoms", finishLoadedObjecthkpWheelConstraintDataAtoms, cleanupLoadedObjecthkpWheelConstraintDataAtoms, 0);

static hkInternalClassMember const hkpWheelConstraintDataClass_Members[] =
{
    { "atoms", &hkpWheelConstraintDataAtomsClass, 0, 25, 0, 0, 256, offsetof(hkpWheelConstraintData, m_atoms), 0 },
    { "initialAxleInB", 0, 0, 12, 0, 0, 0, offsetof(hkpWheelConstraintData, m_initialAxleInB), 0 },
    { "initialSteeringAxisInB", 0, 0, 12, 0, 0, 0, offsetof(hkpWheelConstraintData, m_initialSteeringAxisInB), 0 }
};

hkClass const hkpWheelConstraintDataClass(
    "hkpWheelConstraintData", &hkpConstraintDataClass, sizeof(hkpWheelConstraintData), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpWheelConstraintDataClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpWheelConstraintData::staticClass()
{
    return hkpWheelConstraintDataClass;
}

void finishLoadedObjecthkpWheelConstraintData(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpWheelConstraintData(flag);
}

void cleanupLoadedObjecthkpWheelConstraintData(void * object)
{
    static_cast<hkpWheelConstraintData *>(object)->~hkpWheelConstraintData();
}

void const * getVtablehkpWheelConstraintData()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpWheelConstraintData)];
    } storage;
    new (storage.bytes) hkpWheelConstraintData(flag);
    return storage.vtable;
}

hkTypeInfo const hkpWheelConstraintDataTypeInfo("hkpWheelConstraintData", finishLoadedObjecthkpWheelConstraintData, cleanupLoadedObjecthkpWheelConstraintData, getVtablehkpWheelConstraintData());

/* ---------- reverse engineering */

// const hkpWheelConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpWheelConstraintData@@6B@"
// hkpWheelConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpWheelConstraintData@@8"
// hkpWheelConstraintData::`RTTI Base Class Array'; // "??_R2hkpWheelConstraintData@@8"
// hkpWheelConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpWheelConstraintData@@8"
// hkpConstraintData::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConstraintData@@8"
// hkpConstraintData::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConstraintData@@8"
// hkpConstraintData::`RTTI Base Class Array'; // "??_R2hkpConstraintData@@8"
// const hkpConstraintData::`RTTI Complete Object Locator'; // "??_R4hkpConstraintData@@6B@"
// class hkClassEnum const *const hkpWheelConstraintDataAtomsAxisEnum; // "?hkpWheelConstraintDataAtomsAxisEnum@@3PBVhkClassEnum@@B"
// class hkpWheelConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpWheelConstraintData@@@8"
// class hkpConstraintData::`RTTI Type Descriptor'; // "??_R0?AVhkpConstraintData@@@8"
// class hkClass const hkpWheelConstraintDataAtomsClass; // "?hkpWheelConstraintDataAtomsClass@@3VhkClass@@B"
// class hkTypeInfo const hkpWheelConstraintDataAtomsTypeInfo; // "?hkpWheelConstraintDataAtomsTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpWheelConstraintDataClass; // "?hkpWheelConstraintDataClass@@3VhkClass@@B"
// class hkTypeInfo const hkpWheelConstraintDataTypeInfo; // "?hkpWheelConstraintDataTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpWheelConstraintData::Atoms::staticClass(void);
// public: static class hkClass const & hkpWheelConstraintData::staticClass(void);
// void finishLoadedObjecthkpWheelConstraintDataAtoms(void *, int);
// void cleanupLoadedObjecthkpWheelConstraintDataAtoms(void *);
// void finishLoadedObjecthkpWheelConstraintData(void *, int);
// void cleanupLoadedObjecthkpWheelConstraintData(void *);
// void const * getVtablehkpWheelConstraintData(void);
// public: static void * hkpWheelConstraintData::Atoms::operator new(unsigned int, void *);
// public: hkpWheelConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag);
// public: hkpWheelConstraintData::hkpWheelConstraintData(class hkFinishLoadedObjectFlag);
// merged_8400BD50;
// public: virtual hkpWheelConstraintData::~hkpWheelConstraintData(void);
// public: static void hkpConstraintData::operator delete(void *);
// public: static void * hkpConstraintData::operator new(unsigned int, void *);
// public: hkpConstraintData::hkpConstraintData(class hkFinishLoadedObjectFlag);
// public: virtual void hkpConstraintData::setMaxLinearImpulse(float);
// public: virtual float hkpConstraintData::getMaxLinearImpulse(void) const;
// public: virtual void hkpConstraintData::setBodyToNotify(int);
// public: virtual unsigned char hkpConstraintData::getNotifiedBodyIndex(void) const;
// public: virtual void hkpConstraintData::buildJacobian(class hkpConstraintQueryIn const &, class hkpConstraintQueryOut &);
// public: virtual class hkBool hkpConstraintData::isBuildJacobianCallbackRequired(void) const;
// public: virtual void hkpConstraintData::buildJacobianCallback(class hkpConstraintQueryIn const &);
// merged_8400C210;
// public: virtual hkpConstraintData::~hkpConstraintData(void);

//public: static class hkClass const & hkpWheelConstraintData::Atoms::staticClass(void)
//{
//    mangled_ppc("?staticClass@Atoms@hkpWheelConstraintData@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpWheelConstraintData::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpWheelConstraintData@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpWheelConstraintDataAtoms(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpWheelConstraintDataAtoms@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpWheelConstraintDataAtoms(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpWheelConstraintDataAtoms@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpWheelConstraintData(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpWheelConstraintData@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpWheelConstraintData(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpWheelConstraintData@@YAXPAX@Z");
//};

//void const * getVtablehkpWheelConstraintData(void)
//{
//    mangled_ppc("?getVtablehkpWheelConstraintData@@YAPBXXZ");
//};

//public: static void * hkpWheelConstraintData::Atoms::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Atoms@hkpWheelConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpWheelConstraintData::Atoms::Atoms(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0Atoms@hkpWheelConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkpWheelConstraintData::hkpWheelConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpWheelConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_8400BD50
//{
//    mangled_ppc("merged_8400BD50");
//};

//public: virtual hkpWheelConstraintData::~hkpWheelConstraintData(void)
//{
//    mangled_ppc("??1hkpWheelConstraintData@@UAA@XZ");
//};

//public: static void hkpConstraintData::operator delete(void *)
//{
//    mangled_ppc("??3hkpConstraintData@@SAXPAX@Z");
//};

//public: static void * hkpConstraintData::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpConstraintData@@SAPAXIPAX@Z");
//};

//public: hkpConstraintData::hkpConstraintData(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpConstraintData@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual void hkpConstraintData::setMaxLinearImpulse(float)
//{
//    mangled_ppc("?setMaxLinearImpulse@hkpConstraintData@@UAAXM@Z");
//};

//public: virtual float hkpConstraintData::getMaxLinearImpulse(void) const
//{
//    mangled_ppc("?getMaxLinearImpulse@hkpConstraintData@@UBAMXZ");
//};

//public: virtual void hkpConstraintData::setBodyToNotify(int)
//{
//    mangled_ppc("?setBodyToNotify@hkpConstraintData@@UAAXH@Z");
//};

//public: virtual unsigned char hkpConstraintData::getNotifiedBodyIndex(void) const
//{
//    mangled_ppc("?getNotifiedBodyIndex@hkpConstraintData@@UBAEXZ");
//};

//public: virtual void hkpConstraintData::buildJacobian(class hkpConstraintQueryIn const &, class hkpConstraintQueryOut &)
//{
//    mangled_ppc("?buildJacobian@hkpConstraintData@@UAAXABVhkpConstraintQueryIn@@AAVhkpConstraintQueryOut@@@Z");
//};

//public: virtual class hkBool hkpConstraintData::isBuildJacobianCallbackRequired(void) const
//{
//    mangled_ppc("?isBuildJacobianCallbackRequired@hkpConstraintData@@UBA?AVhkBool@@XZ");
//};

//public: virtual void hkpConstraintData::buildJacobianCallback(class hkpConstraintQueryIn const &)
//{
//    mangled_ppc("?buildJacobianCallback@hkpConstraintData@@UAAXABVhkpConstraintQueryIn@@@Z");
//};

//merged_8400C210
//{
//    mangled_ppc("merged_8400C210");
//};

//public: virtual hkpConstraintData::~hkpConstraintData(void)
//{
//    mangled_ppc("??1hkpConstraintData@@UAA@XZ");
//};

