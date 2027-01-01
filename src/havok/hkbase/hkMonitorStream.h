#pragma once
#ifndef __HKMONITORSTREAM_H__
#define __HKMONITORSTREAM_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        char const * m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;

        void setTime();
    };

    static hkMonitorStream & getInstance();
    hkBool memoryAvailable();
    char * getEnd();
    void setEnd(char * end);

private:
    hkPadSpu<char *> m_start;
    hkPadSpu<char *> m_end;
};

#define HK_MONITOR_TIMER(label) \
    do { \
        hkMonitorStream & stream = hkMonitorStream::getInstance(); \
        if (stream.memoryAvailable()) \
        { \
            hkMonitorStream::TimerCommand * command = reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd()); \
            command->m_commandAndMonitor = label; \
            command->setTime(); \
            stream.setEnd(reinterpret_cast<char *>(command + 1)); \
        } \
    } while (0)

class hkTimeFunctionHelper
{
public:
    ~hkTimeFunctionHelper();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMONITORSTREAM_H__

