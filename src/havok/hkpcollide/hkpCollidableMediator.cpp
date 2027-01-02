/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkIntVector.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollidableMediator.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpEntityAabbUtil.h"
#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkpdynamics/hkpWorld.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Util\\KdTree\\Mediator\\hkpCollidableMediator.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpCollidableMediator::hkpCollidableMediator(hkArray<hkpCollidable const *> & collidables, hkpWorld const * world)
    : m_collidables(&collidables)
{
    if (!world)
    {
        return;
    }
    for (int i = 0; i < m_collidables->getSize(); ++i)
    {
        if (!(*m_collidables)[i]->m_boundingVolumeData.isValid())
        {
            if ((*m_collidables)[i]->m_broadPhaseHandle.getType() == hkpWorldObject::BROAD_PHASE_ENTITY)
            {
                hkpEntity * entity = static_cast<hkpEntity *>((*m_collidables)[i]->getOwner());
                hkpEntityAabbUtil::entityBatchRecalcAabb(world->getCollisionInput(), &entity, 1);
            }
            else
            {
#line 42
                HK_ASSERT2(0xad908101, false, "Internal warning. This assert is safe to ignore. We should never need to recalc aabb in the hkpCollidableMediator.");
                hkpPhantom * phantom = static_cast<hkpPhantom *>((*m_collidables)[i]->getOwner());
#line 45
                HK_ASSERT2(0xad908102, phantom->getWorld(), "The hkpPhantom must be in a hkpWorld.");
                hkAabb aabb;
                phantom->calcAabb(aabb);
                phantom->setBoundingVolumeData(aabb);
            }
        }
    }
}

int hkpCollidableMediator::getNumPrimitives() const
{
    return m_collidables->getSize();
}

void hkpCollidableMediator::projectPrimitive(unsigned long primitiveId, hkKdTreeProjectedEntry & bounds)
{
    hkpCollidable const * collidable = reinterpret_cast<hkpCollidable const *>(primitiveId);
    hkAabbUint32 bvd;

    if (collidable->m_boundingVolumeData.isValid())
    {
        bvd = *reinterpret_cast<hkAabbUint32 const *>(&collidable->m_boundingVolumeData);
    }
    else
    {
        hkAabb aabb;
        hkpWorld * world = hkGetWorldObject(collidable)->getWorld();
        collidable->m_shape->getAabb(collidable->getTransform(), 0.0f, aabb);
        hkpProcessCollisionInput const * pInput = world->getCollisionInput();
        hkVector4Util::convertAabbToUint32(aabb, pInput->m_aabb32Info.m_bitOffsetLow, pInput->m_aabb32Info.m_bitOffsetHigh, pInput->m_aabb32Info.m_bitScale, bvd);
        hkVector4Util::compressExpandedAabbUint32(bvd, bvd);
    }

    hkIntVector const * aabbAsInt = reinterpret_cast<hkIntVector const *>(&bvd);
    hkIntVector aabbMin;
    hkIntVector maxInt;

    enum { SHIFT_BITS = 15 };
    if (SHIFT_BITS > 0)
    {
        aabbMin.setShiftRight32<15>(aabbAsInt[0]);
        maxInt.setShiftRight32<15>(aabbAsInt[1]);
    }
    else
    {
        aabbMin.setShiftLeft32<1>(aabbAsInt[0]);
        maxInt.setShiftLeft32<1>(aabbAsInt[1]);
    }

    hkIntVector vOne;
    vOne.splatImmediate16<1>();
    maxInt.setAddSaturateU16(maxInt, vOne);

    hkIntVector result;
    result.setPackModuloU32(aabbMin, maxInt);
    bounds = *reinterpret_cast<hkKdTreeProjectedEntry const *>(&result);

#line 134
    HK_ASSERT(0x6f703263, bounds.m_min[0] <= bounds.m_max[0]);
#line 135
    HK_ASSERT(0x6f703264, bounds.m_min[1] <= bounds.m_max[1]);
#line 136
    HK_ASSERT(0x6f703265, bounds.m_min[2] <= bounds.m_max[2]);
}

unsigned long hkpCollidableMediator::getPrimitiveId(int primitiveIdx) const
{
    return reinterpret_cast<unsigned long>((*m_collidables)[primitiveIdx]);
}
