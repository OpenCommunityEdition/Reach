#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
/* ---------- headers */

#include "havok\hkpcollide\hkpTriSampledHeightFieldCollection.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkpcollide/hkpSampledHeightFieldShapeClass.h"
#include "havok/hkpcollide/hkpTriangleShape.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\HeightField\\TriSampledHeightField\\hkpTriSampledHeightFieldCollection.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpTriSampledHeightFieldCollection::hkpTriSampledHeightFieldCollection(hkpSampledHeightFieldShape const * shape, float radius)
    : hkpShapeCollection(HK_SHAPE_COLLECTION, COLLECTION_TRISAMPLED_HEIGHTFIELD)
{
#line 26
    HK_ASSERT2(0xf89724ab, shape != HK_NULL, "You must pass a non-NULL shape pointer to this function");
    m_heightfield = shape;
    m_radius = radius;
    m_triangleExtrusion.setZero4();
    m_heightfield->addReference();
    HK_ASSERT2(0x128376ab, shape->m_xRes < 0x7fff, "X Resolution of the HeightField must be less than 32767");
    HK_ASSERT2(0x128377ab, shape->m_zRes < 0xffff, "Y Resolution of the HeightField must be less than 65535");
}

hkpTriSampledHeightFieldCollection::~hkpTriSampledHeightFieldCollection()
{
    m_heightfield->removeReference();
}

hkpShapeKey hkpTriSampledHeightFieldCollection::getFirstKey() const
{
    return 0;
}

hkpShapeKey hkpTriSampledHeightFieldCollection::getNextKey(hkpShapeKey oldKey) const
{
    if (!(oldKey & 1))
        return oldKey | 1;
    int x = getXFromShapeKey(oldKey);
    int z = getZFromShapeKey(oldKey);
    if (++x == m_heightfield->m_xRes - 1)
    {
        x = 0;
        if (++z == m_heightfield->m_zRes - 1)
            return HK_INVALID_SHAPE_KEY;
    }
    return (x << 1) + (z << 16);
}

hkpShape const * hkpTriSampledHeightFieldCollection::getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const
{
    hkpTriSampledHeightFieldCollection const * thisShape = this;
    hkpSampledHeightFieldShape const * innerShape = thisShape->getHeightFieldShape();
    int x = thisShape->getXFromShapeKey(key);
    int z = thisShape->getZFromShapeKey(key);
    hkpTriangleShape * triangle = new (buffer) hkpTriangleShape(m_radius, 0, hkpWeldingUtility::WELDING_TYPE_NONE);
    hkVector4 const & scale = innerShape->m_intToFloatScale;
    hkVector4 v[4];
    for (int i = 0; i < 4; ++i)
    {
        int xi = x + (i >> 1);
        int zi = z + (i & 1);
        v[i].set(float(xi), innerShape->getHeightAt(xi, zi), float(zi), 0.0f);
        v[i].mul4(scale);
    }
    int diagonal = innerShape->getTriangleFlip();
    int keyBit = key & 1;
    int idx0 = (~diagonal & keyBit) * 3;
    int middleIdx = keyBit * (diagonal + 1) + 1;
    int idx2 = 2 - keyBit + diagonal;
    triangle->setVertex(0, v[idx0]);
    triangle->setVertex(1, v[middleIdx]);
    triangle->setVertex(2, v[idx2]);

    hkpWeldingUtility::WeldingType weldingType = thisShape->m_weldingInfo.getSize() == 0 ?
        hkpWeldingUtility::WELDING_TYPE_NONE : hkpWeldingUtility::WELDING_TYPE_ANTICLOCKWISE;
    unsigned short weldingInfo = thisShape->m_weldingInfo.getSize() == 0 ? 0 : thisShape->getWeldingInfo(key);
    triangle->setWeldingType(weldingType);
    triangle->setWeldingInfo(weldingInfo);
    triangle->setExtrusion(thisShape->getTriangleExtrusion());
    return triangle;
}

void hkpTriSampledHeightFieldCollection::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
    hkpTriSampledHeightFieldCollection const * shapeCollection = this;
    float toleranceAndRadius = tolerance + shapeCollection->m_radius;
    hkpSampledHeightFieldShape const * heightField = shapeCollection->getHeightFieldShape();
    hkAabb aabb;
    heightField->getAabb(transform, toleranceAndRadius, aabb);
    hkVector4 minExtruded, maxExtruded;
    minExtruded.setAdd4(aabb.m_min, shapeCollection->m_triangleExtrusion);
    maxExtruded.setAdd4(aabb.m_max, shapeCollection->m_triangleExtrusion);
    bounds.m_min.setMin4(aabb.m_min, minExtruded);
    bounds.m_max.setMax4(aabb.m_max, maxExtruded);
}

int hkpTriSampledHeightFieldCollection::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    int available = spuBufferSizeLeft - sizeof(*this);
    int childSize = m_heightfield->calcSizeForSpu(input, available);
    if (childSize < 0 || childSize > available)
        return -1;
    if (m_heightfield == reinterpret_cast<hkpSampledHeightFieldShape const *>(this + 1))
    {
        const_cast<hkpTriSampledHeightFieldCollection *>(this)->m_childSize = 0;
        return childSize + sizeof(*this);
    }
    const_cast<hkpTriSampledHeightFieldCollection *>(this)->m_childSize = childSize;
    return sizeof(*this);
}

unsigned int hkpTriSampledHeightFieldCollection::getCollisionFilterInfo(hkpShapeKey key) const
{
    return 0;
}

void hkpTriSampledHeightFieldCollection::setWeldingInfo(hkpShapeKey key, short info)
{
    int index = getIndexFromShapeKey(key);
#line 175
    HK_ASSERT2(0x3b082fa1, index >= 0 && index < m_weldingInfo.getSize(), "hkpTriSampledHeightFieldCollection does not have a triangle at index" << index);
    m_weldingInfo[index] = info;
}

void hkpTriSampledHeightFieldCollection::initWeldingInfo(hkpWeldingUtility::WeldingType weldingType)
{
    if (weldingType != hkpWeldingUtility::WELDING_TYPE_NONE)
    {
#line 184
        HK_ASSERT2(0x775dbc32, weldingType == hkpWeldingUtility::WELDING_TYPE_ANTICLOCKWISE, "Welding type for hkpTriSampledHeightFieldCollection must be anit-clockwise.");
        hkpSampledHeightFieldShape const * shape = getHeightFieldShape();
        int numTriangles = 2 * (shape->m_xRes - 1) * (shape->m_zRes - 1);
        m_weldingInfo.reserveExactly(numTriangles);
        m_weldingInfo.setSize(numTriangles);
    }
    else
    {
        m_weldingInfo.clearAndDeallocate();
    }
}

hkpSampledHeightFieldShape const * hkpTriSampledHeightFieldCollection::getHeightFieldShape() const
{
    return m_heightfield;
}

int hkpTriSampledHeightFieldCollection::getXFromShapeKey(hkpShapeKey key) const
{
    return (key & 0xffff) >> 1;
}

int hkpTriSampledHeightFieldCollection::getZFromShapeKey(hkpShapeKey key) const
{
    return key >> 16;
}

hkVector4 const & hkpTriSampledHeightFieldCollection::getTriangleExtrusion() const
{
    return m_triangleExtrusion;
}

unsigned short hkpTriSampledHeightFieldCollection::getWeldingInfo(hkpShapeKey key) const
{
    int index = getIndexFromShapeKey(key);
    return m_weldingInfo[index];
}

int hkpTriSampledHeightFieldCollection::getIndexFromShapeKey(hkpShapeKey key) const
{
    int x = getXFromShapeKey(key);
    int z = getZFromShapeKey(key);
    int index = ((z * (getHeightFieldShape()->m_xRes - 1) + x) << 1) | (key & 1);
    return index;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpTriSampledHeightFieldCollection::hkpTriSampledHeightFieldCollection(class hkpSampledHeightFieldShape const *, float);
// public: virtual hkpTriSampledHeightFieldCollection::~hkpTriSampledHeightFieldCollection(void);
// public: virtual unsigned int hkpTriSampledHeightFieldCollection::getFirstKey(void) const;
// public: virtual unsigned int hkpTriSampledHeightFieldCollection::getNextKey(unsigned int) const;
// public: virtual class hkpShape const * hkpTriSampledHeightFieldCollection::getChildShape(unsigned int, char (&)[512]) const;
// public: virtual void hkpTriSampledHeightFieldCollection::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual int hkpTriSampledHeightFieldCollection::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const;
// public: virtual unsigned int hkpTriSampledHeightFieldCollection::getCollisionFilterInfo(unsigned int) const;
// public: virtual void hkpTriSampledHeightFieldCollection::setWeldingInfo(unsigned int, short);
// public: virtual void hkpTriSampledHeightFieldCollection::initWeldingInfo(enum hkpWeldingUtility::WeldingType);
// public: class hkpSampledHeightFieldShape const * hkpTriSampledHeightFieldCollection::getHeightFieldShape(void) const;
// protected: int hkpTriSampledHeightFieldCollection::getXFromShapeKey(unsigned int) const;
// protected: int hkpTriSampledHeightFieldCollection::getZFromShapeKey(unsigned int) const;
// public: class hkVector4const & hkpTriSampledHeightFieldCollection::getTriangleExtrusion(void) const;
// protected: unsigned short hkpTriSampledHeightFieldCollection::getWeldingInfo(unsigned int) const;
// protected: int hkpTriSampledHeightFieldCollection::getIndexFromShapeKey(unsigned int) const;

//public: hkpTriSampledHeightFieldCollection::hkpTriSampledHeightFieldCollection(class hkpSampledHeightFieldShape const *, float)
//{
//    mangled_ppc("??0hkpTriSampledHeightFieldCollection@@QAA@PBVhkpSampledHeightFieldShape@@M@Z");
//};

//public: virtual hkpTriSampledHeightFieldCollection::~hkpTriSampledHeightFieldCollection(void)
//{
//    mangled_ppc("??1hkpTriSampledHeightFieldCollection@@UAA@XZ");
//};

//public: virtual unsigned int hkpTriSampledHeightFieldCollection::getFirstKey(void) const
//{
//    mangled_ppc("?getFirstKey@hkpTriSampledHeightFieldCollection@@UBAIXZ");
//};

//public: virtual unsigned int hkpTriSampledHeightFieldCollection::getNextKey(unsigned int) const
//{
//    mangled_ppc("?getNextKey@hkpTriSampledHeightFieldCollection@@UBAII@Z");
//};

//public: virtual class hkpShape const * hkpTriSampledHeightFieldCollection::getChildShape(unsigned int, char (&)[512]) const
//{
//    mangled_ppc("?getChildShape@hkpTriSampledHeightFieldCollection@@UBAPBVhkpShape@@IAAY0CAA@D@Z");
//};

//public: virtual void hkpTriSampledHeightFieldCollection::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpTriSampledHeightFieldCollection@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual int hkpTriSampledHeightFieldCollection::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const
//{
//    mangled_ppc("?calcSizeForSpu@hkpTriSampledHeightFieldCollection@@UBAHABUCalcSizeForSpuInput@hkpShape@@H@Z");
//};

//public: virtual unsigned int hkpTriSampledHeightFieldCollection::getCollisionFilterInfo(unsigned int) const
//{
//    mangled_ppc("?getCollisionFilterInfo@hkpTriSampledHeightFieldCollection@@UBAII@Z");
//};

//public: virtual void hkpTriSampledHeightFieldCollection::setWeldingInfo(unsigned int, short)
//{
//    mangled_ppc("?setWeldingInfo@hkpTriSampledHeightFieldCollection@@UAAXIF@Z");
//};

//public: virtual void hkpTriSampledHeightFieldCollection::initWeldingInfo(enum hkpWeldingUtility::WeldingType)
//{
//    mangled_ppc("?initWeldingInfo@hkpTriSampledHeightFieldCollection@@UAAXW4WeldingType@hkpWeldingUtility@@@Z");
//};

//public: class hkpSampledHeightFieldShape const * hkpTriSampledHeightFieldCollection::getHeightFieldShape(void) const
//{
//    mangled_ppc("?getHeightFieldShape@hkpTriSampledHeightFieldCollection@@QBAPBVhkpSampledHeightFieldShape@@XZ");
//};

//protected: int hkpTriSampledHeightFieldCollection::getXFromShapeKey(unsigned int) const
//{
//    mangled_ppc("?getXFromShapeKey@hkpTriSampledHeightFieldCollection@@IBAHI@Z");
//};

//protected: int hkpTriSampledHeightFieldCollection::getZFromShapeKey(unsigned int) const
//{
//    mangled_ppc("?getZFromShapeKey@hkpTriSampledHeightFieldCollection@@IBAHI@Z");
//};

//public: class hkVector4const & hkpTriSampledHeightFieldCollection::getTriangleExtrusion(void) const
//{
//    mangled_ppc("?getTriangleExtrusion@hkpTriSampledHeightFieldCollection@@QBAABVhkVector4@@XZ");
//};

//protected: unsigned short hkpTriSampledHeightFieldCollection::getWeldingInfo(unsigned int) const
//{
//    mangled_ppc("?getWeldingInfo@hkpTriSampledHeightFieldCollection@@IBAGI@Z");
//};

//protected: int hkpTriSampledHeightFieldCollection::getIndexFromShapeKey(unsigned int) const
//{
//    mangled_ppc("?getIndexFromShapeKey@hkpTriSampledHeightFieldCollection@@IBAHI@Z");
//};
