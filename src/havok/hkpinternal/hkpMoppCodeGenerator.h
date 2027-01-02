#pragma once
#ifndef __HKPMOPPCODEGENERATOR_H__
#define __HKPMOPPCODEGENERATOR_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppCode.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppCodeGenerator : public hkReferencedObject
{
public:
    struct JumpCommandInfo
    {
        int m_position;
        int m_target;
    };

    explicit hkpMoppCodeGenerator(int size);
    virtual ~hkpMoppCodeGenerator();
    hkpMoppCode * compileCode();
    void validateJumpCommands() const;
    int getPos() const;
    int getSize() const;
    void undo(int numBytes);
    void pad(int numBytes);
    void addCode(int code);
    void addCommand5(int cmd, int param);
    void addCommand8(int cmd, int param);
    void addCommand16(int cmd, int param);
    void addCommand24(int cmd, int param);
    void addCommand32(int cmd, unsigned int param);
    void addParam24(int param);
    static void * operator new(unsigned int size);

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    friend class hkpMoppCompiler;
    friend class hkpMoppDefaultAssembler;
    friend int copyCodeAndEmbedTerminals(struct hkpMoppCompilerChunkInfo *, hkpMoppCodeGenerator *, hkpMoppCodeGenerator *, hkArray<unsigned int, hkContainerHeapAllocator> &);
    void resize();
    int m_capacity;
    int m_size;
    hkUint8 * m_code;
    hkArray<JumpCommandInfo> m_jumpCommands;
};

inline int hkpMoppCodeGenerator::getPos() const
{
    return m_size;
}

inline int hkpMoppCodeGenerator::getSize() const
{
    return m_capacity;
}

#ifdef HK_LIBRARY_BUILD
inline void * hkpMoppCodeGenerator::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * b = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)));
    b->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return b;
}

inline void hkpMoppCodeGenerator::undo(int numBytes)
{
    m_size -= numBytes;
}

inline void hkpMoppCodeGenerator::addCode(int code)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Builder/Assembler/hkpMoppCodeGenerator.inl"
#line 14
    HK_ASSERT(0x69edca5d, code >= 0);
#line 15
    HK_ASSERT(0x1577cb51, code < 0x100);
#pragma pop_macro("__FILE_HAVOK__")
    m_code[m_capacity - m_size - 1] = static_cast<hkUint8>(code);
    m_size++;
    if (m_size >= m_capacity)
    {
        resize();
    }
}

inline void hkpMoppCodeGenerator::pad(int numBytes)
{
    for (int i = 0; i < numBytes; i++)
    {
        addCode(0xcd);
    }
}

inline void hkpMoppCodeGenerator::addCommand5(int cmd, int param)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Builder/Assembler/hkpMoppCodeGenerator.inl"
#line 35
    HK_ASSERT(0x5b08b857, param >=0 && param < 0x20);
#pragma pop_macro("__FILE_HAVOK__")
    addCode(cmd + param);
}

inline void hkpMoppCodeGenerator::addCommand8(int cmd, int param)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Builder/Assembler/hkpMoppCodeGenerator.inl"
#line 41
    HK_ASSERT(0x601e552e, param >=0 && param < 0x100);
#pragma pop_macro("__FILE_HAVOK__")
    addCode(param);
    addCode(cmd);
}

inline void hkpMoppCodeGenerator::addCommand16(int cmd, int param)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Builder/Assembler/hkpMoppCodeGenerator.inl"
#line 48
    HK_ASSERT(0x19ee5a3f, param >=0 && param < 0x10000);
#pragma pop_macro("__FILE_HAVOK__")
    addCode(param & 0xff);
    addCode((param >> 8));
    addCode(cmd);
}

inline void hkpMoppCodeGenerator::addCommand24(int cmd, int param)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Builder/Assembler/hkpMoppCodeGenerator.inl"
#line 56
    HK_ASSERT(0x707eb4db, param >=0 && param < 0x1000000);
#pragma pop_macro("__FILE_HAVOK__")
    addCode(param & 0xff);
    addCode((param & 0xff00) >> 8);
    addCode((param & 0xff0000) >> 16);
    addCode(cmd);
}

inline void hkpMoppCodeGenerator::addCommand32(int cmd, unsigned int param)
{
    addCode(param & 0xff);
    addCode((param & 0xff00) >> 8);
    addCode((param & 0xff0000) >> 16);
    addCode((param & 0xff000000) >> 24);
    addCode(cmd);
}

inline void hkpMoppCodeGenerator::addParam24(int param)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Internal/Collide/Mopp/Builder/Assembler/hkpMoppCodeGenerator.inl"
#line 65
    HK_ASSERT(0x424ad75b, param >=0 && param < 0x1000000);
#pragma pop_macro("__FILE_HAVOK__")
    addCode(param & 0xff);
    addCode((param & 0xff00) >> 8);
    addCode((param & 0xff0000) >> 16);
}
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPCODEGENERATOR_H__

