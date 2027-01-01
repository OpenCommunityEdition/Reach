/* ---------- headers */

#include "havok\hkpcollide\hkpWeldingUtilityClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const WeldingTypeItems[] =
{
    { hkpWeldingUtility::WELDING_TYPE_ANTICLOCKWISE, "WELDING_TYPE_ANTICLOCKWISE" },
    { hkpWeldingUtility::WELDING_TYPE_CLOCKWISE, "WELDING_TYPE_CLOCKWISE" },
    { hkpWeldingUtility::WELDING_TYPE_TWO_SIDED, "WELDING_TYPE_TWO_SIDED" },
    { hkpWeldingUtility::WELDING_TYPE_NONE, "WELDING_TYPE_NONE" }
};

static hkInternalClassEnumItem const SectorTypeItems[] =
{
    { hkpWeldingUtility::ACCEPT_0, "ACCEPT_0" },
    { hkpWeldingUtility::SNAP_0, "SNAP_0" },
    { hkpWeldingUtility::REJECT, "REJECT" },
    { hkpWeldingUtility::SNAP_1, "SNAP_1" },
    { hkpWeldingUtility::ACCEPT_1, "ACCEPT_1" }
};

static hkInternalClassEnumItem const NumAnglesItems[] =
{
    { hkpWeldingUtility::NUM_ANGLES, "NUM_ANGLES" }
};

static hkInternalClassEnum const hkpWeldingUtilityEnums[] =
{
    { "WeldingType", WeldingTypeItems, 4, 0, 0 },
    { "SectorType", SectorTypeItems, 5, 0, 0 },
    { "NumAngles", NumAnglesItems, 1, 0, 0 }
};

hkClassEnum const * hkpWeldingUtilityWeldingTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWeldingUtilityEnums[0]);
hkClassEnum const * hkpWeldingUtilitySectorTypeEnum = reinterpret_cast<hkClassEnum const *>(&hkpWeldingUtilityEnums[1]);
hkClassEnum const * hkpWeldingUtilityNumAnglesEnum = reinterpret_cast<hkClassEnum const *>(&hkpWeldingUtilityEnums[2]);

hkClass const hkpWeldingUtilityClass(
    "hkpWeldingUtility", 0, sizeof(hkpWeldingUtility), 0, 0,
    reinterpret_cast<hkClassEnum const *>(hkpWeldingUtilityEnums), 3, 0, 0,
    0, 0, 0, 0);

hkClass const & hkpWeldingUtility::staticClass()
{
    return hkpWeldingUtilityClass;
}

void cleanupLoadedObjecthkpWeldingUtility(void * object)
{
    static_cast<hkpWeldingUtility *>(object)->~hkpWeldingUtility();
}

hkTypeInfo const hkpWeldingUtilityTypeInfo("hkpWeldingUtility", 0, cleanupLoadedObjecthkpWeldingUtility, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClassEnum const *const hkpWeldingUtilityWeldingTypeEnum; // "?hkpWeldingUtilityWeldingTypeEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkpWeldingUtilitySectorTypeEnum; // "?hkpWeldingUtilitySectorTypeEnum@@3PBVhkClassEnum@@B"
// class hkClassEnum const *const hkpWeldingUtilityNumAnglesEnum; // "?hkpWeldingUtilityNumAnglesEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpWeldingUtilityClass; // "?hkpWeldingUtilityClass@@3VhkClass@@B"
// class hkTypeInfo const hkpWeldingUtilityTypeInfo; // "?hkpWeldingUtilityTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpWeldingUtility::staticClass(void);
// void cleanupLoadedObjecthkpWeldingUtility(void *);

//public: static class hkClass const & hkpWeldingUtility::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpWeldingUtility@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpWeldingUtility(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpWeldingUtility@@YAXPAX@Z");
//};

