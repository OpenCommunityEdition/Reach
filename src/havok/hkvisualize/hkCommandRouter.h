#pragma once
#ifndef __HKCOMMANDROUTER_H__
#define __HKCOMMANDROUTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkReferencedObject.h"

class hkProcess;
class hkDisplaySerializeIStream;

class hkCommandRouter : public hkReferencedObject
{
public:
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

