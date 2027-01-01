/* ---------- headers */

#include "havok\hkvisualize\hkDisplayConvex.h"

#include "havok/hkbase/hkGeometryClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkDisplayConvex::hkDisplayConvex(hkGeometry * geometry)
    : hkDisplayGeometry(HK_DISPLAY_CONVEX)
{
    m_geometry = geometry;
}

void hkDisplayConvex::buildGeometry()
{
    // The caller supplies the completed convex mesh.
}

void hkDisplayConvex::getWireframeGeometry(hkArray<hkVector4> & lines)
{
    if (m_geometry)
    {
        int a, b, c;
        for (int i = m_geometry->m_triangles.getSize() - 1; i >= 0; --i)
        {
            a = m_geometry->m_triangles[i].m_a;
            b = m_geometry->m_triangles[i].m_b;
            c = m_geometry->m_triangles[i].m_c;

            lines.pushBack(m_geometry->m_vertices[a]);
            lines.pushBack(m_geometry->m_vertices[b]);
            lines.pushBack(m_geometry->m_vertices[a]);
            lines.pushBack(m_geometry->m_vertices[c]);
            lines.pushBack(m_geometry->m_vertices[b]);
            lines.pushBack(m_geometry->m_vertices[c]);
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkDisplayConvex::`RTTI Complete Object Locator'; // "??_R4hkDisplayConvex@@6B@"
// hkDisplayConvex::`RTTI Class Hierarchy Descriptor'; // "??_R3hkDisplayConvex@@8"
// hkDisplayConvex::`RTTI Base Class Array'; // "??_R2hkDisplayConvex@@8"
// hkDisplayConvex::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkDisplayConvex@@8"
// hkDisplayGeometry::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkDisplayGeometry@@8"
// hkDisplayGeometry::`RTTI Class Hierarchy Descriptor'; // "??_R3hkDisplayGeometry@@8"
// hkDisplayGeometry::`RTTI Base Class Array'; // "??_R2hkDisplayGeometry@@8"
// const hkDisplayGeometry::`RTTI Complete Object Locator'; // "??_R4hkDisplayGeometry@@6B@"
// class hkDisplayConvex::`RTTI Type Descriptor'; // "??_R0?AVhkDisplayConvex@@@8"
// class hkDisplayGeometry::`RTTI Type Descriptor'; // "??_R0?AVhkDisplayGeometry@@@8"

// public: hkDisplayConvex::hkDisplayConvex(struct hkGeometry *);
// public: virtual void hkDisplayConvex::buildGeometry(void);
// public: virtual void hkDisplayConvex::getWireframeGeometry(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &);
// public: hkDisplayGeometry::hkDisplayGeometry(enum hkDisplayGeometryType);
// merged_848190B0;
// public: static void hkDisplayGeometry::operator delete(void *);
// merged_84819150;
// public: virtual hkDisplayConvex::~hkDisplayConvex(void);

//public: hkDisplayConvex::hkDisplayConvex(struct hkGeometry *)
//{
//    mangled_ppc("??0hkDisplayConvex@@QAA@PAUhkGeometry@@@Z");
//};

//public: virtual void hkDisplayConvex::buildGeometry(void)
//{
//    mangled_ppc("?buildGeometry@hkDisplayConvex@@UAAXXZ");
//};

//public: virtual void hkDisplayConvex::getWireframeGeometry(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getWireframeGeometry@hkDisplayConvex@@UAAXAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: hkDisplayGeometry::hkDisplayGeometry(enum hkDisplayGeometryType)
//{
//    mangled_ppc("??0hkDisplayGeometry@@QAA@W4hkDisplayGeometryType@@@Z");
//};

//merged_848190B0
//{
//    mangled_ppc("merged_848190B0");
//};

//public: static void hkDisplayGeometry::operator delete(void *)
//{
//    mangled_ppc("??3hkDisplayGeometry@@SAXPAX@Z");
//};

//merged_84819150
//{
//    mangled_ppc("merged_84819150");
//};

//public: virtual hkDisplayConvex::~hkDisplayConvex(void)
//{
//    mangled_ppc("??1hkDisplayConvex@@UAA@XZ");
//};

