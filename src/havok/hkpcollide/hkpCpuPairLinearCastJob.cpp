/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpCpuPairLinearCastJob.h"

#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCollisionQueryJobQueueUtils.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpFixedBufferCdPointCollector.h"
#include "havok/hkpcollide/hkpShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkCpuPairLinearCastImplementation(
    hkpPairLinearCastJob const & job,
    hkpProcessCollisionInput const & input,
    hkpPairLinearCastCommand * commandArray,
    int numCommands)
{
    enum { MAX_RESULTS = 16 };
    hkpRootCdPoint outputBuffer[MAX_RESULTS];
    hkpRootCdPoint startPointResultsBuffer[MAX_RESULTS];

    hkpFixedBufferCdPointCollector collector(outputBuffer, MAX_RESULTS);
    hkpFixedBufferCdPointCollector startPointCollector(startPointResultsBuffer, MAX_RESULTS);

    hkpCollisionAgentConfig config;
    config.m_iterativeLinearCastEarlyOutDistance = job.m_iterativeLinearCastEarlyOutDistance;
    config.m_iterativeLinearCastMaxIterations = job.m_iterativeLinearCastMaxIterations;

    hkpLinearCastCollisionInput linearCastInput;
    linearCastInput.m_tolerance = job.m_tolerance;
    linearCastInput.m_dispatcher = input.m_dispatcher;
    linearCastInput.m_filter = input.m_filter;
    linearCastInput.m_config = &config;

    {
        hkpPairLinearCastCommand * currentCommand = commandArray;
        for (int i = 0; i < numCommands; ++i)
        {
            hkpShape const * shapeA = currentCommand->m_collidableA->getShape();
            hkpShape const * shapeB = currentCommand->m_collidableB->getShape();

            hkVector4 path;
            path.setSub4(currentCommand->m_to, currentCommand->m_from);
            linearCastInput.setPathAndTolerance(path, job.m_tolerance);
            linearCastInput.m_maxExtraPenetration = job.m_maxExtraPenetration;

            new (&collector) hkpFixedBufferCdPointCollector(outputBuffer, currentCommand->m_resultsCapacity);

            if (currentCommand->m_startPointResults)
            {
                new (&startPointCollector) hkpFixedBufferCdPointCollector(startPointResultsBuffer, currentCommand->m_startPointResultsCapacity);
            }

            hkpCollisionDispatcher::LinearCastFunc func = input.m_dispatcher->getLinearCastFunc(shapeA->getType(), shapeB->getType());
            func(
                *currentCommand->m_collidableA,
                *currentCommand->m_collidableB,
                linearCastInput,
                collector,
                currentCommand->m_startPointResults ? &startPointCollector : HK_NULL);

            currentCommand->m_numResultsOut = static_cast<unsigned short>(collector.getNumHits());
            currentCommand->m_numStartPointResultsOut = static_cast<unsigned short>(startPointCollector.getNumHits());

            if (currentCommand->m_numResultsOut > 0)
            {
                hkString::memCpy16NonEmpty(currentCommand->m_results, outputBuffer, currentCommand->m_numResultsOut * (sizeof(hkpRootCdPoint) / 16));
            }

            if (currentCommand->m_startPointResults && currentCommand->m_numStartPointResultsOut > 0)
            {
                hkString::memCpy16NonEmpty(currentCommand->m_startPointResults, startPointResultsBuffer, currentCommand->m_numStartPointResultsOut * (sizeof(hkpRootCdPoint) / 16));
            }

            ++currentCommand;
        }
    }
}

hkJobQueue::JobStatus hkCpuPairLinearCastJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & jobInOut)
{
    HK_MONITOR_TIMER("TtCollQueryPairLinearCast");

    hkpPairLinearCastJob & pairLinearCastJob = reinterpret_cast<hkpPairLinearCastJob &>(jobInOut);
    hkCpuPairLinearCastImplementation(
        pairLinearCastJob,
        *pairLinearCastJob.m_collisionInput,
        const_cast<hkpPairLinearCastCommand *>(pairLinearCastJob.m_commandArray),
        pairLinearCastJob.m_numCommands);

    HK_MONITOR_TIMER("Et");

    return jobQueue.finishJobAndGetNextJob(&jobInOut, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

/* ---------- private code */
