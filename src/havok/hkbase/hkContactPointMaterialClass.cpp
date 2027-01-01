/* ---------- headers */

#include "havok\hkbase\hkContactPointMaterialClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const FlagEnumItems[] =
{
    { hkContactPointMaterial::CONTACT_IS_NEW, "CONTACT_IS_NEW" },
    { hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2, "CONTACT_USES_SOLVER_PATH2" },
    { hkContactPointMaterial::CONTACT_BREAKOFF_OBJECT_ID, "CONTACT_BREAKOFF_OBJECT_ID" },
    { hkContactPointMaterial::CONTACT_IS_DISABLED, "CONTACT_IS_DISABLED" }
};

static hkInternalClassEnum const hkContactPointMaterialEnums[] =
{
    { "FlagEnum", FlagEnumItems, 4, 0, 0 }
};

hkClassEnum const * hkContactPointMaterialFlagEnumEnum = reinterpret_cast<hkClassEnum const *>(&hkContactPointMaterialEnums[0]);

hkInternalClassMember const hkContactPointMaterial::Members[] =
{
    { "userData", 0, 0, 30, 0, 0, 0, offsetof(hkContactPointMaterial, m_userData), 0 },
    { "friction", 0, 0, 4, 0, 0, 0, offsetof(hkContactPointMaterial, m_friction), 0 },
    { "restitution", 0, 0, 4, 0, 0, 0, offsetof(hkContactPointMaterial, m_restitution), 0 },
    { "maxImpulse", 0, 0, 4, 0, 0, 0, offsetof(hkContactPointMaterial, m_maxImpulse), 0 },
    { "flags", 0, 0, 4, 0, 0, 0, offsetof(hkContactPointMaterial, m_flags), 0 }
};

hkClass const hkContactPointMaterialClass(
    "hkContactPointMaterial", 0, sizeof(hkContactPointMaterial), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkContactPointMaterialEnums), 1, reinterpret_cast<hkClassMember const *>(hkContactPointMaterial::Members), 5,
    0, 0, 0, 0);

hkClass const & hkContactPointMaterial::staticClass()
{
    return hkContactPointMaterialClass;
}

void cleanupLoadedObjecthkContactPointMaterial(void * object)
{
    static_cast<hkContactPointMaterial *>(object)->~hkContactPointMaterial();
}

hkTypeInfo const hkContactPointMaterialTypeInfo("hkContactPointMaterial", 0, cleanupLoadedObjecthkContactPointMaterial, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkContactPointMaterial::Members; // "?Members@hkContactPointMaterial@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkContactPointMaterialFlagEnumEnum; // "?hkContactPointMaterialFlagEnumEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkContactPointMaterialClass; // "?hkContactPointMaterialClass@@3VhkClass@@B"
// class hkTypeInfo const hkContactPointMaterialTypeInfo; // "?hkContactPointMaterialTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkContactPointMaterial::staticClass(void);
// void cleanupLoadedObjecthkContactPointMaterial(void *);

//public: static class hkClass const & hkContactPointMaterial::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkContactPointMaterial@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkContactPointMaterial(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkContactPointMaterial@@YAXPAX@Z");
//};

