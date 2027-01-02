#pragma once
#ifndef __HKDISPLAYBOX_H__
#define __HKDISPLAYBOX_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkDisplayGeometry.h"

class hkDisplayBox : public hkDisplayGeometry
{
public:
    hkDisplayBox();
    hkDisplayBox(hkVector4 const & halfExtents);
    hkVector4 const & getHalfExtents() { return m_halfExtents; }
    void setParameters(hkVector4 const & halfExtents, hkTransform const & transform);
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);
    virtual void buildGeometry();

protected:
    hkVector4 m_halfExtents;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYBOX_H__

