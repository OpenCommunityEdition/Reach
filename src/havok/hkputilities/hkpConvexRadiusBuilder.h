#pragma once
#ifndef __HKPCONVEXRADIUSBUILDER_H__
#define __HKPCONVEXRADIUSBUILDER_H__

/* ---------- headers */

#include "havok/hkvisualize/hkDisplayGeometry.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShape;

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
    void buildDisplayGeometries(hkpShape const * shape, hkArray<hkDisplayGeometry *> & geometries);

protected:
    hkpConvexRadiusBuilderEnvironment m_environment;
    hkDisplayGeometry * m_currentRawGeometry;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXRADIUSBUILDER_H__

