#pragma once
#ifndef __HKPCOLLIDABLE_H__
#define __HKPCOLLIDABLE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpCdBodyClass.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"

class hkAabbUint32;

class hkpCollidable : public hkpCdBody
{
public:
    struct BoundingVolumeData
    {
        explicit BoundingVolumeData(hkFinishLoadedObjectFlag flag)
        {
            if (flag.m_finishing)
            {
                if (m_numChildShapeAabbs || m_capacityChildShapeAabbs || m_childShapeAabbs || m_childShapeKeys)
                {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/Collidable/hkpCollidable.inl"
#line 52
                    HK_WARN_ONCE(0xad836432, "Cached aabb's were saved in a packfile!?");
#pragma pop_macro("__FILE_HAVOK__")
                }
                m_numChildShapeAabbs = 0;
                m_capacityChildShapeAabbs = 0;
                m_childShapeAabbs = HK_NULL;
                m_childShapeKeys = HK_NULL;
                invalidate();
            }
        }

        void invalidate()
        {
            m_min[0] = 1;
            m_max[0] = 0;
        }

        unsigned int m_min[3];
        unsigned char m_expansionMin[3];
        unsigned char m_expansionShift;
        unsigned int m_max[3];
        unsigned char m_expansionMax[3];
        unsigned char m_padding;
        unsigned short m_numChildShapeAabbs;
        unsigned short m_capacityChildShapeAabbs;
        hkAabbUint32 * m_childShapeAabbs;
        unsigned int * m_childShapeKeys;
    };

    explicit hkpCollidable(hkFinishLoadedObjectFlag flag)
        : m_broadPhaseHandle(flag), m_boundingVolumeData(flag)
    {
        if (flag.m_finishing)
        {
            m_broadPhaseHandle.setOwner(this);
        }
    }

    ~hkpCollidable();

    unsigned int getCollisionFilterInfo() const;
    hkpShape const * getShape() const;
    hkpTypedBroadPhaseHandle const * getBroadPhaseHandle() const;
    void * getOwner() const;

    signed char m_ownerOffset;
    unsigned char m_forceCollideOntoPpu;
    unsigned short m_shapeSizeOnSpu;
    hkpTypedBroadPhaseHandle m_broadPhaseHandle;
    BoundingVolumeData m_boundingVolumeData;
    float m_allowedPenetrationDepth;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLIDABLE_H__

