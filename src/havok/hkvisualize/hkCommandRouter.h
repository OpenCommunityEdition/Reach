#pragma once
#ifndef __HKCOMMANDROUTER_H__
#define __HKCOMMANDROUTER_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkProcess;
class hkDisplaySerializeIStream;

class hkCommandRouter : public hkReferencedObject
{
public:
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }


    void registerProcess(hkProcess * process);
    void unregisterProcess(hkProcess * process);
    hkBool consumeCommands(hkDisplaySerializeIStream * stream);

protected:
    hkPointerMap<unsigned char, hkProcess *> m_handlers;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCOMMANDROUTER_H__

