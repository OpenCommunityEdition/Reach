/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkSceneData\hkxMeshSection.h"

#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkbase/hkMemUtil.h"
#include "havok/hkSceneData/hkxIndexBuffer.h"
#include "havok/hkSceneData/hkxVertexBuffer.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkxMeshSection::hkxMeshSection(hkxMeshSection const & other)
    : hkReferencedObject(other)
{
    *this = other;
}

unsigned int hkxMeshSection::getNumTriangles() const
{
    unsigned int total = 0;
    for (int i = 0; i < m_indexBuffers.getSize(); ++i)
    {
        hkxIndexBuffer * buffer = m_indexBuffers[i];
        total += buffer->getNumTriangles();
    }
    return total;
}

void hkxMeshSection::getTriangleIndices(unsigned int triangle, unsigned int & a, unsigned int & b, unsigned int & c) const
{
    unsigned int first = 0;
    for (int i = 0; i < m_indexBuffers.getSize(); ++i)
    {
        hkxIndexBuffer * ib = m_indexBuffers[i];
        unsigned int numTris = ib->getNumTriangles();
        if (triangle < first + numTris)
        {
            ib->getTriangleIndices(triangle - first, a, b, c);
            return;
        }
        first += numTris;
    }
}

void hkxMeshSection::collectVertexPositions(hkArray<hkVector4> & vertices) const
{
    hkxVertexBuffer * buffer = m_vertexBuffer;
    if (buffer)
    {
        hkxVertexDescription const & description = buffer->getVertexDesc();
        hkxVertexDescription::ElementDecl const * positionDecl = description.getElementDecl(hkxVertexDescription::HKX_DU_POSITION, 0);
        int numVertices = buffer->getNumVertices();
        if (positionDecl && numVertices > 0)
        {
            void * data = buffer->getVertexDataPtr(*positionDecl);
            int stride = positionDecl->m_byteStride;
            int offset = vertices.getSize();
            vertices.setSize(offset + numVertices);
            for (int i = 0; i < numVertices; ++i)
            {
                hkVector4 const & point = *static_cast<hkVector4 const *>(data);
                vertices[i + offset] = point;
                data = hkAddByteOffset(data, stride);
            }
        }
    }
}

void hkxMeshSection::appendGeometry(hkGeometry & geometry, int materialIndex)
{
    collectVertexPositions(geometry.m_vertices);
    for (int i = 0; i < m_indexBuffers.getSize(); ++i)
    {
        hkxIndexBuffer * ib = m_indexBuffers[i];
        int numIndices = ib->m_indices16.getSize() | ib->m_indices32.getSize();
        bool use16BitIndices = ib->m_indices16.getSize() > 0;
        int index = 0;
        while (index < numIndices)
        {
            hkGeometry::Triangle triangle;
            triangle.m_material = materialIndex;
            switch (ib->m_indexType)
            {
            case hkxIndexBuffer::INDEX_TYPE_TRI_LIST:
                triangle.m_a = use16BitIndices ? ib->m_indices16[index] : ib->m_indices32[index];
                triangle.m_b = use16BitIndices ? ib->m_indices16[index + 1] : ib->m_indices32[index + 1];
                triangle.m_c = use16BitIndices ? ib->m_indices16[index + 2] : ib->m_indices32[index + 2];
                index += 3;
                break;
            case hkxIndexBuffer::INDEX_TYPE_TRI_STRIP:
                if (index < 2)
                {
                    ++index;
                    continue;
                }
                if (index == 2)
                {
                    triangle.m_a = use16BitIndices ? ib->m_indices16[0] : ib->m_indices32[0];
                    triangle.m_b = use16BitIndices ? ib->m_indices16[1] : ib->m_indices32[1];
                    triangle.m_c = use16BitIndices ? ib->m_indices16[2] : ib->m_indices32[2];
                    ++index;
                    break;
                }
                {
                    hkGeometry::Triangle const & previous = geometry.m_triangles[geometry.m_triangles.getSize() - 1];
                    triangle.m_a = previous.m_c;
                    triangle.m_b = previous.m_b;
                    triangle.m_c = use16BitIndices ? ib->m_indices16[index] : ib->m_indices32[index];
                    ++index;
                }
                break;
            default:
                {
                    char buf[512];
                    hkErrStream ostr(buf, sizeof(buf));
                    ostr << "Unsupported index buffer type - Ignoring";
                    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xabbaa883, buf, ".\\Mesh\\hkxMeshSection.cpp", 141);
                }
                index = numIndices;
                continue;
            }
            geometry.m_triangles.pushBack(triangle);
        }
    }
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkxMeshSection::hkxMeshSection(class hkxMeshSection const &);
// public: unsigned int hkxMeshSection::getNumTriangles(void) const;
// public: void hkxMeshSection::getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &) const;
// public: void hkxMeshSection::collectVertexPositions(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &) const;
// public: void hkxMeshSection::appendGeometry(struct hkGeometry &, int);
// public: class hkxMeshSection & hkxMeshSection::operator=(class hkxMeshSection const &);
// public: int hkxVertexBuffer::getNumVertices(void) const;
// public: class hkxVertexDescription const & hkxVertexBuffer::getVertexDesc(void) const;
// public: enum hkxIndexBuffer::IndexType hkEnum<enum hkxIndexBuffer::IndexType, signed char>::operator enum hkxIndexBuffer::IndexType(void) const;
// public: hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator>(void);
// public: hkArray<class hkRefVariant, struct hkContainerHeapAllocator>::hkArray<class hkRefVariant, struct hkContainerHeapAllocator>(void);
// public: hkRefPtr<class hkxVertexBuffer>::hkRefPtr<class hkxVertexBuffer>(void);
// public: void hkRefPtr<class hkxVertexBuffer>::operator=(class hkRefPtr<class hkxVertexBuffer> const &);
// public: class hkxVertexBuffer * hkRefPtr<class hkxVertexBuffer>::operator class hkxVertexBuffer *(void) const;
// public: hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >(void);
// public: class hkRefPtr<class hkxIndexBuffer> const & hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::operator[](int) const;
// public: class hkRefPtr<class hkxIndexBuffer> & hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::operator[](int);
// public: int hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::getSize(void) const;
// public: class hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator> & hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator> const &);
// public: hkRefPtr<class hkxMaterial>::hkRefPtr<class hkxMaterial>(void);
// public: void hkRefPtr<class hkxMaterial>::operator=(class hkRefPtr<class hkxMaterial> const &);
// public: hkArrayBase<class hkRefVariant>::hkArrayBase<class hkRefVariant>(void);
// public: class hkArray<class hkRefVariant, struct hkContainerHeapAllocator> & hkArray<class hkRefVariant, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkRefVariant, struct hkContainerHeapAllocator> const &);
// public: class hkxIndexBuffer * hkRefPtr<class hkxIndexBuffer>::operator class hkxIndexBuffer *(void) const;
// public: class hkxVertexBuffer * hkRefPtr<class hkxVertexBuffer>::val(void) const;
// protected: class hkArrayBase<class hkRefPtr<class hkxIndexBuffer> > & hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkRefPtr<class hkxIndexBuffer> > const &, struct hkTraitBool<0>);
// protected: class hkArrayBase<class hkRefVariant> & hkArrayBase<class hkRefVariant>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkRefVariant> const &, struct hkTraitBool<0>);
// public: class hkxIndexBuffer * hkRefPtr<class hkxIndexBuffer>::val(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::copy(class hkRefPtr<class hkxIndexBuffer> *, class hkRefPtr<class hkxIndexBuffer> const *, int);
// public: static void hkArrayUtil::constructWithArray<class hkRefPtr<class hkxIndexBuffer> >(class hkRefPtr<class hkxIndexBuffer> *, int, class hkRefPtr<class hkxIndexBuffer> const *, struct hkTraitBool<0>);
// public: int hkArrayBase<class hkRefVariant>::getSize(void) const;
// public: void hkArrayBase<class hkRefVariant>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayBase<class hkRefVariant>::copy(class hkRefVariant *, class hkRefVariant const *, int);
// public: static void hkArrayUtil::constructWithArray<class hkRefVariant>(class hkRefVariant *, int, class hkRefVariant const *, struct hkTraitBool<0>);
// public: hkRefPtr<class hkxIndexBuffer>::hkRefPtr<class hkxIndexBuffer>(class hkRefPtr<class hkxIndexBuffer> const &);
// public: void hkRefPtr<class hkxIndexBuffer>::operator=(class hkRefPtr<class hkxIndexBuffer> const &);

//public: hkxMeshSection::hkxMeshSection(class hkxMeshSection const &)
//{
//    mangled_ppc("??0hkxMeshSection@@QAA@ABV0@@Z");
//};

//public: unsigned int hkxMeshSection::getNumTriangles(void) const
//{
//    mangled_ppc("?getNumTriangles@hkxMeshSection@@QBAIXZ");
//};

//public: void hkxMeshSection::getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &) const
//{
//    mangled_ppc("?getTriangleIndices@hkxMeshSection@@QBAXIAAI00@Z");
//};

//public: void hkxMeshSection::collectVertexPositions(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectVertexPositions@hkxMeshSection@@QBAXAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkxMeshSection::appendGeometry(struct hkGeometry &, int)
//{
//    mangled_ppc("?appendGeometry@hkxMeshSection@@QAAXAAUhkGeometry@@H@Z");
//};

//public: class hkxMeshSection & hkxMeshSection::operator=(class hkxMeshSection const &)
//{
//    mangled_ppc("??4hkxMeshSection@@QAAAAV0@ABV0@@Z");
//};

//public: int hkxVertexBuffer::getNumVertices(void) const
//{
//    mangled_ppc("?getNumVertices@hkxVertexBuffer@@QBAHXZ");
//};

//public: class hkxVertexDescription const & hkxVertexBuffer::getVertexDesc(void) const
//{
//    mangled_ppc("?getVertexDesc@hkxVertexBuffer@@QBAABVhkxVertexDescription@@XZ");
//};

//public: enum hkxIndexBuffer::IndexType hkEnum<enum hkxIndexBuffer::IndexType, signed char>::operator enum hkxIndexBuffer::IndexType(void) const
//{
//    mangled_ppc("??B?$hkEnum@W4IndexType@hkxIndexBuffer@@C@@QBA?AW4IndexType@hkxIndexBuffer@@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxIndexBuffer@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArray<class hkRefVariant, struct hkContainerHeapAllocator>::hkArray<class hkRefVariant, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@VhkRefVariant@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxVertexBuffer>::hkRefPtr<class hkxVertexBuffer>(void)
//{
//    mangled_ppc("??0?$hkRefPtr@VhkxVertexBuffer@@@@QAA@XZ");
//};

//public: void hkRefPtr<class hkxVertexBuffer>::operator=(class hkRefPtr<class hkxVertexBuffer> const &)
//{
//    mangled_ppc("??4?$hkRefPtr@VhkxVertexBuffer@@@@QAAXABV0@@Z");
//};

//public: class hkxVertexBuffer * hkRefPtr<class hkxVertexBuffer>::operator class hkxVertexBuffer *(void) const
//{
//    mangled_ppc("??B?$hkRefPtr@VhkxVertexBuffer@@@@QBAPAVhkxVertexBuffer@@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >(void)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxIndexBuffer@@@@@@QAA@XZ");
//};

//public: class hkRefPtr<class hkxIndexBuffer> const & hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@V?$hkRefPtr@VhkxIndexBuffer@@@@@@QBAABV?$hkRefPtr@VhkxIndexBuffer@@@@H@Z");
//};

//public: class hkRefPtr<class hkxIndexBuffer> & hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@V?$hkRefPtr@VhkxIndexBuffer@@@@@@QAAAAV?$hkRefPtr@VhkxIndexBuffer@@@@H@Z");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@V?$hkRefPtr@VhkxIndexBuffer@@@@@@QBAHXZ");
//};

//public: class hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator> & hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkRefPtr<class hkxIndexBuffer>, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@V?$hkRefPtr@VhkxIndexBuffer@@@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: hkRefPtr<class hkxMaterial>::hkRefPtr<class hkxMaterial>(void)
//{
//    mangled_ppc("??0?$hkRefPtr@VhkxMaterial@@@@QAA@XZ");
//};

//public: void hkRefPtr<class hkxMaterial>::operator=(class hkRefPtr<class hkxMaterial> const &)
//{
//    mangled_ppc("??4?$hkRefPtr@VhkxMaterial@@@@QAAXABV0@@Z");
//};

//public: hkArrayBase<class hkRefVariant>::hkArrayBase<class hkRefVariant>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@VhkRefVariant@@@@QAA@XZ");
//};

//public: class hkArray<class hkRefVariant, struct hkContainerHeapAllocator> & hkArray<class hkRefVariant, struct hkContainerHeapAllocator>::operator=(class hkArray<class hkRefVariant, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@VhkRefVariant@@UhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: class hkxIndexBuffer * hkRefPtr<class hkxIndexBuffer>::operator class hkxIndexBuffer *(void) const
//{
//    mangled_ppc("??B?$hkRefPtr@VhkxIndexBuffer@@@@QBAPAVhkxIndexBuffer@@XZ");
//};

//public: class hkxVertexBuffer * hkRefPtr<class hkxVertexBuffer>::val(void) const
//{
//    mangled_ppc("?val@?$hkRefPtr@VhkxVertexBuffer@@@@QBAPAVhkxVertexBuffer@@XZ");
//};

//protected: class hkArrayBase<class hkRefPtr<class hkxIndexBuffer> > & hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkRefPtr<class hkxIndexBuffer> > const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@V?$hkRefPtr@VhkxIndexBuffer@@@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$0A@@@@Z");
//};

//protected: class hkArrayBase<class hkRefVariant> & hkArrayBase<class hkRefVariant>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<class hkRefVariant> const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@VhkRefVariant@@@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: class hkxIndexBuffer * hkRefPtr<class hkxIndexBuffer>::val(void) const
//{
//    mangled_ppc("?val@?$hkRefPtr@VhkxIndexBuffer@@@@QBAPAVhkxIndexBuffer@@XZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@V?$hkRefPtr@VhkxIndexBuffer@@@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayBase<class hkRefPtr<class hkxIndexBuffer> >::copy(class hkRefPtr<class hkxIndexBuffer> *, class hkRefPtr<class hkxIndexBuffer> const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@V?$hkRefPtr@VhkxIndexBuffer@@@@@@SAXPAV?$hkRefPtr@VhkxIndexBuffer@@@@PBV2@H@Z");
//};

//public: static void hkArrayUtil::constructWithArray<class hkRefPtr<class hkxIndexBuffer> >(class hkRefPtr<class hkxIndexBuffer> *, int, class hkRefPtr<class hkxIndexBuffer> const *, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithArray@V?$hkRefPtr@VhkxIndexBuffer@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxIndexBuffer@@@@HPBV1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<class hkRefVariant>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@VhkRefVariant@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefVariant>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@VhkRefVariant@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayBase<class hkRefVariant>::copy(class hkRefVariant *, class hkRefVariant const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@VhkRefVariant@@@@SAXPAVhkRefVariant@@PBV2@H@Z");
//};

//public: static void hkArrayUtil::constructWithArray<class hkRefVariant>(class hkRefVariant *, int, class hkRefVariant const *, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithArray@VhkRefVariant@@@hkArrayUtil@@SAXPAVhkRefVariant@@HPBV1@U?$hkTraitBool@$0A@@@@Z");
//};

//public: hkRefPtr<class hkxIndexBuffer>::hkRefPtr<class hkxIndexBuffer>(class hkRefPtr<class hkxIndexBuffer> const &)
//{
//    mangled_ppc("??0?$hkRefPtr@VhkxIndexBuffer@@@@QAA@ABV0@@Z");
//};

//public: void hkRefPtr<class hkxIndexBuffer>::operator=(class hkRefPtr<class hkxIndexBuffer> const &)
//{
//    mangled_ppc("??4?$hkRefPtr@VhkxIndexBuffer@@@@QAAXABV0@@Z");
//};

