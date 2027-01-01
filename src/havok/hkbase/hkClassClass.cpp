/* ---------- headers */

#include "havok\hkbase\hkClassClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const SignatureFlagsItems[] =
{
    { hkClass::SIGNATURE_LOCAL, "SIGNATURE_LOCAL" }
};

static hkInternalClassEnumItem const FlagValuesItems[] =
{
    { hkClass::FLAGS_NONE, "FLAGS_NONE" },
    { hkClass::FLAGS_NOT_SERIALIZABLE, "FLAGS_NOT_SERIALIZABLE" }
};

static hkInternalClassEnum const hkClassEnums[] =
{
    { "SignatureFlags", SignatureFlagsItems, 1, 0, 0 },
    { "FlagValues", FlagValuesItems, 2, 0, 0 }
};

hkClassEnum const * hkClassSignatureFlagsEnum = reinterpret_cast<hkClassEnum const *>(&hkClassEnums[0]);
hkClassEnum const * hkClassFlagValuesEnum = reinterpret_cast<hkClassEnum const *>(&hkClassEnums[1]);

hkInternalClassMember const hkClass::Members[] =
{
    { "name", 0, 0, 29, 0, 0, 0, offsetof(hkClass, m_name), 0 },
    { "parent", &hkClassClass, 0, 20, 25, 0, 0, offsetof(hkClass, m_parent), 0 },
    { "objectSize", 0, 0, 7, 0, 0, 0, offsetof(hkClass, m_objectSize), 0 },
    { "numImplementedInterfaces", 0, 0, 7, 0, 0, 0, offsetof(hkClass, m_numImplementedInterfaces), 0 },
    { "declaredEnums", &hkClassEnumClass, 0, 26, 25, 0, 0, offsetof(hkClass, m_declaredEnums), 0 },
    { "declaredMembers", &hkClassMemberClass, 0, 26, 25, 0, 0, offsetof(hkClass, m_declaredMembers), 0 },
    { "defaults", 0, 0, 20, 0, 0, 1024, offsetof(hkClass, m_defaults), 0 },
    { "attributes", &hkCustomAttributesClass, 0, 20, 25, 0, 1024, offsetof(hkClass, m_attributes), 0 },
    { "flags", 0, hkClassFlagValuesEnum, 31, 8, 0, 0, offsetof(hkClass, m_flags), 0 },
    { "describedVersion", 0, 0, 7, 0, 0, 0, offsetof(hkClass, m_describedVersion), 0 }
};

hkClass const hkClassClass(
    "hkClass", 0, sizeof(hkClass), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkClassEnums), 2,
    reinterpret_cast<hkClassMember const *>(hkClass::Members), 10, 0, 0, 0, 0);

hkClass const & hkClass::staticClass()
{
    return hkClassClass;
}

void cleanupLoadedObjecthkClass(void * object)
{
    static_cast<hkClass *>(object)->~hkClass();
}

hkTypeInfo const hkClassTypeInfo("hkClass", 0, cleanupLoadedObjecthkClass, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkClassSignatureFlagsEnum; // "?hkClassSignatureFlagsEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkClassFlagValuesEnum; // "?hkClassFlagValuesEnum@@3PBVhkClassEnum@@B"
// public: static struct hkInternalClassMember const *const const hkClass::Members; // "?Members@hkClass@@2QBUhkInternalClassMember@@B"
// class hkClass const hkClassClass; // "?hkClassClass@@3VhkClass@@B"
// class hkTypeInfo const hkClassTypeInfo; // "?hkClassTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkClass::staticClass(void);
// void cleanupLoadedObjecthkClass(void *);

//public: static class hkClass const & hkClass::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkClass@@SAABV1@XZ");
//};

//void cleanupLoadedObjecthkClass(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkClass@@YAXPAX@Z");
//};

