/* ---------- headers */

#include "havok\hkpcollide\hkpAabbTreeCollidableRaycaster.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkpcollide/hkpShape.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Collector\\AabbTreeCollector\\hkpAabbTreeCollidableRaycaster.cpp"

hkpAabbTreeCollidableRaycaster::hkpAabbTreeCollidableRaycaster()
    : m_input(HK_NULL)
    , m_filter(HK_NULL)
    , m_rayShapeCollectionFilter(HK_NULL)
    , m_output(HK_NULL)
    , m_collector(HK_NULL)
    , m_earlyOutHitFraction(1.0f)
{
}

float hkpAabbTreeCollidableRaycaster::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf)
{
#line 32
    HK_ASSERT2(0x221bea50, m_output, "Output must be provided");
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_earlyOutHitFraction;
}

float hkpAabbTreeCollidableRaycaster::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf)
{
#line 40
    HK_ASSERT2(0x221bea50, m_output, "Output must be provided");
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_earlyOutHitFraction;
}

float hkpAabbTreeCollidableRaycaster::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf)
{
#line 48
    HK_ASSERT2(0x221bea50, m_output, "Output must be provided");
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_earlyOutHitFraction;
}

float hkpAabbTreeCollidableRaycaster::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf)
{
#line 56
    HK_ASSERT2(0x221bea50, m_output, "Output must be provided");
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_earlyOutHitFraction;
}

/* ---------- private code */

void hkpAabbTreeCollidableRaycaster::testCollidable(hkpCollidable const * collidable)
{
    hkpShape const * shape = collidable->getShape();
    if (shape && (!m_filter || m_filter->isCollisionEnabled(*m_input, *collidable)))
    {
        hkTransform const & transform = collidable->getTransform();
        hkpShapeRayCastInput shapeInput;
        shapeInput.m_from._setTransformedInversePos(transform, m_input->m_from);
        shapeInput.m_to._setTransformedInversePos(transform, m_input->m_to);
        shapeInput.m_filterInfo = m_input->m_filterInfo;
        shapeInput.m_rayShapeCollectionFilter = m_rayShapeCollectionFilter;

        if (m_collector)
        {
            shape->castRayWithCollector(shapeInput, *collidable, *m_collector);
            m_earlyOutHitFraction = static_cast<float const volatile &>(m_collector->m_earlyOutHitFraction);
        }
        else if (shape->castRay(shapeInput, *m_output))
        {
            m_output->m_rootCollidable = collidable;
            m_output->m_normal._setRotatedDir(transform.getRotation(), m_output->m_normal);
            m_earlyOutHitFraction = static_cast<float const volatile &>(m_output->m_hitFraction);
        }
    }
}
