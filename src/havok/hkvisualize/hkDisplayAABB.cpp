/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkGeometryClass.h"

#include "havok\hkvisualize\hkDisplayAABB.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkDisplayAABB::hkDisplayAABB(hkVector4 const & minExtent, hkVector4 const & maxExtent)
    : hkDisplayGeometry(HK_DISPLAY_AABB)
{
    reinterpret_cast<__vector4 &>(m_minExtent) = reinterpret_cast<__vector4 const &>(minExtent);
    reinterpret_cast<__vector4 &>(m_maxExtent) = reinterpret_cast<__vector4 const &>(maxExtent);
}

hkDisplayAABB::hkDisplayAABB()
    : hkDisplayGeometry(HK_DISPLAY_AABB)
{
    m_minExtent.setZero4();
    m_maxExtent.setZero4();
}

void hkDisplayAABB::setExtents(hkVector4 const & minExtent, hkVector4 const & maxExtent)
{
    m_minExtent = minExtent;
    m_maxExtent = maxExtent;
}

void hkDisplayAABB::buildGeometry()
{
    m_geometry = new hkGeometry;

    m_geometry->m_vertices.expandBy(1)->set(m_minExtent(0), m_minExtent(1), m_minExtent(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_minExtent(0), m_minExtent(1), m_maxExtent(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_maxExtent(0), m_minExtent(1), m_minExtent(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_minExtent(0), m_maxExtent(1), m_minExtent(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2), 0.0f);

    m_geometry->m_triangles.expandBy(1)->set(0, 3, 1);
    m_geometry->m_triangles.expandBy(1)->set(1, 3, 2);

    m_geometry->m_triangles.expandBy(1)->set(2, 6, 5);
    m_geometry->m_triangles.expandBy(1)->set(5, 1, 2);

    m_geometry->m_triangles.expandBy(1)->set(5, 6, 4);
    m_geometry->m_triangles.expandBy(1)->set(4, 6, 7);

    m_geometry->m_triangles.expandBy(1)->set(7, 3, 0);
    m_geometry->m_triangles.expandBy(1)->set(0, 4, 7);

    m_geometry->m_triangles.expandBy(1)->set(0, 1, 4);
    m_geometry->m_triangles.expandBy(1)->set(4, 1, 5);

    m_geometry->m_triangles.expandBy(1)->set(2, 3, 6);
    m_geometry->m_triangles.expandBy(1)->set(6, 3, 7);
}

hkVector4 const & hkDisplayAABB::getMinExtent()
{
    return m_minExtent;
}

hkVector4 const & hkDisplayAABB::getMaxExtent()
{
    return m_maxExtent;
}

void hkDisplayAABB::getWireframeGeometry(hkArray<hkVector4> & lines)
{
    lines.setSize(24);

    lines[0].set(m_minExtent(0), m_minExtent(1), m_minExtent(2), 0.0f);
    lines[1].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2), 0.0f);

    lines[2].set(m_minExtent(0), m_minExtent(1), m_minExtent(2), 0.0f);
    lines[3].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2), 0.0f);

    lines[4].set(m_minExtent(0), m_minExtent(1), m_minExtent(2), 0.0f);
    lines[5].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2), 0.0f);

    lines[6].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2), 0.0f);
    lines[7].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2), 0.0f);

    lines[8].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2), 0.0f);
    lines[9].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2), 0.0f);

    lines[10].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2), 0.0f);
    lines[11].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2), 0.0f);

    lines[12].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2), 0.0f);
    lines[13].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2), 0.0f);

    lines[14].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2), 0.0f);
    lines[15].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2), 0.0f);

    lines[16].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2), 0.0f);
    lines[17].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2), 0.0f);

    lines[18].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2), 0.0f);
    lines[19].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2), 0.0f);

    lines[20].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2), 0.0f);
    lines[21].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2), 0.0f);

    lines[22].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2), 0.0f);
    lines[23].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2), 0.0f);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkDisplayAABB::`RTTI Complete Object Locator'; // "??_R4hkDisplayAABB@@6B@"
// hkDisplayAABB::`RTTI Class Hierarchy Descriptor'; // "??_R3hkDisplayAABB@@8"
// hkDisplayAABB::`RTTI Base Class Array'; // "??_R2hkDisplayAABB@@8"
// hkDisplayAABB::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkDisplayAABB@@8"
// class hkDisplayAABB::`RTTI Type Descriptor'; // "??_R0?AVhkDisplayAABB@@@8"

// public: hkDisplayAABB::hkDisplayAABB(class hkVector4const &, class hkVector4const &);
// public: hkDisplayAABB::hkDisplayAABB(void);
// public: void hkDisplayAABB::setExtents(class hkVector4const &, class hkVector4const &);
// public: virtual void hkDisplayAABB::buildGeometry(void);
// public: class hkVector4const & hkDisplayAABB::getMinExtent(void);
// public: class hkVector4const & hkDisplayAABB::getMaxExtent(void);
// public: virtual void hkDisplayAABB::getWireframeGeometry(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &);
// merged_8481D8D8;
// public: virtual hkDisplayAABB::~hkDisplayAABB(void);

//public: hkDisplayAABB::hkDisplayAABB(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("??0hkDisplayAABB@@QAA@ABVhkVector4@@0@Z");
//};

//public: hkDisplayAABB::hkDisplayAABB(void)
//{
//    mangled_ppc("??0hkDisplayAABB@@QAA@XZ");
//};

//public: void hkDisplayAABB::setExtents(class hkVector4const &, class hkVector4const &)
//{
//    mangled_ppc("?setExtents@hkDisplayAABB@@QAAXABVhkVector4@@0@Z");
//};

//public: virtual void hkDisplayAABB::buildGeometry(void)
//{
//    mangled_ppc("?buildGeometry@hkDisplayAABB@@UAAXXZ");
//};

//public: class hkVector4const & hkDisplayAABB::getMinExtent(void)
//{
//    mangled_ppc("?getMinExtent@hkDisplayAABB@@QAAABVhkVector4@@XZ");
//};

//public: class hkVector4const & hkDisplayAABB::getMaxExtent(void)
//{
//    mangled_ppc("?getMaxExtent@hkDisplayAABB@@QAAABVhkVector4@@XZ");
//};

//public: virtual void hkDisplayAABB::getWireframeGeometry(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getWireframeGeometry@hkDisplayAABB@@UAAXAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//merged_8481D8D8
//{
//    mangled_ppc("merged_8481D8D8");
//};

//public: virtual hkDisplayAABB::~hkDisplayAABB(void)
//{
//    mangled_ppc("??1hkDisplayAABB@@UAA@XZ");
//};

