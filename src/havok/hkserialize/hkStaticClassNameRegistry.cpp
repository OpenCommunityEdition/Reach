/* ---------- headers */

#include "havok\hkserialize\hkStaticClassNameRegistry.h"
#include "havok\hkbase\hkClass.h"
#include "havok\hkbase\hkString.h"
#include "havok\hkserialize\hkVersionUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkStaticClassNameRegistry::hkStaticClassNameRegistry(hkClass * const * classes, int classVersion, char const * name)
{
    m_classes = classes;
    m_classVersion = classVersion;
    m_ready = 0;
    m_name = name;
}

hkStaticClassNameRegistry::hkStaticClassNameRegistry(hkClass const * const * classes, int classVersion, char const * name)
{
    m_classes = classes;
    m_classVersion = classVersion;
    m_ready = 1;
    m_name = name;
}

char const * hkStaticClassNameRegistry::getName() const
{
    return m_name;
}

void hkStaticClassNameRegistry::getClasses(hkArray<hkClass const *> & classes) const
{
    checkIfReady();
    int count = 0;
    for (int i = 0; m_classes[i]; ++i)
    {
        ++count;
    }
    hkClass const ** dest = classes.expandBy(count);
    for (int i = 0; m_classes[i]; ++i)
    {
        dest[i] = m_classes[i];
    }
}

hkClass const * hkStaticClassNameRegistry::getClassByName(char const * name) const
{
    checkIfReady();
    for (int i = 0; m_classes[i]; ++i)
    {
        if (hkString::strCmp(name, m_classes[i]->getName()) == 0)
        {
            return m_classes[i];
        }
    }
    return HK_NULL;
}

void hkStaticClassNameRegistry::checkIfReady() const
{
    if (!m_ready)
    {
        hkVersionUtil::recomputeClassMemberOffsets(const_cast<hkClass * const *>(m_classes), m_classVersion);
        m_ready = 1;
    }
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkStaticClassNameRegistry::`RTTI Complete Object Locator'; // "??_R4hkStaticClassNameRegistry@@6B@"
// hkStaticClassNameRegistry::`RTTI Class Hierarchy Descriptor'; // "??_R3hkStaticClassNameRegistry@@8"
// hkStaticClassNameRegistry::`RTTI Base Class Array'; // "??_R2hkStaticClassNameRegistry@@8"
// hkStaticClassNameRegistry::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkStaticClassNameRegistry@@8"
// class hkStaticClassNameRegistry::`RTTI Type Descriptor'; // "??_R0?AVhkStaticClassNameRegistry@@@8"

// public: hkStaticClassNameRegistry::hkStaticClassNameRegistry(class hkClass *const *, int, char const *);
// public: hkStaticClassNameRegistry::hkStaticClassNameRegistry(class hkClass const *const *, int, char const *);
// public: virtual char const * hkStaticClassNameRegistry::getName(void) const;
// public: virtual void hkStaticClassNameRegistry::getClasses(class hkArray<class hkClass const *, struct hkContainerHeapAllocator> &) const;
// public: virtual class hkClass const * hkStaticClassNameRegistry::getClassByName(char const *) const;
// private: void hkStaticClassNameRegistry::checkIfReady(void) const;
// merged_846EA288;
// public: class hkClass const ** hkArray<class hkClass const *, struct hkContainerHeapAllocator>::expandBy(int);
// public: class hkClass const ** hkArrayBase<class hkClass const *>::_expandBy(class hkMemoryAllocator &, int);
// public: void hkArrayBase<class hkClass const *>::_reserve(class hkMemoryAllocator &, int);

//public: hkStaticClassNameRegistry::hkStaticClassNameRegistry(class hkClass *const *, int, char const *)
//{
//    mangled_ppc("??0hkStaticClassNameRegistry@@QAA@PBQAVhkClass@@HPBD@Z");
//};

//public: hkStaticClassNameRegistry::hkStaticClassNameRegistry(class hkClass const *const *, int, char const *)
//{
//    mangled_ppc("??0hkStaticClassNameRegistry@@QAA@PBQBVhkClass@@HPBD@Z");
//};

//public: virtual char const * hkStaticClassNameRegistry::getName(void) const
//{
//    mangled_ppc("?getName@hkStaticClassNameRegistry@@UBAPBDXZ");
//};

//public: virtual void hkStaticClassNameRegistry::getClasses(class hkArray<class hkClass const *, struct hkContainerHeapAllocator> &) const
//{
//    mangled_ppc("?getClasses@hkStaticClassNameRegistry@@UBAXAAV?$hkArray@PBVhkClass@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual class hkClass const * hkStaticClassNameRegistry::getClassByName(char const *) const
//{
//    mangled_ppc("?getClassByName@hkStaticClassNameRegistry@@UBAPBVhkClass@@PBD@Z");
//};

//private: void hkStaticClassNameRegistry::checkIfReady(void) const
//{
//    mangled_ppc("?checkIfReady@hkStaticClassNameRegistry@@ABAXXZ");
//};

//merged_846EA288
//{
//    mangled_ppc("merged_846EA288");
//};

//public: class hkClass const ** hkArray<class hkClass const *, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@PBVhkClass@@UhkContainerHeapAllocator@@@@QAAPAPBVhkClass@@H@Z");
//};

//public: class hkClass const ** hkArrayBase<class hkClass const *>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@PBVhkClass@@@@QAAPAPBVhkClass@@AAVhkMemoryAllocator@@H@Z");
//};

//public: void hkArrayBase<class hkClass const *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PBVhkClass@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

