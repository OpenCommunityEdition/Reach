/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkMonitorStreamAnalyzerClass.h"

#undef HK_SOURCE_ROOT
#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkInternalClassEnumItem const AbsoluteTimeCounterItems[] =
{
    { hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0, "ABSOLUTE_TIME_TIMER_0" },
    { hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_1, "ABSOLUTE_TIME_TIMER_1" },
    { hkMonitorStreamFrameInfo::ABSOLUTE_TIME_NOT_TIMED, "ABSOLUTE_TIME_NOT_TIMED" }
};

static hkInternalClassEnum const hkMonitorStreamFrameInfoEnums[] =
{
    { "AbsoluteTimeCounter", AbsoluteTimeCounterItems, 3, 0, 0 }
};

hkClassEnum const * hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum =
    reinterpret_cast<hkClassEnum const *>(hkMonitorStreamFrameInfoEnums);

static hkInternalClassMember const hkMonitorStreamStringMapStringMapClass_Members[] =
{
    { "id", 0, 0, 10, 0, 0, 128, offsetof(hkMonitorStreamStringMap::StringMap, m_id), 0 },
    { "string", 0, 0, 33, 0, 0, 0, offsetof(hkMonitorStreamStringMap::StringMap, m_string), 0 },
};

hkClass const hkMonitorStreamStringMapStringMapClass(
    "hkMonitorStreamStringMapStringMap", 0, sizeof(hkMonitorStreamStringMap::StringMap), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMonitorStreamStringMapStringMapClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkMonitorStreamStringMap::StringMap::staticClass()
{
    return hkMonitorStreamStringMapStringMapClass;
}

void finishLoadedObjecthkMonitorStreamStringMapStringMap(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkMonitorStreamStringMap::StringMap(flag);
}

void cleanupLoadedObjecthkMonitorStreamStringMapStringMap(void * object)
{
    static_cast<hkMonitorStreamStringMap::StringMap *>(object)->~StringMap();
}

hkTypeInfo const hkMonitorStreamStringMapStringMapTypeInfo(
    "hkMonitorStreamStringMapStringMap", finishLoadedObjecthkMonitorStreamStringMapStringMap, cleanupLoadedObjecthkMonitorStreamStringMapStringMap, 0);

static hkInternalClassMember const hkMonitorStreamStringMapClass_Members[] =
{
    { "map", &hkMonitorStreamStringMapStringMapClass, 0, 22, 25, 0, 0, offsetof(hkMonitorStreamStringMap, m_map), 0 },
};

hkClass const hkMonitorStreamStringMapClass(
    "hkMonitorStreamStringMap", 0, sizeof(hkMonitorStreamStringMap), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMonitorStreamStringMapClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkMonitorStreamStringMap::staticClass()
{
    return hkMonitorStreamStringMapClass;
}

void finishLoadedObjecthkMonitorStreamStringMap(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkMonitorStreamStringMap(flag);
}

void cleanupLoadedObjecthkMonitorStreamStringMap(void * object)
{
    static_cast<hkMonitorStreamStringMap *>(object)->~hkMonitorStreamStringMap();
}

hkTypeInfo const hkMonitorStreamStringMapTypeInfo(
    "hkMonitorStreamStringMap", finishLoadedObjecthkMonitorStreamStringMap, cleanupLoadedObjecthkMonitorStreamStringMap, 0);

static hkInternalClassMember hkMonitorStreamFrameInfoClass_Members[] =
{
    { "heading", 0, 0, 29, 0, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_heading), 0 },
    { "indexOfTimer0", 0, 0, 7, 0, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_indexOfTimer0), 0 },
    { "indexOfTimer1", 0, 0, 7, 0, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_indexOfTimer1), 0 },
    { "absoluteTimeCounter", 0, hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum, 24, 8, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_absoluteTimeCounter), 0 },
    { "timerFactor0", 0, 0, 11, 0, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_timerFactor0), 0 },
    { "timerFactor1", 0, 0, 11, 0, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_timerFactor1), 0 },
    { "threadId", 0, 0, 7, 0, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_threadId), 0 },
    { "frameStreamStart", 0, 0, 7, 0, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_frameStreamStart), 0 },
    { "frameStreamEnd", 0, 0, 7, 0, 0, 0, offsetof(hkMonitorStreamFrameInfo, m_frameStreamEnd), 0 },
};

hkClass const hkMonitorStreamFrameInfoClass(
    "hkMonitorStreamFrameInfo", 0, sizeof(hkMonitorStreamFrameInfo), 0, 0, reinterpret_cast<hkClassEnum const *>(hkMonitorStreamFrameInfoEnums), 1,
    reinterpret_cast<hkClassMember const *>(hkMonitorStreamFrameInfoClass_Members), 9,
    0, 0, 0, 0);

hkClass const & hkMonitorStreamFrameInfo::staticClass()
{
    return hkMonitorStreamFrameInfoClass;
}

void cleanupLoadedObjecthkMonitorStreamFrameInfo(void * object)
{
    static_cast<hkMonitorStreamFrameInfo *>(object)->~hkMonitorStreamFrameInfo();
}

hkTypeInfo const hkMonitorStreamFrameInfoTypeInfo(
    "hkMonitorStreamFrameInfo", 0, cleanupLoadedObjecthkMonitorStreamFrameInfo, 0);

static hkInternalClassMember hkMonitorStreamColorTable_ColorPairClass_Members[] =
{
    { "colorName", 0, 0, 33, 0, 0, 0, offsetof(hkMonitorStreamColorTable::ColorPair, m_colorName), 0 },
    { "color", 0, hkColorExtendedColorsEnum, 24, 8, 0, 0, offsetof(hkMonitorStreamColorTable::ColorPair, m_color), 0 },
};

hkClass const hkMonitorStreamColorTableColorPairClass(
    "hkMonitorStreamColorTableColorPair", 0, sizeof(hkMonitorStreamColorTable::ColorPair), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMonitorStreamColorTable_ColorPairClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkMonitorStreamColorTable::ColorPair::staticClass()
{
    return hkMonitorStreamColorTableColorPairClass;
}

void finishLoadedObjecthkMonitorStreamColorTableColorPair(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkMonitorStreamColorTable::ColorPair(flag);
}

void cleanupLoadedObjecthkMonitorStreamColorTableColorPair(void * object)
{
    static_cast<hkMonitorStreamColorTable::ColorPair *>(object)->~ColorPair();
}

hkTypeInfo const hkMonitorStreamColorTableColorPairTypeInfo(
    "hkMonitorStreamColorTableColorPair", finishLoadedObjecthkMonitorStreamColorTableColorPair, cleanupLoadedObjecthkMonitorStreamColorTableColorPair, 0);

static hkInternalClassMember const hkMonitorStreamColorTableClass_Members[] =
{
    { "colorPairs", &hkMonitorStreamColorTableColorPairClass, 0, 22, 25, 0, 0, offsetof(hkMonitorStreamColorTable, m_colorPairs), 0 },
    { "defaultColor", 0, 0, 8, 0, 0, 0, offsetof(hkMonitorStreamColorTable, m_defaultColor), 0 },
};

hkClass const hkMonitorStreamColorTableClass(
    "hkMonitorStreamColorTable", &hkReferencedObjectClass, sizeof(hkMonitorStreamColorTable), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkMonitorStreamColorTableClass_Members), 2,
    0, 0, 0, 0);

hkClass const & hkMonitorStreamColorTable::staticClass()
{
    return hkMonitorStreamColorTableClass;
}

void finishLoadedObjecthkMonitorStreamColorTable(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkMonitorStreamColorTable(flag);
}

void cleanupLoadedObjecthkMonitorStreamColorTable(void * object)
{
    static_cast<hkMonitorStreamColorTable *>(object)->~hkMonitorStreamColorTable();
}

void const * getVtablehkMonitorStreamColorTable()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkMonitorStreamColorTable)];
    } storage;
    new (storage.bytes) hkMonitorStreamColorTable(flag);
    return storage.vtable;
}

hkTypeInfo const hkMonitorStreamColorTableTypeInfo(
    "hkMonitorStreamColorTable", finishLoadedObjecthkMonitorStreamColorTable, cleanupLoadedObjecthkMonitorStreamColorTable, getVtablehkMonitorStreamColorTable());

/* ---------- private code */

/* ---------- reverse engineering */

// const hkMonitorStreamColorTable::`RTTI Complete Object Locator'; // "??_R4hkMonitorStreamColorTable@@6B@"
// hkMonitorStreamColorTable::`RTTI Class Hierarchy Descriptor'; // "??_R3hkMonitorStreamColorTable@@8"
// hkMonitorStreamColorTable::`RTTI Base Class Array'; // "??_R2hkMonitorStreamColorTable@@8"
// hkMonitorStreamColorTable::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkMonitorStreamColorTable@@8"
// class hkClassEnum const *const hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum; // "?hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum@@3PBVhkClassEnum@@B"
// struct hkMonitorStreamColorTable::`RTTI Type Descriptor'; // "??_R0?AUhkMonitorStreamColorTable@@@8"
// class hkClass const hkMonitorStreamStringMapStringMapClass; // "?hkMonitorStreamStringMapStringMapClass@@3VhkClass@@B"
// class hkTypeInfo const hkMonitorStreamStringMapStringMapTypeInfo; // "?hkMonitorStreamStringMapStringMapTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkMonitorStreamStringMapClass; // "?hkMonitorStreamStringMapClass@@3VhkClass@@B"
// class hkTypeInfo const hkMonitorStreamStringMapTypeInfo; // "?hkMonitorStreamStringMapTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkMonitorStreamFrameInfoClass; // "?hkMonitorStreamFrameInfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkMonitorStreamFrameInfoTypeInfo; // "?hkMonitorStreamFrameInfoTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkMonitorStreamColorTableColorPairClass; // "?hkMonitorStreamColorTableColorPairClass@@3VhkClass@@B"
// class hkTypeInfo const hkMonitorStreamColorTableColorPairTypeInfo; // "?hkMonitorStreamColorTableColorPairTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkMonitorStreamColorTableClass; // "?hkMonitorStreamColorTableClass@@3VhkClass@@B"
// class hkTypeInfo const hkMonitorStreamColorTableTypeInfo; // "?hkMonitorStreamColorTableTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkMonitorStreamStringMap::StringMap::staticClass(void);
// public: static class hkClass const & hkMonitorStreamStringMap::staticClass(void);
// public: static class hkClass const & hkMonitorStreamFrameInfo::staticClass(void);
// public: static class hkClass const & hkMonitorStreamColorTable::ColorPair::staticClass(void);
// public: static class hkClass const & hkMonitorStreamColorTable::staticClass(void);
// void finishLoadedObjecthkMonitorStreamStringMapStringMap(void *, int);
// void cleanupLoadedObjecthkMonitorStreamStringMapStringMap(void *);
// void finishLoadedObjecthkMonitorStreamStringMap(void *, int);
// void cleanupLoadedObjecthkMonitorStreamStringMap(void *);
// void cleanupLoadedObjecthkMonitorStreamFrameInfo(void *);
// void finishLoadedObjecthkMonitorStreamColorTableColorPair(void *, int);
// void cleanupLoadedObjecthkMonitorStreamColorTableColorPair(void *);
// void finishLoadedObjecthkMonitorStreamColorTable(void *, int);
// void cleanupLoadedObjecthkMonitorStreamColorTable(void *);
// void const * getVtablehkMonitorStreamColorTable(void);
// public: static void * hkMonitorStreamStringMap::StringMap::operator new(unsigned int, void *);
// public: void * hkMonitorStreamStringMap::StringMap::`scalar deleting destructor'(unsigned int);
// public: static void hkMonitorStreamStringMap::StringMap::operator delete(void *);
// public: hkMonitorStreamStringMap::StringMap::~StringMap(void);
// public: static void * hkMonitorStreamStringMap::operator new(unsigned int, void *);
// public: void * hkMonitorStreamStringMap::`scalar deleting destructor'(unsigned int);
// public: static void hkMonitorStreamStringMap::operator delete(void *);
// public: hkMonitorStreamStringMap::~hkMonitorStreamStringMap(void);
// public: hkArray<struct hkMonitorStreamStringMap::StringMap, struct hkContainerHeapAllocator>::~hkArray<struct hkMonitorStreamStringMap::StringMap, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkMonitorStreamStringMap::StringMap, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::~hkArrayBase<struct hkMonitorStreamStringMap::StringMap>(void);
// public: void hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::getCapacity(void) const;
// public: void hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkMonitorStreamStringMap::StringMap>(struct hkMonitorStreamStringMap::StringMap *, int, struct hkTraitBool<0>);
// public: static void * hkMonitorStreamColorTable::ColorPair::operator new(unsigned int, void *);
// public: hkMonitorStreamColorTable::ColorPair::ColorPair(class hkFinishLoadedObjectFlag);
// public: void * hkMonitorStreamColorTable::ColorPair::`scalar deleting destructor'(unsigned int);
// public: static void hkMonitorStreamColorTable::ColorPair::operator delete(void *);
// public: hkMonitorStreamColorTable::ColorPair::~ColorPair(void);
// public: hkEnum<enum hkColor::ExtendedColors, unsigned int>::hkEnum<enum hkColor::ExtendedColors, unsigned int>(void);
// public: static void * hkMonitorStreamColorTable::operator new(unsigned int, void *);
// public: hkMonitorStreamColorTable::hkMonitorStreamColorTable(class hkFinishLoadedObjectFlag);
// merged_83EB5438;
// public: static void hkMonitorStreamColorTable::operator delete(void *);
// public: virtual hkMonitorStreamColorTable::~hkMonitorStreamColorTable(void);
// public: hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>::hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag);
// public: hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>(class hkFinishLoadedObjectFlag);
// public: hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>::~hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::~hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>(void);
// public: void hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::getCapacity(void) const;
// public: void hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkMonitorStreamColorTable::ColorPair>(struct hkMonitorStreamColorTable::ColorPair *, int, struct hkTraitBool<0>);

//public: static class hkClass const & hkMonitorStreamStringMap::StringMap::staticClass(void)
//{
//    mangled_ppc("?staticClass@StringMap@hkMonitorStreamStringMap@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkMonitorStreamStringMap::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkMonitorStreamStringMap@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkMonitorStreamFrameInfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkMonitorStreamFrameInfo@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkMonitorStreamColorTable::ColorPair::staticClass(void)
//{
//    mangled_ppc("?staticClass@ColorPair@hkMonitorStreamColorTable@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkMonitorStreamColorTable::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkMonitorStreamColorTable@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkMonitorStreamStringMapStringMap(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkMonitorStreamStringMapStringMap@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkMonitorStreamStringMapStringMap(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMonitorStreamStringMapStringMap@@YAXPAX@Z");
//};

//void finishLoadedObjecthkMonitorStreamStringMap(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkMonitorStreamStringMap@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkMonitorStreamStringMap(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMonitorStreamStringMap@@YAXPAX@Z");
//};

//void cleanupLoadedObjecthkMonitorStreamFrameInfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMonitorStreamFrameInfo@@YAXPAX@Z");
//};

//void finishLoadedObjecthkMonitorStreamColorTableColorPair(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkMonitorStreamColorTableColorPair@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkMonitorStreamColorTableColorPair(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMonitorStreamColorTableColorPair@@YAXPAX@Z");
//};

//void finishLoadedObjecthkMonitorStreamColorTable(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkMonitorStreamColorTable@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkMonitorStreamColorTable(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkMonitorStreamColorTable@@YAXPAX@Z");
//};

//void const * getVtablehkMonitorStreamColorTable(void)
//{
//    mangled_ppc("?getVtablehkMonitorStreamColorTable@@YAPBXXZ");
//};

//public: static void * hkMonitorStreamStringMap::StringMap::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2StringMap@hkMonitorStreamStringMap@@SAPAXIPAX@Z");
//};

//public: void * hkMonitorStreamStringMap::StringMap::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GStringMap@hkMonitorStreamStringMap@@QAAPAXI@Z");
//};

//public: static void hkMonitorStreamStringMap::StringMap::operator delete(void *)
//{
//    mangled_ppc("??3StringMap@hkMonitorStreamStringMap@@SAXPAX@Z");
//};

//public: hkMonitorStreamStringMap::StringMap::~StringMap(void)
//{
//    mangled_ppc("??1StringMap@hkMonitorStreamStringMap@@QAA@XZ");
//};

//public: static void * hkMonitorStreamStringMap::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkMonitorStreamStringMap@@SAPAXIPAX@Z");
//};

//public: void * hkMonitorStreamStringMap::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GhkMonitorStreamStringMap@@QAAPAXI@Z");
//};

//public: static void hkMonitorStreamStringMap::operator delete(void *)
//{
//    mangled_ppc("??3hkMonitorStreamStringMap@@SAXPAX@Z");
//};

//public: hkMonitorStreamStringMap::~hkMonitorStreamStringMap(void)
//{
//    mangled_ppc("??1hkMonitorStreamStringMap@@QAA@XZ");
//};

//public: hkArray<struct hkMonitorStreamStringMap::StringMap, struct hkContainerHeapAllocator>::~hkArray<struct hkMonitorStreamStringMap::StringMap, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UStringMap@hkMonitorStreamStringMap@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkMonitorStreamStringMap::StringMap, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UStringMap@hkMonitorStreamStringMap@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::~hkArrayBase<struct hkMonitorStreamStringMap::StringMap>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UStringMap@hkMonitorStreamStringMap@@@@QAA@XZ");
//};

//public: void hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UStringMap@hkMonitorStreamStringMap@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UStringMap@hkMonitorStreamStringMap@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkMonitorStreamStringMap::StringMap>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UStringMap@hkMonitorStreamStringMap@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkMonitorStreamStringMap::StringMap>(struct hkMonitorStreamStringMap::StringMap *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UStringMap@hkMonitorStreamStringMap@@@hkArrayUtil@@SAXPAUStringMap@hkMonitorStreamStringMap@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void * hkMonitorStreamColorTable::ColorPair::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2ColorPair@hkMonitorStreamColorTable@@SAPAXIPAX@Z");
//};

//public: hkMonitorStreamColorTable::ColorPair::ColorPair(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0ColorPair@hkMonitorStreamColorTable@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: void * hkMonitorStreamColorTable::ColorPair::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GColorPair@hkMonitorStreamColorTable@@QAAPAXI@Z");
//};

//public: static void hkMonitorStreamColorTable::ColorPair::operator delete(void *)
//{
//    mangled_ppc("??3ColorPair@hkMonitorStreamColorTable@@SAXPAX@Z");
//};

//public: hkMonitorStreamColorTable::ColorPair::~ColorPair(void)
//{
//    mangled_ppc("??1ColorPair@hkMonitorStreamColorTable@@QAA@XZ");
//};

//public: hkEnum<enum hkColor::ExtendedColors, unsigned int>::hkEnum<enum hkColor::ExtendedColors, unsigned int>(void)
//{
//    mangled_ppc("??0?$hkEnum@W4ExtendedColors@hkColor@@I@@QAA@XZ");
//};

//public: static void * hkMonitorStreamColorTable::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkMonitorStreamColorTable@@SAPAXIPAX@Z");
//};

//public: hkMonitorStreamColorTable::hkMonitorStreamColorTable(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkMonitorStreamColorTable@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//merged_83EB5438
//{
//    mangled_ppc("merged_83EB5438");
//};

//public: static void hkMonitorStreamColorTable::operator delete(void *)
//{
//    mangled_ppc("??3hkMonitorStreamColorTable@@SAXPAX@Z");
//};

//public: virtual hkMonitorStreamColorTable::~hkMonitorStreamColorTable(void)
//{
//    mangled_ppc("??1hkMonitorStreamColorTable@@UAA@XZ");
//};

//public: hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>::hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArray@UColorPair@hkMonitorStreamColorTable@@UhkContainerHeapAllocator@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0?$hkArrayBase@UColorPair@hkMonitorStreamColorTable@@@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

//public: hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>::~hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UColorPair@hkMonitorStreamColorTable@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::~hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UColorPair@hkMonitorStreamColorTable@@@@QAA@XZ");
//};

//public: void hkArray<struct hkMonitorStreamColorTable::ColorPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UColorPair@hkMonitorStreamColorTable@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UColorPair@hkMonitorStreamColorTable@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UColorPair@hkMonitorStreamColorTable@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkMonitorStreamColorTable::ColorPair>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UColorPair@hkMonitorStreamColorTable@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkMonitorStreamColorTable::ColorPair>(struct hkMonitorStreamColorTable::ColorPair *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UColorPair@hkMonitorStreamColorTable@@@hkArrayUtil@@SAXPAUColorPair@hkMonitorStreamColorTable@@HU?$hkTraitBool@$0A@@@@Z");
//};

