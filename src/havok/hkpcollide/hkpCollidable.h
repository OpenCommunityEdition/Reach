#pragma once
#ifndef __HKPCOLLIDABLE_H__
#define __HKPCOLLIDABLE_H__

/* ---------- headers */
#include "havok/hkbase/hkMemoryRouter.h"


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
    enum hkpCollidableQualityType getQualityType() const;
    enum ForceCollideOntoPpuReasons
    {
        FORCE_PPU_USER_REQUEST = 1,
        FORCE_PPU_SHAPE_REQUEST = 2,
        FORCE_PPU_MODIFIER_REQUEST = 4
    };

    struct BoundingVolumeData
    {
        BoundingVolumeData();
        void allocate(int numChildren);
        void deallocate();
        bool isValid() const;

        bool hasAllocations() const
        {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/Collidable/hkpCollidable.inl"
#line 64
            HK_ASSERT2(0xad808121, ((m_childShapeAabbs != HK_NULL) == (m_childShapeKeys != HK_NULL)) && ((m_childShapeAabbs != HK_NULL) == (m_capacityChildShapeAabbs != 0)), "BoundingVolumeData sub-allocations incorrect");
#pragma pop_macro("__FILE_HAVOK__")
            return HK_NULL != m_childShapeAabbs;
        }

        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkpCollidable::BoundingVolumeData))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                    0x77bb90a1, "n == sizeof(hkpCollidable::BoundingVolumeData)",
                    "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/Collidable/hkpCollidable.h", 131))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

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

    hkpCollidable(hkpShape const * shape, class hkTransform const * transform, int type);
    hkpCollidable(hkpShape const * shape, class hkMotionState const * motion, int type);
    explicit hkpCollidable(hkFinishLoadedObjectFlag flag)
        : m_broadPhaseHandle(flag), m_boundingVolumeData(flag)
    {
        if (flag.m_finishing)
        {
            m_broadPhaseHandle.setOwner(this);
        }
    }

    float getAllowedPenetrationDepth() const;
    ~hkpCollidable();
    hkBool checkPerformance();
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpCollidable))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpCollidable)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/Collidable/hkpCollidable.h", 41))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkpCollidable));
        }
    }


    unsigned int getCollisionFilterInfo() const;
    hkpShape const * getShape() const;
    hkpTypedBroadPhaseHandle const * getBroadPhaseHandle() const;
    void setCollisionFilterInfo(unsigned int filterInfo);
    hkpTypedBroadPhaseHandle * getBroadPhaseHandle();
    void setShape(hkpShape const * shape);
    void setOwner(void * owner);
    void * getOwner() const;
    int getType() const;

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


inline hkpCollidable::hkpCollidable(hkpShape const * shape, hkTransform const * transform, int type)
    : hkpCdBody(shape, transform)
    , m_ownerOffset(0)
    , m_broadPhaseHandle(type)
    , m_allowedPenetrationDepth(-1.0f)
{
    m_broadPhaseHandle.setOwner(this);
    m_forceCollideOntoPpu = 0;
    m_shapeSizeOnSpu = 0;
    checkPerformance();
}

inline hkpCollidable::~hkpCollidable()
{
}

inline bool hkpCollidable::BoundingVolumeData::isValid() const
{
    return m_min[0] <= m_max[0];
}

#endif // __HKPCOLLIDABLE_H__

