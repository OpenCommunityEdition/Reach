#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkserialize\hkLoader.h"

#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkPackfileData.h"
#include "havok/hkserialize/hkSerializeUtil.h"
#include "havok/hkbase/hkIStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkLoader::~hkLoader()
{
    // Run destructors while the other packfiles are still available.
    for (int i = 0; i < m_loadedData.getSize(); ++i)
    {
        if (m_loadedData[i]->getReferenceCount() == 1)
        {
            m_loadedData[i]->callDestructors();
        }
    }
    for (int i = 0; i < m_loadedData.getSize(); ++i)
    {
        m_loadedData[i]->removeReference();
    }
    m_loadedData.setSize(0);
}

hkRootLevelContainer * hkLoader::load(char const * filename)
{
    return load(filename, hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry());
}

hkRootLevelContainer * hkLoader::load(hkStreamReader * reader)
{
    return load(reader, hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry());
}

hkRootLevelContainer * hkLoader::load(char const * filename, hkTypeInfoRegistry * registry)
{
    return static_cast<hkRootLevelContainer *>(load(filename, hkRootLevelContainerClass, registry));
}

hkRootLevelContainer * hkLoader::load(hkStreamReader * reader, hkTypeInfoRegistry * registry)
{
    return static_cast<hkRootLevelContainer *>(load(reader, hkRootLevelContainerClass, registry));
}

void * hkLoader::load(char const * filename, hkClass const & expectedClass)
{
    return load(filename, expectedClass, hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry());
}

void * hkLoader::load(hkStreamReader * reader, hkClass const & expectedClass)
{
    return load(reader, expectedClass, hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry());
}

void * hkLoader::load(char const * filename, hkClass const & expectedClass, hkTypeInfoRegistry * registry)
{
    hkIstream stream(filename);
    if (stream.isOk())
    {
        return load(stream.getStreamReader(), expectedClass, registry);
    }
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "Unable to open file " << filename;
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x5e543234, buf, ".\\Util\\hkLoader.cpp", 85);
    }
    return HK_NULL;
}

void * hkLoader::load(hkStreamReader * reader, hkClass const & expectedClass, hkTypeInfoRegistry * registry)
{
    hkResource * resource;
    {
        hkSerializeUtil::ErrorDetails details;
        resource = hkSerializeUtil::loadWithDetails(reader, details,
            hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry());
        if (!resource)
        {
            {
                char buf[512];
                hkErrStream ostr(buf, sizeof(buf));
                ostr << details.m_defaultMessage.cString();
                hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x3bf82a57, buf, ".\\Util\\hkLoader.cpp", 96);
            }
            return HK_NULL;
        }

        void * contents = resource->getContentsPointer(expectedClass.getName(), registry);
        if (contents)
        {
            m_loadedData.pushBack(static_cast<hkPackfileData *>(resource));
        }
        return contents;
    }
}

void hkLoader::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    collector->addArray("loadedDataArr", m_loadedData);
    for (int i = 0; i < m_loadedData.getSize(); ++i)
    {
        collector->addChunk(hkStatisticsCollector::MEMORY_NORMAL, "loadedData", m_loadedData[i], sizeof(hkPackfileData), 0);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: virtual hkLoader::~hkLoader(void);
// public: virtual class hkRootLevelContainer * hkLoader::load(char const *);
// public: virtual class hkRootLevelContainer * hkLoader::load(class hkStreamReader *);
// public: virtual class hkRootLevelContainer * hkLoader::load(char const *, class hkTypeInfoRegistry *);
// public: virtual class hkRootLevelContainer * hkLoader::load(class hkStreamReader *, class hkTypeInfoRegistry *);
// public: virtual void * hkLoader::load(char const *, class hkClass const &);
// public: virtual void * hkLoader::load(class hkStreamReader *, class hkClass const &);
// public: virtual void * hkLoader::load(char const *, class hkClass const &, class hkTypeInfoRegistry *);
// public: virtual void * hkLoader::load(class hkStreamReader *, class hkClass const &, class hkTypeInfoRegistry *);
// public: virtual void hkLoader::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: class hkStreamReader * hkIstream::getStreamReader(void);
// public: hkSerializeUtil::ErrorDetails::ErrorDetails(void);
// public: hkSerializeUtil::ErrorDetails::~ErrorDetails(void);
// public: void hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>::pushBack(class hkPackfileData *const &);
// public: void hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>::setSize(int);
// public: hkEnum<enum hkSerializeUtil::ErrorDetails::ErrorID, int>::hkEnum<enum hkSerializeUtil::ErrorDetails::ErrorID, int>(enum hkSerializeUtil::ErrorDetails::ErrorID);
// public: class hkPackfileData *const & hkArrayBase<class hkPackfileData *>::operator[](int) const;
// public: int hkArrayBase<class hkPackfileData *>::getSize(void) const;
// public: void hkArrayBase<class hkPackfileData *>::_pushBack(class hkMemoryAllocator &, class hkPackfileData *const &);
// public: void hkArrayBase<class hkPackfileData *>::_setSize(class hkMemoryAllocator &, int);
// public: hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>::~hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>(void);
// public: void hkStatisticsCollector::addArray<class hkPackfileData *>(char const *, class hkArray<class hkPackfileData *, struct hkContainerHeapAllocator> const &);
// public: void hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArrayBase<class hkPackfileData *>::~hkArrayBase<class hkPackfileData *>(void);
// public: int hkArrayBase<class hkPackfileData *>::getCapacity(void) const;
// public: void hkArrayBase<class hkPackfileData *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkPackfileData *>::_reserve(class hkMemoryAllocator &, int);
// public: class hkPackfileData *const * hkArrayBase<class hkPackfileData *>::begin(void) const;
// public: static void hkArrayUtil::constructWithCopy<class hkPackfileData *>(class hkPackfileData **, int, class hkPackfileData *const &, struct hkTraitBool<1>);
// public: static void hkArrayUtil::destruct<class hkPackfileData *>(class hkPackfileData **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::construct<class hkPackfileData *>(class hkPackfileData **, int, struct hkTraitBool<1>);
// public: void hkArrayBase<class hkPackfileData *>::clear(void);

//public: virtual hkLoader::~hkLoader(void)
//{
//    mangled_ppc("??1hkLoader@@UAA@XZ");
//};

//public: virtual class hkRootLevelContainer * hkLoader::load(char const *)
//{
//    mangled_ppc("?load@hkLoader@@UAAPAVhkRootLevelContainer@@PBD@Z");
//};

//public: virtual class hkRootLevelContainer * hkLoader::load(class hkStreamReader *)
//{
//    mangled_ppc("?load@hkLoader@@UAAPAVhkRootLevelContainer@@PAVhkStreamReader@@@Z");
//};

//public: virtual class hkRootLevelContainer * hkLoader::load(char const *, class hkTypeInfoRegistry *)
//{
//    mangled_ppc("?load@hkLoader@@UAAPAVhkRootLevelContainer@@PBDPAVhkTypeInfoRegistry@@@Z");
//};

//public: virtual class hkRootLevelContainer * hkLoader::load(class hkStreamReader *, class hkTypeInfoRegistry *)
//{
//    mangled_ppc("?load@hkLoader@@UAAPAVhkRootLevelContainer@@PAVhkStreamReader@@PAVhkTypeInfoRegistry@@@Z");
//};

//public: virtual void * hkLoader::load(char const *, class hkClass const &)
//{
//    mangled_ppc("?load@hkLoader@@UAAPAXPBDABVhkClass@@@Z");
//};

//public: virtual void * hkLoader::load(class hkStreamReader *, class hkClass const &)
//{
//    mangled_ppc("?load@hkLoader@@UAAPAXPAVhkStreamReader@@ABVhkClass@@@Z");
//};

//public: virtual void * hkLoader::load(char const *, class hkClass const &, class hkTypeInfoRegistry *)
//{
//    mangled_ppc("?load@hkLoader@@UAAPAXPBDABVhkClass@@PAVhkTypeInfoRegistry@@@Z");
//};

//public: virtual void * hkLoader::load(class hkStreamReader *, class hkClass const &, class hkTypeInfoRegistry *)
//{
//    mangled_ppc("?load@hkLoader@@UAAPAXPAVhkStreamReader@@ABVhkClass@@PAVhkTypeInfoRegistry@@@Z");
//};

//public: virtual void hkLoader::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkLoader@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: class hkStreamReader * hkIstream::getStreamReader(void)
//{
//    mangled_ppc("?getStreamReader@hkIstream@@QAAPAVhkStreamReader@@XZ");
//};

//public: hkSerializeUtil::ErrorDetails::ErrorDetails(void)
//{
//    mangled_ppc("??0ErrorDetails@hkSerializeUtil@@QAA@XZ");
//};

//public: hkSerializeUtil::ErrorDetails::~ErrorDetails(void)
//{
//    mangled_ppc("??1ErrorDetails@hkSerializeUtil@@QAA@XZ");
//};

//public: void hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>::pushBack(class hkPackfileData *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAVhkPackfileData@@UhkContainerHeapAllocator@@@@QAAXABQAVhkPackfileData@@@Z");
//};

//public: void hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@PAVhkPackfileData@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkEnum<enum hkSerializeUtil::ErrorDetails::ErrorID, int>::hkEnum<enum hkSerializeUtil::ErrorDetails::ErrorID, int>(enum hkSerializeUtil::ErrorDetails::ErrorID)
//{
//    mangled_ppc("??0?$hkEnum@W4ErrorID@ErrorDetails@hkSerializeUtil@@H@@QAA@W4ErrorID@ErrorDetails@hkSerializeUtil@@@Z");
//};

//public: class hkPackfileData *const & hkArrayBase<class hkPackfileData *>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkPackfileData@@@@QBAABQAVhkPackfileData@@H@Z");
//};

//public: int hkArrayBase<class hkPackfileData *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkPackfileData@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkPackfileData *>::_pushBack(class hkMemoryAllocator &, class hkPackfileData *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAVhkPackfileData@@@@QAAXAAVhkMemoryAllocator@@ABQAVhkPackfileData@@@Z");
//};

//public: void hkArrayBase<class hkPackfileData *>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@PAVhkPackfileData@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>::~hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAVhkPackfileData@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkStatisticsCollector::addArray<class hkPackfileData *>(char const *, class hkArray<class hkPackfileData *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@PAVhkPackfileData@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@PAVhkPackfileData@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkArray<class hkPackfileData *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAVhkPackfileData@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArrayBase<class hkPackfileData *>::~hkArrayBase<class hkPackfileData *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAVhkPackfileData@@@@QAA@XZ");
//};

//public: int hkArrayBase<class hkPackfileData *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkPackfileData@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkPackfileData *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAVhkPackfileData@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkPackfileData *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PAVhkPackfileData@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: class hkPackfileData *const * hkArrayBase<class hkPackfileData *>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@PAVhkPackfileData@@@@QBAPBQAVhkPackfileData@@XZ");
//};

//public: static void hkArrayUtil::constructWithCopy<class hkPackfileData *>(class hkPackfileData **, int, class hkPackfileData *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAVhkPackfileData@@@hkArrayUtil@@SAXPAPAVhkPackfileData@@HABQAV1@U?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::destruct<class hkPackfileData *>(class hkPackfileData **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAVhkPackfileData@@@hkArrayUtil@@SAXPAPAVhkPackfileData@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::construct<class hkPackfileData *>(class hkPackfileData **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@PAVhkPackfileData@@@hkArrayUtil@@SAXPAPAVhkPackfileData@@HU?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<class hkPackfileData *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAVhkPackfileData@@@@QAAXXZ");
//};

