/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkJobQueue.h"
#include "havok/hkbase/hkBaseSystem.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkString.h"

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Thread\\JobQueue\\hkJobQueue.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkJobQueueHwSetup::hkJobQueueHwSetup()
{
    m_cellRules = PPU_CANNOT_TAKE_SPU_TASKS;
    hkHardwareInfo info;
    hkGetHardwareInfo(info);
    m_numCpuThreads = info.m_numThreads;
}

hkJobQueue::JobPopFuncResult defaultPopDispatchFunc(
    hkJobQueue & queue,
    hkJobQueue::DynamicData * data,
    hkJobQueue::JobQueueEntry & jobIn,
    hkJobQueue::JobQueueEntry & jobOut)
{
    return queue.m_jobFuncs[jobIn.m_jobType].m_popJobFunc(queue, data, jobIn, jobOut);
}

hkJobQueue::JobCreationStatus defaultFinishDispatchFunc(
    hkJobQueue & queue,
    hkJobQueue::DynamicData * data,
    hkJobQueue::JobQueueEntry const & jobIn,
    hkJobQueue::JobQueueEntryInput & newJobCreatedOut)
{
    return queue.m_jobFuncs[jobIn.m_jobType].m_finishJobFunc(queue, data, jobIn, newJobCreatedOut);
}

hkJobQueue::JobPopFuncResult hkDefaultPopJobFunc(
    hkJobQueue & queue,
    hkJobQueue::DynamicData * data,
    hkJobQueue::JobQueueEntry & jobIn,
    hkJobQueue::JobQueueEntry & jobOut)
{
#line 80
    HK_ASSERT2(0x9762fe35, 0, "Unregistered pop job function for job type " << jobIn.m_jobType);
    return hkJobQueue::POP_QUEUE_ENTRY;
}

hkJobQueue::JobCreationStatus hkDefaultFinishJobFunc(
    hkJobQueue & queue,
    hkJobQueue::DynamicData * data,
    hkJobQueue::JobQueueEntry const & jobIn,
    hkJobQueue::JobQueueEntryInput & newJobCreatedOut)
{
#line 89
    HK_ASSERT2(0x9762fe36, 0, "Unregistered finish job function for job type " << jobIn.m_jobType);
    return hkJobQueue::NO_JOB_CREATED;
}

hkJobQueue::hkJobQueue(hkJobQueueCinfo const & cinfo)
{
    hkThreadNumber = 0;

    m_data = new DynamicData();
    m_queryRulesAreUpdated = false;
    m_data->m_outOfMemory = false;

#line 106
    HK_ASSERT2(0x05342310, MAX_NUM_CPU_THREADS >= cinfo.m_jobQueueHwSetup.m_numCpuThreads, "Too many threads specified for platform");

    m_data->m_waitPolicy = WAIT_UNTIL_ALL_WORK_COMPLETE;

    m_hwSetup = cinfo.m_jobQueueHwSetup;
    m_numJobTypes = cinfo.m_maxNumJobTypes;
    m_numSpuElfs = 0;

    for (int i = 0; i < MAX_NUM_QUEUES; ++i)
    {
        Queue & queue = m_data->m_jobQueue[i];
        queue.setCapacity(128);
    }

    m_data->m_masterThreadFinishingFlags = 0;
    for (int i = 0; i < m_numJobTypes; ++i)
    {
        m_jobFuncs[i].m_numProcessJobFuncs = 0;
        m_jobFuncs[i].m_processJobFuncs = HK_NULL;
        m_jobFuncs[i].m_popJobFunc = hkDefaultPopJobFunc;
        m_jobFuncs[i].m_finishJobFunc = hkDefaultFinishJobFunc;
        m_data->m_numActiveJobs[i] = 0;
        m_data->m_masterThreadFinishingFlags |= (1 << i);
    }

    m_popJobFunc = defaultPopDispatchFunc;
    m_finishJobFunc = defaultFinishDispatchFunc;
    m_numQueueSemaphores = 0;

    updateJobQueryRules();
}

hkJobQueue::~hkJobQueue()
{
    delete m_data;

    if (m_queryRulesAreUpdated)
    {
        for (int i = 0; i < m_numQueueSemaphores; ++i)
        {
            delete m_queueSemaphores[i];
        }
    }
}

void hkJobQueue::registerJobWithCpuThread(hkJobType jobType, hkJobSubType subType, int threadId)
{
    CustomJobTypeSetup & setup = m_customJobSetup.expandOne();
    setup.m_jobType = jobType;
    setup.m_jobSubType = subType;
    setup.m_threadId = threadId;

    updateJobQueryRules();
}

void hkJobQueue::updateJobQueryRules()
{
    int numCpuCacheQueues = (m_hwSetup.m_threadIdsSharingCaches.getSize() == 0) ? 1 : m_hwSetup.m_threadIdsSharingCaches.getSize();
    m_numCustomJobs = m_customJobSetup.getSize();

    m_cpuCacheQueuesBegin = 0;
    m_cpuCustomQueuesBegin = m_cpuCacheQueuesBegin + numCpuCacheQueues;
    m_cpuTypesQueuesBegin = m_cpuCustomQueuesBegin + m_customJobSetup.getSize();
    m_numJobQueues = m_cpuTypesQueuesBegin + m_numJobTypes;

    m_cpuSemaphoreBegin = m_cpuCacheQueuesBegin;
    m_directMapSemaphoreEnd = m_cpuTypesQueuesBegin;

    if (m_hwSetup.m_threadIdsSharingCaches.getSize() == 0)
    {
        for (int i = 0; i < m_hwSetup.m_numCpuThreads; ++i)
        {
            m_cpuThreadIndexToSemaphoreIndex[i] = static_cast<hkInt8>(m_cpuCacheQueuesBegin);
        }
    }

    for (int i = 0; i < numCpuCacheQueues; ++i)
    {
        hkInt8 * nextQueue = m_nextQueueToGet[i + m_cpuCacheQueuesBegin];
        *nextQueue++ = static_cast<hkInt8>(i + m_cpuCacheQueuesBegin);

        for (int j = 0; j < m_numJobTypes; ++j)
        {
            *nextQueue++ = static_cast<hkInt8>(j + m_cpuTypesQueuesBegin);
        }

        if (m_hwSetup.m_cellRules == hkJobQueueHwSetup::PPU_CAN_TAKE_SPU_TASKS)
        {
            for (int j = 0; j < m_numJobTypes; ++j)
            {
                *nextQueue++ = static_cast<hkInt8>(j);
            }
        }

        for (int j = 0; j < m_numCustomJobs; ++j)
        {
            *nextQueue++ = static_cast<hkInt8>(j + m_cpuCustomQueuesBegin);
        }

        *nextQueue++ = -1;
    }

    for (int i = 0; i < m_numCustomJobs; ++i)
    {
        m_customJobs[i].m_jobType = m_customJobSetup[i].m_jobType;
        m_customJobs[i].m_jobSubType = m_customJobSetup[i].m_jobSubType;
        m_customJobs[i].m_queueId = static_cast<hkUint8>(i + m_cpuCustomQueuesBegin);

#line 319
        HK_ASSERT2(0x27836482, m_customJobSetup[i].m_threadId <= m_hwSetup.m_numCpuThreads, "You cannot register a job with a thread with an id greater than the job queue is set up to handle.");
#line 320
        HK_ASSERT2(0x27836434, m_cpuThreadIndexToSemaphoreIndex[ m_customJobSetup[i].m_threadId ] < m_cpuCustomQueuesBegin, "Multiple custom jobs per thread not currently supported");

        int oldSemaphoreIndex = m_cpuThreadIndexToSemaphoreIndex[m_customJobSetup[i].m_threadId];
        m_cpuThreadIndexToSemaphoreIndex[m_customJobSetup[i].m_threadId] = m_customJobs[i].m_queueId;

        hkInt8 * nextQueuePtr = m_nextQueueToGet[i + m_cpuCustomQueuesBegin];
        *nextQueuePtr++ = static_cast<hkInt8>(i + m_cpuCustomQueuesBegin);

        for (int j = 0; m_nextQueueToGet[oldSemaphoreIndex][j] != static_cast<hkInt8>(-1); ++j)
        {
            if (m_nextQueueToGet[oldSemaphoreIndex][j] != m_customJobs[i].m_queueId)
            {
                *nextQueuePtr++ = m_nextQueueToGet[oldSemaphoreIndex][j];
            }
        }

        *nextQueuePtr++ = -1;
    }

    int numSems = m_cpuTypesQueuesBegin;
    m_masterThreadQueue = m_cpuThreadIndexToSemaphoreIndex[0];
    bool masterSharesSemaphore = false;
    for (int i = 1; i < m_hwSetup.m_numCpuThreads; ++i)
    {
        if (m_cpuThreadIndexToSemaphoreIndex[i] == m_cpuThreadIndexToSemaphoreIndex[0])
        {
            masterSharesSemaphore = true;
            break;
        }
    }
    if (masterSharesSemaphore)
    {
        m_cpuThreadIndexToSemaphoreIndex[0] = static_cast<hkInt8>(numSems);
        ++numSems;
    }

    if (m_queryRulesAreUpdated)
    {
        for (int i = 0; i < m_numQueueSemaphores; ++i)
        {
            delete m_queueSemaphores[i];
        }
    }

    m_numQueueSemaphores = numSems;

#line 370
    HK_ASSERT2(0x44443331, m_numQueueSemaphores < MAX_NUM_THREAD_TYPES, "Max num thread types exceeded");

    for (int i = 0; i < m_numQueueSemaphores; ++i)
    {
        m_data->m_numThreadsWaiting[i] = 0;
        m_queueSemaphores[i] = new hkSemaphoreBusyWait(0, 1000);
    }

    m_queryRulesAreUpdated = true;
}

void hkJobQueue::setQueueCapacityForJobType(hkJobType type, int queueCapacity)
{
    __declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
    DynamicData * data = lockQueue(dynamicDataStorage);

    data->m_jobQueue[type + m_cpuTypesQueuesBegin].setCapacity(queueCapacity);

    for (int i = 0; i < m_numCustomJobs; ++i)
    {
        data->m_jobQueue[m_customJobs[i].m_queueId].setCapacity(queueCapacity);
    }

    unlockQueue(data);
}

void hkJobQueue::setQueueCapacityForCpuCache(int queueCapacity)
{
}

hkJobQueue::JobStatus hkJobQueue::processAllJobs()
{
    JobQueueEntry job;
    JobStatus status = getNextJob(job, WAIT_FOR_NEXT_JOB);

    while (status == GOT_NEXT_JOB)
    {
        hkJob & typedJob = job;

#line 428
        HK_ASSERT2(0xafe1a255, typedJob.m_jobType < m_numJobTypes, "Invalid job type. Type exceeds allowed m_numJobTypes.");
#line 429
        HK_ASSERT2(0xafe1a256, typedJob.m_jobSubType < m_jobFuncs[typedJob.m_jobType].m_numProcessJobFuncs, "Invalid job type. No function registered");

        switch (typedJob.m_jobType)
        {
        case HK_JOB_TYPE_DYNAMICS:
            HK_MONITOR_TIMER("TtPhysics");
            break;
        case HK_JOB_TYPE_COLLIDE:
            HK_MONITOR_TIMER("TtPhysics");
            break;
        case HK_JOB_TYPE_COLLISION_QUERY:
            HK_MONITOR_TIMER("TtCollision Query");
            break;
        case HK_JOB_TYPE_RAYCAST_QUERY:
            HK_MONITOR_TIMER("TtRayCast Query");
            break;
        case HK_JOB_TYPE_ANIMATION:
            HK_MONITOR_TIMER("TtAnimation");
            break;
        case HK_JOB_TYPE_BEHAVIOR:
            HK_MONITOR_TIMER("TtBehavior");
            break;
        case HK_JOB_TYPE_CLOTH:
            HK_MONITOR_TIMER("TtCloth");
            break;
        case HK_JOB_TYPE_PATHFINDING:
            HK_MONITOR_TIMER("TtPathfinding");
            break;
        case HK_JOB_TYPE_CHARACTER_PROXY:
            HK_MONITOR_TIMER("TtCharacter Proxy");
            break;
        case HK_JOB_TYPE_USER_0:
            HK_MONITOR_TIMER("TtUserJob");
            break;
        default:
            HK_MONITOR_TIMER("TtUnknownJobs");
            break;
        }

        status = m_jobFuncs[typedJob.m_jobType].m_processJobFuncs[typedJob.m_jobSubType](*this, job);

        HK_MONITOR_TIMER("Et");
    }

    return status;
}

hkJobQueue::QueueIndex hkJobQueue::getQueueIndexForJob(hkJob const & job)
{
    for (int i = 0; i < m_numCustomJobs; ++i)
    {
        if (job.m_jobType == m_customJobs[i].m_jobType && job.m_jobSubType == m_customJobs[i].m_jobSubType)
        {
            return m_customJobs[i].m_queueId;
        }
    }

    return m_cpuTypesQueuesBegin + job.m_jobType;
}

hkJobQueue::DynamicData * hkJobQueue::lockQueue(char * dynamicDataStorage)
{
#line 569
    HK_ASSERT(0xff00ff00, (hkUlong(dynamicDataStorage) & 0xf) == 0);
    m_criticalSection.enter();
    return m_data;
}

void hkJobQueue::unlockQueue(DynamicData * dynamicDataStorage)
{
#line 590
    HK_ASSERT(0xff00ff00, (hkUlong(dynamicDataStorage) & 0xf) == 0);
    m_criticalSection.leave();
}

hkJobQueue::JobStatus hkJobQueue::getNextJob(JobQueueEntry & job, WaitStatus waitStatus)
{
    return finishJobAndGetNextJob(HK_NULL, job, waitStatus);
}

void hkJobQueue::releaseOneWaitingThread(DynamicData * data)
{
    int i;
    bool jobsAvailable = false;
    int semaphoreIndex;

    for (i = m_cpuSemaphoreBegin; i < m_directMapSemaphoreEnd; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            if (data->m_numThreadsWaiting[i] != 0)
            {
                semaphoreIndex = i;
                goto releaseSemaphore;
            }
        }
    }

    for (; i < m_numJobQueues; ++i)
    {
        if (!data->m_jobQueue[i].isEmpty())
        {
            jobsAvailable = true;
            break;
        }
    }

    if (jobsAvailable)
    {
        for (semaphoreIndex = m_cpuSemaphoreBegin; semaphoreIndex < m_numQueueSemaphores; ++semaphoreIndex)
        {
            if (data->m_numThreadsWaiting[semaphoreIndex] != 0)
            {
                goto releaseSemaphore;
            }
        }
    }
    return;

releaseSemaphore:
    data->m_numThreadsWaiting[semaphoreIndex]--;
    hkSemaphoreBusyWait::release(m_queueSemaphores[semaphoreIndex], 1);
}

void hkJobQueue::checkQueueAndReleaseOneWaitingThread(QueueIndex queueIndex, DynamicData * data)
{
    Queue * queue = &data->m_jobQueue[queueIndex];
#line 689
    HK_ASSERT(0xf0323454, !queue->isEmpty());

    if (queueIndex < m_numQueueSemaphores && data->m_numThreadsWaiting[queueIndex] > 0)
    {
        data->m_numThreadsWaiting[queueIndex]--;
        hkSemaphoreBusyWait::release(m_queueSemaphores[queueIndex], 1);
    }
    else
    {
        releaseOneWaitingThread(data);
    }
}

void hkJobQueue::addJobQueueLocked(DynamicData * data, JobQueueEntry const & job, JobPriority priority)
{
    QueueIndex queueIndex = getQueueIndexForJob(job);
#line 708
    HK_ASSERT(0xf032e454, queueIndex >= 0 && queueIndex < MAX_NUM_QUEUES);

    Queue * queue = &data->m_jobQueue[queueIndex];
    if (priority == JOB_PRIORITY_HIGH)
    {
        queue->enqueueInFront(job);
    }
    else
    {
        queue->enqueue(job);
    }

    checkQueueAndReleaseOneWaitingThread(queueIndex, data);
}

void hkJobQueue::addJob(JobQueueEntry & job, JobPriority priority)
{
#line 727
    HK_ASSERT2(0x67556565, HK_THREAD_LOCAL_GET(hkThreadNumber) < m_hwSetup.m_numCpuThreads, "More thread using job queue than Job queue was initialized to handle");

    __declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
    DynamicData * data = lockQueue(dynamicDataStorage);

    addJobQueueLocked(data, job, priority);

    unlockQueue(data);
}

void hkJobQueue::addJob(hkJob & job, JobPriority priority)
{
    JobQueueEntry entry;
    hkString::memCpy(&entry, &job, job.m_size);
    addJob(entry, priority);
}

void hkJobQueue::addJobBatch(hkArrayBase<hkJob *> const & jobs, JobPriority priority)
{
#line 750
    HK_ASSERT2(0x67556565, HK_THREAD_LOCAL_GET(hkThreadNumber) < m_hwSetup.m_numCpuThreads, "More thread using job queue than Job queue was initialized to handle");

    hkTimeFunctionHelper timer;
    HK_MONITOR_TIMER("TtAddJobBatch");

    __declspec(align(16)) char storage[sizeof(DynamicData)];
    DynamicData * data = lockQueue(storage);

    for (int i = 0; i < jobs.getSize(); ++i)
    {
        JobQueueEntry entry;
        hkString::memCpy(&entry, jobs[i], jobs[i]->m_size);

        QueueIndex queueIndex = getQueueIndexForJob(entry);
        if (priority == JOB_PRIORITY_HIGH)
        {
            data->m_jobQueue[queueIndex].enqueueInFront(entry);
        }
        else
        {
            data->m_jobQueue[queueIndex].enqueue(entry);
        }
        checkQueueAndReleaseOneWaitingThread(queueIndex, data);
    }

    unlockQueue(data);
}

void hkJobQueue::setWaitPolicy(WaitPolicy waitPolicy)
{
#line 783
    HK_ASSERT2(0x5454dd52, HK_THREAD_LOCAL_GET(hkThreadNumber) == 0, "Only the master thread may call this function");

    __declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
    DynamicData * data = lockQueue(dynamicDataStorage);
    m_data->m_waitPolicy = waitPolicy;
    if (waitPolicy == WAIT_UNTIL_ALL_WORK_COMPLETE)
    {
        releaseWaitingThreads(data);
    }
    unlockQueue(data);
}

hkJobQueue::WaitPolicy hkJobQueue::getWaitPolicy()
{
#line 797
    HK_ASSERT2(0x5454dd52, HK_THREAD_LOCAL_GET(hkThreadNumber) == 0, "Only the master thread may call this function");
    return m_data->m_waitPolicy;
}

int hkJobQueue::getMasterThreadFinishingFlags()
{
#line 803
    HK_ASSERT2(0x5454dd52, HK_THREAD_LOCAL_GET(hkThreadNumber) == 0, "Only the master thread may call this function");
    return m_data->m_masterThreadFinishingFlags;
}

void hkJobQueue::setMasterThreadFinishingFlags(int flags)
{
#line 809
    HK_ASSERT2(0x5454dd52, HK_THREAD_LOCAL_GET(hkThreadNumber) == 0, "Only the master thread may call this function");

    __declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
    DynamicData * data = lockQueue(dynamicDataStorage);
    m_data->m_masterThreadFinishingFlags = flags;
    if (data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]] > 0)
    {
        data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]]--;
        hkSemaphoreBusyWait::release(m_queueSemaphores[m_cpuThreadIndexToSemaphoreIndex[0]], 1);
    }
    unlockQueue(data);
}

void hkJobQueue::finishJob(JobQueueEntry const * oldJob, FinishJobFlag flag)
{
#line 1020
    HK_ASSERT2(0x67556565, HK_THREAD_LOCAL_GET(hkThreadNumber) < m_hwSetup.m_numCpuThreads, "More thread using job queue than Job queue was initialized to handle");

    hkTimeFunctionHelper timeBlock;
    HK_MONITOR_TIMER("TtfinishJob");

#line 1031
    HK_ASSERT(0x975efae9, oldJob != HK_NULL);

    __declspec(align(16)) char storage[sizeof(DynamicData)];
    DynamicData * queueData = lockQueue(storage);

    hkBool newJobCreated(false);
    JobQueueEntryInput newJobCreatedOut;
    QueueIndex queueIndex = -1;

    if (m_finishJobFunc(*this, queueData, *oldJob, newJobCreatedOut) == JOB_CREATED)
    {
        queueIndex = getQueueIndexForJob(newJobCreatedOut.m_job);
        if (newJobCreatedOut.m_overridePriority == JOB_PRIORITY_HIGH)
        {
            queueData->m_jobQueue[queueIndex].enqueueInFront(newJobCreatedOut.m_job);
        }
        else
        {
            queueData->m_jobQueue[queueIndex].enqueue(newJobCreatedOut.m_job);
        }
        checkQueueAndReleaseOneWaitingThread(queueIndex, queueData);
    }

    if (flag == FINISH_FLAG_NORMAL)
    {
        --queueData->m_numActiveJobs[oldJob->m_jobType];
    }

    unlockQueue(queueData);
}

hkJobQueue::JobStatus hkJobQueue::finishJobAndGetNextJob(JobQueueEntry const * oldJob, JobQueueEntry & jobOut, WaitStatus waitStatus)
{
#line 1096
    HK_ASSERT2(0x67556565, HK_THREAD_LOCAL_GET(hkThreadNumber) < m_hwSetup.m_numCpuThreads, "More thread using job queue than Job queue was initialized to handle");

    hkTimeFunctionHelper timer;
    HK_MONITOR_TIMER("TtGetNextJob");

    while (1)
    {
        __declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
        DynamicData * queueData = lockQueue(dynamicDataStorage);

        QueueIndex queueIndexOfNewJob = -1;
        JobQueueEntryInput newJobCreatedOut;
        if (oldJob)
        {
            if (m_finishJobFunc(*this, queueData, *oldJob, newJobCreatedOut) == JOB_CREATED)
            {
                queueIndexOfNewJob = getQueueIndexForJob(newJobCreatedOut.m_job);
                Queue * queue = &queueData->m_jobQueue[queueIndexOfNewJob];
                if (newJobCreatedOut.m_overridePriority == JOB_PRIORITY_HIGH)
                {
                    queue->enqueueInFront(newJobCreatedOut.m_job);
                }
                else
                {
                    queue->enqueue(newJobCreatedOut.m_job);
                }
            }
            --queueData->m_numActiveJobs[oldJob->m_jobType];
            oldJob = HK_NULL;
        }

        JobStatus status = findJobInternal(queueIndexOfNewJob, queueData, waitStatus, jobOut);
        if (status != JOB_INVALID)
        {
            return status;
        }
    }
}

void hkJobQueue::registerJobHandler(hkJobType jobId, hkJobHandlerFuncs jobHandlerFuncs)
{
#line 1146
    HK_ASSERT2(0xaf3526ea, jobId < int(m_numJobTypes), "You can only register a maximum of m_numJobTypes.");
    m_jobFuncs[jobId] = jobHandlerFuncs;
}

hkJobQueue::JobStatus hkJobQueue::finishAddAndGetNextJob(hkJobType oldJobType, JobPriority priority, JobQueueEntry & jobInOut, WaitStatus waitStatus)
{
#line 1155
    HK_ASSERT2(0x67556565, HK_THREAD_LOCAL_GET(hkThreadNumber) < m_hwSetup.m_numCpuThreads, "More thread using job queue than Job queue was initialized to handle");

    hkTimeFunctionHelper timer;
    HK_MONITOR_TIMER("TtGetNextJob");

    bool needToAddJob = true;
    while (1)
    {
        __declspec(align(16)) char dynamicDataStorage[sizeof(DynamicData)];
        DynamicData * data = lockQueue(dynamicDataStorage);

        QueueIndex queueIndexOfNewJob = -1;
        if (needToAddJob)
        {
            --data->m_numActiveJobs[oldJobType];

            queueIndexOfNewJob = getQueueIndexForJob(jobInOut);
            Queue * queue = &data->m_jobQueue[queueIndexOfNewJob];
            if (priority == JOB_PRIORITY_HIGH)
            {
                queue->enqueueInFront(jobInOut);
            }
            else
            {
                queue->enqueue(jobInOut);
            }
            needToAddJob = false;
        }

        JobStatus status = findJobInternal(queueIndexOfNewJob, data, waitStatus, jobInOut);
        if (status != JOB_INVALID)
        {
            return status;
        }
    }
}

void hkJobQueue::releaseWaitingThreads(DynamicData * data)
{
    for (int i = 0; i < m_numQueueSemaphores; ++i)
    {
        int numWaiting = data->m_numThreadsWaiting[i];
        data->m_numThreadsWaiting[i] = 0;
        for (; numWaiting > 0; --numWaiting)
        {
            hkSemaphoreBusyWait * sem = m_queueSemaphores[i];
            hkSemaphoreBusyWait::release(sem, 1);
        }
    }
}

inline hkJobQueue::JobStatus hkJobQueue::findJobInternal(QueueIndex queueIndexOfNewJob, DynamicData * data, WaitStatus waitStatus, JobQueueEntry & jobOut)
{
    QueueIndex queueIndex = findNextJob(jobOut, data);
    if (queueIndexOfNewJob != -1 && queueIndexOfNewJob != queueIndex)
    {
        checkQueueAndReleaseOneWaitingThread(queueIndexOfNewJob, data);
    }

    if (queueIndex >= 0)
    {
        unlockQueue(data);
        return GOT_NEXT_JOB;
    }

    bool masterThreadShouldFinish = false;
    bool allWorkCompleted = false;
    int numJobs = 0;
    for (int i = m_cpuSemaphoreBegin; i < m_directMapSemaphoreEnd; ++i)
    {
        numJobs += data->m_jobQueue[i].getSize();
    }

    if (numJobs == 0)
    {
        int activeJobsMask = 0;
        for (int i = 0; i < m_numJobTypes; ++i)
        {
            int hasJobs = (data->m_numActiveJobs[i] > 0 || !data->m_jobQueue[m_cpuTypesQueuesBegin + i].isEmpty()) ? 1 : 0;
            activeJobsMask |= hasJobs << i;
        }
        masterThreadShouldFinish = (activeJobsMask & data->m_masterThreadFinishingFlags) == 0;
        allWorkCompleted = (activeJobsMask == 0);
    }

    if (masterThreadShouldFinish)
    {
        if (hkThreadNumber == 0)
        {
            if (allWorkCompleted)
            {
                releaseWaitingThreads(data);
            }
            unlockQueue(data);
            return ALL_JOBS_FINISHED;
        }
        else if (data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]] > 0)
        {
            data->m_numThreadsWaiting[m_cpuThreadIndexToSemaphoreIndex[0]]--;
            hkSemaphoreBusyWait::release(m_queueSemaphores[m_cpuThreadIndexToSemaphoreIndex[0]], 1);
        }
    }

    if (allWorkCompleted && data->m_waitPolicy != WAIT_INDEFINITELY)
    {
        releaseWaitingThreads(data);
        unlockQueue(data);
        return ALL_JOBS_FINISHED;
    }

    if (waitStatus == DO_NOT_WAIT_FOR_NEXT_JOB)
    {
        unlockQueue(data);
        return NO_JOBS_AVAILABLE;
    }

    {
        int semIndex = getSemaphoreIndex(hkThreadNumber);
        data->m_numThreadsWaiting[semIndex]++;

        unlockQueue(data);

        HK_MONITOR_TIMER("TtNoJobAvailable");
        hkSemaphoreBusyWait::acquire(m_queueSemaphores[semIndex]);
        HK_MONITOR_TIMER("Et");

        return JOB_INVALID;
    }
}

hkJobQueue::QueueIndex hkJobQueue::findNextJob(JobQueueEntry & jobOut, DynamicData * data)
{
    int threadQueueIndex = (hkThreadNumber == 0) ? m_masterThreadQueue : getSemaphoreIndex(hkThreadNumber);
    hkInt8 * nextQueueList = m_nextQueueToGet[threadQueueIndex];
    QueueIndex queueIndex;
    Queue * queue;

    while ((queueIndex = *nextQueueList) >= 0)
    {
        queue = &data->m_jobQueue[queueIndex];
        ++nextQueueList;
        if (!queue->isEmpty())
        {
            goto foundJob;
        }
    }
    return -1;

foundJob:
    JobQueueEntry jobEntry;
    queue->dequeue(jobEntry);

    if (m_popJobFunc(*this, data, jobEntry, jobOut) == DO_NOT_POP_QUEUE_ENTRY)
    {
        queue->enqueueInFront(jobEntry);
        checkQueueAndReleaseOneWaitingThread(queueIndex, data);
    }

    ++data->m_numActiveJobs[jobEntry.m_jobType];
    return queueIndex;
}

int hkJobQueue::getSemaphoreIndex(int threadNumber)
{
    return m_cpuThreadIndexToSemaphoreIndex[threadNumber];
}

#pragma pop_macro("__FILE_HAVOK__")

/* ---------- private code */
