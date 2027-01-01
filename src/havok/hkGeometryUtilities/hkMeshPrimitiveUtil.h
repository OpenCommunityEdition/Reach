#pragma once
#ifndef __HKMESHPRIMITIVEUTIL_H__
#define __HKMESHPRIMITIVEUTIL_H__

/* ---------- headers */

#include "havok/hkGeometryUtilities/hkMeshShapeClass.h"
#include "havok/hkbase/hkArrayInline.h"

/* ---------- constants */

/* ---------- definitions */

class hkMeshPrimitiveUtil
{
public:
    enum PrimitiveStyle
    {
        PRIMITIVE_STYLE_UNKNOWN,
        PRIMITIVE_STYLE_POINT,
        PRIMITIVE_STYLE_LINE,
        PRIMITIVE_STYLE_TRIANGLE
    };

    static PrimitiveStyle getPrimitiveStyle(hkMeshSection::PrimitiveType type);
    static int calculateNumPrimitives(hkMeshSection::PrimitiveType type, int numIndices);
    static int calculateNumIndices(hkMeshSection::PrimitiveType type, int numPrimitives);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int baseVertex, hkArray<unsigned short> & output);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int baseVertex, hkArray<unsigned int> & output);
    static void appendTriangleIndices16(hkMeshSection::PrimitiveType type, unsigned short const * indices, int numIndices, int baseVertex, hkArray<unsigned short> & output);
    static void appendTriangleIndices32(hkMeshSection::PrimitiveType type, unsigned int const * indices, int numIndices, int baseVertex, hkArray<unsigned int> & output);
    static void appendTriangleIndices(hkMeshSection const & section, hkArray<unsigned short> & output);
    static void appendTriangleIndices(hkMeshSection const & section, hkArray<unsigned int> & output);
    static void appendTriangleIndices(hkMeshShape const * shape, int sectionIndex, hkArray<unsigned short> & output);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMESHPRIMITIVEUTIL_H__

