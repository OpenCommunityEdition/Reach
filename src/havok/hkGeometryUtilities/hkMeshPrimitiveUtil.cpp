/* ---------- headers */

#include "havok\hkGeometryUtilities\hkMeshPrimitiveUtil.h"

#include "havok/hkbase/hkString.h"

#define __FILE_HAVOK__ ".\\Mesh\\Utils\\PrimitiveUtil\\hkMeshPrimitiveUtil.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkMeshPrimitiveUtil::PrimitiveStyle hkMeshPrimitiveUtil::getPrimitiveStyle(hkMeshSection::PrimitiveType type)
{
    switch (type)
    {
    default:
#line 28
        HK_ASSERT(0xdd827296, !"Unknown type");
        return PRIMITIVE_STYLE_UNKNOWN;
    case hkMeshSection::PRIMITIVE_TYPE_UNKNOWN:
        return PRIMITIVE_STYLE_UNKNOWN;
    case hkMeshSection::PRIMITIVE_TYPE_POINT_LIST:
        return PRIMITIVE_STYLE_POINT;
    case hkMeshSection::PRIMITIVE_TYPE_LINE_LIST:
        return PRIMITIVE_STYLE_LINE;
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        return PRIMITIVE_STYLE_TRIANGLE;
    }
}

int hkMeshPrimitiveUtil::calculateNumIndices(hkMeshSection::PrimitiveType type, int numPrimitives)
{
    switch (type)
    {
    case hkMeshSection::PRIMITIVE_TYPE_POINT_LIST:
        return numPrimitives;
    case hkMeshSection::PRIMITIVE_TYPE_LINE_LIST:
        return numPrimitives * 2;
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        return numPrimitives * 3;
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        return numPrimitives + 2;
    default:
#line 50
        HK_ASSERT(0x31432423, !"Unknown primitive type");
        return 0;
    }
}

int hkMeshPrimitiveUtil::calculateNumPrimitives(hkMeshSection::PrimitiveType type, int numIndices)
{
    switch (type)
    {
    case hkMeshSection::PRIMITIVE_TYPE_POINT_LIST:
        return numIndices;
    case hkMeshSection::PRIMITIVE_TYPE_LINE_LIST:
        return numIndices / 2;
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        return numIndices / 3;
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        return numIndices - 2;
    default:
#line 64
        HK_ASSERT(0x31432423, !"Unknown primitive type");
        return 0;
    }
}

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int baseVertex, hkArray<unsigned short> & output)
{
    switch (type)
    {
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
    {
        unsigned short * dst = output.expandBy(numIndices);
        for (int i = 0; i < numIndices; ++i)
            dst[i] = static_cast<unsigned short>(baseVertex + i);
        break;
    }
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
    {
        unsigned short * dst = output.expandBy((numIndices - 2) * 3);
        for (int i = 2; i < numIndices; ++i)
        {
            *dst++ = static_cast<unsigned short>(baseVertex + i - 2);
            if ((i & 1) == 0)
            {
                *dst++ = static_cast<unsigned short>(baseVertex + i - 1);
                *dst++ = static_cast<unsigned short>(baseVertex + i);
            }
            else
            {
                *dst++ = static_cast<unsigned short>(baseVertex + i);
                *dst++ = static_cast<unsigned short>(baseVertex + i - 1);
            }
        }
        break;
    }
    default:
#line 102
        HK_ASSERT(0x00243432, !"Unhandled type");
    }
}

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshSection::PrimitiveType type, int numIndices, int baseVertex, hkArray<unsigned int> & output)
{
    switch (type)
    {
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
    {
        unsigned int * dst = output.expandBy(numIndices);
        for (int i = 0; i < numIndices; ++i)
            dst[i] = static_cast<unsigned short>(baseVertex + i);
        break;
    }
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
    {
        unsigned int * dst = output.expandBy((numIndices - 2) * 3);
        for (int i = 2; i < numIndices; ++i)
        {
            *dst++ = static_cast<unsigned int>(baseVertex + i - 2);
            if ((i & 1) == 0)
            {
                *dst++ = static_cast<unsigned int>(baseVertex + i - 1);
                *dst++ = static_cast<unsigned int>(baseVertex + i);
            }
            else
            {
                *dst++ = static_cast<unsigned int>(baseVertex + i);
                *dst++ = static_cast<unsigned int>(baseVertex + i - 1);
            }
        }
        break;
    }
    default:
#line 140
        HK_ASSERT(0x00243432, !"Unhandled type");
    }
}

void hkMeshPrimitiveUtil::appendTriangleIndices16(hkMeshSection::PrimitiveType type, unsigned short const * indices, int numIndices, int baseVertex, hkArray<unsigned short> & output)
{
    switch (type)
    {
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
    {
        unsigned short * dst = output.expandBy(numIndices);
        if (baseVertex == 0)
            hkString::memCpy(dst, indices, numIndices * sizeof(unsigned short));
        else
        {
            for (int i = 0; i < numIndices; ++i)
                dst[i] = static_cast<unsigned short>(baseVertex + indices[i]);
        }
        break;
    }
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
    {
        unsigned short * dst = output.expandBy((numIndices - 2) * 3);
        for (int i = 2; i < numIndices; ++i)
        {
            *dst++ = static_cast<unsigned short>(baseVertex + indices[i - 2]);
            if ((i & 1) == 0)
            {
                *dst++ = static_cast<unsigned short>(baseVertex + indices[i - 1]);
                *dst++ = static_cast<unsigned short>(baseVertex + indices[i]);
            }
            else
            {
                *dst++ = static_cast<unsigned short>(baseVertex + indices[i]);
                *dst++ = static_cast<unsigned short>(baseVertex + indices[i - 1]);
            }
        }
        break;
    }
    default:
#line 188
        HK_ASSERT(0x00243432, !"Unhandled type");
    }
}

void hkMeshPrimitiveUtil::appendTriangleIndices32(hkMeshSection::PrimitiveType type, unsigned int const * indices, int numIndices, int baseVertex, hkArray<unsigned int> & output)
{
    switch (type)
    {
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
    {
        unsigned int * dst = output.expandBy(numIndices);
        if (baseVertex == 0)
            hkString::memCpy(dst, indices, numIndices * sizeof(unsigned int));
        else
        {
            for (int i = 0; i < numIndices; ++i)
                dst[i] = static_cast<unsigned int>(baseVertex + indices[i]);
        }
        break;
    }
    case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
    {
        unsigned int * dst = output.expandBy((numIndices - 2) * 3);
        for (int i = 2; i < numIndices; ++i)
        {
            *dst++ = static_cast<unsigned int>(baseVertex + indices[i - 2]);
            if ((i & 1) == 0)
            {
                *dst++ = static_cast<unsigned int>(baseVertex + indices[i - 1]);
                *dst++ = static_cast<unsigned int>(baseVertex + indices[i]);
            }
            else
            {
                *dst++ = static_cast<unsigned int>(baseVertex + indices[i]);
                *dst++ = static_cast<unsigned int>(baseVertex + indices[i - 1]);
            }
        }
        break;
    }
    default:
#line 234
        HK_ASSERT(0x00243432, !"Unhandled type");
    }
}

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshSection const & section, hkArray<unsigned short> & output)
{
    switch (section.m_indexType)
    {
    case hkMeshSection::INDEX_TYPE_NONE:
        appendTriangleIndices(section.m_primitiveType, section.m_numIndices, section.m_vertexStartIndex, output);
        break;
    case hkMeshSection::INDEX_TYPE_UINT16:
        switch (section.m_primitiveType)
        {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
            appendTriangleIndices16(section.m_primitiveType, static_cast<unsigned short const *>(section.m_indices), section.m_numIndices, 0, output);
            break;
        default:
#line 261
            HK_ASSERT(0x03421423, !"Unhandled index type");
            return;
        }
        break;
    default:
#line 270
        HK_ASSERT(0x00034234, !"Unknown index type");
    }
}

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshSection const & section, hkArray<unsigned int> & output)
{
    switch (section.m_indexType)
    {
    case hkMeshSection::INDEX_TYPE_NONE:
        appendTriangleIndices(section.m_primitiveType, section.m_numIndices, section.m_vertexStartIndex, output);
        break;
    case hkMeshSection::INDEX_TYPE_UINT32:
        switch (section.m_primitiveType)
        {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
            appendTriangleIndices32(section.m_primitiveType, static_cast<unsigned int const *>(section.m_indices), section.m_numIndices, 0, output);
            break;
        default:
#line 298
            HK_ASSERT(0x03421423, !"Unhandled index type");
            return;
        }
        break;
    case hkMeshSection::INDEX_TYPE_UINT16:
        switch (section.m_primitiveType)
        {
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_LIST:
        case hkMeshSection::PRIMITIVE_TYPE_TRIANGLE_STRIP:
        {
            hkLocalArray<unsigned short> indices(section.m_numIndices);
            appendTriangleIndices16(section.m_primitiveType, static_cast<unsigned short const *>(section.m_indices), section.m_numIndices, 0, indices);
            for (int i = 0; i < section.m_numIndices; ++i)
            {
                unsigned int index = indices[i];
                output.pushBack(index);
            }
            break;
        }
        default:
#line 322
            HK_ASSERT(0x03421423, !"Unhandled index type");
            return;
        }
        break;
    default:
#line 332
        HK_ASSERT(0x00034234, !"Unknown index type");
    }
}

void hkMeshPrimitiveUtil::appendTriangleIndices(hkMeshShape const * shape, int sectionIndex, hkArray<unsigned short> & output)
{
    hkMeshSection section;
    shape->lockSection(sectionIndex, hkMeshShape::ACCESS_INDICES, section);
    appendTriangleIndices(section, output);
    shape->unlockSection(section);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static enum hkMeshPrimitiveUtil::PrimitiveStyle hkMeshPrimitiveUtil::getPrimitiveStyle(enum hkMeshSection::PrimitiveType);
// public: static int hkMeshPrimitiveUtil::calculateNumIndices(enum hkMeshSection::PrimitiveType, int);
// public: static int hkMeshPrimitiveUtil::calculateNumPrimitives(enum hkMeshSection::PrimitiveType, int);
// public: static void hkMeshPrimitiveUtil::appendTriangleIndices(enum hkMeshSection::PrimitiveType, int, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &);
// public: static void hkMeshPrimitiveUtil::appendTriangleIndices(enum hkMeshSection::PrimitiveType, int, int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &);
// public: static void hkMeshPrimitiveUtil::appendTriangleIndices16(enum hkMeshSection::PrimitiveType, unsigned short const *, int, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &);
// public: static void hkMeshPrimitiveUtil::appendTriangleIndices32(enum hkMeshSection::PrimitiveType, unsigned int const *, int, int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &);
// public: static void hkMeshPrimitiveUtil::appendTriangleIndices(struct hkMeshSection const &, class hkArray<unsigned short, struct hkContainerHeapAllocator> &);
// public: static void hkMeshPrimitiveUtil::appendTriangleIndices(struct hkMeshSection const &, class hkArray<unsigned int, struct hkContainerHeapAllocator> &);
// public: static void hkMeshPrimitiveUtil::appendTriangleIndices(class hkMeshShape const *, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &);
// public: hkMeshSection::hkMeshSection(void);
// public: hkEnum<enum hkMeshSection::PrimitiveType, unsigned char>::hkEnum<enum hkMeshSection::PrimitiveType, unsigned char>(void);
// public: hkEnum<enum hkMeshSection::MeshSectionIndexType, unsigned char>::hkEnum<enum hkMeshSection::MeshSectionIndexType, unsigned char>(void);

//public: static enum hkMeshPrimitiveUtil::PrimitiveStyle hkMeshPrimitiveUtil::getPrimitiveStyle(enum hkMeshSection::PrimitiveType)
//{
//    mangled_ppc("?getPrimitiveStyle@hkMeshPrimitiveUtil@@SA?AW4PrimitiveStyle@1@W4PrimitiveType@hkMeshSection@@@Z");
//};

//public: static int hkMeshPrimitiveUtil::calculateNumIndices(enum hkMeshSection::PrimitiveType, int)
//{
//    mangled_ppc("?calculateNumIndices@hkMeshPrimitiveUtil@@SAHW4PrimitiveType@hkMeshSection@@H@Z");
//};

//public: static int hkMeshPrimitiveUtil::calculateNumPrimitives(enum hkMeshSection::PrimitiveType, int)
//{
//    mangled_ppc("?calculateNumPrimitives@hkMeshPrimitiveUtil@@SAHW4PrimitiveType@hkMeshSection@@H@Z");
//};

//public: static void hkMeshPrimitiveUtil::appendTriangleIndices(enum hkMeshSection::PrimitiveType, int, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?appendTriangleIndices@hkMeshPrimitiveUtil@@SAXW4PrimitiveType@hkMeshSection@@HHAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkMeshPrimitiveUtil::appendTriangleIndices(enum hkMeshSection::PrimitiveType, int, int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?appendTriangleIndices@hkMeshPrimitiveUtil@@SAXW4PrimitiveType@hkMeshSection@@HHAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkMeshPrimitiveUtil::appendTriangleIndices16(enum hkMeshSection::PrimitiveType, unsigned short const *, int, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?appendTriangleIndices16@hkMeshPrimitiveUtil@@SAXW4PrimitiveType@hkMeshSection@@PBGHHAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkMeshPrimitiveUtil::appendTriangleIndices32(enum hkMeshSection::PrimitiveType, unsigned int const *, int, int, class hkArray<unsigned int, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?appendTriangleIndices32@hkMeshPrimitiveUtil@@SAXW4PrimitiveType@hkMeshSection@@PBIHHAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkMeshPrimitiveUtil::appendTriangleIndices(struct hkMeshSection const &, class hkArray<unsigned short, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?appendTriangleIndices@hkMeshPrimitiveUtil@@SAXABUhkMeshSection@@AAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkMeshPrimitiveUtil::appendTriangleIndices(struct hkMeshSection const &, class hkArray<unsigned int, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?appendTriangleIndices@hkMeshPrimitiveUtil@@SAXABUhkMeshSection@@AAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkMeshPrimitiveUtil::appendTriangleIndices(class hkMeshShape const *, int, class hkArray<unsigned short, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?appendTriangleIndices@hkMeshPrimitiveUtil@@SAXPBVhkMeshShape@@HAAV?$hkArray@GUhkContainerHeapAllocator@@@@@Z");
//};

//public: hkMeshSection::hkMeshSection(void)
//{
//    mangled_ppc("??0hkMeshSection@@QAA@XZ");
//};

//public: hkEnum<enum hkMeshSection::PrimitiveType, unsigned char>::hkEnum<enum hkMeshSection::PrimitiveType, unsigned char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4PrimitiveType@hkMeshSection@@E@@QAA@XZ");
//};

//public: hkEnum<enum hkMeshSection::MeshSectionIndexType, unsigned char>::hkEnum<enum hkMeshSection::MeshSectionIndexType, unsigned char>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4MeshSectionIndexType@hkMeshSection@@E@@QAA@XZ");
//};

