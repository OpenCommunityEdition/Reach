#pragma once
#ifndef __HKPKDTREEWORLDLINEARCASTER_H__
#define __HKPKDTREEWORLDLINEARCASTER_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpCdPointCollector.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkinternal/hkKdTreeAabbCastUtils.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

class hkpCollidable;
class hkpCollidableCollidableFilter;

struct hkpLinearCastInput
{
    hkpLinearCastInput();
    hkVector4 m_to;
    float m_maxExtraPenetration;
    float m_startPointTolerance;
};

class hkpKdTreeWorldLinearCaster : public hkKdTreeCastCollector
{
public:
    virtual ~hkpKdTreeWorldLinearCaster() {}
    void linearCast(hkKdTree const * tree, hkpCollidable const * collidable, hkpLinearCastInput const & input,
        hkpCollidableCollidableFilter const * filter, hkpCollisionInput const & collisionInput, hkpCollisionAgentConfig * config,
        hkpCdPointCollector & castCollector, hkpCdPointCollector * startCollector);

protected:
    virtual hkBool addMidPhaseHit(unsigned long primitiveId);
    virtual hkBool hasHit();
    virtual float getHitFraction();

    hkpLinearCastInput const * m_input;
    hkpCollidableCollidableFilter const * m_filter;
    hkpCdPointCollector * m_castCollector;
    hkpCdPointCollector * m_startCollector;
    hkpCollidable const * m_collidable;
    hkEnum<hkpShapeType, int> m_shapeType;
    hkpLinearCastCollisionInput m_castInput;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPKDTREEWORLDLINEARCASTER_H__

