#pragma once
#ifndef __HKGPCONVEXHULL_H__
#define __HKGPCONVEXHULL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkgpConvexHullImpl;
struct hkGeometry;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;
        float m_minCosFaceAngle;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_setSourceIndices;
        hkBool m_ensurePlaneEnclosing;
        hkBool m_sortInputs;
        hkBool m_simplify;
    };

    enum Inputs
    {
        INTERNAL,
        SOURCE
    };

    struct IUserObject;

    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(struct hkStridedVertices const & points, BuildConfig const & config);
    int buildFromPlanes(hkVector4 const * planes, int count, BuildConfig const & config);
    int getDimensions() const;
    hkResult buildMassProperties();
    float getSurfaceArea() const;
    float getVolume() const;
    bool expandByPlanarMargin(float margin);
    hkVector4 const & getCenterOfMass() const;
    class hkMatrix3 const & getWorldInertia() const;
    void fetchPositions(Inputs inputs, hkArray<hkVector4> & positions) const;
    void generateGeometry(Inputs inputs, hkGeometry & geometry) const;
    void buildIndices(float minCosFaceAngle, bool setSourceIndices = false);
    void fetchPlanes(hkArray<hkVector4> & planes) const;

private:
    hkgpConvexHullImpl * m_impl;
    void * m_userData;
    IUserObject * m_userObject;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKGPCONVEXHULL_H__

