#pragma once
#ifndef __HKPINERTIATENSORCOMPUTERINTERNAL_H__
#define __HKPINERTIATENSORCOMPUTERINTERNAL_H__

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkGeometryClass.h"

class InternalInertiaTensorComputer
{
public:
    float sqr(float x);
    float cube(float x);
    void compProjectionIntegrals(hkVector4 const * f);
    void compFaceIntegrals(hkVector4 const * f, hkVector4 const & n);
    void compVolumeIntegrals(hkGeometry const * geom, hkVector4 const & offset);
    void computeInertialTensorInternal(float mass, float density, hkVector4 & centerOfMass, hkMatrix3 & inertiaTensor);
    static void compGeometryAabb(hkVector4 const * verts, int numVerts, hkVector4 & center, hkVector4 & halfExtents);

    int m_A;
    int m_B;
    int m_C;

    float m_P1;
    float m_Pa;
    float m_Pb;
    float m_Paa;
    float m_Pab;
    float m_Pbb;
    float m_Paaa;
    float m_Paab;
    float m_Pabb;
    float m_Pbbb;

    float m_Fa;
    float m_Fb;
    float m_Fc;
    float m_Faa;
    float m_Fbb;
    float m_Fcc;
    float m_Faaa;
    float m_Fbbb;
    float m_Fccc;
    float m_Faab;
    float m_Fbbc;
    float m_Fcca;

    float m_T0;
    float m_T1[3];
    float m_T2[3];
    float m_TP[3];
};

#endif // __HKPINERTIATENSORCOMPUTERINTERNAL_H__
