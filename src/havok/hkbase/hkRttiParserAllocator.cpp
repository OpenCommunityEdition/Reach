/* ---------- headers */

#include "havok\hkbase\hkRttiParserAllocator.h"

#include "havok\hkbase\hkMemoryAllocator.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkRttiParserAllocator::hkRttiParserAllocator(hkMemoryAllocator * allocator)
    : m_server(allocator)
    , m_nodes(sizeof(hkRttiParser::Node), __alignof(hkRttiParser::Node), 1024, &m_server)
    , m_allocator(allocator)
    , m_buffers(0)
{
}

hkRttiParserAllocator::~hkRttiParserAllocator()
{
    clear();
}

hkRttiParser::Node * hkRttiParserAllocator::newNode(hkRttiParser::Type type)
{
    hkRttiParser::Node * node = static_cast<hkRttiParser::Node *>(m_nodes.alloc());
    node->m_type = type;
    node->m_name.empty();
    node->m_contains = 0;
    node->m_next = 0;
    node->m_dimension = 0;
    return node;
}

void * hkRttiParserAllocator::newBuffer(int size)
{
    Buffer * buffer = static_cast<Buffer *>(m_allocator->blockAlloc(size + sizeof(Buffer)));
    buffer->m_size = size + sizeof(Buffer);
    buffer->m_next = m_buffers;
    m_buffers = buffer;
    return buffer + 1;
}

void hkRttiParserAllocator::clear()
{
    m_nodes.freeAll();
    Buffer * buffer = m_buffers;
    while (buffer)
    {
        Buffer * next = buffer->m_next;
        m_allocator->blockFree(buffer, buffer->m_size);
        buffer = next;
    }
    m_buffers = 0;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkRttiParserAllocator::`RTTI Complete Object Locator'; // "??_R4hkRttiParserAllocator@@6B@"
// hkRttiParserAllocator::`RTTI Class Hierarchy Descriptor'; // "??_R3hkRttiParserAllocator@@8"
// hkRttiParserAllocator::`RTTI Base Class Array'; // "??_R2hkRttiParserAllocator@@8"
// hkRttiParserAllocator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkRttiParserAllocator@@8"
// hkRttiParser::Allocator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@Allocator@hkRttiParser@@8"
// hkRttiParser::Allocator::`RTTI Class Hierarchy Descriptor'; // "??_R3Allocator@hkRttiParser@@8"
// hkRttiParser::Allocator::`RTTI Base Class Array'; // "??_R2Allocator@hkRttiParser@@8"
// const hkRttiParser::Allocator::`RTTI Complete Object Locator'; // "??_R4Allocator@hkRttiParser@@6B@"
// class hkRttiParserAllocator::`RTTI Type Descriptor'; // "??_R0?AVhkRttiParserAllocator@@@8"
// struct hkRttiParser::Allocator::`RTTI Type Descriptor'; // "??_R0?AUAllocator@hkRttiParser@@@8"

// public: hkRttiParserAllocator::hkRttiParserAllocator(class hkMemoryAllocator *);
// public: virtual hkRttiParserAllocator::~hkRttiParserAllocator(void);
// public: virtual struct hkRttiParser::Node * hkRttiParserAllocator::newNode(enum hkRttiParser::Type);
// public: virtual void * hkRttiParserAllocator::newBuffer(int);
// public: virtual void hkRttiParserAllocator::clear(void);
// merged_83F0F1C8;
// public: static void hkRttiParserAllocator::operator delete(void *);
// public: hkRttiParser::Allocator::Allocator(void);
// merged_83F0F238;
// public: virtual hkRttiParser::Allocator::~Allocator(void);
// public: void hkSubString::empty(void);

//public: hkRttiParserAllocator::hkRttiParserAllocator(class hkMemoryAllocator *)
//{
//    mangled_ppc("??0hkRttiParserAllocator@@QAA@PAVhkMemoryAllocator@@@Z");
//};

//public: virtual hkRttiParserAllocator::~hkRttiParserAllocator(void)
//{
//    mangled_ppc("??1hkRttiParserAllocator@@UAA@XZ");
//};

//public: virtual struct hkRttiParser::Node * hkRttiParserAllocator::newNode(enum hkRttiParser::Type)
//{
//    mangled_ppc("?newNode@hkRttiParserAllocator@@UAAPAUNode@hkRttiParser@@W4Type@3@@Z");
//};

//public: virtual void * hkRttiParserAllocator::newBuffer(int)
//{
//    mangled_ppc("?newBuffer@hkRttiParserAllocator@@UAAPAXH@Z");
//};

//public: virtual void hkRttiParserAllocator::clear(void)
//{
//    mangled_ppc("?clear@hkRttiParserAllocator@@UAAXXZ");
//};

//merged_83F0F1C8
//{
//    mangled_ppc("merged_83F0F1C8");
//};

//public: static void hkRttiParserAllocator::operator delete(void *)
//{
//    mangled_ppc("??3hkRttiParserAllocator@@SAXPAX@Z");
//};

//public: hkRttiParser::Allocator::Allocator(void)
//{
//    mangled_ppc("??0Allocator@hkRttiParser@@QAA@XZ");
//};

//merged_83F0F238
//{
//    mangled_ppc("merged_83F0F238");
//};

//public: virtual hkRttiParser::Allocator::~Allocator(void)
//{
//    mangled_ppc("??1Allocator@hkRttiParser@@UAA@XZ");
//};

//public: void hkSubString::empty(void)
//{
//    mangled_ppc("?empty@hkSubString@@QAAXXZ");
//};

