#pragma once

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"

class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
    explicit hkProcess(hkBool selectable);
    virtual ~hkProcess();
    virtual int getProcessTag() = 0;
    virtual void getConsumableCommands(unsigned char *& commands, int & count);
    virtual void consumeCommand(unsigned char command);
    virtual bool isOk();
    virtual void init();
    virtual void step(float frameTime);

    hkBool m_selectable;
    hkDisplaySerializeIStream * m_inStream;
    hkDisplaySerializeOStream * m_outStream;
    hkDebugDisplayHandler * m_displayHandler;
    hkProcessHandler * m_processHandler;
};

