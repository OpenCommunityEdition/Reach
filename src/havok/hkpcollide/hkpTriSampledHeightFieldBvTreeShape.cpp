/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpcollide/hkpSampledHeightFieldShapeClass.h"
#include "havok\hkpcollide\hkpTriSampledHeightFieldBvTreeShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpTriSampledHeightFieldBvTreeShape::hkpTriSampledHeightFieldBvTreeShape(hkpTriSampledHeightFieldCollection const * collection, hkBool wantAabbRejectionTest)
    : hkpBvTreeShape(HK_SHAPE_BV_TREE, BVTREE_TRISAMPLED_HEIGHTFIELD),
      m_childContainer(collection, hkpShapeContainer::REFERENCE_POLICY_INCREMENT)
{
    m_wantAabbRejectionTest = wantAabbRejectionTest;
}

void hkpTriSampledHeightFieldBvTreeShape::queryObb(hkTransform const & transform, hkVector4 const & halfExtents, float tolerance, hkArray<unsigned int> & hits) const
{
    hkAabb aabb;
    hkAabbUtil::calcAabb(transform, halfExtents, tolerance, aabb);
    queryAabb(aabb, hits);
}

hkBool hkpTriSampledHeightFieldBvTreeShape::getExtentsForQueryAabb(hkAabb & aabb, hkpTriSampledHeightFieldCollection const * collection,
    unsigned int & minX, unsigned int & maxX, unsigned int & minZ, unsigned int & maxZ)
{
    hkpSampledHeightFieldShape const * heightfield = collection->getHeightFieldShape();
    float radius = collection->getRadius();
    hkVector4 radiusVec;
    radiusVec.setAll(radius);
    aabb.m_max.add4(radiusVec);
    aabb.m_min.sub4(radiusVec);

    {
        hkIntUnion64 indices;
        hkVector4 minVal, maxIndex;

        {
            hkAabb heightfieldAabb;
            heightfield->getAabb(hkTransform::getIdentity(), 0.0f, heightfieldAabb);
            hkVector4Comparison xzMask;
            xzMask.set(hkVector4Comparison::MASK_XZ);
            hkVector4Comparison cmpMin = aabb.m_min.compareLessThan4(heightfieldAabb.m_min);
            hkVector4Comparison maxOutside = aabb.m_max.compareGreaterThan4(heightfieldAabb.m_max);
            cmpMin.setAnd(cmpMin, xzMask);
            aabb.m_min.select32(aabb.m_min, heightfieldAabb.m_min, cmpMin);
            maxOutside.setAnd(maxOutside, xzMask);
            aabb.m_max.select32(aabb.m_max, heightfieldAabb.m_max, maxOutside);
        }
        if (aabb.isEmpty())
        {
            return false;
        }

        minVal.setZero4();
        maxIndex.set(float(heightfield->m_xRes - 2), 0.0f, float(heightfield->m_zRes - 2), 0.0f);
        hkVector4Util::convertToUint16WithClip(aabb.m_min, heightfield->m_floatToIntOffsetFloorCorrected, heightfield->m_floatToIntScale, minVal, maxIndex, indices);
        minX = indices.m_uint16[0];
        minZ = indices.m_uint16[2];
        hkVector4Util::convertToUint16WithClip(aabb.m_max, heightfield->m_floatToIntOffsetFloorCorrected, heightfield->m_floatToIntScale, minVal, maxIndex, indices);
        maxX = indices.m_uint16[0];
        maxZ = indices.m_uint16[2];
    }
    return true;
}

void _addHit(unsigned int key, unsigned int * hits, int & numHits, int maxHits)
{
    if (numHits < maxHits)
    {
        hits[numHits] = key;
        ++numHits;
    }
}

unsigned int hkpTriSampledHeightFieldBvTreeShape::queryAabbImpl(hkAabb const & input, unsigned int * hits, int maxHits) const
{
    hkpTriSampledHeightFieldBvTreeShape const * thisShape = this;
    hkpTriSampledHeightFieldCollection const * collection = thisShape->getShapeCollection();
    hkAabb aabb;
    aabb = input;
    unsigned int minX, maxX, minZ, maxZ;
    hkBool isInside = getExtentsForQueryAabb(aabb, collection, minX, maxX, minZ, maxZ);
    if (!isInside)
    {
        return 0;
    }

    int count = 0;
    hkpSampledHeightFieldShape const * heightField = collection->getHeightFieldShape();
    if (m_wantAabbRejectionTest)
    {
        hkBool allBelow = true;
        hkBool allAbove = true;
        for (unsigned int x = minX; x <= maxX; ++x)
        {
            for (unsigned int z = minZ; z <= maxZ; ++z)
            {
                _addHit((x << 1) + (z << 16), hits, count, maxHits);
                _addHit(((x << 1) + (z << 16)) | 1, hits, count, maxHits);
                if (allBelow || allAbove)
                {
                    float height = heightField->m_intToFloatScale(1) * heightField->getHeightAt(x, z);
                    if (aabb.m_min(1) < height)
                    {
                        allBelow = false;
                    }
                    if (aabb.m_max(1) > height)
                    {
                        allAbove = false;
                    }
                }
            }
        }
        if (allBelow || allAbove)
        {
            for (unsigned int x = minX; x <= maxX + 1; ++x)
            {
                float height = heightField->m_intToFloatScale(1) * heightField->getHeightAt(x, maxZ + 1);
                if (aabb.m_min(1) < height)
                {
                    allBelow = false;
                }
                if (aabb.m_max(1) > height)
                {
                    allAbove = false;
                }
            }
            for (unsigned int z = minZ; z <= maxZ + 1; ++z)
            {
                float height = heightField->m_intToFloatScale(1) * heightField->getHeightAt(maxX + 1, z);
                if (aabb.m_min(1) < height)
                {
                    allBelow = false;
                }
                if (aabb.m_max(1) > height)
                {
                    allAbove = false;
                }
            }
        }
        if (allBelow || allAbove)
        {
            return 0;
        }
    }
    else
    {
        for (unsigned int x = minX; x <= maxX; ++x)
        {
            for (unsigned int z = minZ; z <= maxZ; ++z)
            {
                _addHit((x << 1) + (z << 16), hits, count, maxHits);
                _addHit(((x << 1) + (z << 16)) | 1, hits, count, maxHits);
            }
        }
    }
    return count;
}

void hkpTriSampledHeightFieldBvTreeShape::queryAabb(hkAabb const & input, hkArray<unsigned int> & hits) const
{
    hkAabb aabb;
    aabb = input;
    unsigned int minX, maxX, minZ, maxZ;
    hkBool isInside = getExtentsForQueryAabb(aabb, getShapeCollection(), minX, maxX, minZ, maxZ);
    if (!isInside)
    {
        return;
    }

    hkpSampledHeightFieldShape const * heightField = getShapeCollection()->getHeightFieldShape();
    int initialSize = hits.getSize();
    if (m_wantAabbRejectionTest)
    {
        hkBool allBelow = true;
        hkBool allAbove = true;
        for (unsigned int x = minX; x <= maxX; ++x)
        {
            for (unsigned int z = minZ; z <= maxZ; ++z)
            {
                hits.pushBack((x << 1) + (z << 16));
                hits.pushBack(((x << 1) + (z << 16)) | 1);
                if (allBelow || allAbove)
                {
                    float height = heightField->m_intToFloatScale(1) * heightField->getHeightAt(x, z);
                    if (aabb.m_min(1) < height)
                    {
                        allBelow = false;
                    }
                    if (aabb.m_max(1) > height)
                    {
                        allAbove = false;
                    }
                }
            }
        }
        if (allBelow || allAbove)
        {
            for (unsigned int x = minX; x <= maxX + 1; ++x)
            {
                float height = heightField->m_intToFloatScale(1) * heightField->getHeightAt(x, maxZ + 1);
                if (aabb.m_min(1) < height)
                {
                    allBelow = false;
                }
                if (aabb.m_max(1) > height)
                {
                    allAbove = false;
                }
            }
            for (unsigned int z = minZ; z <= maxZ + 1; ++z)
            {
                float height = heightField->m_intToFloatScale(1) * heightField->getHeightAt(maxX + 1, z);
                if (aabb.m_min(1) < height)
                {
                    allBelow = false;
                }
                if (aabb.m_max(1) > height)
                {
                    allAbove = false;
                }
            }
        }
        if (allBelow || allAbove)
        {
            hits.setSize(initialSize);
        }
    }
    else
    {
        for (unsigned int x = minX; x <= maxX; ++x)
        {
            for (unsigned int z = minZ; z <= maxZ; ++z)
            {
                hits.pushBack((x << 1) + (z << 16));
                hits.pushBack(((x << 1) + (z << 16)) | 1);
            }
        }
    }
}

void hkpTriSampledHeightFieldBvTreeShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & out) const
{
    hkpTriSampledHeightFieldBvTreeShape const * shape = this;
    shape->getShapeCollection()->getAabb(transform, tolerance, out);
}

hkBool hkpTriSampledHeightFieldBvTreeShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    hkpTriSampledHeightFieldBvTreeShape const * shape = this;
    return shape->getShapeCollection()->getHeightFieldShape()->castRay(input, output);
}

void hkpTriSampledHeightFieldBvTreeShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const
{
    getShapeCollection()->getHeightFieldShape()->castRayWithCollector(input, body, collector);
}

int hkpTriSampledHeightFieldBvTreeShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int sizeLeft) const
{
    int childSize = m_childContainer.getChild()->calcSizeForSpu(input, 256);
    if (childSize < 0 || childSize > 256)
    {
        return -1;
    }
    const_cast<hkpTriSampledHeightFieldBvTreeShape *>(this)->m_childSize = childSize;
    return sizeof(*this);
}

hkBool hkAabb::isEmpty() const
{
    hkVector4Comparison empty = m_min.compareGreaterThanEqual4(m_max);
    return empty.anyIsSet(hkVector4Comparison::MASK_XYZ) != 0;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpTriSampledHeightFieldBvTreeShape::hkpTriSampledHeightFieldBvTreeShape(class hkpTriSampledHeightFieldCollection const *, class hkBool);
// public: virtual void hkpTriSampledHeightFieldBvTreeShape::queryObb(class hkTransform const &, class hkVector4const &, float, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const;
// protected: static class hkBool hkpTriSampledHeightFieldBvTreeShape::getExtentsForQueryAabb(class hkAabb &, class hkpTriSampledHeightFieldCollection const *, unsigned int &, unsigned int &, unsigned int &, unsigned int &);
// public: virtual unsigned int hkpTriSampledHeightFieldBvTreeShape::queryAabbImpl(class hkAabb const &, unsigned int *, int) const;
// public: virtual void hkpTriSampledHeightFieldBvTreeShape::queryAabb(class hkAabb const &, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const;
// public: virtual void hkpTriSampledHeightFieldBvTreeShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual class hkBool hkpTriSampledHeightFieldBvTreeShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpTriSampledHeightFieldBvTreeShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual int hkpTriSampledHeightFieldBvTreeShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const;
// public: float hkpTriSampledHeightFieldCollection::getRadius(void) const;
// void _addHit(unsigned int, unsigned int *, int &, int);
// public: void hkArray<unsigned int, struct hkContainerHeapAllocator>::setSize(int);
// public: void hkArrayBase<unsigned int>::_setSize(class hkMemoryAllocator &, int);
// public: class hkBool hkAabb::isEmpty(void) const;

//public: hkpTriSampledHeightFieldBvTreeShape::hkpTriSampledHeightFieldBvTreeShape(class hkpTriSampledHeightFieldCollection const *, class hkBool)
//{
//    mangled_ppc("??0hkpTriSampledHeightFieldBvTreeShape@@QAA@PBVhkpTriSampledHeightFieldCollection@@VhkBool@@@Z");
//};

//public: virtual void hkpTriSampledHeightFieldBvTreeShape::queryObb(class hkTransform const &, class hkVector4const &, float, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?queryObb@hkpTriSampledHeightFieldBvTreeShape@@UBAXABVhkTransform@@ABVhkVector4@@MAAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//protected: static class hkBool hkpTriSampledHeightFieldBvTreeShape::getExtentsForQueryAabb(class hkAabb &, class hkpTriSampledHeightFieldCollection const *, unsigned int &, unsigned int &, unsigned int &, unsigned int &)
//{
//    mangled_ppc("?getExtentsForQueryAabb@hkpTriSampledHeightFieldBvTreeShape@@KA?AVhkBool@@AAVhkAabb@@PBVhkpTriSampledHeightFieldCollection@@AAI222@Z");
//};

//public: virtual unsigned int hkpTriSampledHeightFieldBvTreeShape::queryAabbImpl(class hkAabb const &, unsigned int *, int) const
//{
//    mangled_ppc("?queryAabbImpl@hkpTriSampledHeightFieldBvTreeShape@@UBAIABVhkAabb@@PAIH@Z");
//};

//public: virtual void hkpTriSampledHeightFieldBvTreeShape::queryAabb(class hkAabb const &, class hkArray<unsigned int, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?queryAabb@hkpTriSampledHeightFieldBvTreeShape@@UBAXABVhkAabb@@AAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual void hkpTriSampledHeightFieldBvTreeShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpTriSampledHeightFieldBvTreeShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual class hkBool hkpTriSampledHeightFieldBvTreeShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpTriSampledHeightFieldBvTreeShape@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpTriSampledHeightFieldBvTreeShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpTriSampledHeightFieldBvTreeShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual int hkpTriSampledHeightFieldBvTreeShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const
//{
//    mangled_ppc("?calcSizeForSpu@hkpTriSampledHeightFieldBvTreeShape@@UBAHABUCalcSizeForSpuInput@hkpShape@@H@Z");
//};

//public: float hkpTriSampledHeightFieldCollection::getRadius(void) const
//{
//    mangled_ppc("?getRadius@hkpTriSampledHeightFieldCollection@@QBAMXZ");
//};

//void _addHit(unsigned int, unsigned int *, int &, int)
//{
//    mangled_ppc("?_addHit@@YAXIPAIAAHH@Z");
//};

//public: void hkArray<unsigned int, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@IUhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: void hkArrayBase<unsigned int>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@I@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: class hkBool hkAabb::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@hkAabb@@QBA?AVhkBool@@XZ");
//};

