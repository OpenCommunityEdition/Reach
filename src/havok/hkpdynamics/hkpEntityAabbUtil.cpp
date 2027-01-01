/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkAabbUtilInline.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkpdynamics/hkpEntity.h"

#include "havok\hkpdynamics\hkpEntityAabbUtil.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Entity\\Util\\hkpEntityAabbUtil.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpEntityAabbUtil::entityBatchRecalcAabb(hkpCollisionInput const * input, hkpEntity * const * entities, int numEntities)
{
    float tolerance = input->getTolerance() * 0.5f;
    for (int i = 0; i < numEntities; ++i)
    {
        hkpEntity * entity = entities[i];
        hkpCollidable * collidable = const_cast<hkpCollidable *>(entity->getCollidable());
        hkpShape const * shape = collidable->m_shape;
        int capacity = collidable->m_boundingVolumeData.m_capacityChildShapeAabbs;
        if (capacity)
        {
            hkpShapeContainer const * container = shape->getContainer();
            int numChildShapes = container->getNumChildShapes();
            hkAabbUint32 * childShapeAabbs = HK_NULL;
            hkpShapeKey * childShapeKeys = HK_NULL;
            hkLocalBuffer<hkAabbUint32> aabbBuffer(numChildShapes, HK_NULL);
            hkLocalBuffer<hkpShapeKey> keyBuffer(numChildShapes, HK_NULL);
            childShapeAabbs = aabbBuffer.begin();
            childShapeKeys = keyBuffer.begin();
            hkAabbUtil::OffsetAabbInput inputAabb;
            hkAabbUtil::initOffsetAabbInput(entity->m_motion.getMotionState(), inputAabb);

            {
                hkVector4 const & com = entity->getMotion()->getCenterOfMassInWorld();
                hkAabb aabb;
                aabb.m_min = com;
                aabb.m_max = com;
                hkAabb expandedAabb = aabb;
                hkpShapeKey * keysPtr;
                {
                    __declspec(align(16)) hkpShapeBuffer buffer;
                    {
                        hkAabbUint32 * aabbPtr = childShapeAabbs;
                        keysPtr = childShapeKeys;
                        for (hkpShapeKey key = container->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = container->getNextKey(key))
                        {
                            hkpShape const * childShape = container->getChildShape(key, buffer);
                            {
                                hkAabb localAabb;
                                childShape->getAabb(entity->m_motion.getTransform(), tolerance, localAabb);
                                hkAabb sweptAabb;
                                hkAabbUtil::sweepOffsetAabb(inputAabb, localAabb, sweptAabb);
                                aabb.m_min.setMin4(aabb.m_min, localAabb.m_min);
                                aabb.m_max.setMax4(aabb.m_max, localAabb.m_max);
                                expandedAabb.m_min.setMin4(expandedAabb.m_min, sweptAabb.m_min);
                                expandedAabb.m_max.setMax4(expandedAabb.m_max, sweptAabb.m_max);
                                hkVector4Util::convertAabbToUint32(localAabb, input->m_aabb32Info.m_bitOffsetLow,
                                    input->m_aabb32Info.m_bitOffsetHigh, input->m_aabb32Info.m_bitScale, *aabbPtr);
                                {
                                    hkAabbUint32 expandedBounds;
                                    hkVector4Util::convertAabbToUint32(sweptAabb, input->m_aabb32Info.m_bitOffsetLow,
                                        input->m_aabb32Info.m_bitOffsetHigh, input->m_aabb32Info.m_bitScale, expandedBounds);
                                    hkVector4Util::compressExpandedAabbUint32(expandedBounds, *aabbPtr);
                                }
                            }
                            aabbPtr->m_shapeKeyByte = hkUint8(key);
                            *keysPtr = key;
                            ++aabbPtr;
                            ++keysPtr;
                        }
                    }
                    collidable->m_boundingVolumeData.m_numChildShapeAabbs = hkUint16(keysPtr - childShapeKeys);
                }
#line 120
                HK_ASSERT2(0x46aefcee, (((hkUlong)&collidable->m_boundingVolumeData) & 0xF) == 0, "Unaligned bounding volume data!");
                hkAabbUint32 * collidableAabbPtr = reinterpret_cast<hkAabbUint32 *>(&collidable->m_boundingVolumeData);
                hkVector4Util::convertAabbToUint32(aabb, input->m_aabb32Info.m_bitOffsetLow,
                    input->m_aabb32Info.m_bitOffsetHigh, input->m_aabb32Info.m_bitScale, *collidableAabbPtr);
                hkAabbUint32 expandedUint;
                hkVector4Util::convertAabbToUint32(expandedAabb, input->m_aabb32Info.m_bitOffsetLow,
                    input->m_aabb32Info.m_bitOffsetHigh, input->m_aabb32Info.m_bitScale, expandedUint);
                hkVector4Util::compressExpandedAabbUint32(expandedUint, *collidableAabbPtr);
            }
            if (numChildShapes)
            {
#line 204
                HK_ASSERT2(0xad808141, childShapeAabbs && childShapeKeys, "Attempting to sort aabb's although we failed to extract them im the first place.");
                {
                    hkLocalBuffer<hkValueIndexPair> sortBuffer(numChildShapes, HK_NULL);
                    {
                        hkValueIndexPair * sortPair = sortBuffer.begin();
                        if (numChildShapes > 1)
                        {
                            hkAabbUint32 const * child = childShapeAabbs;
                            for (int i = 0; i < numChildShapes; ++i)
                            {
                                sortPair->m_index = i;
                                sortPair->m_value = child->m_min[0];
                                ++child;
                                ++sortPair;
                            }
                            hkAlgorithm::quickSort(sortBuffer.begin(), numChildShapes);
                        }
                        else if (numChildShapes == 1)
                        {
                            sortPair->m_index = 0;
                        }
                        {
                            hkAabbUint32 * dst = collidable->m_boundingVolumeData.m_childShapeAabbs;
                            hkpShapeKey * dstKey = collidable->m_boundingVolumeData.m_childShapeKeys;
                            sortPair = sortBuffer.begin();
                            for (int i = 0; i < numChildShapes; ++i)
                            {
                                *dst++ = childShapeAabbs[sortPair->m_index];
                                *dstKey = childShapeKeys[sortPair->m_index];
                                ++dstKey;
                                ++sortPair;
                            }
                        }
                        for (int i = 0; i < numChildShapes - 1; ++i)
                        {
#line 235
                            HK_ASSERT(0xf0341232, collidable->m_boundingVolumeData.m_childShapeAabbs[i].m_min[0] <= collidable->m_boundingVolumeData.m_childShapeAabbs[i+1].m_min[0]);
                        }
                    }
                }
            }
        }
        else
        {
            hkAabb aabb;
            shape->getAabb(entity->m_motion.getTransform(), tolerance, aabb);
            hkAabb expandedAabb;
            hkAabbUtil::sweepAabb(entity->m_motion.getMotionState(), tolerance, aabb, expandedAabb);
#line 310
            HK_ASSERT2(0x5237ca31, (((hkUlong)&collidable->m_boundingVolumeData) & 0xF) == 0, "Unaligned bounding volume data!");
            hkAabbUint32 * aabbOut = reinterpret_cast<hkAabbUint32 *>(&collidable->m_boundingVolumeData);
            hkVector4Util::convertAabbToUint32(aabb, input->m_aabb32Info.m_bitOffsetLow,
                input->m_aabb32Info.m_bitOffsetHigh, input->m_aabb32Info.m_bitScale, *aabbOut);
            hkAabbUint32 expandedUint;
            hkVector4Util::convertAabbToUint32(expandedAabb, input->m_aabb32Info.m_bitOffsetLow,
                input->m_aabb32Info.m_bitOffsetHigh, input->m_aabb32Info.m_bitScale, expandedUint);
            hkVector4Util::compressExpandedAabbUint32(expandedUint, *aabbOut);
        }
    }
}

void hkpEntityAabbUtil::entityBatchInvalidateAabb(hkpEntity * const * entities, int numEntities)
{
    for (int i = 0; i < numEntities; ++i)
    {
        entities[i]->getCollidableRw()->m_boundingVolumeData.invalidate();
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpEntityAabbUtil::entityBatchRecalcAabb(struct hkpCollisionInput const *, class hkpEntity *const *, int);
// public: static void hkpEntityAabbUtil::entityBatchInvalidateAabb(class hkpEntity *const *, int);
// public: static void hkAabbUtil::sweepAabb(class hkMotionState const *, float, class hkAabb const &, class hkAabb &);
// public: struct hkAabbUint32* hkFixedArray<struct hkAabbUint32>::begin(void);
// public: hkLocalBuffer<struct hkAabbUint32>::hkLocalBuffer<struct hkAabbUint32>(int, char const *);
// public: hkLocalBuffer<struct hkAabbUint32>::~hkLocalBuffer<struct hkAabbUint32>(void);
// public: class hkValueIndexPair * hkFixedArray<class hkValueIndexPair>::begin(void);
// public: hkLocalBuffer<class hkValueIndexPair>::hkLocalBuffer<class hkValueIndexPair>(int, char const *);
// public: hkLocalBuffer<class hkValueIndexPair>::~hkLocalBuffer<class hkValueIndexPair>(void);
// void hkAlgorithm::quickSort<class hkValueIndexPair>(class hkValueIndexPair *, int);
// protected: hkFixedArray<struct hkAabbUint32>::hkFixedArray<struct hkAabbUint32>(void);
// public: void hkPadSpu<struct hkAabbUint32*>::operator=(struct hkAabbUint32*);
// public: struct hkAabbUint32* hkPadSpu<struct hkAabbUint32*>::val(void) const;
// public: struct hkAabbUint32* hkPadSpu<struct hkAabbUint32*>::operator struct hkAabbUint32*(void) const;
// protected: hkFixedArray<class hkValueIndexPair>::hkFixedArray<class hkValueIndexPair>(void);
// public: void hkPadSpu<class hkValueIndexPair *>::operator=(class hkValueIndexPair *);
// public: class hkValueIndexPair * hkPadSpu<class hkValueIndexPair *>::val(void) const;
// public: class hkValueIndexPair * hkPadSpu<class hkValueIndexPair *>::operator class hkValueIndexPair *(void) const;
// public: hkPadSpu<struct hkAabbUint32*>::hkPadSpu<struct hkAabbUint32*>(void);
// public: hkPadSpu<class hkValueIndexPair *>::hkPadSpu<class hkValueIndexPair *>(void);
// class hkValueIndexPair * hkAllocateStack<class hkValueIndexPair>(int, char const *);
// void hkDeallocateStack<class hkValueIndexPair>(class hkValueIndexPair *);
// void hkAlgorithm::quickSort<class hkValueIndexPair, class hkAlgorithm::less<class hkValueIndexPair> >(class hkValueIndexPair *, int, class hkAlgorithm::less<class hkValueIndexPair>);
// void hkAlgorithm::quickSortRecursive<class hkValueIndexPair, class hkAlgorithm::less<class hkValueIndexPair> >(class hkValueIndexPair *, int, int, class hkAlgorithm::less<class hkValueIndexPair>);
// public: int hkAlgorithm::less<class hkValueIndexPair>::operator()(class hkValueIndexPair const &, class hkValueIndexPair const &);
// public: bool hkValueIndexPair::operator<(class hkValueIndexPair const &) const;

//public: static void hkpEntityAabbUtil::entityBatchRecalcAabb(struct hkpCollisionInput const *, class hkpEntity *const *, int)
//{
//    mangled_ppc("?entityBatchRecalcAabb@hkpEntityAabbUtil@@SAXPBUhkpCollisionInput@@PBQAVhkpEntity@@H@Z");
//};

//public: static void hkpEntityAabbUtil::entityBatchInvalidateAabb(class hkpEntity *const *, int)
//{
//    mangled_ppc("?entityBatchInvalidateAabb@hkpEntityAabbUtil@@SAXPBQAVhkpEntity@@H@Z");
//};

//public: static void hkAabbUtil::sweepAabb(class hkMotionState const *, float, class hkAabb const &, class hkAabb &)
//{
//    mangled_ppc("?sweepAabb@hkAabbUtil@@SAXPBVhkMotionState@@MABVhkAabb@@AAV3@@Z");
//};

//public: struct hkAabbUint32* hkFixedArray<struct hkAabbUint32>::begin(void)
//{
//    mangled_ppc("?begin@?$hkFixedArray@UhkAabbUint32@@@@QAAPAUhkAabbUint32@@XZ");
//};

//public: hkLocalBuffer<struct hkAabbUint32>::hkLocalBuffer<struct hkAabbUint32>(int, char const *)
//{
//    mangled_ppc("??0?$hkLocalBuffer@UhkAabbUint32@@@@QAA@HPBD@Z");
//};

//public: hkLocalBuffer<struct hkAabbUint32>::~hkLocalBuffer<struct hkAabbUint32>(void)
//{
//    mangled_ppc("??1?$hkLocalBuffer@UhkAabbUint32@@@@QAA@XZ");
//};

//public: class hkValueIndexPair * hkFixedArray<class hkValueIndexPair>::begin(void)
//{
//    mangled_ppc("?begin@?$hkFixedArray@VhkValueIndexPair@@@@QAAPAVhkValueIndexPair@@XZ");
//};

//public: hkLocalBuffer<class hkValueIndexPair>::hkLocalBuffer<class hkValueIndexPair>(int, char const *)
//{
//    mangled_ppc("??0?$hkLocalBuffer@VhkValueIndexPair@@@@QAA@HPBD@Z");
//};

//public: hkLocalBuffer<class hkValueIndexPair>::~hkLocalBuffer<class hkValueIndexPair>(void)
//{
//    mangled_ppc("??1?$hkLocalBuffer@VhkValueIndexPair@@@@QAA@XZ");
//};

//void hkAlgorithm::quickSort<class hkValueIndexPair>(class hkValueIndexPair *, int)
//{
//    mangled_ppc("??$quickSort@VhkValueIndexPair@@@hkAlgorithm@@YAXPAVhkValueIndexPair@@H@Z");
//};

//protected: hkFixedArray<struct hkAabbUint32>::hkFixedArray<struct hkAabbUint32>(void)
//{
//    mangled_ppc("??0?$hkFixedArray@UhkAabbUint32@@@@IAA@XZ");
//};

//public: void hkPadSpu<struct hkAabbUint32*>::operator=(struct hkAabbUint32*)
//{
//    mangled_ppc("??4?$hkPadSpu@PAUhkAabbUint32@@@@QAAXPAUhkAabbUint32@@@Z");
//};

//public: struct hkAabbUint32* hkPadSpu<struct hkAabbUint32*>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PAUhkAabbUint32@@@@QBAPAUhkAabbUint32@@XZ");
//};

//public: struct hkAabbUint32* hkPadSpu<struct hkAabbUint32*>::operator struct hkAabbUint32*(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PAUhkAabbUint32@@@@QBAPAUhkAabbUint32@@XZ");
//};

//protected: hkFixedArray<class hkValueIndexPair>::hkFixedArray<class hkValueIndexPair>(void)
//{
//    mangled_ppc("??0?$hkFixedArray@VhkValueIndexPair@@@@IAA@XZ");
//};

//public: void hkPadSpu<class hkValueIndexPair *>::operator=(class hkValueIndexPair *)
//{
//    mangled_ppc("??4?$hkPadSpu@PAVhkValueIndexPair@@@@QAAXPAVhkValueIndexPair@@@Z");
//};

//public: class hkValueIndexPair * hkPadSpu<class hkValueIndexPair *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PAVhkValueIndexPair@@@@QBAPAVhkValueIndexPair@@XZ");
//};

//public: class hkValueIndexPair * hkPadSpu<class hkValueIndexPair *>::operator class hkValueIndexPair *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PAVhkValueIndexPair@@@@QBAPAVhkValueIndexPair@@XZ");
//};

//public: hkPadSpu<struct hkAabbUint32*>::hkPadSpu<struct hkAabbUint32*>(void)
//{
//    mangled_ppc("??0?$hkPadSpu@PAUhkAabbUint32@@@@QAA@XZ");
//};

//public: hkPadSpu<class hkValueIndexPair *>::hkPadSpu<class hkValueIndexPair *>(void)
//{
//    mangled_ppc("??0?$hkPadSpu@PAVhkValueIndexPair@@@@QAA@XZ");
//};

//class hkValueIndexPair * hkAllocateStack<class hkValueIndexPair>(int, char const *)
//{
//    mangled_ppc("??$hkAllocateStack@VhkValueIndexPair@@@@YAPAVhkValueIndexPair@@HPBD@Z");
//};

//void hkDeallocateStack<class hkValueIndexPair>(class hkValueIndexPair *)
//{
//    mangled_ppc("??$hkDeallocateStack@VhkValueIndexPair@@@@YAXPAVhkValueIndexPair@@@Z");
//};

//void hkAlgorithm::quickSort<class hkValueIndexPair, class hkAlgorithm::less<class hkValueIndexPair> >(class hkValueIndexPair *, int, class hkAlgorithm::less<class hkValueIndexPair>)
//{
//    mangled_ppc("??$quickSort@VhkValueIndexPair@@V?$less@VhkValueIndexPair@@@hkAlgorithm@@@hkAlgorithm@@YAXPAVhkValueIndexPair@@HV?$less@VhkValueIndexPair@@@0@@Z");
//};

//void hkAlgorithm::quickSortRecursive<class hkValueIndexPair, class hkAlgorithm::less<class hkValueIndexPair> >(class hkValueIndexPair *, int, int, class hkAlgorithm::less<class hkValueIndexPair>)
//{
//    mangled_ppc("??$quickSortRecursive@VhkValueIndexPair@@V?$less@VhkValueIndexPair@@@hkAlgorithm@@@hkAlgorithm@@YAXPAVhkValueIndexPair@@HHV?$less@VhkValueIndexPair@@@0@@Z");
//};

//public: int hkAlgorithm::less<class hkValueIndexPair>::operator()(class hkValueIndexPair const &, class hkValueIndexPair const &)
//{
//    mangled_ppc("??R?$less@VhkValueIndexPair@@@hkAlgorithm@@QAAHABVhkValueIndexPair@@0@Z");
//};

//public: bool hkValueIndexPair::operator<(class hkValueIndexPair const &) const
//{
//    mangled_ppc("??MhkValueIndexPair@@QBA_NABV0@@Z");
//};

