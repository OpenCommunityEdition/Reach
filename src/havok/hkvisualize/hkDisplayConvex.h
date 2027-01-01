#pragma once
#ifndef __HKDISPLAYCONVEX_H__
#define __HKDISPLAYCONVEX_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkDisplayGeometry.h"

class hkDisplayConvex : public hkDisplayGeometry
{
public:
    explicit hkDisplayConvex(hkGeometry * geometry);
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);
    virtual void buildGeometry();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYCONVEX_H__

