/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpFastMeshShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpcollide/hkpTriangleShape.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Deprecated\\FastMesh\\hkpFastMeshShape.cpp"

hkpFastMeshShape::hkpFastMeshShape(float radius, int numBitsForSubpartIndex)
    : hkpMeshShape(radius, numBitsForSubpartIndex)
{
#line 19
    HK_WARN(0x32285b9a, "Use of hkpFastMeshShape is deprecated. Please use hkpExtendedMeshShape or some other shape.");
}

hkpShape const * hkpFastMeshShape::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
#line 25
    HK_WARN_ONCE(0x32285b9a, "Use of hkpFastMeshShape is deprecated. Please use hkpExtendedMeshShape or some other shape.");

    HK_ASSERT2(0x6810be4e, m_subparts.getSize() == 1, "hkpFastMeshShape only works with one subpart");

    int triIndex = key;
    Subpart const & part = m_subparts[0];
#line 35
    HK_ASSERT2(0x27c96ec3, part.m_stridingType == INDICES_INT16, "hkpFastMeshShape only works with INDICES_INT16");
    HK_ASSERT2(0x3e4da054, (part.m_vertexStriding & 15) == 0, "hkpFastMeshShape only works with vertex striding of multiple of 16");
    HK_ASSERT2(0x21ca33fc, (hkUlong(part.m_vertexBase) & 15) == 0, "hkpFastMeshShape only works with aligned vertices");

    unsigned short const * vertexIndices = hkAddByteOffsetConst(static_cast<unsigned short const *>(part.m_indexBase), part.m_indexStriding * triIndex);
#line 42
    HK_ASSERT2(0x0978f756, part.m_flipAlternateTriangles == 0 || part.m_flipAlternateTriangles == 1, "m_flipAlternateTriangles must equal 0 or 1");

    int flip = triIndex & part.m_flipAlternateTriangles;
    hkVector4 const * base = reinterpret_cast<hkVector4 const *>(part.m_vertexBase);
    hkVector4 const * a = hkAddByteOffsetConst(base, part.m_vertexStriding * vertexIndices[0]);
    hkVector4 const * b = hkAddByteOffsetConst(base, part.m_vertexStriding * vertexIndices[1 + flip]);
    hkVector4 const * c = hkAddByteOffsetConst(base, part.m_vertexStriding * vertexIndices[1 + (flip ^ 1)]);
    unsigned short weldingInfo = m_weldingInfo.getSize() == 0 ? 0 : m_weldingInfo[part.m_triangleOffset + triIndex];

#line 56
    if (!(sizeof( hkpTriangleShape ) <= HK_SHAPE_BUFFER_SIZE))
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x51b0bd8f, "sizeof( hkpTriangleShape ) <= HK_SHAPE_BUFFER_SIZE", __FILE_HAVOK__, 56))
            __debugbreak();
    }
    hkpTriangleShape * triangleShape = new (&buffer) hkpTriangleShape(m_radius, weldingInfo, m_weldingType);
    triangleShape->getVertex(0).setMul4(*a, m_scaling);
    triangleShape->getVertex(1).setMul4(*b, m_scaling);
    triangleShape->getVertex(2).setMul4(*c, m_scaling);
    return triangleShape;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Shape/Convex/Triangle/hkpTriangleShape.inl"

hkVector4 & hkpTriangleShape::getVertex(int i)
{
#line 62
    HK_ASSERT2(0x312d54aa, i>=0 && i < 3, "A triangle has only 3 vertices");
    return (&m_vertexA)[i];
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpFastMeshShape::hkpFastMeshShape(float, int);
// public: virtual class hkpShape const * hkpFastMeshShape::getChildShape(unsigned int, char (&)[512]) const;
// public: class hkVector4& hkpTriangleShape::getVertex(int);

//public: hkpFastMeshShape::hkpFastMeshShape(float, int)
//{
//    mangled_ppc("??0hkpFastMeshShape@@QAA@MH@Z");
//};

//public: virtual class hkpShape const * hkpFastMeshShape::getChildShape(unsigned int, char (&)[512]) const
//{
//    mangled_ppc("?getChildShape@hkpFastMeshShape@@UBAPBVhkpShape@@IAAY0CAA@D@Z");
//};

//public: class hkVector4& hkpTriangleShape::getVertex(int)
//{
//    mangled_ppc("?getVertex@hkpTriangleShape@@QAAAAVhkVector4@@H@Z");
//};

