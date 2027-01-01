/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleDefaultAnalogDriverInputClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDriverInputAnalogStatusClass_Members[] =
{
    { "positionX", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDriverInputAnalogStatus, m_positionX), 0 },
    { "positionY", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDriverInputAnalogStatus, m_positionY), 0 },
    { "handbrakeButtonPressed", 0, 0, 1, 0, 0, 0, offsetof(hkpVehicleDriverInputAnalogStatus, m_handbrakeButtonPressed), 0 },
    { "reverseButtonPressed", 0, 0, 1, 0, 0, 0, offsetof(hkpVehicleDriverInputAnalogStatus, m_reverseButtonPressed), 0 },
};

hkClass const hkpVehicleDriverInputAnalogStatusClass(
    "hkpVehicleDriverInputAnalogStatus", &hkpVehicleDriverInputStatusClass, sizeof(hkpVehicleDriverInputAnalogStatus), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDriverInputAnalogStatusClass_Members), 4, 0, 0, 0, 0);

hkClass const & hkpVehicleDriverInputAnalogStatus::staticClass()
{
    return hkpVehicleDriverInputAnalogStatusClass;
}

void finishLoadedObjecthkpVehicleDriverInputAnalogStatus(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDriverInputAnalogStatus(flag);
}

void cleanupLoadedObjecthkpVehicleDriverInputAnalogStatus(void * object)
{
    static_cast<hkpVehicleDriverInputAnalogStatus *>(object)->~hkpVehicleDriverInputAnalogStatus();
}

void const * getVtablehkpVehicleDriverInputAnalogStatus()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDriverInputAnalogStatus)];
    } storage;
    new (storage.bytes) hkpVehicleDriverInputAnalogStatus(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDriverInputAnalogStatusTypeInfo("hkpVehicleDriverInputAnalogStatus", finishLoadedObjecthkpVehicleDriverInputAnalogStatus, cleanupLoadedObjecthkpVehicleDriverInputAnalogStatus, getVtablehkpVehicleDriverInputAnalogStatus());

static hkInternalClassMember hkpVehicleDefaultAnalogDriverInputClass_Members[] =
{
    { "slopeChangePointX", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultAnalogDriverInput, m_slopeChangePointX), 0 },
    { "initialSlope", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultAnalogDriverInput, m_initialSlope), 0 },
    { "deadZone", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultAnalogDriverInput, m_deadZone), 0 },
    { "autoReverse", 0, 0, 1, 0, 0, 0, offsetof(hkpVehicleDefaultAnalogDriverInput, m_autoReverse), 0 },
};

hkClass const hkpVehicleDefaultAnalogDriverInputClass(
    "hkpVehicleDefaultAnalogDriverInput", &hkpVehicleDriverInputClass, sizeof(hkpVehicleDefaultAnalogDriverInput), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultAnalogDriverInputClass_Members), 4, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultAnalogDriverInput::staticClass()
{
    return hkpVehicleDefaultAnalogDriverInputClass;
}

void finishLoadedObjecthkpVehicleDefaultAnalogDriverInput(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDefaultAnalogDriverInput(flag);
}

void cleanupLoadedObjecthkpVehicleDefaultAnalogDriverInput(void * object)
{
    static_cast<hkpVehicleDefaultAnalogDriverInput *>(object)->~hkpVehicleDefaultAnalogDriverInput();
}

void const * getVtablehkpVehicleDefaultAnalogDriverInput()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDefaultAnalogDriverInput)];
    } storage;
    new (storage.bytes) hkpVehicleDefaultAnalogDriverInput(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDefaultAnalogDriverInputTypeInfo("hkpVehicleDefaultAnalogDriverInput", finishLoadedObjecthkpVehicleDefaultAnalogDriverInput, cleanupLoadedObjecthkpVehicleDefaultAnalogDriverInput, getVtablehkpVehicleDefaultAnalogDriverInput());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleDriverInputAnalogStatus::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDriverInputAnalogStatus@@6B@"
// hkpVehicleDriverInputAnalogStatus::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDriverInputAnalogStatus@@8"
// hkpVehicleDriverInputAnalogStatus::`RTTI Base Class Array'; // "??_R2hkpVehicleDriverInputAnalogStatus@@8"
// hkpVehicleDriverInputAnalogStatus::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDriverInputAnalogStatus@@8"
// hkpVehicleDriverInputStatus::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDriverInputStatus@@8"
// hkpVehicleDriverInputStatus::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDriverInputStatus@@8"
// hkpVehicleDriverInputStatus::`RTTI Base Class Array'; // "??_R2hkpVehicleDriverInputStatus@@8"
// const hkpVehicleDriverInputStatus::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDriverInputStatus@@6B@"
// const hkpVehicleDefaultAnalogDriverInput::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDefaultAnalogDriverInput@@6B@"
// hkpVehicleDefaultAnalogDriverInput::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDefaultAnalogDriverInput@@8"
// hkpVehicleDefaultAnalogDriverInput::`RTTI Base Class Array'; // "??_R2hkpVehicleDefaultAnalogDriverInput@@8"
// hkpVehicleDefaultAnalogDriverInput::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDefaultAnalogDriverInput@@8"
// hkpVehicleDriverInput::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDriverInput@@8"
// hkpVehicleDriverInput::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDriverInput@@8"
// hkpVehicleDriverInput::`RTTI Base Class Array'; // "??_R2hkpVehicleDriverInput@@8"
// const hkpVehicleDriverInput::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDriverInput@@6B@"
// class hkpVehicleDriverInputAnalogStatus::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDriverInputAnalogStatus@@@8"
// class hkpVehicleDriverInputStatus::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDriverInputStatus@@@8"
// class hkpVehicleDefaultAnalogDriverInput::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDefaultAnalogDriverInput@@@8"
// class hkpVehicleDriverInput::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDriverInput@@@8"
// class hkClass const hkpVehicleDriverInputAnalogStatusClass; // "?hkpVehicleDriverInputAnalogStatusClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDriverInputAnalogStatusTypeInfo; // "?hkpVehicleDriverInputAnalogStatusTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpVehicleDefaultAnalogDriverInputClass; // "?hkpVehicleDefaultAnalogDriverInputClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultAnalogDriverInputTypeInfo; // "?hkpVehicleDefaultAnalogDriverInputTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleDriverInputAnalogStatus::staticClass(void);
// public: static class hkClass const & hkpVehicleDefaultAnalogDriverInput::staticClass(void);
// void finishLoadedObjecthkpVehicleDriverInputAnalogStatus(void *, int);
// void cleanupLoadedObjecthkpVehicleDriverInputAnalogStatus(void *);
// void const * getVtablehkpVehicleDriverInputAnalogStatus(void);
// void finishLoadedObjecthkpVehicleDefaultAnalogDriverInput(void *, int);
// void cleanupLoadedObjecthkpVehicleDefaultAnalogDriverInput(void *);
// void const * getVtablehkpVehicleDefaultAnalogDriverInput(void);
// public: hkpVehicleDriverInputAnalogStatus::hkpVehicleDriverInputAnalogStatus(class hkFinishLoadedObjectFlag);
// merged_84830C90;
// public: virtual hkpVehicleDriverInputAnalogStatus::~hkpVehicleDriverInputAnalogStatus(void);
// public: static void hkpVehicleDriverInputStatus::operator delete(void *);
// public: static void * hkpVehicleDriverInputStatus::operator new(unsigned int, void *);
// public: virtual hkpVehicleDriverInputStatus::~hkpVehicleDriverInputStatus(void);
// public: hkpVehicleDriverInputStatus::hkpVehicleDriverInputStatus(class hkFinishLoadedObjectFlag);
// merged_84830DF8;
// public: hkpVehicleDefaultAnalogDriverInput::hkpVehicleDefaultAnalogDriverInput(class hkFinishLoadedObjectFlag);
// merged_84830E90;
// public: virtual hkpVehicleDefaultAnalogDriverInput::~hkpVehicleDefaultAnalogDriverInput(void);
// public: static void hkpVehicleDriverInput::operator delete(void *);
// public: static void * hkpVehicleDriverInput::operator new(unsigned int, void *);
// public: hkpVehicleDriverInput::hkpVehicleDriverInput(class hkFinishLoadedObjectFlag);
// merged_84830FB0;
// public: virtual hkpVehicleDriverInput::~hkpVehicleDriverInput(void);

//public: static class hkClass const & hkpVehicleDriverInputAnalogStatus::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDriverInputAnalogStatus@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpVehicleDefaultAnalogDriverInput::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDefaultAnalogDriverInput@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleDriverInputAnalogStatus(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDriverInputAnalogStatus@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDriverInputAnalogStatus(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDriverInputAnalogStatus@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDriverInputAnalogStatus(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDriverInputAnalogStatus@@YAPBXXZ");
//};

//void finishLoadedObjecthkpVehicleDefaultAnalogDriverInput(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDefaultAnalogDriverInput@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDefaultAnalogDriverInput(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultAnalogDriverInput@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDefaultAnalogDriverInput(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDefaultAnalogDriverInput@@YAPBXXZ");
//};

//public: hkpVehicleDriverInputAnalogStatus::hkpVehicleDriverInputAnalogStatus(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDriverInputAnalogStatus@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84830C90
//{
//    mangled_ppc("merged_84830C90");
//};

//public: virtual hkpVehicleDriverInputAnalogStatus::~hkpVehicleDriverInputAnalogStatus(void)
//{
//    mangled_ppc("??1hkpVehicleDriverInputAnalogStatus@@UAA@XZ");
//};

//public: static void hkpVehicleDriverInputStatus::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleDriverInputStatus@@SAXPAX@Z");
//};

//public: static void * hkpVehicleDriverInputStatus::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleDriverInputStatus@@SAPAXIPAX@Z");
//};

//public: virtual hkpVehicleDriverInputStatus::~hkpVehicleDriverInputStatus(void)
//{
//    mangled_ppc("??1hkpVehicleDriverInputStatus@@UAA@XZ");
//};

//public: hkpVehicleDriverInputStatus::hkpVehicleDriverInputStatus(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDriverInputStatus@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84830DF8
//{
//    mangled_ppc("merged_84830DF8");
//};

//public: hkpVehicleDefaultAnalogDriverInput::hkpVehicleDefaultAnalogDriverInput(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDefaultAnalogDriverInput@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84830E90
//{
//    mangled_ppc("merged_84830E90");
//};

//public: virtual hkpVehicleDefaultAnalogDriverInput::~hkpVehicleDefaultAnalogDriverInput(void)
//{
//    mangled_ppc("??1hkpVehicleDefaultAnalogDriverInput@@UAA@XZ");
//};

//public: static void hkpVehicleDriverInput::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleDriverInput@@SAXPAX@Z");
//};

//public: static void * hkpVehicleDriverInput::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleDriverInput@@SAPAXIPAX@Z");
//};

//public: hkpVehicleDriverInput::hkpVehicleDriverInput(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDriverInput@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84830FB0
//{
//    mangled_ppc("merged_84830FB0");
//};

//public: virtual hkpVehicleDriverInput::~hkpVehicleDriverInput(void)
//{
//    mangled_ppc("??1hkpVehicleDriverInput@@UAA@XZ");
//};

