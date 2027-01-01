/* ---------- headers */

#include "havok\hkputilities\hkpInertiaTensorComputerClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkpMassPropertiesClass_Members[] =
{
    { "volume", 0, 0, 11, 0, 0, 0, offsetof(hkpMassProperties, m_volume), 0 },
    { "mass", 0, 0, 11, 0, 0, 0, offsetof(hkpMassProperties, m_mass), 0 },
    { "centerOfMass", 0, 0, 12, 0, 0, 0, offsetof(hkpMassProperties, m_centerOfMass), 0 },
    { "inertiaTensor", 0, 0, 14, 0, 0, 0, offsetof(hkpMassProperties, m_inertiaTensor), 0 }
};

hkClass const hkpMassPropertiesClass(
    "hkpMassProperties", 0, sizeof(hkpMassProperties), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkpMassPropertiesClass_Members), 4,
    0, 0, 0, 0);

hkClass const & hkpMassProperties::staticClass()
{
    return hkpMassPropertiesClass;
}

void finishLoadedObjecthkpMassProperties(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMassProperties(flag);
}

void cleanupLoadedObjecthkpMassProperties(void * object)
{
    static_cast<hkpMassProperties *>(object)->~hkpMassProperties();
}

hkTypeInfo const hkpMassPropertiesTypeInfo("hkpMassProperties", finishLoadedObjecthkpMassProperties, cleanupLoadedObjecthkpMassProperties, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpMassPropertiesClass; // "?hkpMassPropertiesClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMassPropertiesTypeInfo; // "?hkpMassPropertiesTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpMassProperties::staticClass(void);
// void finishLoadedObjecthkpMassProperties(void *, int);
// void cleanupLoadedObjecthkpMassProperties(void *);
// public: static void * hkpMassProperties::operator new(unsigned int, void *);
// public: hkpMassProperties::hkpMassProperties(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpMassProperties::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMassProperties@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpMassProperties(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMassProperties@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMassProperties(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMassProperties@@YAXPAX@Z");
//};

//public: static void * hkpMassProperties::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpMassProperties@@SAPAXIPAX@Z");
//};

//public: hkpMassProperties::hkpMassProperties(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpMassProperties@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

