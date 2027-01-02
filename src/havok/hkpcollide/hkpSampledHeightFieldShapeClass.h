#pragma once
#ifndef __HKPSAMPLEDHEIGHTFIELDSHAPECLASS_H__
#define __HKPSAMPLEDHEIGHTFIELDSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

/* ---------- constants */

/* ---------- definitions */

class hkpHeightFieldShape : public hkpShape
{
public:
    explicit hkpHeightFieldShape(hkFinishLoadedObjectFlag flag);
    explicit hkpHeightFieldShape(hkpShapeType type);

    struct CollideSpheresInput;
    struct hkpSphereCastInput;

    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const = 0;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const = 0;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const = 0;
    virtual void collideSpheres(CollideSpheresInput const & input, hkVector4 * output) const = 0;
    virtual void castSphere(hkpSphereCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const = 0;
};

struct hkpHeightFieldShape::CollideSpheresInput
{
    class hkSphere const * m_spheres;
    int m_numSpheres;
    float m_tolerance;
};

struct hkpHeightFieldShape::hkpSphereCastInput : public hkpShapeRayCastInput
{
    float m_radius;
    float m_maxExtraRadius;
};

class hkpSampledHeightFieldBaseCinfo;

class hkpSampledHeightFieldShape : public hkpHeightFieldShape
{
public:
    enum HeightFieldType
    {
        HEIGHTFIELD_STORAGE,
        HEIGHTFIELD_COMPRESSED,
        HEIGHTFIELD_USER,
        HEIGHTFIELD_MAX_ID
    };

    hkpSampledHeightFieldShape();
    hkpSampledHeightFieldShape(hkpSampledHeightFieldBaseCinfo const & info, HeightFieldType type);
    float getHeightAt(int x, int z) const;
    hkBool getTriangleFlip() const;
    void getCinfo(hkpSampledHeightFieldBaseCinfo & cinfo) const;
    void getHeightAndNormalAt(int xPos, int zPos, float subX, float subZ, hkVector4 & normalOut, float & heightOut, int & triangleIndexOut) const;

    explicit hkpSampledHeightFieldShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpSampledHeightFieldShape();
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual void castSphere(hkpSphereCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual float getHeightAtImpl(int x, int z) const = 0;
    virtual hkBool getTriangleFlipImpl() const = 0;
private:
    void castRayInternal(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkBool reportPenetratingStartPosition, float maxExtraPenetration, hkpRayHitCollector & collector) const;
    void _getHeightAndNormalAt(int xPos, int zPos, float subX, float subZ, hkVector4 & normalOut, float & heightOut, int & triangleIndexOut) const;
public:

    int m_xRes;
    int m_zRes;
    float m_heightCenter;
    hkBool m_useProjectionBasedHeight;
    hkEnum<HeightFieldType, unsigned char> m_heightfieldType;
    hkVector4 m_intToFloatScale;
    hkVector4 m_floatToIntScale;
    hkVector4 m_floatToIntOffsetFloorCorrected;
    hkVector4 m_extents;
};

struct hkpSampledHeightFieldShapeDefaults
{
    int offsets[9];
    unsigned char heightfieldType;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * hkpSampledHeightFieldShapeHeightFieldTypeEnum;
extern hkClass const hkpHeightFieldShapeClass;
extern hkClass const hkpSampledHeightFieldShapeClass;

/* ---------- public code */

#endif // __HKPSAMPLEDHEIGHTFIELDSHAPECLASS_H__

