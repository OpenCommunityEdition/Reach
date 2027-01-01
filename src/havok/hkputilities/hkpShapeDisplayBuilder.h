#pragma once
#ifndef __HKPSHAPEDISPLAYBUILDER_H__
#define __HKPSHAPEDISPLAYBUILDER_H__

/* ---------- headers */

#include "havok/hkvisualize/hkDisplayGeometry.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShape;

#include "havok/hkpcollide/hkpShapeType.h"

class hkpShapeDisplayBuilder : public hkReferencedObject
{
public:
    struct hkpShapeDisplayBuilderEnvironment
    {
        hkpShapeDisplayBuilderEnvironment();
        int m_sphereThetaRes;
        int m_spherePhiRes;
    };

    explicit hkpShapeDisplayBuilder(hkpShapeDisplayBuilderEnvironment const & environment);
    static void operator delete(void * p);
    void buildShapeDisplay(hkpShape const * shape, hkTransform const & transform, hkArray<hkDisplayGeometry *> & geometries);
    void resetCurrentRawGeometry();
    static void addObjectToDebugDisplay(hkpShape const * shape, hkTransform & transform, unsigned long id);
    hkDisplayGeometry * getCurrentRawGeometry(hkArray<hkDisplayGeometry *> & geometries);
    void buildDisplayGeometries(hkpShape const * shape, hkArray<hkDisplayGeometry *> & geometries);

protected:
    hkpShapeDisplayBuilderEnvironment m_environment;
    hkDisplayGeometry * m_currentRawGeometry;
};

class hkpUserShapeDisplayBuilder : public hkReferencedObject, public hkSingleton<hkpUserShapeDisplayBuilder>
{
public:
    typedef void (*BuildFunction)(hkpShape const *, hkTransform const &, hkArray<hkDisplayGeometry *> &, hkpShapeDisplayBuilder *);
    struct UserShapeBuilder
    {
        BuildFunction m_builder;
        hkpShapeType m_type;
    };
    void registerUserShapeDisplayBuilder(BuildFunction builder, hkpShapeType type);
    hkArray<UserShapeBuilder> m_builders;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPEDISPLAYBUILDER_H__

