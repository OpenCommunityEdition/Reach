#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkbase\hkBaseSystem.h"

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkSingletonInline.h"
#include "havok/hkbase/hkMultiThreadCheck.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkDefaultError.h"
#include "havok/hkbase/hkNativeFileSystem.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkSocket.h"
#include "havok/hkbase/hkBufferedStreamReader.h"
#include "havok/hkbase/hkBufferedStreamWriter.h"
#include "havok/hkbase/hkStdioStreamReader.h"
#include "havok/hkbase/hkStdioStreamWriter.h"

#define __FILE_HAVOK__ ".\\System\\hkBaseSystem.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void showKeycode(char const * text);
void showHavokBuild();
hkReferencedObject * hkDummySingletoncreate();

/* ---------- globals */

hkBool hkBaseSystemIsInitialized;
hkBool hkBaseSystemInitVerbose = true;
template<> hkDummySingleton * hkSingleton<hkDummySingleton>::s_instance = HK_NULL;
static hkSingletonInitNode hkSingletonRegisterhkDummySingleton("hkDummySingleton", hkDummySingletoncreate, reinterpret_cast<void **>(&hkDummySingleton::s_instance));


/* ---------- public code */

void hkGetHardwareInfo(hkHardwareInfo & info)
{
    info.m_numThreads = 6;
}

void hkBaseSystem::initSingletons()
{
    hkSingletonInitNode ** tail = &hkSingletonInitList;
    hkSingletonInitNode * cur = *tail;
    hkArray<hkSingletonInitNode *, hkContainerTempAllocator> again;
    if (!cur)
    {
        printf("\n*****************************************************************\n");
        printf("Havok Error:\n");
        printf("The singletons list is empty - the static variable constructors have\n");
        printf("not been called. Check that the global constructor chain has been called.\n");
        printf("Hint: if you are using Metrowerks, check that you have called mwInit()\n");
        printf("prior to calling hkBaseSystem::init().\n");
        printf("*****************************************************************\n");
        __debugbreak();
    }
    while (cur)
    {
        if (!*cur->m_instance && cur->m_create)
        {
            hkReferencedObject * obj = cur->m_create();
            if (obj)
            {
                *cur->m_instance = obj;
                tail = &cur->m_next;
                cur = cur->m_next;
            }
            else
            {
                again.pushBack(cur);
                cur = cur->m_next;
                (*tail)->m_next = HK_NULL;
                *tail = cur;
            }
        }
        else
        {
            tail = &cur->m_next;
            cur = cur->m_next;
        }
    }
    while (again.getSize())
    {
        int origSize = again.getSize();
        for (int i = origSize - 1; i >= 0; --i)
        {
            cur = again[i];
#line 231
            HK_ASSERT(0x491ec52a, cur->m_next == HK_NULL);
            hkReferencedObject * obj = cur->m_create();
            if (obj)
            {
                *cur->m_instance = obj;
                *tail = cur;
                tail = &cur->m_next;
                again.removeAt(i);
            }
        }
#line 243
        HK_ASSERT2(0x14db3060, again.getSize() < origSize, "cycle detected in singleton construction");
    }
}

void hkBaseSystem::quitSingletons()
{
    hkInplaceArray<hkSingletonInitNode *, 128> nodes;
    hkSingletonInitNode * cur = hkSingletonInitList;
    while (cur)
    {
        nodes.pushBack(cur);
        cur = cur->m_next;
    }
    for (int i = nodes.getSize() - 1; i >= 0; --i)
    {
        hkReferencedObject * obj = static_cast<hkReferencedObject *>(*nodes[i]->m_instance);
        if (obj)
        {
            obj->removeReferenceLockUnchecked();
            *nodes[i]->m_instance = HK_NULL;
        }
    }
}

hkResult hkBaseSystem::init(hkMemoryRouter * router, void (*report)(char const *, void *), void * context)
{
    if (hkBaseSystemIsInitialized == false)
    {
        initThread(router);
        hkFileSystem::replaceInstance(new hkNativeFileSystem);
        hkSingleton<hkError>::replaceInstance(new hkDefaultError(report, context));
        initSingletons();
        hkDummySingleton::getInstance().forceLinkage();
        hkBaseSystemIsInitialized = true;
        showHavokBuild();
        hkMultiThreadCheck::staticInit();
    }
    return HK_SUCCESS;
}

void showHavokBuild()
{
    if (hkBaseSystemInitVerbose)
    {
        printf("------------------------------------------------------------------\n");
        printf(" Havok - Build (%d)\n", 20090926);
        printf(" Version %d.%d.%d (%s)\n", 7, 0, 0, "r1");
        printf(" Base system initialized.   \n");
        printf("------------------------------------------------------------------\n");
        printf("Havok License Keys:\n");
        showKeycode(HK_PHYSICS_KEYCODE);
        showKeycode(HK_ANIMATION_KEYCODE);
        showKeycode(HK_BEHAVIOR_KEYCODE);
        showKeycode(HK_DESTRUCTION_KEYCODE);
        showKeycode(HK_CLOTH_KEYCODE);
        showKeycode(HK_AI_KEYCODE);
        printf("------------------------------------------------------------------\n");
    }
}

void showKeycode(char const * text)
{
    if (!text || !*text)
    {
        return;
    }
    int const capacity = 20;
    char expiration[capacity];
    char nameBuffer[capacity];
    while (*text && *text++ != ':')
    {
    }
    char * datePtr = expiration;
    while (*text && datePtr - expiration < capacity - 1 && *text != '.')
    {
        *datePtr++ = *text++;
    }
    *datePtr = 0;
    char * namePtr = nameBuffer;
    ++text;
    while (*text && namePtr - nameBuffer < capacity - 1 && *text != '.')
    {
        *namePtr++ = *text++;
    }
    *namePtr = 0;
    ++text;
    printf(" %-11s : %s (expires %s)\n", nameBuffer, text, expiration);
}

hkResult hkBaseSystem::initThread(hkMemoryRouter * router)
{
    hkMemoryRouter::replaceInstance(router);
    hkMonitorStream::init();
    return HK_SUCCESS;
}

hkResult hkBaseSystem::quitThread()
{
    if (hkMonitorStream * stream = hkMonitorStream::getInstancePtr())
    {
        stream->quit();
    }
    if (hkMemoryRouter * router = hkMemoryRouter::getInstancePtr())
    {
        hkMemoryRouter::replaceInstance(HK_NULL);
    }
    return HK_SUCCESS;
}

hkResult hkBaseSystem::quit()
{
    hkResult result = HK_SUCCESS;
    if (hkBaseSystemIsInitialized)
    {
        hkMultiThreadCheck::staticQuit();
        hkReferencedObject::setLockMode(hkReferencedObject::LOCK_MODE_NONE);
        quitSingletons();
        if (hkSocket::s_platformNetInitialized && hkSocket::s_platformNetQuit)
        {
            hkSocket::s_platformNetQuit();
            hkSocket::s_platformNetInitialized = false;
        }
        hkSingleton<hkError>::replaceInstance(HK_NULL);
        hkFileSystem::replaceInstance(HK_NULL);
        quitThread();
        hkBaseSystemIsInitialized = false;
    }
    return result;
}

hkBool hkBaseSystem::isInitialized()
{
    return hkBaseSystemIsInitialized;
}

hkReferencedObject * hkDummySingletoncreate()
{
    return new hkDummySingleton;
}

hkBool hkBool::operator==(bool value) const
{
    return m_bool == value;
}

void * hkReferencedObject::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return object;
}

hkResult hkFileSystem::listDirectory(char const *, DirectoryListing &)
{
    return HK_FAILURE;
}

hkStreamReader * hkNativeFileSystem::openReader(char const * name)
{
    hkStringBuf path;
    hkStreamReader * reader = new hkStdioStreamReader(havokToPlatformConvertPath(name, path));
    if (reader->markSupported() == false)
    {
        hkStreamReader * buffered = new hkBufferedStreamReader(reader, 4096);
        reader->removeReference();
        return buffered;
    }
    return reader;
}

hkStringBuf::hkStringBuf()
{
    setLength(0);
    m_string[0] = 0;
}

void hkStringBuf::setLength(int length)
{
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Common/Base/Container/String/hkStringBuf.inl"
#line 11
    HK_ASSERT(0x3b46ed0d, length >= 0);
    m_string.setSize(length + 1);
    m_string[length] = 0;
}

hkMemoryAllocator & hkContainerTempAllocator::get(void *)
{
    return hkMemoryRouter::getInstance().temp();
}

hkMemoryAllocator & hkMemoryRouter::temp()
{
    return *m_temp;
}

void * hkStreamReader::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkStreamReader * reader = static_cast<hkStreamReader *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    reader->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return reader;
}

hkStreamWriter * hkNativeFileSystem::openWriter(char const * name)
{
    hkStringBuf path;
    hkStreamWriter * writer = new hkStdioStreamWriter(havokToPlatformConvertPath(name, path));
    hkStreamWriter * buffered = new hkBufferedStreamWriter(writer, 4096);
    writer->removeReference();
    return buffered;
}

char const * hkNativeFileSystem::havokToPlatformConvertPath(char const * path, hkStringBuf & result)
{
    return s_havokToPlatformConvert(path, result);
}

hkResult hkNativeFileSystem::listDirectory(char const * path, DirectoryListing & listing)
{
    return s_listDirectory(path, listing);
}

hkStringBuf::~hkStringBuf()
{
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkNativeFileSystem::`RTTI Complete Object Locator'; // "??_R4hkNativeFileSystem@@6B@"
// hkNativeFileSystem::`RTTI Class Hierarchy Descriptor'; // "??_R3hkNativeFileSystem@@8"
// hkNativeFileSystem::`RTTI Base Class Array'; // "??_R2hkNativeFileSystem@@8"
// hkNativeFileSystem::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkNativeFileSystem@@8"
// hkFileSystem::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkFileSystem@@8"
// hkFileSystem::`RTTI Class Hierarchy Descriptor'; // "??_R3hkFileSystem@@8"
// hkFileSystem::`RTTI Base Class Array'; // "??_R2hkFileSystem@@8"
// hkSingleton<class hkFileSystem>::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@?$hkSingleton@VhkFileSystem@@@@8"
// hkSingleton<class hkFileSystem>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkSingleton@VhkFileSystem@@@@8"
// hkSingleton<class hkFileSystem>::`RTTI Base Class Array'; // "??_R2?$hkSingleton@VhkFileSystem@@@@8"
// hkSingleton<class hkFileSystem>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkSingleton@VhkFileSystem@@@@8"
// const hkFileSystem::`RTTI Complete Object Locator'; // "??_R4hkFileSystem@@6B@"
// const hkDummySingleton::`RTTI Complete Object Locator'; // "??_R4hkDummySingleton@@6B@"
// hkDummySingleton::`RTTI Class Hierarchy Descriptor'; // "??_R3hkDummySingleton@@8"
// hkDummySingleton::`RTTI Base Class Array'; // "??_R2hkDummySingleton@@8"
// hkDummySingleton::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkDummySingleton@@8"
// hkSingleton<class hkDummySingleton>::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@?$hkSingleton@VhkDummySingleton@@@@8"
// hkSingleton<class hkDummySingleton>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkSingleton@VhkDummySingleton@@@@8"
// hkSingleton<class hkDummySingleton>::`RTTI Base Class Array'; // "??_R2?$hkSingleton@VhkDummySingleton@@@@8"
// hkSingleton<class hkDummySingleton>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkSingleton@VhkDummySingleton@@@@8"
// class hkNativeFileSystem::`RTTI Type Descriptor'; // "??_R0?AVhkNativeFileSystem@@@8"
// class hkFileSystem::`RTTI Type Descriptor'; // "??_R0?AVhkFileSystem@@@8"
// class hkSingleton<class hkFileSystem>::`RTTI Type Descriptor'; // "??_R0?AV?$hkSingleton@VhkFileSystem@@@@@8"
// class hkDummySingleton::`RTTI Type Descriptor'; // "??_R0?AVhkDummySingleton@@@8"
// class hkSingleton<class hkDummySingleton>::`RTTI Type Descriptor'; // "??_R0?AV?$hkSingleton@VhkDummySingleton@@@@@8"
// public: static class hkDummySingleton *hkSingleton<class hkDummySingleton>::s_instance; // "?s_instance@?$hkSingleton@VhkDummySingleton@@@@2PAVhkDummySingleton@@A"
// class hkBool hkBaseSystemIsInitialized; // "?hkBaseSystemIsInitialized@@3VhkBool@@A"
// class hkBool hkBaseSystemInitVerbose; // "?hkBaseSystemInitVerbose@@3VhkBool@@A"

// void hkGetHardwareInfo(struct hkHardwareInfo &);
// void hkBaseSystem::initSingletons(void);
// void hkBaseSystem::quitSingletons(void);
// enum hkResult hkBaseSystem::init(class hkMemoryRouter *, void (*)(char const *, void *), void *);
// void showHavokBuild(void);
// void showKeycode(char const *);
// enum hkResult hkBaseSystem::initThread(class hkMemoryRouter *);
// enum hkResult hkBaseSystem::quitThread(void);
// enum hkResult hkBaseSystem::quit(void);
// class hkBool hkBaseSystem::isInitialized(void);
// class hkReferencedObject * hkDummySingletoncreate(void);
// public: class hkBool hkBool::operator==(bool) const;
// public: static void * hkReferencedObject::operator new(unsigned int);
// public: hkNativeFileSystem::hkNativeFileSystem(void);
// public: hkFileSystem::hkFileSystem(void);
// public: virtual enum hkResult hkFileSystem::listDirectory(char const *, struct hkFileSystem::DirectoryListing &);
// merged_83EB7248;
// public: virtual hkFileSystem::~hkFileSystem(void);
// public: virtual class hkStreamReader * hkNativeFileSystem::openReader(char const *);
// public: hkStringBuf::hkStringBuf(void);
// private: void hkStringBuf::setLength(int);
// public: void hkArray<char, struct hkContainerTempAllocator>::setSize(int);
// public: class hkMemoryAllocator & hkContainerTempAllocator::get(void *);
// public: class hkMemoryAllocator & hkMemoryRouter::temp(void);
// public: hkInplaceArray<char, 32, struct hkContainerTempAllocator>::hkInplaceArray<char, 32, struct hkContainerTempAllocator>(int);
// public: hkArray<char, struct hkContainerTempAllocator>::hkArray<char, struct hkContainerTempAllocator>(char *, int, int);
// public: static void * hkStreamReader::operator new(unsigned int);
// public: virtual class hkStreamWriter * hkNativeFileSystem::openWriter(char const *);
// public: static char const * hkNativeFileSystem::havokToPlatformConvertPath(char const *, class hkStringBuf &);
// public: virtual enum hkResult hkNativeFileSystem::listDirectory(char const *, struct hkFileSystem::DirectoryListing &);
// public: hkStringBuf::~hkStringBuf(void);
// public: hkInplaceArray<char, 32, struct hkContainerTempAllocator>::~hkInplaceArray<char, 32, struct hkContainerTempAllocator>(void);
// public: hkArray<char, struct hkContainerTempAllocator>::~hkArray<char, struct hkContainerTempAllocator>(void);
// public: void hkArray<char, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// merged_83EB7888;
// public: virtual hkNativeFileSystem::~hkNativeFileSystem(void);
// public: static void hkSingleton<class hkFileSystem>::replaceInstance(class hkFileSystem *);
// protected: hkSingleton<class hkFileSystem>::hkSingleton<class hkFileSystem>(void);
// public: static class hkDummySingleton & hkSingleton<class hkDummySingleton>::getInstance(void);
// public: void hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>::pushBack(struct hkSingletonInitNode *const &);
// public: hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>::hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>(void);
// public: void hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>::pushBack(struct hkSingletonInitNode *const &);
// public: hkInplaceArray<struct hkSingletonInitNode *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkSingletonInitNode *, 128, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkSingletonInitNode *>::hkArrayBase<struct hkSingletonInitNode *>(void);
// public: struct hkSingletonInitNode *& hkArrayBase<struct hkSingletonInitNode *>::operator[](int);
// public: int hkArrayBase<struct hkSingletonInitNode *>::getSize(void) const;
// public: void hkArrayBase<struct hkSingletonInitNode *>::removeAt(int);
// public: void hkArrayBase<struct hkSingletonInitNode *>::_pushBack(class hkMemoryAllocator &, struct hkSingletonInitNode *const &);
// public: hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>::~hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkSingletonInitNode *>::~hkArrayBase<struct hkSingletonInitNode *>(void);
// public: hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>::~hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>(void);
// public: hkInplaceArray<struct hkSingletonInitNode *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkSingletonInitNode *, 128, struct hkContainerHeapAllocator>(int);
// public: hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>::hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>(struct hkSingletonInitNode **, int, int);
// public: void hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// public: hkArrayBase<struct hkSingletonInitNode *>::hkArrayBase<struct hkSingletonInitNode *>(struct hkSingletonInitNode **, int, int);
// public: int hkArrayBase<struct hkSingletonInitNode *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkSingletonInitNode *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkSingletonInitNode *>(struct hkSingletonInitNode **, int, struct hkTraitBool<1>);
// void hkMemUtil::memCpyOneAligned<4, 4>(void *, void const *);
// public: static void hkArrayUtil::constructWithCopy<struct hkSingletonInitNode *>(struct hkSingletonInitNode **, int, struct hkSingletonInitNode *const &, struct hkTraitBool<1>);
// public: void hkArrayBase<struct hkSingletonInitNode *>::clear(void);
// public: hkDummySingleton::hkDummySingleton(void);
// public: virtual void hkDummySingleton::forceLinkage(void);
// merged_83EB8490;
// public: virtual hkDummySingleton::~hkDummySingleton(void);
// protected: hkSingleton<class hkDummySingleton>::hkSingleton<class hkDummySingleton>(void);

//void hkGetHardwareInfo(struct hkHardwareInfo &)
//{
//    mangled_ppc("?hkGetHardwareInfo@@YAXAAUhkHardwareInfo@@@Z");
//};

//void hkBaseSystem::initSingletons(void)
//{
//    mangled_ppc("?initSingletons@hkBaseSystem@@YAXXZ");
//};

//void hkBaseSystem::quitSingletons(void)
//{
//    mangled_ppc("?quitSingletons@hkBaseSystem@@YAXXZ");
//};

//enum hkResult hkBaseSystem::init(class hkMemoryRouter *, void (*)(char const *, void *), void *)
//{
//    mangled_ppc("?init@hkBaseSystem@@YA?AW4hkResult@@PAVhkMemoryRouter@@P6AXPBDPAX@Z2@Z");
//};

//void showHavokBuild(void)
//{
//    mangled_ppc("?showHavokBuild@@YAXXZ");
//};

//void showKeycode(char const *)
//{
//    mangled_ppc("?showKeycode@@YAXPBD@Z");
//};

//enum hkResult hkBaseSystem::initThread(class hkMemoryRouter *)
//{
//    mangled_ppc("?initThread@hkBaseSystem@@YA?AW4hkResult@@PAVhkMemoryRouter@@@Z");
//};

//enum hkResult hkBaseSystem::quitThread(void)
//{
//    mangled_ppc("?quitThread@hkBaseSystem@@YA?AW4hkResult@@XZ");
//};

//enum hkResult hkBaseSystem::quit(void)
//{
//    mangled_ppc("?quit@hkBaseSystem@@YA?AW4hkResult@@XZ");
//};

//class hkBool hkBaseSystem::isInitialized(void)
//{
//    mangled_ppc("?isInitialized@hkBaseSystem@@YA?AVhkBool@@XZ");
//};

//class hkReferencedObject * hkDummySingletoncreate(void)
//{
//    mangled_ppc("?hkDummySingletoncreate@@YAPAVhkReferencedObject@@XZ");
//};

//public: class hkBool hkBool::operator==(bool) const
//{
//    mangled_ppc("??8hkBool@@QBA?AV0@_N@Z");
//};

//public: static void * hkReferencedObject::operator new(unsigned int)
//{
//    mangled_ppc("??2hkReferencedObject@@SAPAXI@Z");
//};

//public: hkNativeFileSystem::hkNativeFileSystem(void)
//{
//    mangled_ppc("??0hkNativeFileSystem@@QAA@XZ");
//};

//public: hkFileSystem::hkFileSystem(void)
//{
//    mangled_ppc("??0hkFileSystem@@QAA@XZ");
//};

//public: virtual enum hkResult hkFileSystem::listDirectory(char const *, struct hkFileSystem::DirectoryListing &)
//{
//    mangled_ppc("?listDirectory@hkFileSystem@@UAA?AW4hkResult@@PBDAAUDirectoryListing@1@@Z");
//};

//merged_83EB7248
//{
//    mangled_ppc("merged_83EB7248");
//};

//public: virtual hkFileSystem::~hkFileSystem(void)
//{
//    mangled_ppc("??1hkFileSystem@@UAA@XZ");
//};

//public: virtual class hkStreamReader * hkNativeFileSystem::openReader(char const *)
//{
//    mangled_ppc("?openReader@hkNativeFileSystem@@UAAPAVhkStreamReader@@PBD@Z");
//};

//public: hkStringBuf::hkStringBuf(void)
//{
//    mangled_ppc("??0hkStringBuf@@QAA@XZ");
//};

//private: void hkStringBuf::setLength(int)
//{
//    mangled_ppc("?setLength@hkStringBuf@@AAAXH@Z");
//};

//public: void hkArray<char, struct hkContainerTempAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@DUhkContainerTempAllocator@@@@QAAXH@Z");
//};

//public: class hkMemoryAllocator & hkContainerTempAllocator::get(void *)
//{
//    mangled_ppc("?get@hkContainerTempAllocator@@QAAAAVhkMemoryAllocator@@PAX@Z");
//};

//public: class hkMemoryAllocator & hkMemoryRouter::temp(void)
//{
//    mangled_ppc("?temp@hkMemoryRouter@@QAAAAVhkMemoryAllocator@@XZ");
//};

//public: hkInplaceArray<char, 32, struct hkContainerTempAllocator>::hkInplaceArray<char, 32, struct hkContainerTempAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@D$0CA@UhkContainerTempAllocator@@@@QAA@H@Z");
//};

//public: hkArray<char, struct hkContainerTempAllocator>::hkArray<char, struct hkContainerTempAllocator>(char *, int, int)
//{
//    mangled_ppc("??0?$hkArray@DUhkContainerTempAllocator@@@@QAA@PADHH@Z");
//};

//public: static void * hkStreamReader::operator new(unsigned int)
//{
//    mangled_ppc("??2hkStreamReader@@SAPAXI@Z");
//};

//public: virtual class hkStreamWriter * hkNativeFileSystem::openWriter(char const *)
//{
//    mangled_ppc("?openWriter@hkNativeFileSystem@@UAAPAVhkStreamWriter@@PBD@Z");
//};

//public: static char const * hkNativeFileSystem::havokToPlatformConvertPath(char const *, class hkStringBuf &)
//{
//    mangled_ppc("?havokToPlatformConvertPath@hkNativeFileSystem@@SAPBDPBDAAVhkStringBuf@@@Z");
//};

//public: virtual enum hkResult hkNativeFileSystem::listDirectory(char const *, struct hkFileSystem::DirectoryListing &)
//{
//    mangled_ppc("?listDirectory@hkNativeFileSystem@@UAA?AW4hkResult@@PBDAAUDirectoryListing@hkFileSystem@@@Z");
//};

//public: hkStringBuf::~hkStringBuf(void)
//{
//    mangled_ppc("??1hkStringBuf@@QAA@XZ");
//};

//public: hkInplaceArray<char, 32, struct hkContainerTempAllocator>::~hkInplaceArray<char, 32, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@D$0CA@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkArray<char, struct hkContainerTempAllocator>::~hkArray<char, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@DUhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: void hkArray<char, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@DUhkContainerTempAllocator@@@@QAAXXZ");
//};

//merged_83EB7888
//{
//    mangled_ppc("merged_83EB7888");
//};

//public: virtual hkNativeFileSystem::~hkNativeFileSystem(void)
//{
//    mangled_ppc("??1hkNativeFileSystem@@UAA@XZ");
//};

//public: static void hkSingleton<class hkFileSystem>::replaceInstance(class hkFileSystem *)
//{
//    mangled_ppc("?replaceInstance@?$hkSingleton@VhkFileSystem@@@@SAXPAVhkFileSystem@@@Z");
//};

//protected: hkSingleton<class hkFileSystem>::hkSingleton<class hkFileSystem>(void)
//{
//    mangled_ppc("??0?$hkSingleton@VhkFileSystem@@@@IAA@XZ");
//};

//public: static class hkDummySingleton & hkSingleton<class hkDummySingleton>::getInstance(void)
//{
//    mangled_ppc("?getInstance@?$hkSingleton@VhkDummySingleton@@@@SAAAVhkDummySingleton@@XZ");
//};

//public: void hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>::pushBack(struct hkSingletonInitNode *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUhkSingletonInitNode@@UhkContainerHeapAllocator@@@@QAAXABQAUhkSingletonInitNode@@@Z");
//};

//public: hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>::hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAUhkSingletonInitNode@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>::pushBack(struct hkSingletonInitNode *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUhkSingletonInitNode@@UhkContainerTempAllocator@@@@QAAXABQAUhkSingletonInitNode@@@Z");
//};

//public: hkInplaceArray<struct hkSingletonInitNode *, 128, struct hkContainerHeapAllocator>::~hkInplaceArray<struct hkSingletonInitNode *, 128, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkInplaceArray@PAUhkSingletonInitNode@@$0IA@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkSingletonInitNode *>::hkArrayBase<struct hkSingletonInitNode *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUhkSingletonInitNode@@@@QAA@XZ");
//};

//public: struct hkSingletonInitNode *& hkArrayBase<struct hkSingletonInitNode *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAUhkSingletonInitNode@@@@QAAAAPAUhkSingletonInitNode@@H@Z");
//};

//public: int hkArrayBase<struct hkSingletonInitNode *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUhkSingletonInitNode@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkSingletonInitNode *>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@PAUhkSingletonInitNode@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkSingletonInitNode *>::_pushBack(class hkMemoryAllocator &, struct hkSingletonInitNode *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAUhkSingletonInitNode@@@@QAAXAAVhkMemoryAllocator@@ABQAUhkSingletonInitNode@@@Z");
//};

//public: hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>::~hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUhkSingletonInitNode@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkSingletonInitNode *>::~hkArrayBase<struct hkSingletonInitNode *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUhkSingletonInitNode@@@@QAA@XZ");
//};

//public: hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>::~hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUhkSingletonInitNode@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkInplaceArray<struct hkSingletonInitNode *, 128, struct hkContainerHeapAllocator>::hkInplaceArray<struct hkSingletonInitNode *, 128, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@PAUhkSingletonInitNode@@$0IA@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>::hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>(struct hkSingletonInitNode **, int, int)
//{
//    mangled_ppc("??0?$hkArray@PAUhkSingletonInitNode@@UhkContainerHeapAllocator@@@@QAA@PAPAUhkSingletonInitNode@@HH@Z");
//};

//public: void hkArray<struct hkSingletonInitNode *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUhkSingletonInitNode@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkSingletonInitNode *, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUhkSingletonInitNode@@UhkContainerTempAllocator@@@@QAAXXZ");
//};

//public: hkArrayBase<struct hkSingletonInitNode *>::hkArrayBase<struct hkSingletonInitNode *>(struct hkSingletonInitNode **, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUhkSingletonInitNode@@@@QAA@PAPAUhkSingletonInitNode@@HH@Z");
//};

//public: int hkArrayBase<struct hkSingletonInitNode *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUhkSingletonInitNode@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkSingletonInitNode *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUhkSingletonInitNode@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkSingletonInitNode *>(struct hkSingletonInitNode **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUhkSingletonInitNode@@@hkArrayUtil@@SAXPAPAUhkSingletonInitNode@@HU?$hkTraitBool@$00@@@Z");
//};

//void hkMemUtil::memCpyOneAligned<4, 4>(void *, void const *)
//{
//    mangled_ppc("??$memCpyOneAligned@$03$03@hkMemUtil@@YAXPAXPBX@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkSingletonInitNode *>(struct hkSingletonInitNode **, int, struct hkSingletonInitNode *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAUhkSingletonInitNode@@@hkArrayUtil@@SAXPAPAUhkSingletonInitNode@@HABQAU1@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<struct hkSingletonInitNode *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUhkSingletonInitNode@@@@QAAXXZ");
//};

//public: hkDummySingleton::hkDummySingleton(void)
//{
//    mangled_ppc("??0hkDummySingleton@@QAA@XZ");
//};

//public: virtual void hkDummySingleton::forceLinkage(void)
//{
//    mangled_ppc("?forceLinkage@hkDummySingleton@@UAAXXZ");
//};

//merged_83EB8490
//{
//    mangled_ppc("merged_83EB8490");
//};

//public: virtual hkDummySingleton::~hkDummySingleton(void)
//{
//    mangled_ppc("??1hkDummySingleton@@UAA@XZ");
//};

//protected: hkSingleton<class hkDummySingleton>::hkSingleton<class hkDummySingleton>(void)
//{
//    mangled_ppc("??0?$hkSingleton@VhkDummySingleton@@@@IAA@XZ");
//};

