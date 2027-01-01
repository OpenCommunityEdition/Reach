/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkvisualize\hkDisplaySphere.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkQuaternion.h"

void _subdivideRecursive(hkGeometry & geometry, int triangleIndex, float radius, float depth);

hkDisplaySphere::hkDisplaySphere(hkSphere const & sphere, int thetaRes, int phiRes)
    : hkDisplayGeometry(HK_DISPLAY_SPHERE)
    , m_sphere(sphere)
    , m_thetaRes(thetaRes)
    , m_phiRes(phiRes)
{
    m_transform.set(hkQuaternion::getIdentity(), sphere.getPosition());
}

void hkDisplaySphere::buildGeometry()
{
    m_geometry = new hkGeometry;

    // Start with an icosahedron inscribed in the sphere.
    float radius = m_sphere.getRadius();
    {
        float x = radius * 0.525731112119133606f;
        float z = radius * 0.850650808352039932f;
        hkArray<hkVector4> & v = m_geometry->m_vertices;
        v.setSize(12);
        int i = 0;
        v[i++].set(-x, 0.0f, z, 0.0f);
        v[i++].set(x, 0.0f, z, 0.0f);
        v[i++].set(-x, 0.0f, -z, 0.0f);
        v[i++].set(x, 0.0f, -z, 0.0f);
        v[i++].set(0.0f, z, x, 0.0f);
        v[i++].set(0.0f, z, -x, 0.0f);
        v[i++].set(0.0f, -z, x, 0.0f);
        v[i++].set(0.0f, -z, -x, 0.0f);
        v[i++].set(z, x, 0.0f, 0.0f);
        v[i++].set(-z, x, 0.0f, 0.0f);
        v[i++].set(z, -x, 0.0f, 0.0f);
        v[i++].set(-z, -x, 0.0f, 0.0f);

        {
            hkArray<hkGeometry::Triangle> & triangles = m_geometry->m_triangles;
            triangles.setSize(20);
            i = 0;
            triangles[i++].set(1, 4, 0);
            triangles[i++].set(4, 9, 0);
            triangles[i++].set(4, 5, 9);
            triangles[i++].set(8, 5, 4);
            triangles[i++].set(1, 8, 4);
            triangles[i++].set(1, 10, 8);
            triangles[i++].set(10, 3, 8);
            triangles[i++].set(8, 3, 5);
            triangles[i++].set(3, 2, 5);
            triangles[i++].set(3, 7, 2);
            triangles[i++].set(3, 10, 7);
            triangles[i++].set(10, 6, 7);
            triangles[i++].set(6, 11, 7);
            triangles[i++].set(6, 0, 11);
            triangles[i++].set(6, 1, 0);
            triangles[i++].set(10, 1, 6);
            triangles[i++].set(11, 0, 9);
            triangles[i++].set(2, 11, 9);
            triangles[i++].set(5, 2, 9);
            triangles[i++].set(11, 2, 7);
        }
    }
    for (int i = 0; i < 20; ++i)
    {
        _subdivideRecursive(*m_geometry, i, radius, 2.0f);
    }
}

void _subdivideRecursive(hkGeometry & geometry, int triangleIndex, float radius, float depth)
{
    if (depth == 0.0f)
    {
        return;
    }
    int vertexStart = geometry.m_vertices.getSize();
    int triangleStart = geometry.m_triangles.getSize();
    geometry.m_vertices.expandBy(3);
    geometry.m_triangles.expandBy(3);

    {
        hkGeometry::Triangle & triangle = geometry.m_triangles[triangleIndex];
        {
            hkVector4 const & a = geometry.m_vertices[triangle.m_a];
            hkVector4 const & b = geometry.m_vertices[triangle.m_b];
            hkVector4 const & pointC = geometry.m_vertices[triangle.m_c];
            hkVector4 & midAB = geometry.m_vertices[vertexStart];
            hkVector4 & bc = geometry.m_vertices[vertexStart + 1];
            hkVector4 & ca = geometry.m_vertices[vertexStart + 2];

            midAB.setAdd4(a, b);
            midAB.normalize3();
            midAB.mul4(radius);
            bc.setAdd4(b, pointC);
            bc.normalize3();
            bc.mul4(radius);
            ca.setAdd4(pointC, a);
            ca.normalize3();
            ca.mul4(radius);
        }

        {
            hkGeometry::Triangle & triangleA = geometry.m_triangles[triangleStart];
            hkGeometry::Triangle & triangleB = geometry.m_triangles[triangleStart + 1];
            hkGeometry::Triangle & triangleC = geometry.m_triangles[triangleStart + 2];
            triangleA.m_a = triangle.m_a;
            triangleA.m_b = vertexStart;
            triangleA.m_c = vertexStart + 2;
            triangleB.m_a = vertexStart;
            triangleB.m_b = triangle.m_b;
            triangleB.m_c = vertexStart + 1;
            triangleC.m_a = vertexStart + 2;
            triangleC.m_b = vertexStart + 1;
            triangleC.m_c = triangle.m_c;
            triangle.m_a = vertexStart;
            triangle.m_b = vertexStart + 1;
            triangle.m_c = vertexStart + 2;
        }
    }
    _subdivideRecursive(geometry, triangleStart, radius, depth - 1.0f);
    _subdivideRecursive(geometry, triangleStart + 1, radius, depth - 1.0f);
    _subdivideRecursive(geometry, triangleStart + 2, radius, depth - 1.0f);
    _subdivideRecursive(geometry, triangleIndex, radius, depth - 1.0f);
}

void hkDisplaySphere::getWireframeGeometry(hkArray<hkVector4> &)
{
    // Sphere displays supply only the triangulated surface and leave the line buffer untouched.
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkDisplaySphere::`RTTI Complete Object Locator'; // "??_R4hkDisplaySphere@@6B@"
// hkDisplaySphere::`RTTI Class Hierarchy Descriptor'; // "??_R3hkDisplaySphere@@8"
// hkDisplaySphere::`RTTI Base Class Array'; // "??_R2hkDisplaySphere@@8"
// hkDisplaySphere::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkDisplaySphere@@8"
// class hkDisplaySphere::`RTTI Type Descriptor'; // "??_R0?AVhkDisplaySphere@@@8"

// public: hkDisplaySphere::hkDisplaySphere(class hkSphere const &, int, int);
// public: virtual void hkDisplaySphere::buildGeometry(void);
// void _subdivideRecursive(struct hkGeometry &, int, float, float);
// public: virtual void hkDisplaySphere::getWireframeGeometry(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &);
// merged_8481B800;
// public: virtual hkDisplaySphere::~hkDisplaySphere(void);
// public: void hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArrayBase<struct hkGeometry::Triangle>::_setSize(class hkMemoryAllocator &, int);

//public: hkDisplaySphere::hkDisplaySphere(class hkSphere const &, int, int)
//{
//    mangled_ppc("??0hkDisplaySphere@@QAA@ABVhkSphere@@HH@Z");
//};

//public: virtual void hkDisplaySphere::buildGeometry(void)
//{
//    mangled_ppc("?buildGeometry@hkDisplaySphere@@UAAXXZ");
//};

//void _subdivideRecursive(struct hkGeometry &, int, float, float)
//{
//    mangled_ppc("?_subdivideRecursive@@YAXAAUhkGeometry@@HMM@Z");
//};

//public: virtual void hkDisplaySphere::getWireframeGeometry(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?getWireframeGeometry@hkDisplaySphere@@UAAXAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//merged_8481B800
//{
//    mangled_ppc("merged_8481B800");
//};

//public: virtual hkDisplaySphere::~hkDisplaySphere(void)
//{
//    mangled_ppc("??1hkDisplaySphere@@UAA@XZ");
//};

//public: void hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UTriangle@hkGeometry@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkGeometry::Triangle>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UTriangle@hkGeometry@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

