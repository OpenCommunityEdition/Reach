/* ---------- headers */

#include "havok\hkbase\hkAabbClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassMember const hkAabbClass_Members[] =
{
    { "min", 0, 0, 12, 0, 0, 0, offsetof(hkAabb, m_min), 0 },
    { "max", 0, 0, 12, 0, 0, 0, offsetof(hkAabb, m_max), 0 }
};

hkClass const hkAabbClass(
    "hkAabb", 0, sizeof(hkAabb), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkAabbClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkAabb::staticClass()
{
    return hkAabbClass;
}

void cleanupLoadedObjecthkAabb(void * object)
{
    static_cast<hkAabb *>(object)->~hkAabb();
}

hkTypeInfo const hkAabbTypeInfo("hkAabb", 0, cleanupLoadedObjecthkAabb, 0);

static hkInternalClassMember const hkAabbUint32Class_Members[] =
{
    { "min", 0, 0, 8, 0, 3, 256, offsetof(hkAabbUint32, m_min), 0 },
    { "expansionMin", 0, 0, 4, 0, 3, 0, offsetof(hkAabbUint32, m_expansionMin), 0 },
    { "expansionShift", 0, 0, 4, 0, 0, 0, offsetof(hkAabbUint32, m_expansionShift), 0 },
    { "max", 0, 0, 8, 0, 3, 0, offsetof(hkAabbUint32, m_max), 0 },
    { "expansionMax", 0, 0, 4, 0, 3, 0, offsetof(hkAabbUint32, m_expansionMax), 0 },
    { "shapeKeyByte", 0, 0, 4, 0, 0, 0, offsetof(hkAabbUint32, m_shapeKeyByte), 0 }
};

hkClass const hkAabbUint32Class(
    "hkAabbUint32", 0, sizeof(hkAabbUint32), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkAabbUint32Class_Members), 6,
    0, 0, 0, 0);

hkClass const & hkAabbUint32::staticClass()
{
    return hkAabbUint32Class;
}

void cleanupLoadedObjecthkAabbUint32(void * object)
{
    static_cast<hkAabbUint32 *>(object)->~hkAabbUint32();
}

hkTypeInfo const hkAabbUint32TypeInfo("hkAabbUint32", 0, cleanupLoadedObjecthkAabbUint32, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkAabbClass; // "?hkAabbClass@@3VhkClass@@B"
// class hkTypeInfo const hkAabbTypeInfo; // "?hkAabbTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkAabbUint32Class; // "?hkAabbUint32Class@@3VhkClass@@B"
// class hkTypeInfo const hkAabbUint32TypeInfo; // "?hkAabbUint32TypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkAabb::staticClass(void);
// public: static class hkClass const & hkAabbUint32::staticClass(void);
// void cleanupLoadedObjecthkAabb(void *);
// void cleanupLoadedObjecthkAabbUint32(void *);

//public: static class hkClass const & hkAabb::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkAabb@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkAabbUint32::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkAabbUint32@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkAabb(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkAabb@@YAXPAX@Z");
//};

//void cleanupLoadedObjecthkAabbUint32(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkAabbUint32@@YAXPAX@Z");
//};

