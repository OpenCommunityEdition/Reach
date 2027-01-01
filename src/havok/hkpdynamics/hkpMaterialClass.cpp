/* ---------- headers */

#include "havok\hkpdynamics\hkpMaterialClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <stddef.h>

static hkInternalClassEnumItem const ResponseTypeItems[] =
{
    { hkpMaterial::RESPONSE_INVALID, "RESPONSE_INVALID" },
    { hkpMaterial::RESPONSE_SIMPLE_CONTACT, "RESPONSE_SIMPLE_CONTACT" },
    { hkpMaterial::RESPONSE_REPORTING, "RESPONSE_REPORTING" },
    { hkpMaterial::RESPONSE_NONE, "RESPONSE_NONE" },
    { hkpMaterial::RESPONSE_MAX_ID, "RESPONSE_MAX_ID" }
};

static hkInternalClassEnum const hkpMaterialEnums[] =
{
    { "ResponseType", ResponseTypeItems, 5, 0, 0 }
};

hkClassEnum const * hkpMaterialResponseTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpMaterialEnums[0]);

hkInternalClassMember const hkpMaterial::Members[] =
{
    { "responseType", 0, hkpMaterialResponseTypeEnum, 24, 3, 0, 0, offsetof(hkpMaterial, m_responseType), 0 },
    { "friction", 0, 0, 11, 0, 0, 0, offsetof(hkpMaterial, m_friction), 0 },
    { "restitution", 0, 0, 11, 0, 0, 0, offsetof(hkpMaterial, m_restitution), 0 }
};

hkClass const hkpMaterialClass(
    "hkpMaterial", 0, sizeof(hkpMaterial), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpMaterialEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpMaterial::Members), 3,
    0, 0, 0, 0);

hkClass const & hkpMaterial::staticClass()
{
    return hkpMaterialClass;
}

void finishLoadedObjecthkpMaterial(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpMaterial(flag);
}

void cleanupLoadedObjecthkpMaterial(void * object)
{
    static_cast<hkpMaterial *>(object)->~hkpMaterial();
}

hkTypeInfo const hkpMaterialTypeInfo("hkpMaterial", finishLoadedObjecthkpMaterial, cleanupLoadedObjecthkpMaterial, 0);


/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkpMaterialResponseTypeEnum; // "?hkpMaterialResponseTypeEnum@@3PBVhkClassEnum@@B"
// public: static struct hkInternalClassMember const *const const hkpMaterial::Members; // "?Members@hkpMaterial@@2QBUhkInternalClassMember@@B"
// class hkClass const hkpMaterialClass; // "?hkpMaterialClass@@3VhkClass@@B"
// class hkTypeInfo const hkpMaterialTypeInfo; // "?hkpMaterialTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpMaterial::staticClass(void);
// void finishLoadedObjecthkpMaterial(void *, int);
// void cleanupLoadedObjecthkpMaterial(void *);
// public: static void * hkpMaterial::operator new(unsigned int, void *);
// public: hkpMaterial::hkpMaterial(class hkFinishLoadedObjectFlag);
// public: hkEnum<enum hkpMaterial::ResponseType, signed char>::hkEnum<enum hkpMaterial::ResponseType, signed char>(void);

//public: static class hkClass const & hkpMaterial::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpMaterial@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkpMaterial(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpMaterial@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpMaterial(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpMaterial@@YAXPAX@Z");
//};

//public: static void * hkpMaterial::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpMaterial@@SAPAXIPAX@Z");
//};

//public: hkpMaterial::hkpMaterial(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpMaterial@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkEnum<enum hkpMaterial::ResponseType, signed char>::hkEnum<enum hkpMaterial::ResponseType, signed char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4ResponseType@hkpMaterial@@C@@QAA@XZ");
//};

