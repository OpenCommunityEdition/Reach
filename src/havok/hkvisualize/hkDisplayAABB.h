#pragma once
#ifndef __HKDISPLAYAABB_H__
#define __HKDISPLAYAABB_H__

/* ---------- headers */

#include "havok\hkvisualize\hkDisplayGeometry.h"

/* ---------- constants */

/* ---------- definitions */

class hkDisplayAABB : public hkDisplayGeometry
{
public:
    hkDisplayAABB(hkVector4 const & minExtent, hkVector4 const & maxExtent);
    hkDisplayAABB();
    void setExtents(hkVector4 const & minExtent, hkVector4 const & maxExtent);
    virtual void buildGeometry();
    hkVector4 const & getMinExtent();
    hkVector4 const & getMaxExtent();
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);

protected:
    hkVector4 m_minExtent;
    hkVector4 m_maxExtent;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYAABB_H__

