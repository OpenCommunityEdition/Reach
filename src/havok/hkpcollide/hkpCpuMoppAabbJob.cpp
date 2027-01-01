/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkMonitorStream.h"

#include "havok\hkpcollide\hkpCpuMoppAabbJob.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkJobQueue::JobStatus hkCpuMoppAabbQueryJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & entry)
{
    HK_MONITOR_TIMER("TtCollQueryMoppAabbQuery");
    const hkpMoppAabbJob & queryJob = reinterpret_cast<const hkpMoppAabbJob &>(entry);
    hkpMoppObbVirtualMachine obb;
    const int codeSize = sizeof(hkpMoppCode) + 16;
    __declspec(align(16)) char storage[codeSize];
    hkpMoppCode * codePtr = reinterpret_cast<hkpMoppCode *>((reinterpret_cast<unsigned int>(storage) + 15) & ~15u);
    codePtr->initialize(reinterpret_cast<const hkpMoppCode::CodeInfo &>(queryJob.m_codeInfo), queryJob.m_code, 512);
    for (int i = 0; i < queryJob.m_numCommands; ++i)
        hkCpuMoppAabbJobProcessCommand(obb, codePtr, queryJob.m_commandArray[i]);
    HK_MONITOR_TIMER("Et");
    return queue.finishJobAndGetNextJob(&entry, entry, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

void hkCpuMoppAabbJobProcessCommand(
    hkpMoppObbVirtualMachine & machine, hkpMoppCode * codePtr, const hkpMoppAabbCommand & command)
{
    hkArray<hkpMoppPrimitiveInfo> results(command.m_results, 0, 4096);
    machine.queryAabb(codePtr, command.m_aabb, &results);
    hkpMoppPrimitiveInfo end;
    end.m_primitiveId = 0xffffffff;
    results.pushBack(end);
}

/* ---------- private code */

/* ---------- reverse engineering */

// enum hkJobQueue::JobStatus hkCpuMoppAabbQueryJob(class hkJobQueue &, struct hkJobQueue::JobQueueEntry &);
// void hkCpuMoppAabbJobProcessCommand(class hkpMoppObbVirtualMachine &, class hkpMoppCode *, struct hkpMoppAabbCommand const &);
// public: void hkArray<class hkpMoppPrimitiveInfo, struct hkContainerHeapAllocator>::pushBack(class hkpMoppPrimitiveInfo const &);
// public: void hkArrayBase<class hkpMoppPrimitiveInfo>::_pushBack(class hkMemoryAllocator &, class hkpMoppPrimitiveInfo const &);
// public: static void hkArrayUtil::constructWithCopy<class hkpMoppPrimitiveInfo>(class hkpMoppPrimitiveInfo *, int, class hkpMoppPrimitiveInfo const &, struct hkTraitBool<0>);

//enum hkJobQueue::JobStatus hkCpuMoppAabbQueryJob(class hkJobQueue &, struct hkJobQueue::JobQueueEntry &)
//{
//    mangled_ppc("?hkCpuMoppAabbQueryJob@@YA?AW4JobStatus@hkJobQueue@@AAV2@AAUJobQueueEntry@2@@Z");
//};

//void hkCpuMoppAabbJobProcessCommand(class hkpMoppObbVirtualMachine &, class hkpMoppCode *, struct hkpMoppAabbCommand const &)
//{
//    mangled_ppc("?hkCpuMoppAabbJobProcessCommand@@YAXAAVhkpMoppObbVirtualMachine@@PAVhkpMoppCode@@ABUhkpMoppAabbCommand@@@Z");
//};

//public: void hkArray<class hkpMoppPrimitiveInfo, struct hkContainerHeapAllocator>::pushBack(class hkpMoppPrimitiveInfo const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@VhkpMoppPrimitiveInfo@@UhkContainerHeapAllocator@@@@QAAXABVhkpMoppPrimitiveInfo@@@Z");
//};

//public: void hkArrayBase<class hkpMoppPrimitiveInfo>::_pushBack(class hkMemoryAllocator &, class hkpMoppPrimitiveInfo const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@VhkpMoppPrimitiveInfo@@@@QAAXAAVhkMemoryAllocator@@ABVhkpMoppPrimitiveInfo@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<class hkpMoppPrimitiveInfo>(class hkpMoppPrimitiveInfo *, int, class hkpMoppPrimitiveInfo const &, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$constructWithCopy@VhkpMoppPrimitiveInfo@@@hkArrayUtil@@SAXPAVhkpMoppPrimitiveInfo@@HABV1@U?$hkTraitBool@$0A@@@@Z");
//};

