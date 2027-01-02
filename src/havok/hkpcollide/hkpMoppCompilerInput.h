#pragma once
#ifndef __HKPMOPPCOMPILERINPUT_H__
#define __HKPMOPPCOMPILERINPUT_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppCompilerInput
{
public:
    hkpMoppCompilerInput();

    void setAbsoluteFitToleranceOfTriangles(float inTight);
    float getAbsoluteFitToleranceOfTriangles() const;

    void setAbsoluteFitToleranceOfAxisAlignedTriangles(hkVector4 const & inTight);
    hkVector4 getAbsoluteFitToleranceOfAxisAlignedTriangles() const;

    void setRelativeFitToleranceOfInternalNodes(float inUnused);
    float getRelativeFitToleranceOfInternalNodes() const;

    void setAbsoluteFitToleranceOfInternalNodes(float inMin);
    float getAbsoluteFitToleranceOfInternalNodes() const;

public:
    hkVector4 m_absoluteFitToleranceOfAxisAlignedTriangles;
    float m_relativeFitToleranceOfInternalNodes;
    float m_absoluteFitToleranceOfInternalNodes;
    float m_absoluteFitToleranceOfTriangles;
    hkBool m_useShapeKeys;
    hkBool m_enablePrimitiveSplitting;
    hkBool m_enableChunkSubdivision;
    hkBool m_enableInterleavedBuilding;
    hkBool m_cachePrimitiveExtents;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPCOMPILERINPUT_H__

