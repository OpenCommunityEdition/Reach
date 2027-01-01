/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkDefaultError.h"

#include "havok/hkbase/hkStackTracer.h"
#include "havok/hkbase/hkString.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkDefaultError::hkDefaultError(ReportFunction report, void * context)
    : m_report(report), m_context(context)
{
}

void hkDefaultError::setEnabled(int id, hkBool enabled)
{
    if (enabled)
        m_disabled.remove(id);
    else
        m_disabled.insert(id, 1);
}

hkBool hkDefaultError::isEnabled(int id)
{
    return !m_disabled.getWithDefault(id, 0);
}

void hkDefaultError::enableAll()
{
    m_disabled.clear();
}

void hkDefaultError::showMessage(char const * type, int id, char const * description, char const * file, int line, hkBool trace)
{
    int const bufferSize = 2048;
    char buffer[bufferSize];
    hkString::snprintf(buffer, bufferSize, "%s(%d): [0x%08X] %s : %s\n", file, line, id, type, description);
    buffer[bufferSize - 1] = 0;
    m_report(buffer, m_context);

    if (trace)
    {
        if (!&hkStackTracer::getInstance())
            hkStackTracer::replaceInstance(hkStackTracer::create());

        unsigned long stack[20];
        {
            int count = hkStackTracer::getInstance().getStackTrace(stack, 20);
            if (count > 2)
            {
                m_report("Stack trace is:\n", m_context);
                hkStackTracer::getInstance().dumpStackTrace(stack + 2, count - 2, m_report, m_context);
            }
        }
    }
}

int hkDefaultError::message(Message m, int id, char const * description, char const * file, int line)
{
    if (id == -1 && m_sectionIds.getSize())
        id = m_sectionIds.back();

    {
        if (!isEnabled(id))
            return 0;
    }

    char const * type = "";
    hkBool printStackTrace(false);
    switch (m)
    {
    case MESSAGE_REPORT:
        type = "Report";
        break;
    case MESSAGE_WARNING:
        type = "Warning";
        break;
    case MESSAGE_ASSERT:
        type = "Assert";
        printStackTrace = true;
        break;
    case MESSAGE_ERROR:
        type = "Error";
        printStackTrace = true;
        break;
    }

    showMessage(type, id, description, file, line, printStackTrace);
    return m == MESSAGE_ASSERT || m == MESSAGE_ERROR;
}

void hkDefaultError::sectionBegin(int id, char const *)
{
    m_sectionIds.pushBack(id);
}

void hkDefaultError::sectionEnd()
{
    m_sectionIds.popBack();
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkDefaultError::`RTTI Complete Object Locator'; // "??_R4hkDefaultError@@6B@"
// hkDefaultError::`RTTI Class Hierarchy Descriptor'; // "??_R3hkDefaultError@@8"
// hkDefaultError::`RTTI Base Class Array'; // "??_R2hkDefaultError@@8"
// hkDefaultError::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkDefaultError@@8"
// hkError::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkError@@8"
// hkError::`RTTI Class Hierarchy Descriptor'; // "??_R3hkError@@8"
// hkError::`RTTI Base Class Array'; // "??_R2hkError@@8"
// hkSingleton<class hkError>::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@?$hkSingleton@VhkError@@@@8"
// hkSingleton<class hkError>::`RTTI Class Hierarchy Descriptor'; // "??_R3?$hkSingleton@VhkError@@@@8"
// hkSingleton<class hkError>::`RTTI Base Class Array'; // "??_R2?$hkSingleton@VhkError@@@@8"
// hkSingleton<class hkError>::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@?$hkSingleton@VhkError@@@@8"
// const hkError::`RTTI Complete Object Locator'; // "??_R4hkError@@6B@"
// class hkDefaultError::`RTTI Type Descriptor'; // "??_R0?AVhkDefaultError@@@8"
// class hkError::`RTTI Type Descriptor'; // "??_R0?AVhkError@@@8"
// class hkSingleton<class hkError>::`RTTI Type Descriptor'; // "??_R0?AV?$hkSingleton@VhkError@@@@@8"

// public: hkDefaultError::hkDefaultError(void (*)(char const *, void *), void *);
// public: virtual void hkDefaultError::setEnabled(int, class hkBool);
// public: virtual class hkBool hkDefaultError::isEnabled(int);
// public: virtual void hkDefaultError::enableAll(void);
// protected: void hkDefaultError::showMessage(char const *, int, char const *, char const *, int, class hkBool);
// public: virtual int hkDefaultError::message(enum hkError::Message, int, char const *, char const *, int);
// public: virtual void hkDefaultError::sectionBegin(int, char const *);
// public: virtual void hkDefaultError::sectionEnd(void);
// merged_83EDEED0;
// public: virtual hkDefaultError::~hkDefaultError(void);
// public: hkPointerMap<int, int, struct hkContainerHeapAllocator>::~hkPointerMap<int, int, struct hkContainerHeapAllocator>(void);
// public: hkPointerMap<int, int, struct hkContainerHeapAllocator>::hkPointerMap<int, int, struct hkContainerHeapAllocator>(void);
// public: int hkPointerMap<int, int, struct hkContainerHeapAllocator>::insert(int, int);
// public: int hkPointerMap<int, int, struct hkContainerHeapAllocator>::getWithDefault(int, int) const;
// public: enum hkResult hkPointerMap<int, int, struct hkContainerHeapAllocator>::remove(int);
// public: void hkPointerMap<int, int, struct hkContainerHeapAllocator>::clear(void);
// public: static void hkSingleton<class hkStackTracer>::replaceInstance(class hkStackTracer *);
// public: int & hkArrayBase<int>::back(void);
// public: void hkArrayBase<int>::popBack(int);

//public: hkDefaultError::hkDefaultError(void (*)(char const *, void *), void *)
//{
//    mangled_ppc("??0hkDefaultError@@QAA@P6AXPBDPAX@Z1@Z");
//};

//public: virtual void hkDefaultError::setEnabled(int, class hkBool)
//{
//    mangled_ppc("?setEnabled@hkDefaultError@@UAAXHVhkBool@@@Z");
//};

//public: virtual class hkBool hkDefaultError::isEnabled(int)
//{
//    mangled_ppc("?isEnabled@hkDefaultError@@UAA?AVhkBool@@H@Z");
//};

//public: virtual void hkDefaultError::enableAll(void)
//{
//    mangled_ppc("?enableAll@hkDefaultError@@UAAXXZ");
//};

//protected: void hkDefaultError::showMessage(char const *, int, char const *, char const *, int, class hkBool)
//{
//    mangled_ppc("?showMessage@hkDefaultError@@IAAXPBDH00HVhkBool@@@Z");
//};

//public: virtual int hkDefaultError::message(enum hkError::Message, int, char const *, char const *, int)
//{
//    mangled_ppc("?message@hkDefaultError@@UAAHW4Message@hkError@@HPBD1H@Z");
//};

//public: virtual void hkDefaultError::sectionBegin(int, char const *)
//{
//    mangled_ppc("?sectionBegin@hkDefaultError@@UAAXHPBD@Z");
//};

//public: virtual void hkDefaultError::sectionEnd(void)
//{
//    mangled_ppc("?sectionEnd@hkDefaultError@@UAAXXZ");
//};

//merged_83EDEED0
//{
//    mangled_ppc("merged_83EDEED0");
//};

//public: virtual hkDefaultError::~hkDefaultError(void)
//{
//    mangled_ppc("??1hkDefaultError@@UAA@XZ");
//};

//public: hkPointerMap<int, int, struct hkContainerHeapAllocator>::~hkPointerMap<int, int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkPointerMap@HHUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkPointerMap<int, int, struct hkContainerHeapAllocator>::hkPointerMap<int, int, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkPointerMap@HHUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: int hkPointerMap<int, int, struct hkContainerHeapAllocator>::insert(int, int)
//{
//    mangled_ppc("?insert@?$hkPointerMap@HHUhkContainerHeapAllocator@@@@QAAHHH@Z");
//};

//public: int hkPointerMap<int, int, struct hkContainerHeapAllocator>::getWithDefault(int, int) const
//{
//    mangled_ppc("?getWithDefault@?$hkPointerMap@HHUhkContainerHeapAllocator@@@@QBAHHH@Z");
//};

//public: enum hkResult hkPointerMap<int, int, struct hkContainerHeapAllocator>::remove(int)
//{
//    mangled_ppc("?remove@?$hkPointerMap@HHUhkContainerHeapAllocator@@@@QAA?AW4hkResult@@H@Z");
//};

//public: void hkPointerMap<int, int, struct hkContainerHeapAllocator>::clear(void)
//{
//    mangled_ppc("?clear@?$hkPointerMap@HHUhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: static void hkSingleton<class hkStackTracer>::replaceInstance(class hkStackTracer *)
//{
//    mangled_ppc("?replaceInstance@?$hkSingleton@VhkStackTracer@@@@SAXPAVhkStackTracer@@@Z");
//};

//public: int & hkArrayBase<int>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@H@@QAAAAHXZ");
//};

//public: void hkArrayBase<int>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@H@@QAAXH@Z");
//};

