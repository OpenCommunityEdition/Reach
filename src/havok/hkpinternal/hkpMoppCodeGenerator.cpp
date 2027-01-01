/* ---------- headers */

#define HK_SOURCE_ROOT "r:\\depot\\Other\\DevRel\\Clients\\Bungie\\Reach\\700\\700_Release\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkString.h"

#include "havok\hkpinternal\hkpMoppCodeGenerator.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Builder\\Assembler\\hkpMoppCodeGenerator.cpp"
static const int HK_MEMORY_CLASS_MOPP = 41;
static const int HK_MOPP_JUMP_CHUNK32 = 0x70;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpMoppCodeGenerator::hkpMoppCodeGenerator(int size)
{
    m_code = hkAllocate<hkUint8>(size, HK_MEMORY_CLASS_MOPP);
    m_capacity = size;
    m_size = 0;
}

hkpMoppCodeGenerator::~hkpMoppCodeGenerator()
{
    if (m_code)
        hkDeallocate(m_code);
}

void hkpMoppCodeGenerator::resize()
{
    // Commands are written backwards, so the old data stays at the end.
    hkUint8 * newCode = hkAllocate<hkUint8>(m_capacity * 2, HK_MEMORY_CLASS_MOPP);
    hkString::memSet(newCode, 0xcd, m_capacity);
    hkString::memCpy(newCode + m_capacity, m_code, m_capacity);
    m_capacity *= 2;
    hkDeallocate(m_code);
    m_code = newCode;
}

hkpMoppCode * hkpMoppCodeGenerator::compileCode()
{
    validateJumpCommands();
    int size = m_size;
    hkpMoppCode * code = new hkpMoppCode;
    code->m_data.reserveExactly(size);
    code->m_data.setSize(size);
    hkString::memCpy(&code->m_data[0], m_code + (m_capacity - m_size), size);
    hkDeallocate(m_code);
    m_code = HK_NULL;
    m_size = 0;
    m_capacity = size;
    return code;
}

void hkpMoppCodeGenerator::validateJumpCommands() const
{
    for (int i = 0; i < m_jumpCommands.getSize(); ++i)
    {
        JumpCommandInfo const & jc = m_jumpCommands[i];
        if (m_code[getSize() - jc.m_position] != HK_MOPP_JUMP_CHUNK32)
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x7584cd60,
                "m_code[ getSize() - jc.m_position] == HK_MOPP_JUMP_CHUNK32", __FILE_HAVOK__, 84))
                __debugbreak();
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpMoppCodeGenerator::`RTTI Complete Object Locator'; // "??_R4hkpMoppCodeGenerator@@6B@"
// hkpMoppCodeGenerator::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMoppCodeGenerator@@8"
// hkpMoppCodeGenerator::`RTTI Base Class Array'; // "??_R2hkpMoppCodeGenerator@@8"
// hkpMoppCodeGenerator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMoppCodeGenerator@@8"
// class hkpMoppCodeGenerator::`RTTI Type Descriptor'; // "??_R0?AVhkpMoppCodeGenerator@@@8"

// public: hkpMoppCodeGenerator::hkpMoppCodeGenerator(int);
// public: virtual hkpMoppCodeGenerator::~hkpMoppCodeGenerator(void);
// protected: void hkpMoppCodeGenerator::resize(void);
// public: class hkpMoppCode * hkpMoppCodeGenerator::compileCode(void);
// public: void hkpMoppCodeGenerator::validateJumpCommands(void) const;
// merged_848050F0;
// public: static void hkpMoppCodeGenerator::operator delete(void *);
// public: hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>(void);
// public: struct hkpMoppCodeGenerator::JumpCommandInfo const & hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::operator[](int) const;
// public: hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>::~hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::~hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>(void);
// unsigned char * hkAllocate<unsigned char>(int, int);
// void hkDeallocate<unsigned char>(unsigned char *);
// public: void hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkpMoppCodeGenerator::JumpCommandInfo>(struct hkpMoppCodeGenerator::JumpCommandInfo *, int, struct hkTraitBool<0>);

//public: hkpMoppCodeGenerator::hkpMoppCodeGenerator(int)
//{
//    mangled_ppc("??0hkpMoppCodeGenerator@@QAA@H@Z");
//};

//public: virtual hkpMoppCodeGenerator::~hkpMoppCodeGenerator(void)
//{
//    mangled_ppc("??1hkpMoppCodeGenerator@@UAA@XZ");
//};

//protected: void hkpMoppCodeGenerator::resize(void)
//{
//    mangled_ppc("?resize@hkpMoppCodeGenerator@@IAAXXZ");
//};

//public: class hkpMoppCode * hkpMoppCodeGenerator::compileCode(void)
//{
//    mangled_ppc("?compileCode@hkpMoppCodeGenerator@@QAAPAVhkpMoppCode@@XZ");
//};

//public: void hkpMoppCodeGenerator::validateJumpCommands(void) const
//{
//    mangled_ppc("?validateJumpCommands@hkpMoppCodeGenerator@@QBAXXZ");
//};

//merged_848050F0
//{
//    mangled_ppc("merged_848050F0");
//};

//public: static void hkpMoppCodeGenerator::operator delete(void *)
//{
//    mangled_ppc("??3hkpMoppCodeGenerator@@SAXPAX@Z");
//};

//public: hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>::hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UJumpCommandInfo@hkpMoppCodeGenerator@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UJumpCommandInfo@hkpMoppCodeGenerator@@@@QAA@XZ");
//};

//public: struct hkpMoppCodeGenerator::JumpCommandInfo const & hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UJumpCommandInfo@hkpMoppCodeGenerator@@@@QBAABUJumpCommandInfo@hkpMoppCodeGenerator@@H@Z");
//};

//public: hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>::~hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UJumpCommandInfo@hkpMoppCodeGenerator@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::~hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UJumpCommandInfo@hkpMoppCodeGenerator@@@@QAA@XZ");
//};

//unsigned char * hkAllocate<unsigned char>(int, int)
//{
//    mangled_ppc("??$hkAllocate@E@@YAPAEHH@Z");
//};

//void hkDeallocate<unsigned char>(unsigned char *)
//{
//    mangled_ppc("??$hkDeallocate@E@@YAXPAE@Z");
//};

//public: void hkArray<struct hkpMoppCodeGenerator::JumpCommandInfo, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UJumpCommandInfo@hkpMoppCodeGenerator@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UJumpCommandInfo@hkpMoppCodeGenerator@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UJumpCommandInfo@hkpMoppCodeGenerator@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpMoppCodeGenerator::JumpCommandInfo>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UJumpCommandInfo@hkpMoppCodeGenerator@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkpMoppCodeGenerator::JumpCommandInfo>(struct hkpMoppCodeGenerator::JumpCommandInfo *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UJumpCommandInfo@hkpMoppCodeGenerator@@@hkArrayUtil@@SAXPAUJumpCommandInfo@hkpMoppCodeGenerator@@HU?$hkTraitBool@$0A@@@@Z");
//};

