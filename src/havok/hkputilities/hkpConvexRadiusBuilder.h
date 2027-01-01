#pragma once
#ifndef __HKPCONVEXRADIUSBUILDER_H__
#define __HKPCONVEXRADIUSBUILDER_H__

/* ---------- headers */

#include "havok/hkvisualize/hkDisplayGeometry.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShape;

#include "havok/hkpcollide/hkpShapeType.h"

class hkpConvexRadiusBuilder : public hkReferencedObject
{
public:
    struct hkpConvexRadiusBuilderEnvironment
    {
        hkpConvexRadiusBuilderEnvironment();
        float m_minVisibleRadius;
    };

    explicit hkpConvexRadiusBuilder(hkpConvexRadiusBuilderEnvironment const & environment);
    static void operator delete(void * p);
    void buildShapeDisplay(hkpShape const * shape, hkTransform const & transform, hkArray<hkDisplayGeometry *> & geometries);
    void resetCurrentRawGeometry();
    void buildDisplayGeometries(hkpShape const * shape, hkArray<hkDisplayGeometry *> & geometries);

protected:
    hkDisplayGeometry * getCurrentRawGeometry(hkArray<hkDisplayGeometry *> & geometries);
    hkpConvexRadiusBuilderEnvironment m_environment;
    hkDisplayGeometry * m_currentRawGeometry;
};

class hkpUserConvexRadiusBuilder : public hkReferencedObject, public hkSingleton<hkpUserConvexRadiusBuilder>
{
public:
    typedef void (*BuildFunction)(hkpShape const *, hkTransform const &, hkArray<hkDisplayGeometry *> &, hkpConvexRadiusBuilder *);
    struct UserShapeBuilder
    {
        BuildFunction m_builder;
        hkpShapeType m_type;
    };
    void registerUserConvexRadiusDisplayBuilder(BuildFunction builder, hkpShapeType type);
    hkArray<UserShapeBuilder> m_builders;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXRADIUSBUILDER_H__

