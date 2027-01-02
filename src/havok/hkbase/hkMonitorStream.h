#pragma once
#ifndef __HKMONITORSTREAM_H__
#define __HKMONITORSTREAM_H__

/* ---------- headers */
#include "havok/hkbase/hkError.h"


#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

class hkMonitorStream
{
public:
    struct Command
    {
        char const * m_commandAndMonitor;
    };

    struct AddValueCommand
    {
        char const * m_commandAndMonitor;
        float m_value;
    };

    struct TimerCommand
    {
        char const * m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;

        void setTime();
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        char const * m_firstSplit;
    };

    struct TimerBeginObjectNameCommand : public TimerCommand
    {
        char const * m_objectName;
    };

    struct MemoryCommand : public Command
    {
        void * m_ptr;
        int m_sizeAndFlags;
    };

    static hkMonitorStream & getInstance();
    static hkMonitorStream * getInstancePtr();
    hkBool memoryAvailable();
    char * getEnd();
    void setEnd(char * end);

    hkMonitorStream();

    static void init();
    void quit();
    void resize(int size);
    void setStaticBuffer(char * buffer, int size);
    void reset();

    static void * operator new(unsigned int n, void * memory)
    {
        if (n != sizeof(hkMonitorStream) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkMonitorStream)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Monitor/hkMonitorStream.h", 49))
        {
            __debugbreak();
        }
        return memory;
    }

    inline char * getStart() { return m_start.val(); }
    inline char * getCapacity() { return m_capacity.val(); }
    inline hkBool isBufferAllocatedOnTheHeap() { return m_isHeapAllocated; }


private:
    enum { MONITOR_COMMAND_RESERVE = 32 };

    hkPadSpu<char *> m_start;
    hkPadSpu<char *> m_end;
    hkPadSpu<char *> m_capacity;
    hkPadSpu<char *> m_capacityMinusReserve;
    hkBool m_isHeapAllocated;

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

#define HK_MONITOR_TIMER_LIST(label, split) \
    do { \
        hkMonitorStream & stream = hkMonitorStream::getInstance(); \
        if (stream.memoryAvailable()) \
        { \
            hkMonitorStream::TimerBeginListCommand * command = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(stream.getEnd()); \
            command->m_commandAndMonitor = label; \
            command->m_firstSplit = split; \
            command->setTime(); \
            stream.setEnd(reinterpret_cast<char *>(command + 1)); \
        } \
    } while (0)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMONITORSTREAM_H__


