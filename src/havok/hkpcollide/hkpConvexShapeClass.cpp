/* ---------- headers */

#include "havok\hkpcollide\hkpConvexShapeClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const WeldResultItems[] =
{
    { hkpConvexShape::WELD_RESULT_REJECT_CONTACT_POINT, "WELD_RESULT_REJECT_CONTACT_POINT" },
    { hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED, "WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED" },
    { hkpConvexShape::WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED, "WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED" },
};

static hkInternalClassEnum const hkpConvexShapeEnums[] =
{
    { "WeldResult", WeldResultItems, 3, 0, 0 }
};

hkClassEnum const * hkpConvexShapeWeldResultEnum = reinterpret_cast<hkClassEnum const *>(hkpConvexShapeEnums);

hkInternalClassMember const hkpConvexShape::Members[] =
{
    { "radius", 0, 0, 11, 0, 0, 0, offsetof(hkpConvexShape, m_radius), 0 },
};

hkClass const hkpConvexShapeClass(
    "hkpConvexShape", &hkpSphereRepShapeClass, sizeof(hkpConvexShape), 0, 0, reinterpret_cast<hkClassEnum const *>(hkpConvexShapeEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkpConvexShape::Members), 1,
    0, 0, 0, 0);

hkInternalClassMember const hkpConvexTransformShapeBase::Members[] =
{
    { "childShape", &hkpSingleShapeContainerClass, 0, 25, 0, 0, 0, offsetof(hkpConvexTransformShapeBase, m_childShape), 0 },
    { "childShapeSize", 0, 0, 7, 0, 0, 1024, offsetof(hkpConvexTransformShapeBase, m_childShapeSize), 0 },
};

hkClass const hkpConvexTransformShapeBaseClass(
    "hkpConvexTransformShapeBase", &hkpConvexShapeClass, sizeof(hkpConvexTransformShapeBase), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpConvexTransformShapeBase::Members), 2,
    0, 0, 0, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkpConvexShape::Members; // "?Members@hkpConvexShape@@2QBUhkInternalClassMember@@B"
// public: static struct hkInternalClassMember const *const const hkpConvexTransformShapeBase::Members; // "?Members@hkpConvexTransformShapeBase@@2QBUhkInternalClassMember@@B"
// class hkClassEnum const *const hkpConvexShapeWeldResultEnum; // "?hkpConvexShapeWeldResultEnum@@3PBVhkClassEnum@@B"
// class hkClass const hkpConvexShapeClass; // "?hkpConvexShapeClass@@3VhkClass@@B"
// class hkClass const hkpConvexTransformShapeBaseClass; // "?hkpConvexTransformShapeBaseClass@@3VhkClass@@B"

