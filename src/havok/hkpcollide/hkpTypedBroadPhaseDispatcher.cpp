#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpcollide/hkpTypedBroadPhaseDispatcher.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkTraceStream.h"
#include "havok/hkbase/hkMath.h"

#define __FILE_HAVOK__ ".\\Dispatch\\BroadPhase\\hkpTypedBroadPhaseDispatcher.cpp"

hkpNullBroadPhaseListener::hkpNullBroadPhaseListener()
{
}

void hkpNullBroadPhaseListener::operator delete(void * object)
{
    hkpNullBroadPhaseListener * listener = static_cast<hkpNullBroadPhaseListener *>(object);
    hkMemoryRouter::getInstance().heap().blockFree(object, listener->m_memSizeAndFlags);
}

hkpTypedBroadPhaseDispatcher::hkpTypedBroadPhaseDispatcher()
{
    for (int i = 0; i < HK_MAX_BROADPHASE_TYPE; ++i)
    {
        for (int j = 0; j < HK_MAX_BROADPHASE_TYPE; ++j)
        {
            m_listeners[i][j] = &m_nullListener;
        }
    }
}

hkpTypedBroadPhaseDispatcher::~hkpTypedBroadPhaseDispatcher()
{
}

void hkpTypedBroadPhaseDispatcher::addPairs(hkpTypedBroadPhaseHandlePair * pairs, int count, hkpCollidableCollidableFilter const * filter) const
{
    while (--count >= 0)
    {
        hkpCollidable * a = static_cast<hkpCollidable *>(pairs->m_a->getOwner());
        hkpCollidable * b = static_cast<hkpCollidable *>(pairs->m_b->getOwner());
        if (filter->isCollisionEnabled(*a, *b))
        {
            int typeA = pairs->getElementA()->getType();
            int typeB = pairs->getElementB()->getType();
#line 48
            HK_ASSERT(0xf0ff0010, 0 <= typeA && typeA < HK_MAX_BROADPHASE_TYPE);
            HK_ASSERT(0xf0ff0011, 0 <= typeB && typeB < HK_MAX_BROADPHASE_TYPE);
            m_listeners[typeA][typeB]->addCollisionPair(*pairs);
        }
        ++pairs;
    }
}

void hkpTypedBroadPhaseDispatcher::removePairs(hkpTypedBroadPhaseHandlePair * pairs, int count) const
{
    while (--count >= 0)
    {
        int typeA = pairs->getElementA()->getType();
        int typeB = pairs->getElementB()->getType();
#line 62
        HK_ASSERT(0xf0ff0012, 0 <= typeA && typeA < HK_MAX_BROADPHASE_TYPE);
        HK_ASSERT(0xf0ff0013, 0 <= typeB && typeB < HK_MAX_BROADPHASE_TYPE);
        m_listeners[typeA][typeB]->removeCollisionPair(*pairs);
        ++pairs;
    }
}

unsigned __int64 keyFromPair(hkpBroadPhaseHandlePair const & pair)
{
    return *reinterpret_cast<unsigned __int64 const *>(&pair);
}

#define COUNT_FROM_VALUE(value) (static_cast<int>(value) & 0xff)

void hkpTypedBroadPhaseDispatcher::removeDuplicates(hkArray<hkpBroadPhaseHandlePair> & newPairs, hkArray<hkpBroadPhaseHandlePair> & deletedPairs)
{
    enum { HK_TRACE_ENABLED = 0 };
    if (HK_TRACE_ENABLED)
    {
        hkTraceStream::getInstance().dontPrintf("rem.dupl", "# removing duplicates: %dn %dd\n", newPairs.getSize(), deletedPairs.getSize());
    }
    int minSize = hkMath::min2(newPairs.getSize(), deletedPairs.getSize());
    if (minSize < 32)
    {
        int numDeleted = 0;
        for (int i = 0; i < deletedPairs.getSize(); ++i)
        {
            int j;
            for (j = 0; j < newPairs.getSize(); ++j)
            {
                if ((newPairs[j].m_a == deletedPairs[i].m_a && newPairs[j].m_b == deletedPairs[i].m_b) ||
                    (newPairs[j].m_b == deletedPairs[i].m_a && newPairs[j].m_a == deletedPairs[i].m_b))
                {
                    break;
                }
            }
            if (j == newPairs.getSize())
            {
                if (numDeleted != i)
                {
                    deletedPairs[numDeleted] = deletedPairs[i];
                }
                ++numDeleted;
            }
            else
            {
                newPairs.removeAtAndCopy(j);
            }
        }
        deletedPairs.setSize(numDeleted);
    }
    else
    {
        typedef hkMap<unsigned __int64, unsigned __int64> PairMap;
        int numBytes = PairMap::getSizeInBytesFor(newPairs.getSize());
        hkArray<char, hkContainerTempAllocator> buffer(numBytes);
        PairMap map(buffer.begin(), numBytes);

        {
            for (int i = 0; i < newPairs.getSize(); ++i)
            {
                hkpBroadPhaseHandlePair pair = newPairs[i];
                if (pair.m_a > pair.m_b)
                {
                    hkAlgorithm::swap(pair.m_a, pair.m_b);
                }
                unsigned __int64 key = keyFromPair(pair);
                PairMap::Iterator it = map.findKey(key);
                if (map.isValid(it))
                {
                    __int64 value = map.getValue(it);
                    ++value;
#line 159
                    HK_ASSERT2(0xad000730, COUNT_FROM_VALUE(value) != 0, "Count overflow");
                    map.setValue(it, value);
                    newPairs[i].m_a = HK_NULL;
                }
                else
                {
                    unsigned __int64 value = (i << 8) | 1;
                    map.insert(key, value);
                }
            }
        }
        {
            int numDeleted = 0;
            for (int i = 0; i < deletedPairs.getSize(); ++i)
            {
                hkpBroadPhaseHandlePair pair = deletedPairs[i];
                if (pair.m_a > pair.m_b)
                {
                    hkAlgorithm::swap(pair.m_a, pair.m_b);
                }
                PairMap::Iterator it = map.findKey(keyFromPair(pair));
                if (map.isValid(it))
                {
                    unsigned __int64 value = map.getValue(it);
                    int count = COUNT_FROM_VALUE(value);
                    if (count > 1)
                    {
                        --value;
                        map.setValue(it, value);
                    }
                    else
                    {
                        map.remove(it);
                        int index = static_cast<unsigned int>(value) >> 8;
                        newPairs[index].m_a = HK_NULL;
                    }
                }
                else
                {
                    deletedPairs[numDeleted] = deletedPairs[i];
                    ++numDeleted;
                }
            }
            deletedPairs.setSize(numDeleted);
        }
        {
            int numNew = 0;
            for (int i = 0; i < newPairs.getSize(); ++i)
            {
                if (newPairs[i].m_a)
                {
                    newPairs[numNew++] = newPairs[i];
                }
            }
            newPairs.setSize(numNew);
        }
    }
}

#undef COUNT_FROM_VALUE
