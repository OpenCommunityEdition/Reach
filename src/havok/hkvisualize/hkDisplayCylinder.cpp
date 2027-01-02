/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkQuaternion.h"

#include "havok\hkvisualize\hkDisplayCylinder.h"

/* ---------- constants */

extern __vector4 const hkQuadReal1000;
extern __vector4 const hkQuadReal0100;
extern __vector4 const hkQuadReal0010;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkDisplayCylinder::hkDisplayCylinder(hkVector4 const & a, hkVector4 const & b, float radius, int sides, int heightSegments)
    : hkDisplayGeometry(HK_DISPLAY_CYLINDER)
    , m_sides(sides)
    , m_heightSegments(heightSegments)
{
    m_a = a;
    m_b = b;
    m_radius = radius;
}

void hkDisplayCylinder::buildGeometry()
{
    int const & numHeightSegments = m_heightSegments;
    int const & sides = m_sides;

    hkVector4 delta;
    delta.setSub4(m_a, m_b);
    float dist = delta.length3();

    hkVector4 const & bot = m_b;

    hkVector4 stepVec;
    stepVec.setSub4(m_a, m_b);
    stepVec.mul4(1.0f / static_cast<float>(numHeightSegments));

    hkVector4 axisDir;
    reinterpret_cast<__vector4 &>(axisDir) = reinterpret_cast<__vector4 const &>(stepVec);
    axisDir.normalize3();

    hkVector4 orthoVec;
    if (hkMath::fabs(axisDir(0)) > 0.5f)
    {
        orthoVec = hkQuadReal0100;
    }
    else if (hkMath::fabs(axisDir(1)) > 0.5f)
    {
        orthoVec = hkQuadReal0010;
    }
    else
    {
        orthoVec = hkQuadReal1000;
    }

    hkVector4 rad;
    rad.setCross(axisDir, orthoVec);
    rad.normalize3();
    rad.mul4(m_radius);

    hkQuaternion stepQ(axisDir, (2.0f * 3.14159265358979323846f) / static_cast<float>(sides));
    hkQuaternion rotQ(axisDir, 0.0f);

    m_geometry = new hkGeometry;
    *m_geometry->m_vertices.expandBy(1) = bot;

    hkVector4 topPt;
    topPt.setMul4(static_cast<float>(numHeightSegments), stepVec);
    topPt.add4(bot);
    *m_geometry->m_vertices.expandBy(1) = topPt;

    for (int i = 0; i < sides; ++i)
    {
        hkVector4 dir;
        dir.setRotatedDir(rotQ, rad);

        hkVector4 v;
        v.setAdd4(bot, dir);

        for (int j = 0; j < numHeightSegments; ++j)
        {
            *m_geometry->m_vertices.expandBy(1) = v;
            v.add4(stepVec);
        }
        *m_geometry->m_vertices.expandBy(1) = v;

        hkQuaternion prev(rotQ);
        rotQ.setMul(prev, stepQ);
    }

    {
        int stride = numHeightSegments + 1;
        int numVerts = sides * (numHeightSegments + 1) + 2;
        int quad[4] = { 2, stride + 2, 3, stride + 3 };

        for (int i = 0; i < sides; ++i)
        {
            for (int j = 0; j < numHeightSegments; ++j)
            {
                m_geometry->m_triangles.expandBy(1)->set(quad[0], quad[1], quad[2]);
                m_geometry->m_triangles.expandBy(1)->set(quad[2], quad[1], quad[3]);
                ++quad[0];
                ++quad[1];
                ++quad[2];
                ++quad[3];
            }
            ++quad[0];
            ++quad[1];
            ++quad[2];
            ++quad[3];
            if (quad[3] >= numVerts)
            {
                quad[1] += 2 - numVerts;
                quad[3] += 2 - numVerts;
            }
        }

        for (int cap = 0; cap < 2; ++cap)
        {
            int start = (cap != 0 ? numHeightSegments : 0) + 2;
            for (int i = 0; i < sides; ++i)
            {
                int next = start + stride;
                if (next >= numVerts)
                {
                    next += 2 - numVerts;
                }
                if (cap != 0)
                {
                    m_geometry->m_triangles.expandBy(1)->set(cap, start, next);
                }
                else
                {
                    m_geometry->m_triangles.expandBy(1)->set(cap, next, start);
                }
                start = next;
            }
        }
    }
}

void hkDisplayCylinder::getWireframeGeometry(hkArray<hkVector4> & lines)
{
}

/* ---------- private code */
