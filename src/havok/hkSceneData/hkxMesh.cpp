/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkSceneData\hkxMesh.h"

#include "havok/hkbase/hkGeometryClass.h"
#include "havok/hkSceneData/hkxMeshSection.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkxMesh::hkxMesh(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_sections(flag), m_userChannelInfos(flag)
{
}

hkxMesh::~hkxMesh()
{
}

void hkxMesh::collectVertexPositions(hkArray<hkVector4> & vertices) const
{
    for (int i = 0; i < m_sections.getSize(); ++i)
    {
        hkxMeshSection const * section = m_sections[i];
        section->collectVertexPositions(vertices);
    }
}

void hkxMesh::appendGeometry(hkGeometry & geometry, hkArray<hkxMaterial *> * materials) const
{
    int materialIndex = -1;
    for (int i = 0; i < m_sections.getSize(); ++i)
    {
        int vertexOffset = geometry.m_vertices.getSize();
        if (materials)
        {
            hkxMaterial * material = m_sections[i]->m_material;
            materialIndex = materials->indexOf(material);
            if (materialIndex == -1)
            {
                materialIndex = materials->getSize();
                materials->pushBack(material);
            }
        }

        hkGeometry section;
        m_sections[i]->appendGeometry(section, materialIndex);
        for (int j = 0; j < section.m_triangles.getSize(); ++j)
        {
            section.m_triangles[j].m_a += vertexOffset;
            section.m_triangles[j].m_b += vertexOffset;
            section.m_triangles[j].m_c += vertexOffset;
        }
        geometry.m_vertices.insertAt(vertexOffset, section.m_vertices.begin(), section.m_vertices.getSize());
        geometry.m_triangles.insertAt(geometry.m_triangles.getSize(), section.m_triangles.begin(), section.m_triangles.getSize());
    }
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxMesh::`RTTI Complete Object Locator'; // "??_R4hkxMesh@@6B@"
// hkxMesh::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxMesh@@8"
// hkxMesh::`RTTI Base Class Array'; // "??_R2hkxMesh@@8"
// hkxMesh::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxMesh@@8"
// class hkxMesh::`RTTI Type Descriptor'; // "??_R0?AVhkxMesh@@@8"

// public: hkxMesh::hkxMesh(class hkFinishLoadedObjectFlag);
// public: virtual hkxMesh::~hkxMesh(void);
// public: void hkxMesh::collectVertexPositions(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &) const;
// public: void hkxMesh::appendGeometry(struct hkGeometry &, class hkArray<class hkxMaterial *, struct hkContainerHeapAllocator> *) const;
// merged_848546C8;
// public: static void hkxMesh::operator delete(void *);
// public: hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: void hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::insertAt(int, struct hkGeometry::Triangle const *, int);
// public: void hkArray<class hkxMaterial *, struct hkContainerHeapAllocator>::pushBack(class hkxMaterial *const &);
// public: hkArrayBase<class hkRefPtr<class hkxMeshSection> >::hkArrayBase<class hkRefPtr<class hkxMeshSection> >(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >(class hkFinishLoadedObjectFlag);
// public: class hkxMaterial * hkRefPtr<class hkxMaterial>::operator class hkxMaterial *(void) const;
// public: class hkRefPtr<class hkxMeshSection> const & hkArrayBase<class hkRefPtr<class hkxMeshSection> >::operator[](int) const;
// public: int hkArrayBase<class hkRefPtr<class hkxMeshSection> >::getSize(void) const;
// public: hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxMeshSection> >::~hkArrayBase<class hkRefPtr<class hkxMeshSection> >(void);
// public: hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::~hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >(void);
// public: void hkArrayBase<struct hkGeometry::Triangle>::_insertAt(class hkMemoryAllocator &, int, struct hkGeometry::Triangle const *, int);
// public: class hkxMeshSection * hkRefPtr<class hkxMeshSection>::operator->(void) const;
// public: class hkxMeshSection * hkRefPtr<class hkxMeshSection>::operator class hkxMeshSection *(void) const;
// public: int hkArrayBase<class hkxMaterial *>::getSize(void) const;
// public: int hkArrayBase<class hkxMaterial *>::indexOf(class hkxMaterial *const &, int, int) const;
// public: void hkArrayBase<class hkxMaterial *>::_pushBack(class hkMemoryAllocator &, class hkxMaterial *const &);
// public: void hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: class hkxMaterial * hkRefPtr<class hkxMaterial>::val(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxMeshSection> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkGeometry::Triangle>::_spliceInto(class hkMemoryAllocator &, int, int, struct hkGeometry::Triangle const *, int);
// public: class hkxMeshSection * hkRefPtr<class hkxMeshSection>::val(void) const;
// public: int hkArrayBase<class hkxMaterial *>::getCapacity(void) const;
// public: static void hkArrayUtil::constructWithCopy<class hkxMaterial *>(class hkxMaterial **, int, class hkxMaterial *const &, struct hkTraitBool<1>);
// public: int hkArrayBase<class hkRefPtr<class hkxMeshSection> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxMeshSection> >::clear(void);
// public: int hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::getCapacity(void) const;
// public: void hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::clear(void);
// public: static void hkArrayUtil::constructWithArray<struct hkGeometry::Triangle>(struct hkGeometry::Triangle *, int, struct hkGeometry::Triangle const *, struct hkTraitBool<1>);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxMeshSection> >(class hkRefPtr<class hkxMeshSection> *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxMesh::UserChannelInfo> >(class hkRefPtr<class hkxMesh::UserChannelInfo> *, int, struct hkTraitBool<0>);
// public: void * hkRefPtr<class hkxMeshSection>::`scalar deleting destructor'(unsigned int);
// public: void * hkRefPtr<class hkxMesh::UserChannelInfo>::`scalar deleting destructor'(unsigned int);
// public: static void hkRefPtr<class hkxMeshSection>::operator delete(void *);
// public: static void hkRefPtr<class hkxMesh::UserChannelInfo>::operator delete(void *);
// public: hkRefPtr<class hkxMeshSection>::~hkRefPtr<class hkxMeshSection>(void);
// public: hkRefPtr<class hkxMesh::UserChannelInfo>::~hkRefPtr<class hkxMesh::UserChannelInfo>(void);

//public: hkxMesh::hkxMesh(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkxMesh@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: virtual hkxMesh::~hkxMesh(void)
//{
//    mangled_ppc("??1hkxMesh@@UAA@XZ");
//};

//public: void hkxMesh::collectVertexPositions(class hkArray<class hkVector4, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?collectVertexPositions@hkxMesh@@QBAXAAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkxMesh::appendGeometry(struct hkGeometry &, class hkArray<class hkxMaterial *, struct hkContainerHeapAllocator> *) const
//{
//    mangled_ppc("?appendGeometry@hkxMesh@@QBAXAAUhkGeometry@@PAV?$hkArray@PAVhkxMaterial@@UhkContainerHeapAllocator@@@@@Z");
//};

//merged_848546C8
//{
//    mangled_ppc("merged_848546C8");
//};

//public: static void hkxMesh::operator delete(void *)
//{
//    mangled_ppc("??3hkxMesh@@SAXPAX@Z");
//};

//public: hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VhkxMeshSection@@@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>::hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void hkArray<struct hkGeometry::Triangle, struct hkContainerHeapAllocator>::insertAt(int, struct hkGeometry::Triangle const *, int)
//{
//    mangled_ppc("?insertAt@?$hkArray@UTriangle@hkGeometry@@UhkContainerHeapAllocator@@@@QAAXHPBUTriangle@hkGeometry@@H@Z");
//};

//public: void hkArray<class hkxMaterial *, struct hkContainerHeapAllocator>::pushBack(class hkxMaterial *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAVhkxMaterial@@UhkContainerHeapAllocator@@@@QAAXABQAVhkxMaterial@@@Z");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMeshSection> >::hkArrayBase<class hkRefPtr<class hkxMeshSection> >(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VhkxMeshSection@@@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: class hkxMaterial * hkRefPtr<class hkxMaterial>::operator class hkxMaterial *(void) const
//{
//    mangled_ppc("??B?$hkRefPtr@VhkxMaterial@@@@QBAPAVhkxMaterial@@XZ");
//};

//public: class hkRefPtr<class hkxMeshSection> const & hkArrayBase<class hkRefPtr<class hkxMeshSection> >::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@V?$hkRefPtr@VhkxMeshSection@@@@@@QBAABV?$hkRefPtr@VhkxMeshSection@@@@H@Z");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxMeshSection> >::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@V?$hkRefPtr@VhkxMeshSection@@@@@@QBAHXZ");
//};

//public: hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VhkxMeshSection@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMeshSection> >::~hkArrayBase<class hkRefPtr<class hkxMeshSection> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VhkxMeshSection@@@@@@QAA@XZ");
//};

//public: hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>::~hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::~hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >(void)
//{
//    mangled_ppc("??1?$hkArrayBase@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@@@QAA@XZ");
//};

//public: void hkArrayBase<struct hkGeometry::Triangle>::_insertAt(class hkMemoryAllocator &, int, struct hkGeometry::Triangle const *, int)
//{
//    mangled_ppc("?_insertAt@?$hkArrayBase@UTriangle@hkGeometry@@@@QAAXAAVhkMemoryAllocator@@HPBUTriangle@hkGeometry@@H@Z");
//};

//public: class hkxMeshSection * hkRefPtr<class hkxMeshSection>::operator->(void) const
//{
//    mangled_ppc("??C?$hkRefPtr@VhkxMeshSection@@@@QBAPAVhkxMeshSection@@XZ");
//};

//public: class hkxMeshSection * hkRefPtr<class hkxMeshSection>::operator class hkxMeshSection *(void) const
//{
//    mangled_ppc("??B?$hkRefPtr@VhkxMeshSection@@@@QBAPAVhkxMeshSection@@XZ");
//};

//public: int hkArrayBase<class hkxMaterial *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkxMaterial@@@@QBAHXZ");
//};

//public: int hkArrayBase<class hkxMaterial *>::indexOf(class hkxMaterial *const &, int, int) const
//{
//    mangled_ppc("?indexOf@?$hkArrayBase@PAVhkxMaterial@@@@QBAHABQAVhkxMaterial@@HH@Z");
//};

//public: void hkArrayBase<class hkxMaterial *>::_pushBack(class hkMemoryAllocator &, class hkxMaterial *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAVhkxMaterial@@@@QAAXAAVhkMemoryAllocator@@ABQAVhkxMaterial@@@Z");
//};

//public: void hkArray<class hkRefPtr<class hkxMeshSection>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VhkxMeshSection@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<class hkRefPtr<class hkxMesh::UserChannelInfo>, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: class hkxMaterial * hkRefPtr<class hkxMaterial>::val(void) const
//{
//    mangled_ppc("?val@?$hkRefPtr@VhkxMaterial@@@@QBAPAVhkxMaterial@@XZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxMeshSection> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VhkxMeshSection@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkGeometry::Triangle>::_spliceInto(class hkMemoryAllocator &, int, int, struct hkGeometry::Triangle const *, int)
//{
//    mangled_ppc("?_spliceInto@?$hkArrayBase@UTriangle@hkGeometry@@@@QAAXAAVhkMemoryAllocator@@HHPBUTriangle@hkGeometry@@H@Z");
//};

//public: class hkxMeshSection * hkRefPtr<class hkxMeshSection>::val(void) const
//{
//    mangled_ppc("?val@?$hkRefPtr@VhkxMeshSection@@@@QBAPAVhkxMeshSection@@XZ");
//};

//public: int hkArrayBase<class hkxMaterial *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkxMaterial@@@@QBAHXZ");
//};

//public: static void hkArrayUtil::constructWithCopy<class hkxMaterial *>(class hkxMaterial **, int, class hkxMaterial *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAVhkxMaterial@@@hkArrayUtil@@SAXPAPAVhkxMaterial@@HABQAV1@U?$hkTraitBool@$00@@@Z");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxMeshSection> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VhkxMeshSection@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxMeshSection> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VhkxMeshSection@@@@@@QAAXXZ");
//};

//public: int hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkRefPtr<class hkxMesh::UserChannelInfo> >::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::constructWithArray<struct hkGeometry::Triangle>(struct hkGeometry::Triangle *, int, struct hkGeometry::Triangle const *, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithArray@UTriangle@hkGeometry@@@hkArrayUtil@@SAXPAUTriangle@hkGeometry@@HPBU12@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxMeshSection> >(class hkRefPtr<class hkxMeshSection> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VhkxMeshSection@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VhkxMeshSection@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkRefPtr<class hkxMesh::UserChannelInfo> >(class hkRefPtr<class hkxMesh::UserChannelInfo> *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@V?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@@hkArrayUtil@@SAXPAV?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void * hkRefPtr<class hkxMeshSection>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VhkxMeshSection@@@@QAAPAXI@Z");
//};

//public: void * hkRefPtr<class hkxMesh::UserChannelInfo>::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_G?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@QAAPAXI@Z");
//};

//public: static void hkRefPtr<class hkxMeshSection>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VhkxMeshSection@@@@SAXPAX@Z");
//};

//public: static void hkRefPtr<class hkxMesh::UserChannelInfo>::operator delete(void *)
//{
//    mangled_ppc("??3?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@SAXPAX@Z");
//};

//public: hkRefPtr<class hkxMeshSection>::~hkRefPtr<class hkxMeshSection>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VhkxMeshSection@@@@QAA@XZ");
//};

//public: hkRefPtr<class hkxMesh::UserChannelInfo>::~hkRefPtr<class hkxMesh::UserChannelInfo>(void)
//{
//    mangled_ppc("??1?$hkRefPtr@VUserChannelInfo@hkxMesh@@@@QAA@XZ");
//};

