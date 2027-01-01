/* ---------- headers */

#include "havok\hkbase\hkMultiThreadCheckClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const AccessTypeItems[] =
{
    { hkMultiThreadCheck::HK_ACCESS_IGNORE, "HK_ACCESS_IGNORE" },
    { hkMultiThreadCheck::HK_ACCESS_RO, "HK_ACCESS_RO" },
    { hkMultiThreadCheck::HK_ACCESS_RW, "HK_ACCESS_RW" }
};

static hkInternalClassEnumItem const ReadModeItems[] =
{
    { hkMultiThreadCheck::NON_RECURSIVE, "THIS_OBJECT_ONLY" },
    { hkMultiThreadCheck::RECURSIVE, "RECURSIVE" }
};

static hkInternalClassEnum const hkMultiThreadCheckEnums[] =
{
    { "AccessType", AccessTypeItems, 3, 0, 0 },
    { "ReadMode", ReadModeItems, 2, 0, 0 }
};

hkClassEnum const * hkMultiThreadCheckAccessTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkMultiThreadCheckEnums[0]);
hkClassEnum const * hkMultiThreadCheckReadModeEnum = reinterpret_cast<hkClassEnum const *>(&hkMultiThreadCheckEnums[1]);

hkInternalClassMember const hkMultiThreadCheck::Members[] =
{
    { "threadId", 0, 0, 8, 0, 0, 1024, offsetof(hkMultiThreadCheck, m_threadId), 0 },
    { "markCount", 0, 0, 5, 0, 0, 1024, offsetof(hkMultiThreadCheck, m_markCount), 0 },
    { "markBitStack", 0, 0, 6, 0, 0, 1024, offsetof(hkMultiThreadCheck, m_markBitStack), 0 }
};

hkClass const hkMultiThreadCheckClass(
    "hkMultiThreadCheck", 0, sizeof(hkMultiThreadCheck), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkMultiThreadCheckEnums), 2, reinterpret_cast<hkClassMember const *>(hkMultiThreadCheck::Members), 3,
    0, 0, 0, 0);

hkClass const & hkMultiThreadCheck::staticClass()
{
    return hkMultiThreadCheckClass;
}

void cleanupLoadedObjecthkMultiThreadCheck(void * object)
{
    static_cast<hkMultiThreadCheck *>(object)->~hkMultiThreadCheck();
}

hkTypeInfo const hkMultiThreadCheckTypeInfo("hkMultiThreadCheck", 0, cleanupLoadedObjecthkMultiThreadCheck, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkMultiThreadCheck::Members; // "?Members@hkMultiThreadCheck@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkMultiThreadCheckAccessTypeEnum; // "?hkMultiThreadCheckAccessTypeEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkMultiThreadCheckReadModeEnum; // "?hkMultiThreadCheckReadModeEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkMultiThreadCheckClass; // "?hkMultiThreadCheckClass@@3VhkClass@@B"
// class hkTypeInfo const hkMultiThreadCheckTypeInfo; // "?hkMultiThreadCheckTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkMultiThreadCheck::staticClass(void);
// void cleanupLoadedObjecthkMultiThreadCheck(void *);

//public: static class hkClass const & hkMultiThreadCheck::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkMultiThreadCheck@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkMultiThreadCheck(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMultiThreadCheck@@YAXPAX@Z");
//};

