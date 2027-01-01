#pragma once
#ifndef __HKPROCESSFACTORY_H__
#define __HKPROCESSFACTORY_H__

/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok\hkbase\hkStringPtr.h"
#include "havok\hkbase\hkWin32CriticalSection.h"
#include "havok\hkbase\hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayUtil.h"

class hkProcess;
class hkProcessContext;

class hkProcessFactory
    : public hkReferencedObject, public hkSingleton<hkProcessFactory>
{
public:
    typedef hkProcess * (*CreateFunction)(hkArray<hkProcessContext *> const & contexts);

    hkProcessFactory();
    virtual ~hkProcessFactory();
    int registerProcess(char const * name, CreateFunction create);
    char const * getProcessName(int tag);
    int getProcessId(char const * name);
    hkProcess * createProcess(int tag, hkArray<hkProcessContext *> & contexts);
    hkProcess * createProcess(char const * name, hkArray<hkProcessContext *> & contexts);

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

private:
    friend class hkServerProcessHandler;
    struct ProcessIdPair
    {
        hkStringPtr m_name;
        CreateFunction m_create;
        int m_tag;

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ProcessIdPair));
            }
        }
    };

    int m_freeTag;
    hkArray<ProcessIdPair> m_name2creationFunction;
    hkCriticalSection * m_lock;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPROCESSFACTORY_H__

