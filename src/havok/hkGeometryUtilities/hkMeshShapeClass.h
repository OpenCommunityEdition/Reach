#pragma once
#ifndef __HKMESHSHAPECLASS_H__
#define __HKMESHSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkMeshVertexBuffer;

class hkMeshMaterial : public hkReferencedObject
{
};

struct hkMeshSection
{
    enum MeshSectionIndexType
    {
        INDEX_TYPE_NONE,
        INDEX_TYPE_UINT16,
        INDEX_TYPE_UINT32
    };

    enum PrimitiveType
    {
        PRIMITIVE_TYPE_UNKNOWN,
        PRIMITIVE_TYPE_POINT_LIST,
        PRIMITIVE_TYPE_LINE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_LIST,
        PRIMITIVE_TYPE_TRIANGLE_STRIP
    };

    static hkClass const & staticClass();

    hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;
    void const * m_indices;
    hkMeshVertexBuffer * m_vertexBuffer;
    hkMeshMaterial * m_material;
    int m_sectionIndex;
};

struct hkMeshSectionCinfo
{
    static hkClass const & staticClass();

    hkMeshVertexBuffer * m_vertexBuffer;
    hkMeshMaterial * m_material;
    hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;
    int m_numPrimitives;
    hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;
    void const * m_indices;
    int m_vertexStartIndex;
    int m_transformIndex;
};

class hkMeshShape : public hkReferencedObject
{
public:
    hkMeshShape() {}

    explicit hkMeshShape(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    virtual int getNumSections() const = 0;
    virtual void lockSection(int section, unsigned char access, hkMeshSection & result) const = 0;
    virtual void unlockSection(hkMeshSection const & section) const = 0;

    // Names are optional. The base shape has no name storage.
    virtual char const * getName() const { return HK_NULL; }
    virtual void setName(char const *) const {}

    enum AccessFlags
    {
        ACCESS_INDICES = 1,
        ACCESS_VERTEX_BUFFER = 2
    };
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkReferencedObjectClass;
extern hkClass const hkMeshVertexBufferClass;
extern hkClass const hkMeshMaterialClass;
extern hkClass const hkMeshSectionClass;
extern hkClass const hkMeshSectionCinfoClass;
extern hkClass const hkMeshShapeClass;
extern hkTypeInfo const hkMeshSectionTypeInfo;
extern hkTypeInfo const hkMeshSectionCinfoTypeInfo;
extern hkClassEnum const * hkMeshSectionMeshSectionIndexTypeEnum;
extern hkClassEnum const * hkMeshSectionPrimitiveTypeEnum;
extern hkClassEnum const * hkMeshShapeAccessFlagsEnum;

/* ---------- public code */

#endif // __HKMESHSHAPECLASS_H__

