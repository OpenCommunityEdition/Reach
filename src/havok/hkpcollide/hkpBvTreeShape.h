#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkpcollide/hkpShape.h"

class hkpBvTreeShape : public hkpShape
{
public:
    enum BvTreeType
    {
        BVTREE_MOPP,
        BVTREE_TRISAMPLED_HEIGHTFIELD,
        BVTREE_USER,
        BVTREE_MAX
    };

    hkEnum<BvTreeType, unsigned char> m_bvTreeType;
};
