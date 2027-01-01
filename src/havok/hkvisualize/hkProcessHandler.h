#pragma once

/* ---------- definitions */

#include "havok/hkbase/hkResult.h"

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler() {}
    virtual hkResult registerProcess(char const * name, int id) = 0;
    virtual int getProcessId(char const * name) = 0;
    virtual char const * getProcessName(int id) = 0;
    virtual hkResult selectProcess(int id) = 0;
    virtual hkResult createProcess(int id) = 0;
    virtual hkResult deleteProcess(int id) = 0;
};
