#pragma once
#ifndef __HKDISPLAYSPHERE_H__
#define __HKDISPLAYSPHERE_H__

/* ---------- headers */

#include "havok/hkvisualize/hkDisplayGeometry.h"
#include "havok/hkbase/hkSphereClass.h"

/* ---------- constants */

/* ---------- definitions */

class hkDisplaySphere : public hkDisplayGeometry
{
public:
    hkDisplaySphere(hkSphere const & sphere, int thetaRes, int phiRes);
    void getSphere(hkSphere & sphere) { sphere = m_sphere; }
    int getXRes() { return m_thetaRes; }
    int getYRes() { return m_phiRes; }
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);

protected:
    hkSphere m_sphere;
    int m_thetaRes;
    int m_phiRes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYSPHERE_H__

