/* ---------- headers */

#include "havok\hkpcollide\hkpCollisionFilterClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const filterTypeItems[] =
{
    { hkpCollisionFilter::HK_FILTER_UNKNOWN, "HK_FILTER_UNKNOWN" },
    { hkpCollisionFilter::HK_FILTER_NULL, "HK_FILTER_NULL" },
    { hkpCollisionFilter::HK_FILTER_GROUP, "HK_FILTER_GROUP" },
    { hkpCollisionFilter::HK_FILTER_LIST, "HK_FILTER_LIST" },
    { hkpCollisionFilter::HK_FILTER_CUSTOM, "HK_FILTER_CUSTOM" },
    { hkpCollisionFilter::HK_FILTER_PAIR, "HK_FILTER_PAIR" },
    { hkpCollisionFilter::HK_FILTER_CONSTRAINT, "HK_FILTER_CONSTRAINT" }
};

static hkInternalClassEnum const hkpCollisionFilterEnums[] =
{
    { "hkpFilterType", filterTypeItems, 7, 0, 0 }
};

hkClassEnum const * const hkpCollisionFilterhkpFilterTypeEnum =
    reinterpret_cast<hkClassEnum const *>(hkpCollisionFilterEnums);

static hkInternalClassMember hkpCollisionFilterClass_Members[] =
{
    { "prepad", 0, 0, 8, 0, 2, 0, offsetof(hkpCollisionFilter, m_prepad), 0 },
    { "type", 0, hkpCollisionFilterhkpFilterTypeEnum, 24, 8, 0, 0, offsetof(hkpCollisionFilter, m_type), 0 },
    { "postpad", 0, 0, 8, 0, 3, 0, offsetof(hkpCollisionFilter, m_postpad), 0 }
};

hkClass const hkpCollisionFilterClass(
    "hkpCollisionFilter", &hkReferencedObjectClass, sizeof(hkpCollisionFilter), 0, 4,
    reinterpret_cast<hkClassEnum const *>(hkpCollisionFilterEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpCollisionFilterClass_Members), 3,
    0, 0, 0, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkpCollisionFilterhkpFilterTypeEnum; // "?hkpCollisionFilterhkpFilterTypeEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpCollisionFilterClass; // "?hkpCollisionFilterClass@@3VhkClass@@B"

