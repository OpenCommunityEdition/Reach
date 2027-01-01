/* ---------- headers */

#define __FILE_HAVOK__ ".\\Agent3\\Machine\\hkpAgentMachineUtil.cpp"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpcollide/hkpAgent1nMachine.h"
#include "havok/hkpcollide/hkpAgent1nTrack.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

#include "havok\hkpcollide\hkpAgentMachineUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpAgentMachineUtil::calc1nStatistics(hkpAgent1nTrack const & track, hkpCollisionInput const & input, hkStatisticsCollector * collector)
{
    collector->addArray("SectorPtrs", track.m_sectors);
    int sectorIndex = 0;
    {
        void * stream;
        void * end;
        goto nextSector;

        for (;;)
        {
            int headerSize = sizeof(hkpAgent1nMachineEntry);
            switch (static_cast<hkpAgentEntry *>(stream)->m_streamCommand)
            {
            case hkAgent3::STREAM_CALL_WITH_TIM:
            case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
            case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
                headerSize = sizeof(hkpAgent1nMachineEntry) + sizeof(hkVector4);
                // fall through
            case hkAgent3::STREAM_CALL:
            case hkAgent3::STREAM_CALL_FLIPPED:
            case hkAgent3::STREAM_CALL_AGENT:
            case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
            {
                hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(stream);
                void * data = hkAddByteOffset(entry, headerSize);
                hkpCollisionDispatcher::Agent3CalcStatisticsFunc calcFunc = input.m_dispatcher->getAgent3CalcStatisticsFunc(entry->m_agentType);
                if (calcFunc)
                {
                    calcFunc(entry, data, input, collector);
                }
            }
            // fall through
            case hkAgent3::STREAM_NULL:
            {
                hkpAgentEntry * entry = static_cast<hkpAgentEntry *>(stream);
                stream = hkAddByteOffset(stream, entry->m_size);
                break;
            }
            case hkAgent3::STREAM_END:
                return;
            default:
#line 72
                HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
            }
            if (stream >= end)
            {
nextSector:
                hkpAgent1nSector * sector = track.m_sectors[sectorIndex];
                stream = sector->getBegin();
                end = sector->getEnd();
                collector->addNormalChunk("Sector", sector, sector->m_bytesAllocated + 16, sizeof(hkpAgent1nSector));
                ++sectorIndex;
            }
        }
    }
}

void hkpAgentMachineUtil::calcNnStatistics(hkpAgentNnTrack const & track, hkpCollisionInput const & input, hkStatisticsCollector * collector)
{
    for (int i = 0; i < track.m_sectors.getSize(); ++i)
    {
        hkpAgentNnSector * sector = track.m_sectors[i];
        int size = track.getSectorSize(i);
        collector->addNormalChunk("Sector", sector, size, sizeof(hkpAgentNnSector));
    }

    {
        int index = 0;
        while (index < track.m_sectors.getSize())
        {
            hkpAgentNnSector * sector = track.m_sectors[index];
            hkpAgentNnEntry * agent = sector->getBegin();
            ++index;
            hkpAgentNnEntry * end = index == track.m_sectors.getSize() ? hkAddByteOffset(agent, track.m_bytesUsedInLastSector) : sector->getEnd();
            for (; agent < end; agent = hkAddByteOffset(agent, agent->m_size))
            {
                int command = agent->m_streamCommand;
                void * data;
                switch (command)
                {
                case hkAgent3::STREAM_CALL:
                case hkAgent3::STREAM_CALL_AGENT:
                case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
                case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
                    data = hkAddByteOffset(agent, sizeof(hkpAgentNnEntry));
                    goto collect;
                case hkAgent3::STREAM_CALL_WITH_TIM:
                case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
                    data = hkAddByteOffset(agent, sizeof(hkpAgentNnEntry) + sizeof(hkVector4));
collect:
                {
                    hkpCollisionDispatcher::Agent3CalcStatisticsFunc calc = input.m_dispatcher->getAgent3CalcStatisticsFunc(agent->m_agentType);
                    if (calc)
                    {
                        calc(agent, data, input, collector);
                    }
                    collector->addReferencedObject("ContactMgr", agent->m_contactMgr, 0);
                    break;
                }
                case hkAgent3::STREAM_NULL:
                    break;
                default:
#line 144
                    HK_ASSERT2(0xf0456651, 0, "Unknown command in hkAgentNnMachine_CalcStatistics");
                }
            }
        }
    }
}

void hkpAgentMachineUtil::calcNnStatisticsContactMgrsOnly(hkpAgentNnTrack const & track, hkStatisticsCollector * collector)
{
    collector->addArray("Sectors", track.m_sectors);
    int index = 0;
    while (index < track.m_sectors.getSize())
    {
        hkpAgentNnSector * sector = track.m_sectors[index];
        hkpAgentNnEntry * agent = sector->getBegin();
        ++index;
        hkpAgentNnEntry * end = index == track.m_sectors.getSize() ? hkAddByteOffset(agent, track.m_bytesUsedInLastSector) : sector->getEnd();
        for (; agent < end; agent = hkAddByteOffset(agent, agent->m_size))
        {
            switch (agent->m_streamCommand)
            {
            case hkAgent3::STREAM_CALL:
            case hkAgent3::STREAM_CALL_AGENT:
            case hkAgent3::STREAM_CALL_WITH_TIM:
            case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
            case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
                collector->addReferencedObject("ContactMgr", agent->m_contactMgr, 0);
                break;
            case hkAgent3::STREAM_NULL:
                break;
            default:
#line 175
                HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
            }
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpAgentMachineUtil::calc1nStatistics(struct hkpAgent1nTrack const &, struct hkpCollisionInput const &, class hkStatisticsCollector *);
// public: static void hkpAgentMachineUtil::calcNnStatistics(struct hkpAgentNnTrack const &, struct hkpCollisionInput const &, class hkStatisticsCollector *);
// public: static void hkpAgentMachineUtil::calcNnStatisticsContactMgrsOnly(struct hkpAgentNnTrack const &, class hkStatisticsCollector *);
// public: void hkStatisticsCollector::addArray<struct hkpAgentNnSector *>(char const *, class hkArray<struct hkpAgentNnSector *, struct hkContainerHeapAllocator> const &);
// public: struct hkpAgentNnSector *const * hkArrayBase<struct hkpAgentNnSector *>::begin(void) const;
// public: void (* hkpCollisionDispatcher::getAgent3CalcStatisticsFunc(int) const)(struct hkpAgentEntry *, void *, struct hkpCollisionInput const &, class hkStatisticsCollector *);

//public: static void hkpAgentMachineUtil::calc1nStatistics(struct hkpAgent1nTrack const &, struct hkpCollisionInput const &, class hkStatisticsCollector *)
//{
//    mangled_ppc("?calc1nStatistics@hkpAgentMachineUtil@@SAXABUhkpAgent1nTrack@@ABUhkpCollisionInput@@PAVhkStatisticsCollector@@@Z");
//};

//public: static void hkpAgentMachineUtil::calcNnStatistics(struct hkpAgentNnTrack const &, struct hkpCollisionInput const &, class hkStatisticsCollector *)
//{
//    mangled_ppc("?calcNnStatistics@hkpAgentMachineUtil@@SAXABUhkpAgentNnTrack@@ABUhkpCollisionInput@@PAVhkStatisticsCollector@@@Z");
//};

//public: static void hkpAgentMachineUtil::calcNnStatisticsContactMgrsOnly(struct hkpAgentNnTrack const &, class hkStatisticsCollector *)
//{
//    mangled_ppc("?calcNnStatisticsContactMgrsOnly@hkpAgentMachineUtil@@SAXABUhkpAgentNnTrack@@PAVhkStatisticsCollector@@@Z");
//};

//public: void hkStatisticsCollector::addArray<struct hkpAgentNnSector *>(char const *, class hkArray<struct hkpAgentNnSector *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@PAUhkpAgentNnSector@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@PAUhkpAgentNnSector@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: struct hkpAgentNnSector *const * hkArrayBase<struct hkpAgentNnSector *>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@PAUhkpAgentNnSector@@@@QBAPBQAUhkpAgentNnSector@@XZ");
//};

//public: void (* hkpCollisionDispatcher::getAgent3CalcStatisticsFunc(int) const)(struct hkpAgentEntry *, void *, struct hkpCollisionInput const &, class hkStatisticsCollector *)
//{
//    mangled_ppc("?getAgent3CalcStatisticsFunc@hkpCollisionDispatcher@@QBAP6AXPAUhkpAgentEntry@@PAXABUhkpCollisionInput@@PAVhkStatisticsCollector@@@ZH@Z");
//};

