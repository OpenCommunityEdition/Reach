/* ---------- headers */

#include "havok\hkvisualize\hkProcessFactory.h"

#include "havok/hkbase/hkSingletonInline.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\hkProcessFactory.cpp"

/* ---------- definitions */

/* ---------- prototypes */

hkReferencedObject * hkProcessFactorycreate();

/* ---------- globals */

template<> hkProcessFactory * hkSingleton<hkProcessFactory>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkProcessFactory(
    "hkProcessFactory", hkProcessFactorycreate, reinterpret_cast<void **>(&hkSingleton<hkProcessFactory>::s_instance));

/* ---------- public code */

hkProcessFactory::hkProcessFactory()
    : m_freeTag(0)
{
    m_lock = new hkCriticalSection(2000);
}

hkProcessFactory::~hkProcessFactory()
{
    delete m_lock;
}

int hkProcessFactory::registerProcess(char const * name, CreateFunction create)
{
    ProcessIdPair * pair = HK_NULL;
    m_lock->enter();
    for (int i = 0; i < m_name2creationFunction.getSize(); ++i)
    {
        if (m_name2creationFunction[i].m_name == name)
        {
            pair = &m_name2creationFunction[i];
            if (m_name2creationFunction[i].m_create != create)
            {
#line 42
                HK_ASSERT2(0x7ce319a1, 0, "You are trying to register two different process with the same name - only the first instance will be used");
            }
            break;
        }
    }
    if (!pair)
    {
        pair = m_name2creationFunction.expandBy(1);
        pair->m_name = name;
        pair->m_create = create;
        pair->m_tag = m_freeTag++;
    }
    m_lock->leave();
    return pair->m_tag;
}

char const * hkProcessFactory::getProcessName(int tag)
{
    m_lock->enter();
    char const * name = m_name2creationFunction[tag].m_name.cString();
    m_lock->leave();
    return name;
}

int hkProcessFactory::getProcessId(char const * name)
{
    m_lock->enter();
    for (int i = 0; i < m_name2creationFunction.getSize(); ++i)
    {
        ProcessIdPair const & pair = m_name2creationFunction[i];
        if (pair.m_name == name)
        {
            m_lock->leave();
            return i;
        }
    }
    m_lock->leave();
    return -1;
}

hkProcess * hkProcessFactory::createProcess(int tag, hkArray<hkProcessContext *> & contexts)
{
    hkCriticalSectionLock processLock(m_lock);
#line 90
    HK_ASSERT2(0x7ce319a2, (tag >=0) && (tag < m_freeTag) && (tag < m_name2creationFunction.getSize()), "VDB: Process tag out of range");
    hkProcess * p = m_name2creationFunction[tag].m_create(contexts);
    return p;
}

hkProcess * hkProcessFactory::createProcess(char const * name, hkArray<hkProcessContext *> & contexts)
{
    hkCriticalSectionLock lock(m_lock);
    int tag = getProcessId(name);
    return tag < 0 ? HK_NULL : createProcess(tag, contexts);
}

hkReferencedObject * hkProcessFactorycreate()
{
    return new hkProcessFactory();
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkProcessFactory::`RTTI Complete Object Locator'; // "??_R4hkProcessFactory@@6B@"
// hkProcessFactory::`RTTI Class Hierarchy Descriptor'; // "??_R3hkProcessFactory@@8"
// hkProcessFactory::`RTTI Base Class Array'; // "??_R2hkProcessFactory@@8"
// hkProcessFactory::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkProcessFactory@@8"
// hkSingleton<class hkProcessFactory>::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@?$hkSingleton@VhkProcessFactory@@@@8"
// hkSingleton<class hkProcessFactory>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkSingleton@VhkProcessFactory@@@@8"
// hkSingleton<class hkProcessFactory>::`RTTI Base Class Array'; // "??_R2?$hkSingleton@VhkProcessFactory@@@@8"
// hkSingleton<class hkProcessFactory>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkSingleton@VhkProcessFactory@@@@8"
// class hkProcessFactory::`RTTI Type Descriptor'; // "??_R0?AVhkProcessFactory@@@8"
// class hkSingleton<class hkProcessFactory>::`RTTI Type Descriptor'; // "??_R0?AV?$hkSingleton@VhkProcessFactory@@@@@8"
// public: static class hkProcessFactory *hkSingleton<class hkProcessFactory>::s_instance; // "?s_instance@?$hkSingleton@VhkProcessFactory@@@@2PAVhkProcessFactory@@A"

// public: hkProcessFactory::hkProcessFactory(void);
// public: virtual hkProcessFactory::~hkProcessFactory(void);
// public: int hkProcessFactory::registerProcess(char const *, class hkProcess * (*)(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &));
// public: char const * hkProcessFactory::getProcessName(int);
// public: int hkProcessFactory::getProcessId(char const *);
// public: class hkProcess * hkProcessFactory::createProcess(int, class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> &);
// public: class hkProcess * hkProcessFactory::createProcess(char const *, class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> &);
// class hkReferencedObject * hkProcessFactorycreate(void);
// merged_8481BFB8;
// public: static void hkProcessFactory::operator delete(void *);
// protected: hkSingleton<class hkProcessFactory>::hkSingleton<class hkProcessFactory>(void);
// public: hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>::hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>(void);
// public: struct hkProcessFactory::ProcessIdPair * hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>::expandBy(int);
// public: hkArrayBase<struct hkProcessFactory::ProcessIdPair>::hkArrayBase<struct hkProcessFactory::ProcessIdPair>(void);
// public: struct hkProcessFactory::ProcessIdPair & hkArrayBase<struct hkProcessFactory::ProcessIdPair>::operator[](int);
// public: int hkArrayBase<struct hkProcessFactory::ProcessIdPair>::getSize(void) const;
// public: struct hkProcessFactory::ProcessIdPair * hkArrayBase<struct hkProcessFactory::ProcessIdPair>::_expandBy(class hkMemoryAllocator &, int);
// public: hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>::~hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkProcessFactory::ProcessIdPair>::~hkArrayBase<struct hkProcessFactory::ProcessIdPair>(void);
// public: void hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkProcessFactory::ProcessIdPair>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkProcessFactory::ProcessIdPair>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::construct<struct hkProcessFactory::ProcessIdPair>(struct hkProcessFactory::ProcessIdPair *, int, struct hkTraitBool<0>);
// public: hkProcessFactory::ProcessIdPair::ProcessIdPair(void);
// public: int hkArrayBase<struct hkProcessFactory::ProcessIdPair>::getCapacity(void) const;
// public: void hkArrayBase<struct hkProcessFactory::ProcessIdPair>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkProcessFactory::ProcessIdPair>(struct hkProcessFactory::ProcessIdPair *, int, struct hkTraitBool<0>);
// public: void * hkProcessFactory::ProcessIdPair::`scalar deleting destructor'(unsigned int);
// public: static void hkProcessFactory::ProcessIdPair::operator delete(void *);
// public: hkProcessFactory::ProcessIdPair::~ProcessIdPair(void);
// public: static void * hkProcessFactory::operator new(unsigned int);

//public: hkProcessFactory::hkProcessFactory(void)
//{
//    mangled_ppc("??0hkProcessFactory@@QAA@XZ");
//};

//public: virtual hkProcessFactory::~hkProcessFactory(void)
//{
//    mangled_ppc("??1hkProcessFactory@@UAA@XZ");
//};

//public: int hkProcessFactory::registerProcess(char const *, class hkProcess * (*)(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &))
//{
//    mangled_ppc("?registerProcess@hkProcessFactory@@QAAHPBDP6APAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z@Z");
//};

//public: char const * hkProcessFactory::getProcessName(int)
//{
//    mangled_ppc("?getProcessName@hkProcessFactory@@QAAPBDH@Z");
//};

//public: int hkProcessFactory::getProcessId(char const *)
//{
//    mangled_ppc("?getProcessId@hkProcessFactory@@QAAHPBD@Z");
//};

//public: class hkProcess * hkProcessFactory::createProcess(int, class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?createProcess@hkProcessFactory@@QAAPAVhkProcess@@HAAV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: class hkProcess * hkProcessFactory::createProcess(char const *, class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?createProcess@hkProcessFactory@@QAAPAVhkProcess@@PBDAAV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//class hkReferencedObject * hkProcessFactorycreate(void)
//{
//    mangled_ppc("?hkProcessFactorycreate@@YAPAVhkReferencedObject@@XZ");
//};

//merged_8481BFB8
//{
//    mangled_ppc("merged_8481BFB8");
//};

//public: static void hkProcessFactory::operator delete(void *)
//{
//    mangled_ppc("??3hkProcessFactory@@SAXPAX@Z");
//};

//protected: hkSingleton<class hkProcessFactory>::hkSingleton<class hkProcessFactory>(void)
//{
//    mangled_ppc("??0?$hkSingleton@VhkProcessFactory@@@@IAA@XZ");
//};

//public: hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>::hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UProcessIdPair@hkProcessFactory@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: struct hkProcessFactory::ProcessIdPair * hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@UProcessIdPair@hkProcessFactory@@UhkContainerHeapAllocator@@@@QAAPAUProcessIdPair@hkProcessFactory@@H@Z");
//};

//public: hkArrayBase<struct hkProcessFactory::ProcessIdPair>::hkArrayBase<struct hkProcessFactory::ProcessIdPair>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QAA@XZ");
//};

//public: struct hkProcessFactory::ProcessIdPair & hkArrayBase<struct hkProcessFactory::ProcessIdPair>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QAAAAUProcessIdPair@hkProcessFactory@@H@Z");
//};

//public: int hkArrayBase<struct hkProcessFactory::ProcessIdPair>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QBAHXZ");
//};

//public: struct hkProcessFactory::ProcessIdPair * hkArrayBase<struct hkProcessFactory::ProcessIdPair>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QAAPAUProcessIdPair@hkProcessFactory@@AAVhkMemoryAllocator@@H@Z");
//};

//public: hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>::~hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UProcessIdPair@hkProcessFactory@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkProcessFactory::ProcessIdPair>::~hkArrayBase<struct hkProcessFactory::ProcessIdPair>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QAA@XZ");
//};

//public: void hkArray<struct hkProcessFactory::ProcessIdPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UProcessIdPair@hkProcessFactory@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkProcessFactory::ProcessIdPair>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkProcessFactory::ProcessIdPair>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::construct<struct hkProcessFactory::ProcessIdPair>(struct hkProcessFactory::ProcessIdPair *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UProcessIdPair@hkProcessFactory@@@hkArrayUtil@@SAXPAUProcessIdPair@hkProcessFactory@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: hkProcessFactory::ProcessIdPair::ProcessIdPair(void)
//{
//    mangled_ppc("??0ProcessIdPair@hkProcessFactory@@QAA@XZ");
//};

//public: int hkArrayBase<struct hkProcessFactory::ProcessIdPair>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkProcessFactory::ProcessIdPair>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UProcessIdPair@hkProcessFactory@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkProcessFactory::ProcessIdPair>(struct hkProcessFactory::ProcessIdPair *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UProcessIdPair@hkProcessFactory@@@hkArrayUtil@@SAXPAUProcessIdPair@hkProcessFactory@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void * hkProcessFactory::ProcessIdPair::`scalar deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_GProcessIdPair@hkProcessFactory@@QAAPAXI@Z");
//};

//public: static void hkProcessFactory::ProcessIdPair::operator delete(void *)
//{
//    mangled_ppc("??3ProcessIdPair@hkProcessFactory@@SAXPAX@Z");
//};

//public: hkProcessFactory::ProcessIdPair::~ProcessIdPair(void)
//{
//    mangled_ppc("??1ProcessIdPair@hkProcessFactory@@QAA@XZ");
//};

//public: static void * hkProcessFactory::operator new(unsigned int)
//{
//    mangled_ppc("??2hkProcessFactory@@SAPAXI@Z");
//};

