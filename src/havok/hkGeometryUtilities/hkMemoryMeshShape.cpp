/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok\hkGeometryUtilities\hkMemoryMeshShape.h"

#include "havok/hkGeometryUtilities/hkMeshPrimitiveUtil.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkString.h"

#define __FILE_HAVOK__ ".\\Mesh\\Memory\\hkMemoryMeshShape.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkMemoryMeshShape::hkMemoryMeshShape(hkMeshSectionCinfo const * sections, int numSections)
{
    m_name = HK_NULL;
    int numIndices16 = 0;
    int numIndices32 = 0;
    for (int i = 0; i < numSections; ++i)
    {
        hkMeshSectionCinfo const & section = sections[i];
        int numIndices = hkMeshPrimitiveUtil::calculateNumIndices(section.m_primitiveType, section.m_numPrimitives);
        switch (section.m_indexType)
        {
        case hkMeshSection::INDEX_TYPE_NONE:
            break;
        case hkMeshSection::INDEX_TYPE_UINT16:
            numIndices16 += numIndices;
            break;
        case hkMeshSection::INDEX_TYPE_UINT32:
            numIndices32 += numIndices;
            break;
        default:
#line 39
            HK_ASSERT(0x01312312, !"Unknown type");
        }
    }
    m_indices16.reserve(numIndices16);
    m_indices32.reserve(numIndices32);
    m_sections.setSize(numSections);
    for (int i = 0; i < numSections; ++i)
    {
        hkMeshSectionCinfo const & src = sections[i];
        hkMeshSectionCinfo & dst = m_sections[i];
        dst = src;
        reinterpret_cast<hkReferencedObject const *>(dst.m_vertexBuffer)->addReference();
        if (dst.m_material)
            dst.m_material->addReference();
        switch (src.m_indexType)
        {
        case hkMeshSection::INDEX_TYPE_NONE:
            break;
        case hkMeshSection::INDEX_TYPE_UINT16:
        {
            int numIndices = hkMeshPrimitiveUtil::calculateNumIndices(src.m_primitiveType, src.m_numPrimitives);
            unsigned short * indices = m_indices16.expandBy(numIndices);
            hkString::memCpy(indices, src.m_indices, numIndices * sizeof(unsigned short));
            dst.m_indices = indices;
            break;
        }
        case hkMeshSection::INDEX_TYPE_UINT32:
        {
            int numIndices = hkMeshPrimitiveUtil::calculateNumIndices(src.m_primitiveType, src.m_numPrimitives);
            unsigned int * indices = m_indices32.expandBy(numIndices);
            hkString::memCpy(indices, src.m_indices, numIndices * sizeof(unsigned int));
            dst.m_indices = indices;
        }
        }
    }
}

hkMemoryMeshShape::~hkMemoryMeshShape()
{
    int numSections = m_sections.getSize();
    for (int i = 0; i < numSections; ++i)
    {
        hkMeshSectionCinfo & section = m_sections[i];
        reinterpret_cast<hkReferencedObject const *>(section.m_vertexBuffer)->removeReference();
        if (section.m_material)
            section.m_material->removeReference();
    }
}

int hkMemoryMeshShape::getNumSections() const
{
    return m_sections.getSize();
}

void hkMemoryMeshShape::lockSection(int section, unsigned char access, hkMeshSection & result) const
{
    hkMeshSectionCinfo const & src = m_sections[section];
    result.m_primitiveType = src.m_primitiveType;
    result.m_numPrimitives = src.m_numPrimitives;
    result.m_numIndices = hkMeshPrimitiveUtil::calculateNumIndices(src.m_primitiveType, src.m_numPrimitives);
    result.m_vertexStartIndex = src.m_vertexStartIndex;
    result.m_indexType = src.m_indexType;
    result.m_transformIndex = src.m_transformIndex;
    result.m_vertexBuffer = (access & ACCESS_VERTEX_BUFFER) ? src.m_vertexBuffer : HK_NULL;
    result.m_indices = HK_NULL;
    if ((access & ACCESS_INDICES) && src.m_indexType != hkMeshSection::INDEX_TYPE_NONE)
        result.m_indices = src.m_indices;
    result.m_material = src.m_material;
    result.m_sectionIndex = section;
}

void hkMemoryMeshShape::unlockSection(hkMeshSection const &) const
{
    // Section storage is owned by the shape and remains directly accessible.
}

void hkMemoryMeshShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    collector->addArray("indices16", m_indices16);
    collector->addArray("indices32", m_indices32);
    collector->addArray("sections", m_sections);
    int numSections = m_sections.getSize();
    for (int i = 0; i < numSections; ++i)
    {
        hkMeshSectionCinfo const & section = m_sections[i];
        collector->addReferencedObject("vertexBuffer", reinterpret_cast<hkReferencedObject const *>(section.m_vertexBuffer), 0);
        collector->addReferencedObject("material", section.m_material, 0);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkMemoryMeshShape::hkMemoryMeshShape(struct hkMeshSectionCinfo const *, int);
// public: virtual hkMemoryMeshShape::~hkMemoryMeshShape(void);
// public: virtual int hkMemoryMeshShape::getNumSections(void) const;
// public: virtual void hkMemoryMeshShape::lockSection(int, unsigned char, struct hkMeshSection &) const;
// public: virtual void hkMemoryMeshShape::unlockSection(struct hkMeshSection const &) const;
// public: virtual void hkMemoryMeshShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: hkMeshShape::hkMeshShape(void);
// public: enum hkMeshSection::PrimitiveType hkEnum<enum hkMeshSection::PrimitiveType, unsigned char>::operator enum hkMeshSection::PrimitiveType(void) const;
// public: enum hkMeshSection::MeshSectionIndexType hkEnum<enum hkMeshSection::MeshSectionIndexType, unsigned char>::operator enum hkMeshSection::MeshSectionIndexType(void) const;
// public: class hkBool hkEnum<enum hkMeshSection::MeshSectionIndexType, unsigned char>::operator!=(enum hkMeshSection::MeshSectionIndexType) const;
// public: hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::setSize(int);
// public: hkArrayBase<struct hkMeshSectionCinfo>::hkArrayBase<struct hkMeshSectionCinfo>(void);
// public: struct hkMeshSectionCinfo const & hkArrayBase<struct hkMeshSectionCinfo>::operator[](int) const;
// public: struct hkMeshSectionCinfo & hkArrayBase<struct hkMeshSectionCinfo>::operator[](int);
// public: int hkArrayBase<struct hkMeshSectionCinfo>::getSize(void) const;
// public: void hkArrayBase<struct hkMeshSectionCinfo>::_setSize(class hkMemoryAllocator &, int);
// public: hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::~hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkMeshSectionCinfo>::~hkArrayBase<struct hkMeshSectionCinfo>(void);
// public: void hkStatisticsCollector::addArray<struct hkMeshSectionCinfo>(char const *, class hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator> const &);
// public: void hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<struct hkMeshSectionCinfo>::getCapacity(void) const;
// public: void hkArrayBase<struct hkMeshSectionCinfo>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkMeshSectionCinfo>::_reserve(class hkMemoryAllocator &, int);
// public: struct hkMeshSectionCinfo const * hkArrayBase<struct hkMeshSectionCinfo>::begin(void) const;
// public: static void hkArrayUtil::destruct<struct hkMeshSectionCinfo>(struct hkMeshSectionCinfo *, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::construct<struct hkMeshSectionCinfo>(struct hkMeshSectionCinfo *, int, struct hkTraitBool<1>);
// public: void hkArrayBase<struct hkMeshSectionCinfo>::clear(void);

//public: hkMemoryMeshShape::hkMemoryMeshShape(struct hkMeshSectionCinfo const *, int)
//{
//    mangled_ppc("??0hkMemoryMeshShape@@QAA@PBUhkMeshSectionCinfo@@H@Z");
//};

//public: virtual hkMemoryMeshShape::~hkMemoryMeshShape(void)
//{
//    mangled_ppc("??1hkMemoryMeshShape@@UAA@XZ");
//};

//public: virtual int hkMemoryMeshShape::getNumSections(void) const
//{
//    mangled_ppc("?getNumSections@hkMemoryMeshShape@@UBAHXZ");
//};

//public: virtual void hkMemoryMeshShape::lockSection(int, unsigned char, struct hkMeshSection &) const
//{
//    mangled_ppc("?lockSection@hkMemoryMeshShape@@UBAXHEAAUhkMeshSection@@@Z");
//};

//public: virtual void hkMemoryMeshShape::unlockSection(struct hkMeshSection const &) const
//{
//    mangled_ppc("?unlockSection@hkMemoryMeshShape@@UBAXABUhkMeshSection@@@Z");
//};

//public: virtual void hkMemoryMeshShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkMemoryMeshShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: hkMeshShape::hkMeshShape(void)
//{
//    mangled_ppc("??0hkMeshShape@@QAA@XZ");
//};

//public: enum hkMeshSection::PrimitiveType hkEnum<enum hkMeshSection::PrimitiveType, unsigned char>::operator enum hkMeshSection::PrimitiveType(void) const
//{
//    mangled_ppc("??B?$hkEnum@W4PrimitiveType@hkMeshSection@@E@@QBA?AW4PrimitiveType@hkMeshSection@@XZ");
//};

//public: enum hkMeshSection::MeshSectionIndexType hkEnum<enum hkMeshSection::MeshSectionIndexType, unsigned char>::operator enum hkMeshSection::MeshSectionIndexType(void) const
//{
//    mangled_ppc("??B?$hkEnum@W4MeshSectionIndexType@hkMeshSection@@E@@QBA?AW4MeshSectionIndexType@hkMeshSection@@XZ");
//};

//public: class hkBool hkEnum<enum hkMeshSection::MeshSectionIndexType, unsigned char>::operator!=(enum hkMeshSection::MeshSectionIndexType) const
//{
//    mangled_ppc("??9?$hkEnum@W4MeshSectionIndexType@hkMeshSection@@E@@QBA?AVhkBool@@W4MeshSectionIndexType@hkMeshSection@@@Z");
//};

//public: hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UhkMeshSectionCinfo@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UhkMeshSectionCinfo@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkArrayBase<struct hkMeshSectionCinfo>::hkArrayBase<struct hkMeshSectionCinfo>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UhkMeshSectionCinfo@@@@QAA@XZ");
//};

//public: struct hkMeshSectionCinfo const & hkArrayBase<struct hkMeshSectionCinfo>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UhkMeshSectionCinfo@@@@QBAABUhkMeshSectionCinfo@@H@Z");
//};

//public: struct hkMeshSectionCinfo & hkArrayBase<struct hkMeshSectionCinfo>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UhkMeshSectionCinfo@@@@QAAAAUhkMeshSectionCinfo@@H@Z");
//};

//public: int hkArrayBase<struct hkMeshSectionCinfo>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UhkMeshSectionCinfo@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkMeshSectionCinfo>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UhkMeshSectionCinfo@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::~hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UhkMeshSectionCinfo@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkMeshSectionCinfo>::~hkArrayBase<struct hkMeshSectionCinfo>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UhkMeshSectionCinfo@@@@QAA@XZ");
//};

//public: void hkStatisticsCollector::addArray<struct hkMeshSectionCinfo>(char const *, class hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@UhkMeshSectionCinfo@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@UhkMeshSectionCinfo@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkArray<struct hkMeshSectionCinfo, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UhkMeshSectionCinfo@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkMeshSectionCinfo>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UhkMeshSectionCinfo@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkMeshSectionCinfo>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UhkMeshSectionCinfo@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkMeshSectionCinfo>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UhkMeshSectionCinfo@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: struct hkMeshSectionCinfo const * hkArrayBase<struct hkMeshSectionCinfo>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@UhkMeshSectionCinfo@@@@QBAPBUhkMeshSectionCinfo@@XZ");
//};

//public: static void hkArrayUtil::destruct<struct hkMeshSectionCinfo>(struct hkMeshSectionCinfo *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@UhkMeshSectionCinfo@@@hkArrayUtil@@SAXPAUhkMeshSectionCinfo@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkMeshSectionCinfo>(struct hkMeshSectionCinfo *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@UhkMeshSectionCinfo@@@hkArrayUtil@@SAXPAUhkMeshSectionCinfo@@HU?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<struct hkMeshSectionCinfo>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UhkMeshSectionCinfo@@@@QAAXXZ");
//};

