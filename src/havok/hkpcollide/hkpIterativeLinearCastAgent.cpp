#define HK_DISABLE_MATH_CONSTRUCTORS

/* ---------- headers */

#include "havok\hkpcollide\hkpIterativeLinearCastAgent.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpSimpleClosestContactCollector.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent\\Util\\LinearCast\\hkpIterativeLinearCastAgent.cpp"

void hkpIterativeLinearCastAgent::linearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB,
    hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpSimpleClosestContactCollector ptCollector;
    hkpCollisionInput queryInput = input;
    queryInput.m_tolerance = queryInput.m_tolerance + input.m_cachedPathLength;
    getClosestPoints(bodyA, bodyB, queryInput, ptCollector);
    if (!ptCollector.hasHit())
    {
        return;
    }

    hkpCdPoint workPoint(bodyA, bodyB);
    hkContactPoint const & firstCp = ptCollector.getHitContact();
    workPoint.m_contact.getPosition() = firstCp.getPosition();
    workPoint.m_contact.getSeparatingNormal() = firstCp.getSeparatingNormal();
    float sep = firstCp.getDistance();
    if (sep < input.m_tolerance && startCollector)
    {
        startCollector->addCdPoint(workPoint);
    }

    hkVector4 const & vecPath = input.m_path;
    float d = firstCp.getDistance();
    float projected = firstCp.getNormal().dot3(vecPath);
    float endDistance = d + projected;
    if (endDistance > 0.0f)
    {
        return;
    }
#line 67
    HK_ASSERT2(0x35e26c9c, input.m_maxExtraPenetration >= 0.f, "You have to set the  m_maxExtraPenetration to something bigger than 0");
    if (projected + input.m_maxExtraPenetration >= 0.0f)
    {
        return;
    }
    if (d <= input.m_config->m_iterativeLinearCastEarlyOutDistance)
    {
        if (d > 0.0f)
        {
            float fraction = d / (d - endDistance);
            if (fraction > collector.getEarlyOutDistance())
            {
                return;
            }
            workPoint.m_contact.setDistance(fraction);
        }
        else
        {
            workPoint.m_contact.setDistance(0.0f);
        }
        collector.addCdPoint(workPoint);
        return;
    }

    workPoint.m_contact.setDistance(d / (d - endDistance));
    {
        hkpSimpleClosestContactCollector checkPointCollector;
        hkMotionState motion(*bodyA.getMotionState());
        hkpCdBody movedBody(&bodyA, &motion);
        movedBody.setShape(bodyA.getShape(), -1);
        for (int stepIdx = input.m_config->m_iterativeLinearCastMaxIterations - 1; stepIdx >= 0; --stepIdx)
        {
            checkPointCollector.reset();
            hkVector4 iterPos;
            hkVector4 const & initialPosition = bodyA.getMotionState()->getTransform().getTranslation();
            iterPos.setAddMul4(initialPosition, vecPath, workPoint.m_contact.getDistance());
            motion.getTransform().setTranslation(iterPos);
            getClosestPoints(movedBody, bodyB, queryInput, checkPointCollector);
#line 132
            HK_ASSERT2(0x3ea49f9b, checkPointCollector.hasHit(), "The collision agent reports no hit when queried a second time (the second time is closer than the first time");
            {
                hkContactPoint const & nextContact = checkPointCollector.getHitContact();
                hkVector4 const & curNormal = nextContact.getNormal();
                float normProj = curNormal.dot3(vecPath);
                if (normProj >= 0.0f)
                {
                    return;
                }
                normProj = -normProj;
                float nextDist = nextContact.getDistance();
                float preDistance = normProj * workPoint.m_contact.getDistance();
#line 156
                HK_ASSERT2(0x730fe223, preDistance >= 0.0f, "Numerical accuracy problem in linearCast");
                if (nextDist + preDistance > normProj)
                {
                    return;
                }
                float curFraction = workPoint.m_contact.getDistance() + nextDist / normProj;
                if (curFraction > collector.getEarlyOutDistance())
                {
                    return;
                }
                workPoint.m_contact.setPosition(nextContact.getPosition());
                workPoint.m_contact.setSeparatingNormal(nextContact.getNormal(), curFraction);
                if (nextDist <= input.m_config->m_iterativeLinearCastEarlyOutDistance)
                {
                    break;
                }
            }
        }
    }
    collector.addCdPoint(workPoint);
}

void hkpIterativeLinearCastAgent::staticLinearCast(hkpCdBody const & bodyA, hkpCdBody const & bodyB,
    hkpLinearCastCollisionInput const & input, hkpCdPointCollector & collector, hkpCdPointCollector * startCollector)
{
    hkpSimpleClosestContactCollector ptCollector;
    hkpCollisionInput queryInput = input;
    queryInput.m_tolerance = queryInput.m_tolerance + input.m_cachedPathLength;
    hkpShapeType typeA = bodyA.getShape()->getType();
    hkpShapeType typeB = bodyB.getShape()->getType();
#line 199
    HK_ASSERT2(0xad904281, input.m_dispatcher->hasAlternateType(typeA, HK_SHAPE_CONVEX), "Iterative agent processes a non-conves (probably non-terminal) shape.");
    HK_ASSERT2(0xad904281, input.m_dispatcher->hasAlternateType(typeB, HK_SHAPE_CONVEX), "Iterative agent processes a non-conves (probably non-terminal) shape.");
    hkpCollisionDispatcher::GetClosestPointsFunc getClosestPointsFunc = input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB);
    getClosestPointsFunc(bodyA, bodyB, queryInput, ptCollector);
    if (!ptCollector.hasHit())
    {
        return;
    }

    hkpCdPoint workPoint(bodyA, bodyB);
    hkContactPoint const & firstCp = ptCollector.getHitContact();
    workPoint.m_contact.getSeparatingNormal() = firstCp.getSeparatingNormal();
    workPoint.m_contact.getPosition() = firstCp.getPosition();
    {
        float sep = firstCp.getDistance();
        if (sep < input.m_tolerance && startCollector)
        {
            startCollector->addCdPoint(workPoint);
        }
    }

    hkVector4 const & vecPath = input.m_path;
    float timeOfImpact = 0.0f;
    {
        float d = firstCp.getDistance();
        float projected = firstCp.getNormal().dot3(vecPath);
        float endDistance = d + projected;
        if (endDistance > 0.0f)
        {
            return;
        }
#line 253
        HK_ASSERT2(0x74a9aa26, input.m_maxExtraPenetration >= 0.f, "You have to set the  m_maxExtraPenetration to something bigger than 0");
        if (projected + input.m_maxExtraPenetration >= 0.0f)
        {
            return;
        }
        if (d <= input.m_config->m_iterativeLinearCastEarlyOutDistance)
        {
            if (d > 0.0f && d > collector.getEarlyOutDistance() * (d - endDistance))
            {
                return;
            }
            workPoint.m_contact.setDistance(0.0f);
            collector.addCdPoint(workPoint);
            return;
        }

        timeOfImpact = d / (d - endDistance);
    }
    {
        hkpSimpleClosestContactCollector checkPointCollector;
        hkMotionState motion(*bodyA.getMotionState());
        hkpCdBody movedBody(&bodyA, &motion);
        movedBody.setShape(bodyA.getShape(), -1);
        for (int stepIdx = input.m_config->m_iterativeLinearCastMaxIterations - 1; stepIdx >= 0; --stepIdx)
        {
            checkPointCollector.reset();
            hkVector4 iterPos;
            hkVector4 const & initialPosition = bodyA.getMotionState()->getTransform().getTranslation();
            iterPos.setAddMul4(initialPosition, vecPath, timeOfImpact);
            motion.getTransform().setTranslation(iterPos);
            getClosestPointsFunc(movedBody, bodyB, queryInput, checkPointCollector);
            if (!checkPointCollector.hasHit())
            {
                return;
            }
            hkContactPoint const & nextContact = checkPointCollector.getHitContact();
            hkVector4 const & curNormal = nextContact.getNormal();
            workPoint.m_contact.setPosition(nextContact.getPosition());
            workPoint.m_contact.setSeparatingNormal(nextContact.getNormal(), timeOfImpact);
            float normProj = curNormal.dot3(vecPath);
            if (normProj >= 0.0f)
            {
                return;
            }
            normProj = -normProj;
            float nextDist = nextContact.getDistance();
            float preDistance = normProj * workPoint.m_contact.getDistance();
#line 343
            HK_ASSERT2(0x573be33d, preDistance >= 0.0f, "Numerical accuracy problem in linearCast");
            if (nextDist + preDistance > normProj)
            {
                return;
            }
            if (nextDist <= input.m_config->m_iterativeLinearCastEarlyOutDistance)
            {
                break;
            }
            timeOfImpact += nextDist / normProj;
            if (timeOfImpact > collector.getEarlyOutDistance())
            {
                return;
            }
        }
    }
    collector.addCdPoint(workPoint);
}
