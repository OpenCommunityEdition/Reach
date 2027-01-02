/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkGeometryClass.h"

#include "havok\hkvisualize\hkDisplayBox.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkDisplayBox::hkDisplayBox(hkVector4 const & halfExtents)
    : hkDisplayGeometry(HK_DISPLAY_BOX)
{
    reinterpret_cast<__vector4 &>(m_halfExtents) = reinterpret_cast<__vector4 const &>(halfExtents);
    m_halfExtents = halfExtents;
}

hkDisplayBox::hkDisplayBox()
    : hkDisplayGeometry(HK_DISPLAY_BOX)
{
    m_halfExtents.setZero4();
}

void hkDisplayBox::setParameters(hkVector4 const & halfExtents, hkTransform const & transform)
{
    m_halfExtents = halfExtents;
    m_transform = transform;
}

void hkDisplayBox::buildGeometry()
{
    m_geometry = new hkGeometry;

    m_geometry->m_vertices.expandBy(1)->set(-m_halfExtents(0), m_halfExtents(1), m_halfExtents(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_halfExtents(0), m_halfExtents(1), m_halfExtents(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_halfExtents(0), -m_halfExtents(1), m_halfExtents(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(-m_halfExtents(0), -m_halfExtents(1), m_halfExtents(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(-m_halfExtents(0), m_halfExtents(1), -m_halfExtents(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_halfExtents(0), m_halfExtents(1), -m_halfExtents(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(m_halfExtents(0), -m_halfExtents(1), -m_halfExtents(2), 0.0f);
    m_geometry->m_vertices.expandBy(1)->set(-m_halfExtents(0), -m_halfExtents(1), -m_halfExtents(2), 0.0f);

    for (int i = 0; i < m_geometry->m_vertices.getSize(); ++i)
    {
        m_geometry->m_vertices[i].setTransformedPos(m_transform, m_geometry->m_vertices[i]);
    }

    m_geometry->m_triangles.expandBy(1)->set(3, 2, 1);
    m_geometry->m_triangles.expandBy(1)->set(3, 1, 0);

    m_geometry->m_triangles.expandBy(1)->set(6, 7, 4);
    m_geometry->m_triangles.expandBy(1)->set(6, 4, 5);

    m_geometry->m_triangles.expandBy(1)->set(4, 7, 3);
    m_geometry->m_triangles.expandBy(1)->set(4, 3, 0);

    m_geometry->m_triangles.expandBy(1)->set(2, 6, 5);
    m_geometry->m_triangles.expandBy(1)->set(2, 5, 1);

    m_geometry->m_triangles.expandBy(1)->set(7, 6, 2);
    m_geometry->m_triangles.expandBy(1)->set(7, 2, 3);

    m_geometry->m_triangles.expandBy(1)->set(1, 5, 4);
    m_geometry->m_triangles.expandBy(1)->set(1, 4, 0);
}

void hkDisplayBox::getWireframeGeometry(hkArray<hkVector4> & lines)
{
    lines.setSize(24);

    hkVector4 vertices[8];
    for (int i = 0; i < 8; ++i)
    {
        hkVector4 v;
        reinterpret_cast<__vector4 &>(v) = reinterpret_cast<__vector4 const &>(m_halfExtents);
        if (i & 1)
        {
            v(0) *= -1.0f;
        }
        if (i & 2)
        {
            v(1) *= -1.0f;
        }
        if (i & 4)
        {
            v(2) *= -1.0f;
        }
        vertices[i].setTransformedPos(m_transform, v);
    }

    for (int lineIndex = 0, i = 0; i < 8; ++i)
    {
        for (int j = 1; j < 8; j <<= 1)
        {
            int other = i ^ j;
            if (i < other)
            {
                lines[lineIndex++] = vertices[i];
                lines[lineIndex++] = vertices[other];
            }
        }
    }
}

/* ---------- private code */
