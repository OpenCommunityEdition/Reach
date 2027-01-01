#pragma once
#ifndef __HKSTATISTICSPROCESS_H__
#define __HKSTATISTICSPROCESS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkProcessFactory.h"
#include "havok/hkvisualize/hkProcess.h"

class hkStatisticsProcess : public hkReferencedObject, public hkProcess
{
public:
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static void registerProcess();
    static char const * getName() { return "Statistics"; }
    virtual int getProcessTag() { return m_tag; }
    virtual void step(float frameTime);

    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
        object->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return object;
    }

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    explicit hkStatisticsProcess(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkStatisticsProcess();

    static int m_tag;
    hkArray<hkProcessContext *> m_contexts;
    hkArray<char> m_frameInfo;
    hkArray<char> m_stringMap;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTATISTICSPROCESS_H__

