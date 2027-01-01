/* ---------- headers */

#include "havok\hkpVehicle\hkpVehicleDefaultEngineClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassMember hkpVehicleDefaultEngineClass_Members[] =
{
    { "minRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_minRPM), 0 },
    { "optRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_optRPM), 0 },
    { "maxRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_maxRPM), 0 },
    { "maxTorque", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_maxTorque), 0 },
    { "torqueFactorAtMinRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_torqueFactorAtMinRPM), 0 },
    { "torqueFactorAtMaxRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_torqueFactorAtMaxRPM), 0 },
    { "resistanceFactorAtMinRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_resistanceFactorAtMinRPM), 0 },
    { "resistanceFactorAtOptRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_resistanceFactorAtOptRPM), 0 },
    { "resistanceFactorAtMaxRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_resistanceFactorAtMaxRPM), 0 },
    { "clutchSlipRPM", 0, 0, 11, 0, 0, 0, offsetof(hkpVehicleDefaultEngine, m_clutchSlipRPM), 0 },
};

hkClass const hkpVehicleDefaultEngineClass(
    "hkpVehicleDefaultEngine", &hkpVehicleEngineClass, sizeof(hkpVehicleDefaultEngine), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpVehicleDefaultEngineClass_Members), 10, 0, 0, 0, 0);

hkClass const & hkpVehicleDefaultEngine::staticClass()
{
    return hkpVehicleDefaultEngineClass;
}

void finishLoadedObjecthkpVehicleDefaultEngine(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpVehicleDefaultEngine(flag);
}

void cleanupLoadedObjecthkpVehicleDefaultEngine(void * object)
{
    static_cast<hkpVehicleDefaultEngine *>(object)->~hkpVehicleDefaultEngine();
}

void const * getVtablehkpVehicleDefaultEngine()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkpVehicleDefaultEngine)];
    } storage;
    new (storage.bytes) hkpVehicleDefaultEngine(flag);
    return storage.vtable;
}

hkTypeInfo const hkpVehicleDefaultEngineTypeInfo("hkpVehicleDefaultEngine", finishLoadedObjecthkpVehicleDefaultEngine, cleanupLoadedObjecthkpVehicleDefaultEngine, getVtablehkpVehicleDefaultEngine());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpVehicleDefaultEngine::`RTTI Complete Object Locator'; // "??_R4hkpVehicleDefaultEngine@@6B@"
// hkpVehicleDefaultEngine::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleDefaultEngine@@8"
// hkpVehicleDefaultEngine::`RTTI Base Class Array'; // "??_R2hkpVehicleDefaultEngine@@8"
// hkpVehicleDefaultEngine::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleDefaultEngine@@8"
// hkpVehicleEngine::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpVehicleEngine@@8"
// hkpVehicleEngine::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpVehicleEngine@@8"
// hkpVehicleEngine::`RTTI Base Class Array'; // "??_R2hkpVehicleEngine@@8"
// const hkpVehicleEngine::`RTTI Complete Object Locator'; // "??_R4hkpVehicleEngine@@6B@"
// class hkpVehicleDefaultEngine::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleDefaultEngine@@@8"
// class hkpVehicleEngine::`RTTI Type Descriptor'; // "??_R0?AVhkpVehicleEngine@@@8"
// class hkClass const hkpVehicleDefaultEngineClass; // "?hkpVehicleDefaultEngineClass@@3VhkClass@@B"
// class hkTypeInfo const hkpVehicleDefaultEngineTypeInfo; // "?hkpVehicleDefaultEngineTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpVehicleDefaultEngine::staticClass(void);
// void finishLoadedObjecthkpVehicleDefaultEngine(void *, int);
// void cleanupLoadedObjecthkpVehicleDefaultEngine(void *);
// void const * getVtablehkpVehicleDefaultEngine(void);
// public: hkpVehicleDefaultEngine::hkpVehicleDefaultEngine(class hkFinishLoadedObjectFlag);
// merged_84831AC8;
// public: virtual hkpVehicleDefaultEngine::~hkpVehicleDefaultEngine(void);
// public: static void hkpVehicleEngine::operator delete(void *);
// public: static void * hkpVehicleEngine::operator new(unsigned int, void *);
// public: hkpVehicleEngine::hkpVehicleEngine(class hkFinishLoadedObjectFlag);
// merged_84831BE8;
// public: virtual hkpVehicleEngine::~hkpVehicleEngine(void);

//public: static class hkClass const & hkpVehicleDefaultEngine::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpVehicleDefaultEngine@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpVehicleDefaultEngine(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpVehicleDefaultEngine@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpVehicleDefaultEngine(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpVehicleDefaultEngine@@YAXPAX@Z");
//};

//void const * getVtablehkpVehicleDefaultEngine(void)
//{
//    mangled_ppc("?getVtablehkpVehicleDefaultEngine@@YAPBXXZ");
//};

//public: hkpVehicleDefaultEngine::hkpVehicleDefaultEngine(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleDefaultEngine@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84831AC8
//{
//    mangled_ppc("merged_84831AC8");
//};

//public: virtual hkpVehicleDefaultEngine::~hkpVehicleDefaultEngine(void)
//{
//    mangled_ppc("??1hkpVehicleDefaultEngine@@UAA@XZ");
//};

//public: static void hkpVehicleEngine::operator delete(void *)
//{
//    mangled_ppc("??3hkpVehicleEngine@@SAXPAX@Z");
//};

//public: static void * hkpVehicleEngine::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpVehicleEngine@@SAPAXIPAX@Z");
//};

//public: hkpVehicleEngine::hkpVehicleEngine(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpVehicleEngine@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_84831BE8
//{
//    mangled_ppc("merged_84831BE8");
//};

//public: virtual hkpVehicleEngine::~hkpVehicleEngine(void)
//{
//    mangled_ppc("??1hkpVehicleEngine@@UAA@XZ");
//};

