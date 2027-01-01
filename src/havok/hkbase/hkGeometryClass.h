#pragma once
#ifndef __HKGEOMETRYCLASS_H__
#define __HKGEOMETRYCLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

struct hkGeometry
{
    struct Triangle
    {
        static hkClass const & staticClass();

        void set(int a, int b, int c, int material = -1);

        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkGeometry) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkGeometry)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Types/Geometry/hkGeometry.h", 19))
        {
            __debugbreak();
        }
        return storage;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkGeometry));
        }
    }

    hkGeometry();
    static void * operator new(unsigned int size);

    explicit hkGeometry(hkFinishLoadedObjectFlag flag)
        : m_vertices(flag), m_triangles(flag)
    {
    }

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

template<>
struct hkIsPodType<hkVector4> : public hkTraitBool<true>
{
};

template<>
struct hkIsPodType<hkGeometry::Triangle> : public hkTraitBool<true>
{
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkGeometryTriangleClass;
extern hkTypeInfo const hkGeometryTriangleTypeInfo;
extern hkClass const hkGeometryClass;
extern hkTypeInfo const hkGeometryTypeInfo;

/* ---------- public code */

#endif // __HKGEOMETRYCLASS_H__

