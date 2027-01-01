#pragma once
#ifndef __HKDEBUGDISPLAY_H__
#define __HKDEBUGDISPLAY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkSingleton.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkArrayUtil.h"

class hkDebugDisplayHandler;
class hkCriticalSection;

class hkDebugDisplay : public hkReferencedObject, public hkSingleton<hkDebugDisplay>
{
public:
    hkDebugDisplay();
    virtual ~hkDebugDisplay();
    void addDebugDisplayHandler(hkDebugDisplayHandler * handler);
    void removeDebugDisplayHandler(hkDebugDisplayHandler * handler);

private:
    hkArray<hkDebugDisplayHandler *> m_handlers;
    hkCriticalSection * m_lock;
};


#include "havok/hkvisualize/hkDebugDisplayHandler.h"

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDEBUGDISPLAY_H__

