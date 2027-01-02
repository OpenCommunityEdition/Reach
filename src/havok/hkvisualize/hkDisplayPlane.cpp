/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkGeometryClass.h"

#include "havok\hkvisualize\hkDisplayPlane.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkDisplayPlane::hkDisplayPlane(hkVector4 const & normal, hkVector4 const & perpToNormal, hkVector4 const & center, hkVector4 const & extents)
    : hkDisplayGeometry(HK_DISPLAY_PLANE)
{
    reinterpret_cast<__vector4 &>(m_normal) = reinterpret_cast<__vector4 const &>(normal);
    reinterpret_cast<__vector4 &>(m_center) = reinterpret_cast<__vector4 const &>(center);
    reinterpret_cast<__vector4 &>(m_perpToNormal) = reinterpret_cast<__vector4 const &>(perpToNormal);
    reinterpret_cast<__vector4 &>(m_extents) = reinterpret_cast<__vector4 const &>(extents);
}

hkDisplayPlane::hkDisplayPlane()
    : hkDisplayGeometry(HK_DISPLAY_PLANE)
{
    m_extents.setZero4();
    m_normal.setZero4();
    m_center.setZero4();
    m_perpToNormal.setZero4();
}

void hkDisplayPlane::createPlanePoints(hkVector4 * points)
{
    hkVector4 otherPerp;
    otherPerp.setCross(m_normal, m_perpToNormal);

    for (int i = 0; i < 4; ++i)
    {
        points[i] = m_center;
    }

    hkVector4 otherPerpScaled;
    otherPerpScaled.setMul4(m_extents, otherPerp);

    hkVector4 perpScaled;
    perpScaled.setMul4(m_extents, m_perpToNormal);

    points[0].add4(otherPerpScaled);
    points[0].add4(perpScaled);

    points[1].add4(otherPerpScaled);
    points[1].sub4(perpScaled);

    points[2].sub4(otherPerpScaled);
    points[2].add4(perpScaled);

    points[3].sub4(otherPerpScaled);
    points[3].sub4(perpScaled);
}

hkVector4 & hkDisplayPlane::getNormal()
{
    return m_normal;
}

hkVector4 & hkDisplayPlane::getCenter()
{
    return m_center;
}

hkVector4 & hkDisplayPlane::getPerpToNormal()
{
    return m_perpToNormal;
}

hkVector4 & hkDisplayPlane::getExtents()
{
    return m_extents;
}

void hkDisplayPlane::setParameters(hkVector4 const & normal, hkVector4 const & perpToNormal, hkVector4 const & center, hkVector4 const & extents)
{
    m_normal = normal;
    m_center = center;
    m_perpToNormal = perpToNormal;
    m_extents = extents;
}

void hkDisplayPlane::buildGeometry()
{
    m_geometry = new hkGeometry;
    m_geometry->m_vertices.setSize(5);
    m_geometry->m_vertices[4] = m_center;
    createPlanePoints(&m_geometry->m_vertices[0]);

    m_geometry->m_triangles.expandBy(1)->set(2, 4, 3);
    m_geometry->m_triangles.expandBy(1)->set(0, 4, 2);
    m_geometry->m_triangles.expandBy(1)->set(1, 4, 0);
    m_geometry->m_triangles.expandBy(1)->set(3, 4, 1);
}

void hkDisplayPlane::getWireframeGeometry(hkArray<hkVector4> & lines)
{
    lines.setSize(12);
    hkVector4 points[4];
    createPlanePoints(points);

    lines[0] = points[0];
    lines[1] = points[1];
    lines[2] = points[1];
    lines[3] = points[2];
    lines[4] = points[2];
    lines[5] = points[3];
    lines[6] = points[3];
    lines[7] = points[0];
    lines[8] = points[0];
    lines[9] = points[2];
    lines[10] = points[1];
    lines[11] = points[3];
}

/* ---------- private code */
