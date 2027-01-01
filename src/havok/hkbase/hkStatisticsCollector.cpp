/* ---------- headers */
#include "havok\hkbase\hkClass.h"
#include "havok\hkbase\hkMemoryRouter.h"
#include "havok\hkbase\hkString.h"
#include "havok\hkbase\hkStringBuf.h"
#include "havok\hkbase\hkStringPtr.h"
#include "havok\hkbase\hkVtableClassRegistry.h"


#include "havok\hkbase\hkStatisticsCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */
hkStatisticsCollector::hkStatisticsCollector(hkVtableClassRegistry * registry) :
    m_registry(registry),
    m_useClassSize(false)
{
}

hkClass const * hkStatisticsCollector::findClassType(hkReferencedObject const * object)
{
    if (!object)
    {
        return HK_NULL;
    }
    if (hkClass const * cls = object->getClassType())
    {
        return cls;
    }
    if (m_registry)
    {
        if (hkClass const * registered = m_registry->getClassFromVirtualInstance(object))
        {
            return registered;
        }
    }
    return HK_NULL;
}

hkStatisticsCollector::~hkStatisticsCollector()
{
    m_currentObject = HK_NULL;
}

int hkStatisticsCollector::getAllocatedSize(void const * ptr, int size)
{
    return hkMemoryRouter::getInstance().heap().getAllocatedSize(ptr, size);
}

void hkStatisticsCollector::addNormalChunk(char const * name, void const * ptr, int size, int allocated)
{
    if (size > 0 && allocated == 0)
    {
        allocated = getAllocatedSize(ptr, size);
    }
    addChunk(MEMORY_NORMAL, name, ptr, size, allocated);
}

void hkStatisticsCollector::addObjectChunk(char const * name, void const * ptr, int size, int allocated)
{
    if (size > 0 && allocated == 0)
    {
        allocated = getAllocatedSize(ptr, size);
    }
    addChunk(MEMORY_OBJECT, name, ptr, size, allocated);
}

void hkStatisticsCollector::addStringPtr(char const * name, hkStringPtr const & string)
{
    char const * text = string.cString();
    if (text)
    {
        int length = hkString::strLen(text);
        addChunk(MEMORY_ARRAY, name, text, length, getAllocatedSize(text, length));
    }
}

int hkStatisticsCollector::getReferencedObjectSize(hkReferencedObject const * object)
{
    int size = object->m_memSizeAndFlags & 0x7fff;
    if (size == 0 && m_useClassSize)
    {
        hkClass const * cls = m_registry->getClassFromVirtualInstance(object);
        if (cls)
        {
            size = cls->getObjectSize();
        }
        else
        {
            size = 0;
        }
    }
    return size;
}

void hkStatisticsCollector::addReferencedObjectMemory(hkReferencedObject const * object, int flags)
{
    if (flags & OBJECT_IS_EMBEDDED)
    {
        return;
    }
    int size = getReferencedObjectSize(object);
    int allocatedSize = hkMemoryRouter::getInstance().heap().getAllocatedSize(object, size);
    addChunk(MEMORY_OBJECT, HK_NULL, object, size, allocatedSize);
}

void hkStatisticsCollector::addObjectMemory(hkClass const & cls, void const * object, int flags)
{
    if (flags & OBJECT_IS_EMBEDDED)
    {
        return;
    }
    int size = cls.getObjectSize();
    int allocatedSize = hkMemoryRouter::getInstance().heap().getAllocatedSize(object, size);
    addChunk(MEMORY_OBJECT, HK_NULL, object, size, allocatedSize);
}

char const * hkStatisticsCollector::memoryTypeToCstring(MemoryType type)
{
    switch (type)
    {
    case MEMORY_OBJECT: return "Object ";
    case MEMORY_NORMAL: return "Normal ";
    case MEMORY_ALLOCATED: return "Alloc'd";
    case MEMORY_ARRAY: return "Array  ";
    case MEMORY_OTHER: return "Other  ";
    default: return "Unknown";
    }
}

void hkStatisticsCollector::memorySizeToText(int size, hkStringBuf & text)
{
    if (size < 1024)
    {
        text.printf("%i Bytes", size);
    }
    else if (size < 10 * 1024)
    {
        text.printf("%.1f Kb", size / 1024.0f);
    }
    else if (size < 1024 * 1024)
    {
        text.printf("%i Kb", size / 1024);
    }
    else
    {
        text.printf("%.2f Mb", size / (1024.0f * 1024.0f));
    }
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkStatisticsCollector::`RTTI Complete Object Locator'; // "??_R4hkStatisticsCollector@@6B@"
// hkStatisticsCollector::`RTTI Class Hierarchy Descriptor'; // "??_R3hkStatisticsCollector@@8"
// hkStatisticsCollector::`RTTI Base Class Array'; // "??_R2hkStatisticsCollector@@8"
// hkStatisticsCollector::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkStatisticsCollector@@8"
// class hkStatisticsCollector::`RTTI Type Descriptor'; // "??_R0?AVhkStatisticsCollector@@@8"

// public: hkStatisticsCollector::hkStatisticsCollector(class hkVtableClassRegistry *);
// public: class hkClass const * hkStatisticsCollector::findClassType(class hkReferencedObject const *);
// public: virtual hkStatisticsCollector::~hkStatisticsCollector(void);
// public: static int hkStatisticsCollector::getAllocatedSize(void const *, int);
// public: void hkStatisticsCollector::addNormalChunk(char const *, void const *, int, int);
// public: void hkStatisticsCollector::addObjectChunk(char const *, void const *, int, int);
// public: void hkStatisticsCollector::addStringPtr(char const *, class hkStringPtr const &);
// public: int hkStatisticsCollector::getReferencedObjectSize(class hkReferencedObject const *);
// protected: void hkStatisticsCollector::addReferencedObjectMemory(class hkReferencedObject const *, int);
// protected: void hkStatisticsCollector::addObjectMemory(class hkClass const &, void const *, int);
// public: static char const * hkStatisticsCollector::memoryTypeToCstring(enum hkStatisticsCollector::MemoryType);
// public: static void hkStatisticsCollector::memorySizeToText(int, class hkStringBuf &);
// merged_83EF9670;

//public: hkStatisticsCollector::hkStatisticsCollector(class hkVtableClassRegistry *)
//{
//    mangled_ppc("??0hkStatisticsCollector@@QAA@PAVhkVtableClassRegistry@@@Z");
//};

//public: class hkClass const * hkStatisticsCollector::findClassType(class hkReferencedObject const *)
//{
//    mangled_ppc("?findClassType@hkStatisticsCollector@@QAAPBVhkClass@@PBVhkReferencedObject@@@Z");
//};

//public: virtual hkStatisticsCollector::~hkStatisticsCollector(void)
//{
//    mangled_ppc("??1hkStatisticsCollector@@UAA@XZ");
//};

//public: static int hkStatisticsCollector::getAllocatedSize(void const *, int)
//{
//    mangled_ppc("?getAllocatedSize@hkStatisticsCollector@@SAHPBXH@Z");
//};

//public: void hkStatisticsCollector::addNormalChunk(char const *, void const *, int, int)
//{
//    mangled_ppc("?addNormalChunk@hkStatisticsCollector@@QAAXPBDPBXHH@Z");
//};

//public: void hkStatisticsCollector::addObjectChunk(char const *, void const *, int, int)
//{
//    mangled_ppc("?addObjectChunk@hkStatisticsCollector@@QAAXPBDPBXHH@Z");
//};

//public: void hkStatisticsCollector::addStringPtr(char const *, class hkStringPtr const &)
//{
//    mangled_ppc("?addStringPtr@hkStatisticsCollector@@QAAXPBDABVhkStringPtr@@@Z");
//};

//public: int hkStatisticsCollector::getReferencedObjectSize(class hkReferencedObject const *)
//{
//    mangled_ppc("?getReferencedObjectSize@hkStatisticsCollector@@QAAHPBVhkReferencedObject@@@Z");
//};

//protected: void hkStatisticsCollector::addReferencedObjectMemory(class hkReferencedObject const *, int)
//{
//    mangled_ppc("?addReferencedObjectMemory@hkStatisticsCollector@@IAAXPBVhkReferencedObject@@H@Z");
//};

//protected: void hkStatisticsCollector::addObjectMemory(class hkClass const &, void const *, int)
//{
//    mangled_ppc("?addObjectMemory@hkStatisticsCollector@@IAAXABVhkClass@@PBXH@Z");
//};

//public: static char const * hkStatisticsCollector::memoryTypeToCstring(enum hkStatisticsCollector::MemoryType)
//{
//    mangled_ppc("?memoryTypeToCstring@hkStatisticsCollector@@SAPBDW4MemoryType@1@@Z");
//};

//public: static void hkStatisticsCollector::memorySizeToText(int, class hkStringBuf &)
//{
//    mangled_ppc("?memorySizeToText@hkStatisticsCollector@@SAXHAAVhkStringBuf@@@Z");
//};

//merged_83EF9670
//{
//    mangled_ppc("merged_83EF9670");
//};

