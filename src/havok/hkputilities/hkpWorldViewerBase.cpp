/* ---------- headers */

#include "havok\hkputilities\hkpWorldViewerBase.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkString.h"

hkpWorldViewerBase::hkpWorldViewerBase(hkArray<hkProcessContext *> const & contexts)
    : hkProcess(true)
    , m_context(0)
{
    int i;
    int const numContexts = contexts.getSize();
    for (i = 0; i < numContexts; ++i)
    {
        if (hkString::strCmp("Physics", contexts[i]->getType()) == 0)
        {
            m_context = static_cast<hkpPhysicsContext *>(contexts[i]);
            break;
        }
    }
    if (m_context)
    {
        m_context->addWorldAddedListener(this);
        m_context->addReference();
    }
}

hkpWorldViewerBase::~hkpWorldViewerBase()
{
    if (m_context)
    {
        m_context->removeWorldAddedListener(this);
        m_context->removeReference();
        m_context = 0;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpWorldViewerBase::`vftable'{for `hkpPhysicsContextWorldListener'}; // "??_7hkpWorldViewerBase@@6BhkpPhysicsContextWorldListener@@@"
// const hkpWorldViewerBase::`vftable'{for `hkProcess'}; // "??_7hkpWorldViewerBase@@6BhkProcess@@@"
// const hkpWorldViewerBase::`vftable'{for `hkReferencedObject'}; // "??_7hkpWorldViewerBase@@6BhkReferencedObject@@@"
// const hkpWorldViewerBase::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpWorldViewerBase@@6BhkReferencedObject@@@"
// const hkpWorldViewerBase::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkpWorldViewerBase@@6BhkProcess@@@"
// const hkpWorldViewerBase::`RTTI Complete Object Locator'{for `hkpPhysicsContextWorldListener'}; // "??_R4hkpWorldViewerBase@@6BhkpPhysicsContextWorldListener@@@"
// const hkProcess::`RTTI Complete Object Locator'; // "??_R4hkProcess@@6B@"
// const hkpPhysicsContextWorldListener::`RTTI Complete Object Locator'; // "??_R4hkpPhysicsContextWorldListener@@6B@"

// public: hkpWorldViewerBase::hkpWorldViewerBase(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: virtual hkpWorldViewerBase::~hkpWorldViewerBase(void);
// public: hkProcess::hkProcess(class hkBool);
// public: virtual void hkProcess::getConsumableCommands(unsigned char *&, int &);
// public: virtual void hkProcess::consumeCommand(unsigned char);
// public: virtual void hkProcess::step(float);
// merged_83F5E0A0;
// public: virtual hkProcess::~hkProcess(void);
// merged_83F5E100;
// public: hkpPhysicsContextWorldListener::hkpPhysicsContextWorldListener(void);
// merged_83F5E168;
// public: virtual hkpPhysicsContextWorldListener::~hkpPhysicsContextWorldListener(void);
// [thunk]: public: virtual void * hkpWorldViewerBase::`vector deleting destructor'(unsigned int);
// [thunk]: public: virtual void * hkpWorldViewerBase::`vector deleting destructor'(unsigned int);

//public: hkpWorldViewerBase::hkpWorldViewerBase(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpWorldViewerBase@@QAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual hkpWorldViewerBase::~hkpWorldViewerBase(void)
//{
//    mangled_ppc("??1hkpWorldViewerBase@@UAA@XZ");
//};

//public: hkProcess::hkProcess(class hkBool)
//{
//    mangled_ppc("??0hkProcess@@QAA@VhkBool@@@Z");
//};

//public: virtual void hkProcess::getConsumableCommands(unsigned char *&, int &)
//{
//    mangled_ppc("?getConsumableCommands@hkProcess@@UAAXAAPAEAAH@Z");
//};

//public: virtual void hkProcess::consumeCommand(unsigned char)
//{
//    mangled_ppc("?consumeCommand@hkProcess@@UAAXE@Z");
//};

//public: virtual void hkProcess::step(float)
//{
//    mangled_ppc("?step@hkProcess@@UAAXM@Z");
//};

//merged_83F5E0A0
//{
//    mangled_ppc("merged_83F5E0A0");
//};

//public: virtual hkProcess::~hkProcess(void)
//{
//    mangled_ppc("??1hkProcess@@UAA@XZ");
//};

//merged_83F5E100
//{
//    mangled_ppc("merged_83F5E100");
//};

//public: hkpPhysicsContextWorldListener::hkpPhysicsContextWorldListener(void)
//{
//    mangled_ppc("??0hkpPhysicsContextWorldListener@@QAA@XZ");
//};

//merged_83F5E168
//{
//    mangled_ppc("merged_83F5E168");
//};

//public: virtual hkpPhysicsContextWorldListener::~hkpPhysicsContextWorldListener(void)
//{
//    mangled_ppc("??1hkpPhysicsContextWorldListener@@UAA@XZ");
//};

//[thunk]: public: virtual void * hkpWorldViewerBase::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWorldViewerBase@@WCA@AAPAXI@Z");
//};

//[thunk]: public: virtual void * hkpWorldViewerBase::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpWorldViewerBase@@W7AAPAXI@Z");
//};

