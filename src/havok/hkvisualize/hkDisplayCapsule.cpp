/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkvisualize\hkDisplayCapsule.h"

#include "havok/hkGeometryUtilities/hkGeometryUtils.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkDisplayCapsule::hkDisplayCapsule(hkVector4 const & a, hkVector4 const & b, float radius, int heightSegments, int sides)
    : hkDisplayGeometry(HK_DISPLAY_CAPSULE), m_heightSegments(heightSegments), m_sides(sides)
{
    m_a = a;
    m_b = b;
    m_radius = radius;
}

void hkDisplayCapsule::buildGeometry()
{
    hkGeometryUtils::createCapsuleGeometry(m_a, m_b, m_radius, m_sides, m_heightSegments, m_transform, m_geometry);
}

void hkDisplayCapsule::getWireframeGeometry(hkArray<hkVector4> &)
{
    // Capsule display uses the generated triangle mesh only.
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkDisplayCapsule::`RTTI Complete Object Locator'; // "??_R4hkDisplayCapsule@@6B@"
// hkDisplayCapsule::`RTTI Class Hierarchy Descriptor'; // "??_R3hkDisplayCapsule@@8"
// hkDisplayCapsule::`RTTI Base Class Array'; // "??_R2hkDisplayCapsule@@8"
// hkDisplayCapsule::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkDisplayCapsule@@8"
// class hkDisplayCapsule::`RTTI Type Descriptor'; // "??_R0?AVhkDisplayCapsule@@@8"

// public: hkDisplayCapsule::hkDisplayCapsule(class hkVector4const &, class hkVector4const &, float, int, int);
// public: virtual void hkDisplayCapsule::buildGeometry(void);
// public: virtual void hkDisplayCapsule::getWireframeGeometry(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &);
// merged_8481A448;
// public: virtual hkDisplayCapsule::~hkDisplayCapsule(void);

//public: hkDisplayCapsule::hkDisplayCapsule(class hkVector4const &, class hkVector4const &, float, int, int)
//{
//    mangled_ppc("??0hkDisplayCapsule@@QAA@ABVhkVector4@@0MHH@Z");
//};

//public: virtual void hkDisplayCapsule::buildGeometry(void)
//{
//    mangled_ppc("?buildGeometry@hkDisplayCapsule@@UAAXXZ");
//};

//public: virtual void hkDisplayCapsule::getWireframeGeometry(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getWireframeGeometry@hkDisplayCapsule@@UAAXAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//merged_8481A448
//{
//    mangled_ppc("merged_8481A448");
//};

//public: virtual hkDisplayCapsule::~hkDisplayCapsule(void)
//{
//    mangled_ppc("??1hkDisplayCapsule@@UAA@XZ");
//};

