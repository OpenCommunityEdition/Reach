#pragma once
#ifndef __HKPSHAPEDISPLAYBUILDER_H__
#define __HKPSHAPEDISPLAYBUILDER_H__

/* ---------- headers */

#include "havok/hkvisualize/hkDisplayGeometry.h"

/* ---------- constants */

/* ---------- definitions */

class hkpShape;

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
    virtual ~hkpShapeDisplayBuilder();
    void buildDisplayGeometries(hkpShape const * shape, hkArray<hkDisplayGeometry *> & geometries);

protected:
    hkpShapeDisplayBuilderEnvironment m_environment;
    hkDisplayGeometry * m_currentRawGeometry;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSHAPEDISPLAYBUILDER_H__

