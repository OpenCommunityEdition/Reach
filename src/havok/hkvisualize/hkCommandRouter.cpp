/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkvisualize\hkCommandRouter.h"

#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkvisualize/hkDisplaySerializeIStream.h"
#include "havok/hkvisualize/hkProcess.h"

#define __FILE_HAVOK__ ".\\hkCommandRouter.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkCommandRouter::registerProcess(hkProcess * process)
{
    unsigned char * commands = HK_NULL;
    int numCommands = 0;
    process->getConsumableCommands(commands, numCommands);
    for (int i = 0; i < numCommands; ++i)
    {
        unsigned char cmd = commands[i];
        m_handlers.insert(cmd, process);
    }
}

void hkCommandRouter::unregisterProcess(hkProcess * process)
{
    unsigned char * commands = HK_NULL;
    int numCommands = 0;
    process->getConsumableCommands(commands, numCommands);
    for (int i = 0; i < numCommands; ++i)
    {
        unsigned char cmd = commands[i];
        m_handlers.remove(cmd);
    }
}

hkBool hkCommandRouter::consumeCommands(hkDisplaySerializeIStream * stream)
{
    enum { PICK_OBJECT = 0xb0, DRAG_OBJECT = 0xb1, END_STEP = 0xf0 };
    hkProcess * handler;
    unsigned char command;
    do
    {
        command = stream->read8u();
        if (command != END_STEP)
        {
            if (m_handlers.get(command, &handler) == HK_SUCCESS && handler)
            {
#line 59
                HK_ASSERT2(0x7ce319b1, handler->m_inStream == stream, "VDB CommandRouter: Something gone astray with the inout streams..");
                handler->consumeCommand(command);
            }
            else
            {
                // Consume the picking payload even if the picking process is unavailable.
                hkVector4 position;
                if (command == PICK_OBJECT)
                {
                    stream->readQuadVector4(position);
                    stream->read64u();
                }
                else if (command == DRAG_OBJECT)
                {
                    stream->readQuadVector4(position);
                }

                hkStringBuf warning;
                warning.printf("VDB: Found a command (%x) with no handler. Could corrupt the stream.", command);
                {
                    char buffer[512];
                    hkErrStream report(buffer, sizeof(buffer));
                    report << warning.cString();
                    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0x0fdf334d, buffer, __FILE_HAVOK__, 77);
                }
            }
        }
    } while (stream->isOk() && command != END_STEP);
    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkCommandRouter::registerProcess(class hkProcess *);
// public: void hkCommandRouter::unregisterProcess(class hkProcess *);
// public: class hkBool hkCommandRouter::consumeCommands(class hkDisplaySerializeIStream *);
// public: int hkPointerMap<unsigned char, class hkProcess *, struct hkContainerHeapAllocator>::insert(unsigned char, class hkProcess *);
// public: enum hkResult hkPointerMap<unsigned char, class hkProcess *, struct hkContainerHeapAllocator>::get(unsigned char, class hkProcess **) const;
// public: enum hkResult hkPointerMap<unsigned char, class hkProcess *, struct hkContainerHeapAllocator>::remove(unsigned char);

//public: void hkCommandRouter::registerProcess(class hkProcess *)
//{
//    mangled_ppc("?registerProcess@hkCommandRouter@@QAAXPAVhkProcess@@@Z");
//};

//public: void hkCommandRouter::unregisterProcess(class hkProcess *)
//{
//    mangled_ppc("?unregisterProcess@hkCommandRouter@@QAAXPAVhkProcess@@@Z");
//};

//public: class hkBool hkCommandRouter::consumeCommands(class hkDisplaySerializeIStream *)
//{
//    mangled_ppc("?consumeCommands@hkCommandRouter@@QAA?AVhkBool@@PAVhkDisplaySerializeIStream@@@Z");
//};

//public: int hkPointerMap<unsigned char, class hkProcess *, struct hkContainerHeapAllocator>::insert(unsigned char, class hkProcess *)
//{
//    mangled_ppc("?insert@?$hkPointerMap@EPAVhkProcess@@UhkContainerHeapAllocator@@@@QAAHEPAVhkProcess@@@Z");
//};

//public: enum hkResult hkPointerMap<unsigned char, class hkProcess *, struct hkContainerHeapAllocator>::get(unsigned char, class hkProcess **) const
//{
//    mangled_ppc("?get@?$hkPointerMap@EPAVhkProcess@@UhkContainerHeapAllocator@@@@QBA?AW4hkResult@@EPAPAVhkProcess@@@Z");
//};

//public: enum hkResult hkPointerMap<unsigned char, class hkProcess *, struct hkContainerHeapAllocator>::remove(unsigned char)
//{
//    mangled_ppc("?remove@?$hkPointerMap@EPAVhkProcess@@UhkContainerHeapAllocator@@@@QAA?AW4hkResult@@E@Z");
//};

