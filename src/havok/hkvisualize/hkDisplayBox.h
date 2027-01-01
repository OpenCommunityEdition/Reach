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
    hkDisplayBox(hkVector4 const & halfExtents);
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);
    virtual void buildGeometry();

protected:
    hkVector4 m_halfExtents;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYBOX_H__

