/* ---------- headers */

#define HK_LIBRARY_BUILD
#include "havok/hkbase/hkAabb.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

#include "havok\hkpcollide\hkpCollidable.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\Collidable\\hkpCollidable.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkBool hkpCollidable::checkPerformance()
{
    if (!m_shape)
        return false;

    hkBool result = true;
    const int maxChildren = 100;
    if (m_shape->getType() == HK_SHAPE_LIST && static_cast<hkpShapeCollection const *>(m_shape)->getNumChildShapes() > maxChildren)
    {
#line 33
        HK_WARN(0x2ff8c16c, "Collidable at address " << this << " has an hkpListShape with > " << maxChildren << " children.\nThis can cause a significant performance loss when the shape is collided e.g. with another complex hkpListShape.\nWhen using hkpListShape with many children consider using hkpConvexListShape or buliding an hkpMoppBvTreeShape around it.\n");
        result = false;
    }
    if (m_shape->getType() == HK_SHAPE_TRIANGLE_COLLECTION && static_cast<hkpShapeCollection const *>(m_shape)->getNumChildShapes() > maxChildren)
    {
#line 43
        HK_WARN(0x2ff8c16e, "Collidable at address " << this << " has a mesh shape.\nThis can cause a significant performance loss.\nThe collection of triangle shapes (hkpMeshShape) should not be used for dynamic bodies.\nYou should consider building an hkpMoppBvTreeShape around the mesh.\n");
        result = false;
    }
    if (m_shape->getType() == HK_SHAPE_COLLECTION && static_cast<hkpShapeCollection const *>(m_shape)->getNumChildShapes() > maxChildren)
    {
#line 53
        HK_WARN(0x578cef50, "Collidable at address " << this << " has a shape collection without a hkpBvTreeShape.\nThis can cause performance loss. To avoid getting this message\nadd a hkpBvTreeShape above this shape.");
        result = false;
    }
    if (m_shape->getType() == HK_SHAPE_TRANSFORM)
    {
#line 63
        HK_WARN(0x2ff8c16f, "Collidable at address " << this << " has a transform shape as the root shape.\nThis can cause a significant performance loss. To avoid getting this message\ncompose the transform into the collidable and remove the transform shape.\nPlease see the 'hkpTransformShape' documentation in the User Guide for more information.\n");
        result = false;
    }
    return result;
}

hkpCollidable::BoundingVolumeData::BoundingVolumeData()
{
    m_numChildShapeAabbs = 0;
    m_capacityChildShapeAabbs = 0;
    m_childShapeAabbs = HK_NULL;
    m_childShapeKeys = HK_NULL;
    invalidate();
}

void hkpCollidable::BoundingVolumeData::deallocate()
{
#line 83
    HK_ASSERT2(0xaf35fe31, hasAllocations(), "Deallocating non-existent structure.");
    hkDeallocateChunk(m_childShapeAabbs, m_capacityChildShapeAabbs, 2);
    hkDeallocateChunk(m_childShapeKeys, (m_capacityChildShapeAabbs + 3) & ~3, 2);
    m_childShapeAabbs = HK_NULL;
    m_childShapeKeys = HK_NULL;
    m_numChildShapeAabbs = 0;
    m_capacityChildShapeAabbs = 0;
}

void hkpCollidable::BoundingVolumeData::allocate(int numChildren)
{
#line 94
    HK_ASSERT2(0xad808123, !hasAllocations(), "Deallocating non-existent structure.");
    m_numChildShapeAabbs = static_cast<unsigned short>(numChildren);
    m_capacityChildShapeAabbs = static_cast<unsigned short>(numChildren);
    m_childShapeAabbs = hkAllocateChunk<hkAabbUint32>(m_capacityChildShapeAabbs, 2);
    m_childShapeKeys = hkAllocateChunk<unsigned int>((m_capacityChildShapeAabbs + 3) & ~3, 2);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: class hkBool hkpCollidable::checkPerformance(void);
// public: hkpCollidable::BoundingVolumeData::BoundingVolumeData(void);
// public: void hkpCollidable::BoundingVolumeData::deallocate(void);
// public: void hkpCollidable::BoundingVolumeData::allocate(int);
// void hkDeallocateChunk<struct hkAabbUint32>(struct hkAabbUint32*, int, int);
// void hkDeallocateChunk<unsigned int>(unsigned int *, int, int);
// struct hkAabbUint32* hkAllocateChunk<struct hkAabbUint32>(int, int);
// unsigned int * hkAllocateChunk<unsigned int>(int, int);
// public: bool hkpCollidable::BoundingVolumeData::hasAllocations(void) const;

//public: class hkBool hkpCollidable::checkPerformance(void)
//{
//    mangled_ppc("?checkPerformance@hkpCollidable@@QAA?AVhkBool@@XZ");
//};

//public: hkpCollidable::BoundingVolumeData::BoundingVolumeData(void)
//{
//    mangled_ppc("??0BoundingVolumeData@hkpCollidable@@QAA@XZ");
//};

//public: void hkpCollidable::BoundingVolumeData::deallocate(void)
//{
//    mangled_ppc("?deallocate@BoundingVolumeData@hkpCollidable@@QAAXXZ");
//};

//public: void hkpCollidable::BoundingVolumeData::allocate(int)
//{
//    mangled_ppc("?allocate@BoundingVolumeData@hkpCollidable@@QAAXH@Z");
//};

//void hkDeallocateChunk<struct hkAabbUint32>(struct hkAabbUint32*, int, int)
//{
//    mangled_ppc("??$hkDeallocateChunk@UhkAabbUint32@@@@YAXPAUhkAabbUint32@@HH@Z");
//};

//void hkDeallocateChunk<unsigned int>(unsigned int *, int, int)
//{
//    mangled_ppc("??$hkDeallocateChunk@I@@YAXPAIHH@Z");
//};

//struct hkAabbUint32* hkAllocateChunk<struct hkAabbUint32>(int, int)
//{
//    mangled_ppc("??$hkAllocateChunk@UhkAabbUint32@@@@YAPAUhkAabbUint32@@HH@Z");
//};

//unsigned int * hkAllocateChunk<unsigned int>(int, int)
//{
//    mangled_ppc("??$hkAllocateChunk@I@@YAPAIHH@Z");
//};

//public: bool hkpCollidable::BoundingVolumeData::hasAllocations(void) const
//{
//    mangled_ppc("?hasAllocations@BoundingVolumeData@hkpCollidable@@QBA_NXZ");
//};

