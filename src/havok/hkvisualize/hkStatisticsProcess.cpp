/* ---------- headers */

#define HK_LIBRARY_BUILD
#include "havok\hkvisualize\hkStatisticsProcess.h"

#include "havok/hkbase/hkArrayStreamWriter.h"
#include "havok/hkvisualize/hkDisplaySerializeOStream.h"
#include "havok/hkvisualize/hkObjectSerialize.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkMonitorStreamAnalyzer.h"
#include "havok/hkbase/hkStopwatch.h"
#include "havok/hkputilities/hkpPhysicsContext.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Process\\hkStatisticsProcess.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

int hkStatisticsProcess::m_tag;

/* ---------- public code */

hkProcess * hkStatisticsProcess::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkStatisticsProcess(contexts);
}

void hkStatisticsProcess::registerProcess()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

hkStatisticsProcess::hkStatisticsProcess(hkArray<hkProcessContext *> const & contexts)
    : hkProcess(true)
{
    hkMonitorStreamFrameInfo info;
    info.m_heading = HK_NULL;
    info.m_absoluteTimeCounter = hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0;
    info.m_indexOfTimer0 = 0;
    info.m_indexOfTimer1 = 1;
    info.m_timerFactor0 = 1000.0f / hkStopwatch::getTicksPerSecond();
    info.m_timerFactor1 = 1.0f;
    {
        hkArray<hkObjectSerialize::GlobalFixup> globalFixups;
        hkArrayStreamWriter archive(&m_frameInfo, hkArrayStreamWriter::ARRAY_INPLACE);
        hkObjectSerialize::writeObject(&archive, hkStructureLayout::MsvcWin32LayoutRules, 1, &info, hkMonitorStreamFrameInfoClass, globalFixups);
#line 62
        HK_ASSERT2(0x54e4565e, globalFixups.getSize() == 0, "Monitor Stream Info should not have external ptrs!");
    }
    m_contexts = contexts;
}

hkStatisticsProcess::~hkStatisticsProcess()
{
}

void hkStatisticsProcess::step(float frameTime)
{
    if (!m_outStream)
        return;

    hkArray<hkObjectSerialize::GlobalFixup> globalFixups;
    hkArray<char const *> starts;
    hkArray<char const *> ends;
    for (int i = 0; i < m_contexts.getSize(); ++i)
    {
        if (m_contexts[i]->m_monitorStreamBegins.getSize() > 0)
        {
            starts = m_contexts[i]->m_monitorStreamBegins;
            ends = m_contexts[i]->m_monitorStreamEnds;
            break;
        }
    }
    if (starts.getSize() == 0)
    {
        hkMonitorStream & stream = hkMonitorStream::getInstance();
        char const * begin = stream.getStart();
        char const * end = stream.getEnd();
        starts.pushBack(begin);
        ends.pushBack(end);
    }

    m_stringMap.setSize(0);
    int totalSize = 0;
    {
        hkPointerMap<void const *, char const *> stringMap;
        hkMonitorStreamStringMap strings;
        for (int i = 0; i < starts.getSize(); ++i)
        {
            hkMonitorStreamAnalyzer::extractStringMap(starts[i], ends[i], stringMap);
            totalSize += ends[i] - starts[i];
        }
        for (hkPointerMap<void const *, char const *>::Iterator it = stringMap.getIterator(); stringMap.isValid(it); it = stringMap.getNext(it))
        {
            hkMonitorStreamStringMap::StringMap & entry = strings.m_map.expandOne();
            entry.m_id = reinterpret_cast<unsigned __int64>(stringMap.getKey(it));
            entry.m_string = stringMap.getValue(it);
        }

        hkArrayStreamWriter archive(&m_stringMap, hkArrayStreamWriter::ARRAY_INPLACE);
        hkObjectSerialize::writeObject(&archive, hkStructureLayout::MsvcWin32LayoutRules, 1, &strings, hkMonitorStreamStringMapClass, globalFixups);
#line 220
        HK_ASSERT2(0x15456e56, globalFixups.getSize() == 0, "String Map should not have external ptrs!");
    }

    if (totalSize < 1)
        return;
    int numStreams = starts.getSize();
    // The frame contains the timer data and the serialized string strings packet.
    int dataSize = m_frameInfo.getSize();
    int packetSize = m_stringMap.getSize();
    int frameSize = totalSize + numStreams * 4 + 5 + (packetSize + 4) + (dataSize + 4);
    m_outStream->write32u(frameSize);
    m_outStream->write8u(10);
    m_outStream->write32(dataSize);
    if (dataSize > 0)
        m_outStream->writeRaw(m_frameInfo.begin(), dataSize);
    m_outStream->write32(packetSize);
    if (packetSize > 0)
        m_outStream->writeRaw(m_stringMap.begin(), packetSize);
    m_outStream->write32(numStreams);
    for (int i = 0; i < numStreams; ++i)
    {
        int size = ends[i] - starts[i];
        m_outStream->write32(size);
        if (size > 0)
            m_outStream->writeRaw(starts[i], size);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkStatisticsProcess::`vftable'{for `hkProcess'}; // "??_7hkStatisticsProcess@@6BhkProcess@@@"
// const hkStatisticsProcess::`vftable'{for `hkReferencedObject'}; // "??_7hkStatisticsProcess@@6BhkReferencedObject@@@"
// const hkStatisticsProcess::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkStatisticsProcess@@6BhkReferencedObject@@@"
// hkStatisticsProcess::`RTTI Class Hierarchy Descriptor'; // "??_R3hkStatisticsProcess@@8"
// hkStatisticsProcess::`RTTI Base Class Array'; // "??_R2hkStatisticsProcess@@8"
// hkStatisticsProcess::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkStatisticsProcess@@8"
// const hkStatisticsProcess::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkStatisticsProcess@@6BhkProcess@@@"
// class hkStatisticsProcess::`RTTI Type Descriptor'; // "??_R0?AVhkStatisticsProcess@@@8"
// protected: static int hkStatisticsProcess::m_tag; // "?m_tag@hkStatisticsProcess@@1HA"

// public: static class hkProcess * hkStatisticsProcess::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static void hkStatisticsProcess::registerProcess(void);
// protected: hkStatisticsProcess::hkStatisticsProcess(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// protected: virtual hkStatisticsProcess::~hkStatisticsProcess(void);
// public: virtual void hkStatisticsProcess::step(float);
// public: static void * hkStatisticsProcess::operator new(unsigned int);
// public: static char const * hkStatisticsProcess::getName(void);
// public: virtual int hkStatisticsProcess::getProcessTag(void);
// merged_84823898;
// public: static void hkStatisticsProcess::operator delete(void *);
// public: struct hkMonitorStreamStringMap::StringMap & hkArray<struct hkMonitorStreamStringMap::StringMap, struct hkContainerHeapAllocator>::expandOne(void);
// public: void hkEnum<enum hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int>::operator=(enum hkMonitorStreamFrameInfo::AbsoluteTimeCounter);
// public: struct hkMonitorStreamStringMap::StringMap & hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::_expandOne(class hkMemoryAllocator &);
// public: class hkArray<char const *, struct hkContainerHeapAllocator> & hkArray<char const *, struct hkContainerHeapAllocator>::operator=(class hkArray<char const *, struct hkContainerHeapAllocator> const &);
// public: static void hkArrayUtil::construct<struct hkMonitorStreamStringMap::StringMap>(struct hkMonitorStreamStringMap::StringMap *, int, struct hkTraitBool<0>);
// protected: class hkArrayBase<char const *> & hkArrayBase<char const *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<char const *> const &, struct hkTraitBool<1>);
// public: static void hkArrayBase<char const *>::copy(char const **, char const *const *, int);
// [thunk]: protected: virtual void * hkStatisticsProcess::`vector deleting destructor'(unsigned int);

//public: static class hkProcess * hkStatisticsProcess::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkStatisticsProcess@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkStatisticsProcess::registerProcess(void)
//{
//    mangled_ppc("?registerProcess@hkStatisticsProcess@@SAXXZ");
//};

//protected: hkStatisticsProcess::hkStatisticsProcess(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkStatisticsProcess@@IAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//protected: virtual hkStatisticsProcess::~hkStatisticsProcess(void)
//{
//    mangled_ppc("??1hkStatisticsProcess@@MAA@XZ");
//};

//public: virtual void hkStatisticsProcess::step(float)
//{
//    mangled_ppc("?step@hkStatisticsProcess@@UAAXM@Z");
//};

//public: static void * hkStatisticsProcess::operator new(unsigned int)
//{
//    mangled_ppc("??2hkStatisticsProcess@@SAPAXI@Z");
//};

//public: static char const * hkStatisticsProcess::getName(void)
//{
//    mangled_ppc("?getName@hkStatisticsProcess@@SAPBDXZ");
//};

//public: virtual int hkStatisticsProcess::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkStatisticsProcess@@UAAHXZ");
//};

//merged_84823898
//{
//    mangled_ppc("merged_84823898");
//};

//public: static void hkStatisticsProcess::operator delete(void *)
//{
//    mangled_ppc("??3hkStatisticsProcess@@SAXPAX@Z");
//};

//public: struct hkMonitorStreamStringMap::StringMap & hkArray<struct hkMonitorStreamStringMap::StringMap, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@UStringMap@hkMonitorStreamStringMap@@UhkContainerHeapAllocator@@@@QAAAAUStringMap@hkMonitorStreamStringMap@@XZ");
//};

//public: void hkEnum<enum hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int>::operator=(enum hkMonitorStreamFrameInfo::AbsoluteTimeCounter)
//{
//    mangled_ppc("??4?$hkEnum@W4AbsoluteTimeCounter@hkMonitorStreamFrameInfo@@I@@QAAXW4AbsoluteTimeCounter@hkMonitorStreamFrameInfo@@@Z");
//};

//public: struct hkMonitorStreamStringMap::StringMap & hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@UStringMap@hkMonitorStreamStringMap@@@@QAAAAUStringMap@hkMonitorStreamStringMap@@AAVhkMemoryAllocator@@@Z");
//};

//public: class hkArray<char const *, struct hkContainerHeapAllocator> & hkArray<char const *, struct hkContainerHeapAllocator>::operator=(class hkArray<char const *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??4?$hkArray@PBDUhkContainerHeapAllocator@@@@QAAAAV0@ABV0@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkMonitorStreamStringMap::StringMap>(struct hkMonitorStreamStringMap::StringMap *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UStringMap@hkMonitorStreamStringMap@@@hkArrayUtil@@SAXPAUStringMap@hkMonitorStreamStringMap@@HU?$hkTraitBool@$0A@@@@Z");
//};

//protected: class hkArrayBase<char const *> & hkArrayBase<char const *>::copyFromArray(class hkMemoryAllocator &, class hkArrayBase<char const *> const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("?copyFromArray@?$hkArrayBase@PBD@@IAAAAV1@AAVhkMemoryAllocator@@ABV1@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayBase<char const *>::copy(char const **, char const *const *, int)
//{
//    mangled_ppc("?copy@?$hkArrayBase@PBD@@SAXPAPBDPBQBDH@Z");
//};

//[thunk]: protected: virtual void * hkStatisticsProcess::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkStatisticsProcess@@O7AAPAXI@Z");
//};

