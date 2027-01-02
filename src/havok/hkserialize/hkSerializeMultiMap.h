#pragma once
#ifndef __HKSERIALIZEMULTIMAP_H__
#define __HKSERIALIZEMULTIMAP_H__

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkPointerMap.h"

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/Util/hkSerializeMultiMap.inl"

template<typename Key, typename T>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        T value;
        int next;
    };

    hkSerializeMultiMap() : m_freeIndex(-1) {}
    int getFirstIndex(Key key) const { return m_indexMap.getWithDefault(key, -1); }
    T const & getValue(int index) const { return m_values[index].value; }
    int getNextIndex(int index) const { return m_values[index].next; }
    int getNumKeys() const { return m_indexMap.getSize(); }

    void clear()
    {
        m_values.clear();
        m_indexMap.clear();
        m_freeIndex = -1;
    }

    void removeByValue(Key key, T const & v)
    {
        for (int i = getFirstIndex(key); i != -1; i = getNextIndex(i))
        {
            if (getValue(i) == v)
            {
                removeByIndex(key, i);
                return;
            }
        }
#line 142
        HK_ASSERT2(0x72ca9f58, 0, "value not in map");
    }

    int insert(Key key, T const & value)
    {
        int first = m_indexMap.getWithDefault(key, -1);
        int newIndex = getFreeIndex();
        Value & newValue = m_values[newIndex];
        newValue.value = value;
        newValue.next = first;
        return m_indexMap.insert(key, newIndex);
    }

    int addPendingValue(T const & value, int nextIndex)
    {
        int thisIndex = getFreeIndex();
        Value & v = m_values[thisIndex];
        v.value = value;
        v.next = nextIndex;
        return thisIndex;
    }

    void realizePendingKey(Key k, int index)
    {
#line 55
        HK_ASSERT(0x66e29b43, m_indexMap.hasKey(k) == false);
        if (!(m_values[index].next || 1) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x71031385, "m_valueChain[index].next || 1", __FILE_HAVOK__, __LINE__))
        {
            __debugbreak();
        }
        m_indexMap.insert(k, index);
    }

    int removeByIndex(Key key, int index)
    {
        int removedIndex;
        int next;
        {
            int i = m_indexMap.getWithDefault(key, -2);
#line 80
            HK_ASSERT2(0x3d731cce, i != -2, "key is not in map");
            while (i != -1 && i != index)
            {
                i = m_values[i].next;
            }
#line 85
            HK_ASSERT2(0x77145182, i != -1, "value is not accessible from key");
        }
        next = m_values[index].next;
        removedIndex = next;
        if (next != -1)
        {
            m_values[index] = m_values[next];
            next = index;
        }
        else
        {
            typename hkPointerMap<Key, int>::Iterator iterator = m_indexMap.findKey(key);
            int head = m_indexMap.getValue(iterator);
            if (head == index)
            {
                m_indexMap.setValue(iterator, -1);
                removedIndex = index;
                index = -1;
            }
            else if (m_values[head].next == index)
            {
                m_values[head].next = -1;
                removedIndex = index;
            }
            else
            {
                m_indexMap.setValue(iterator, m_values[head].next);
                m_values[index].value = m_values[head].value;
                removedIndex = head;
            }
        }
        m_values[removedIndex].next = m_freeIndex;
        m_freeIndex = removedIndex;
        return next;
    }

    void removeKey(Key key)
    {
        typename hkPointerMap<Key, int>::Iterator it = m_indexMap.findKey(key);
#line 149
        HK_ASSERT(0x17f621ad, m_indexMap.isValid(it));
        int head = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        if (head != -1)
        {
            int lastIndex = head;
            while (m_values[lastIndex].next != -1)
            {
                lastIndex = m_values[lastIndex].next;
            }
            m_values[lastIndex].next = m_freeIndex;
            m_freeIndex = head;
        }
    }

    hkArray<Value> m_values;
    hkPointerMap<Key, int> m_indexMap;

protected:
    int getFreeIndex()
    {
        int index;
        if (m_freeIndex != -1)
        {
            index = m_freeIndex;
            m_freeIndex = m_values[m_freeIndex].next;
        }
        else
        {
            index = m_values.getSize();
            m_values.expandOne();
        }
        return index;
    }

    int m_freeIndex;
};

#pragma pop_macro("__FILE_HAVOK__")

template<>
struct hkIsPodType<hkSerializeMultiMap<void *, void *>::Value> : public hkTraitBool<true>
{
};

#endif // __HKSERIALIZEMULTIMAP_H__
