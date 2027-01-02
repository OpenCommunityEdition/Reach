#pragma once
#ifndef __HKPACKFILEOBJECTUPDATETRACKER_H__
#define __HKPACKFILEOBJECTUPDATETRACKER_H__

/* ---------- headers */

#include "havok/hkbase/hkError.h"
#include "havok/hkserialize/hkPackfileData.h"

/* ---------- constants */

/* ---------- definitions */

extern hkOstream * hkSerializeLog;

#ifndef __HKSERIALIZEMULTIMAP_H__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/Util/hkSerializeMultiMap.inl"

template<typename Key, typename T>
class hkSerializeMultiMap
{
public:
    hkSerializeMultiMap();
    ~hkSerializeMultiMap();

    int getFirstIndex(Key key) const;
    int getNextIndex(int index) const;
    T const & getValue(int index) const;
    int removeByIndex(Key key, int index);
    int insert(Key key, T const & value);

    void removeKey(Key key)
    {
        typename hkPointerMap<Key, int>::Iterator it = m_indexMap.findKey(key);
#line 149
        HK_ASSERT(0x17f621ad, m_indexMap.isValid(it));
        int index = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        if (index != -1)
        {
            int last = index;
            while (m_values[last].m_next != -1)
            {
                last = m_values[last].m_next;
            }
            m_values[last].m_next = m_freeList;
            m_freeList = index;
        }
    }

    void changeKey(Key oldKey, Key newKey)
    {
        typename hkPointerMap<Key, int>::Iterator it = m_indexMap.findKey(oldKey);
#line 168
        HK_ASSERT(0x17f621ad, m_indexMap.isValid(it));
        int index = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        HK_ASSERT(0x6ebd7acf, m_indexMap.hasKey(newKey) == false);
        m_indexMap.insert(newKey, index);
    }

private:
    struct Value
    {
        T m_value;
        int m_next;
    };

    hkArray<Value> m_values;
    hkPointerMap<Key, int> m_indexMap;
    int m_freeList;
};

#undef __FILE_HAVOK__
#endif // __HKSERIALIZEMULTIMAP_H__

class hkObjectUpdateTracker : public hkReferencedObject
{
public:
    virtual void addAllocation(void * p) = 0;
    virtual void addChunk(void * p, int bytes, HK_MEMORY_CLASS memoryClass) = 0;
    virtual void objectPointedBy(void * obj, void * loc) = 0;
    virtual void replaceObject(void * oldObject, void * newObject, hkClass const * newClass) = 0;
    virtual void addFinish(void * newObject, char const * className) = 0;
    virtual void removeFinish(void * object) = 0;
};

class hkPackfileObjectUpdateTracker : public hkObjectUpdateTracker
{
public:
    hkPackfileObjectUpdateTracker(hkPackfileData * data);
    virtual ~hkPackfileObjectUpdateTracker();
    void setTopLevelObject(void * topLevel, char const * topClass);
    char const * getTopLevelClassName();
    virtual void addAllocation(void * p);
    virtual void addChunk(void * p, int bytes, HK_MEMORY_CLASS memoryClass);
    virtual void objectPointedBy(void * obj, void * loc);
    virtual void replaceObject(void * oldObject, void * newObject, hkClass const * newClass);
    virtual void addFinish(void * newObject, char const * className);
    virtual void removeFinish(void * object);

private:
    friend class hkXmlPackfileReader;
    friend class hkXmlPackfileUpdateTracker;
    hkPackfileData * m_data;
    hkSerializeMultiMap<void *, void *> m_pointers;
public:
    hkPointerMap<void *, char const *> m_finish;
    void * m_topLevelObject;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPACKFILEOBJECTUPDATETRACKER_H__
