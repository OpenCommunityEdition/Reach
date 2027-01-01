/* ---------- headers */

#include "havok\hkserialize\hkPackfileObjectUpdateTracker.h"

#define __FILE_HAVOK__ ".\\Version\\hkPackfileObjectUpdateTracker.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkPackfileObjectUpdateTracker::hkPackfileObjectUpdateTracker(hkPackfileData * data)
    : m_data(data), m_topLevelObject(HK_NULL)
{
    m_data->addReference();
}

hkPackfileObjectUpdateTracker::~hkPackfileObjectUpdateTracker()
{
    m_data->removeReference();
}

void hkPackfileObjectUpdateTracker::setTopLevelObject(void * topLevel, char const * topClass)
{
#line 25
    HK_ASSERT(0x53409994, topLevel!= HK_NULL);
    HK_ASSERT(0x53409995, topClass != HK_NULL);
    HK_ASSERT(0x53409996, m_topLevelObject == HK_NULL);
    m_topLevelObject = topLevel;
    m_finish.insert(topLevel, topClass);
    objectPointedBy(m_topLevelObject, &m_topLevelObject);
}

char const * hkPackfileObjectUpdateTracker::getTopLevelClassName()
{
#line 35
    HK_ASSERT(0x22151a55, m_topLevelObject != HK_NULL);
    return m_finish.getWithDefault(m_topLevelObject, HK_NULL);
}

void hkPackfileObjectUpdateTracker::addAllocation(void * p)
{
    m_data->addAllocation(p);
}

void hkPackfileObjectUpdateTracker::addChunk(void * p, int bytes, HK_MEMORY_CLASS memoryClass)
{
    m_data->addChunk(p, bytes, memoryClass);
}

void hkPackfileObjectUpdateTracker::objectPointedBy(void * obj, void * loc)
{
    if (hkSerializeLog)
    {
        hkSerializeLog->printf("TrackObjectPointedBy(obj=0x%p,loc=0x%p)\n", obj, loc);
    }
    void * oldObject = *static_cast<void **>(loc);
    if (oldObject)
    {
        for (int i = m_pointers.getFirstIndex(oldObject); i != -1; i = m_pointers.getNextIndex(i))
        {
            if (m_pointers.getValue(i) == loc)
            {
                if (obj == oldObject)
                {
                    return;
                }
                m_pointers.removeByIndex(oldObject, i);
                break;
            }
        }
    }
    if (obj)
    {
        m_pointers.insert(obj, loc);
    }
    *static_cast<void **>(loc) = obj;
}

void hkPackfileObjectUpdateTracker::replaceObject(void * oldObject, void * newObject, hkClass const * newClass)
{
#line 79
    HK_ASSERT(0x2ab05659, oldObject);
    if (hkSerializeLog)
    {
        hkSerializeLog->printf("TrackReplaceObject(oldObj=0x%p,newObj=0x%p,klassname=\"%s\")\n",
            oldObject, newObject, newClass ? newClass->getName() : "");
    }
    int newIndex;
    {
        const int firstIndex = m_pointers.getFirstIndex(oldObject);
        newIndex = newObject ? m_pointers.getFirstIndex(newObject) : -1;

        for (int i = firstIndex; i != -1; i = m_pointers.getNextIndex(i))
        {
            void * ptrOldObject = m_pointers.getValue(i);
#line 87
            HK_ASSERT2(0x7fe24edd, *static_cast<void**>(ptrOldObject) == oldObject,
                "Expected 0x" << oldObject << " at 0x" << ptrOldObject << " (0x" << *static_cast<void **>(ptrOldObject) << ").");
            *static_cast<void **>(ptrOldObject) = newObject;
            if (newIndex != -1)
            {
                for (int j = newIndex; j != -1; j = m_pointers.getNextIndex(j))
                {
                    void * ptrNewObject = m_pointers.getValue(j);
#line 99
                    HK_ASSERT(0x6f42cb23, ptrNewObject != ptrOldObject);
                }
                m_pointers.insert(newObject, ptrOldObject);
            }
        }

        if (newIndex != -1 || !newObject)
        {
            m_pointers.removeKey(oldObject);
        }
        else if (firstIndex != -1)
        {
            m_pointers.changeKey(oldObject, newObject);
        }
    }

    for (int i = 0; i < m_data->m_exports.getSize(); ++i)
    {
        if (m_data->m_exports[i].m_data == oldObject)
        {
            m_data->m_exports[i].m_data = newObject;
        }
    }
    removeFinish(oldObject);
    if (newClass)
    {
        addFinish(newObject, newClass->getName());
    }
}

void hkPackfileObjectUpdateTracker::addFinish(void * newObject, char const * className)
{
#line 134
    HK_ASSERT(0x567037f2, m_finish.hasKey(newObject) == false);
    m_finish.insert(newObject, className);
}

void hkPackfileObjectUpdateTracker::removeFinish(void * object)
{
    m_finish.remove(object);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkPackfileObjectUpdateTracker::`RTTI Complete Object Locator'; // "??_R4hkPackfileObjectUpdateTracker@@6B@"

// public: hkPackfileObjectUpdateTracker::hkPackfileObjectUpdateTracker(class hkPackfileData *);
// public: virtual hkPackfileObjectUpdateTracker::~hkPackfileObjectUpdateTracker(void);
// public: void hkPackfileObjectUpdateTracker::setTopLevelObject(void *, char const *);
// public: char const * hkPackfileObjectUpdateTracker::getTopLevelClassName(void);
// public: virtual void hkPackfileObjectUpdateTracker::addAllocation(void *);
// public: virtual void hkPackfileObjectUpdateTracker::addChunk(void *, int, enum HK_MEMORY_CLASS);
// public: virtual void hkPackfileObjectUpdateTracker::objectPointedBy(void *, void *);
// public: virtual void hkPackfileObjectUpdateTracker::replaceObject(void *, void *, class hkClass const *);
// public: virtual void hkPackfileObjectUpdateTracker::addFinish(void *, char const *);
// public: virtual void hkPackfileObjectUpdateTracker::removeFinish(void *);
// merged_8475BBA0;
// public: class hkBool hkPointerMap<void *, char const *, struct hkContainerHeapAllocator>::hasKey(void *) const;
// public: enum hkResult hkPointerMap<void *, char const *, struct hkContainerHeapAllocator>::remove(void *);
// public: void hkSerializeMultiMap<void *, void *>::removeKey(void *);
// public: void hkSerializeMultiMap<void *, void *>::changeKey(void *, void *);

//public: hkPackfileObjectUpdateTracker::hkPackfileObjectUpdateTracker(class hkPackfileData *)
//{
//    mangled_ppc("??0hkPackfileObjectUpdateTracker@@QAA@PAVhkPackfileData@@@Z");
//};

//public: virtual hkPackfileObjectUpdateTracker::~hkPackfileObjectUpdateTracker(void)
//{
//    mangled_ppc("??1hkPackfileObjectUpdateTracker@@UAA@XZ");
//};

//public: void hkPackfileObjectUpdateTracker::setTopLevelObject(void *, char const *)
//{
//    mangled_ppc("?setTopLevelObject@hkPackfileObjectUpdateTracker@@QAAXPAXPBD@Z");
//};

//public: char const * hkPackfileObjectUpdateTracker::getTopLevelClassName(void)
//{
//    mangled_ppc("?getTopLevelClassName@hkPackfileObjectUpdateTracker@@QAAPBDXZ");
//};

//public: virtual void hkPackfileObjectUpdateTracker::addAllocation(void *)
//{
//    mangled_ppc("?addAllocation@hkPackfileObjectUpdateTracker@@UAAXPAX@Z");
//};

//public: virtual void hkPackfileObjectUpdateTracker::addChunk(void *, int, enum HK_MEMORY_CLASS)
//{
//    mangled_ppc("?addChunk@hkPackfileObjectUpdateTracker@@UAAXPAXHW4HK_MEMORY_CLASS@@@Z");
//};

//public: virtual void hkPackfileObjectUpdateTracker::objectPointedBy(void *, void *)
//{
//    mangled_ppc("?objectPointedBy@hkPackfileObjectUpdateTracker@@UAAXPAX0@Z");
//};

//public: virtual void hkPackfileObjectUpdateTracker::replaceObject(void *, void *, class hkClass const *)
//{
//    mangled_ppc("?replaceObject@hkPackfileObjectUpdateTracker@@UAAXPAX0PBVhkClass@@@Z");
//};

//public: virtual void hkPackfileObjectUpdateTracker::addFinish(void *, char const *)
//{
//    mangled_ppc("?addFinish@hkPackfileObjectUpdateTracker@@UAAXPAXPBD@Z");
//};

//public: virtual void hkPackfileObjectUpdateTracker::removeFinish(void *)
//{
//    mangled_ppc("?removeFinish@hkPackfileObjectUpdateTracker@@UAAXPAX@Z");
//};

//merged_8475BBA0
//{
//    mangled_ppc("merged_8475BBA0");
//};

//public: class hkBool hkPointerMap<void *, char const *, struct hkContainerHeapAllocator>::hasKey(void *) const
//{
//    mangled_ppc("?hasKey@?$hkPointerMap@PAXPBDUhkContainerHeapAllocator@@@@QBA?AVhkBool@@PAX@Z");
//};

//public: enum hkResult hkPointerMap<void *, char const *, struct hkContainerHeapAllocator>::remove(void *)
//{
//    mangled_ppc("?remove@?$hkPointerMap@PAXPBDUhkContainerHeapAllocator@@@@QAA?AW4hkResult@@PAX@Z");
//};

//public: void hkSerializeMultiMap<void *, void *>::removeKey(void *)
//{
//    mangled_ppc("?removeKey@?$hkSerializeMultiMap@PAXPAX@@QAAXPAX@Z");
//};

//public: void hkSerializeMultiMap<void *, void *>::changeKey(void *, void *)
//{
//    mangled_ppc("?changeKey@?$hkSerializeMultiMap@PAXPAX@@QAAXPAX0@Z");
//};

