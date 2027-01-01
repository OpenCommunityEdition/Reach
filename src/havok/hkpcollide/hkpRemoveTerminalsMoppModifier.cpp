/* ---------- headers */

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkBitField.h"
#include "havok/hkSceneData/hkxIndexBuffer.h" // hkIsPodType<unsigned int>
#include "havok/hkpinternal/hkpMoppMachine.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkpcollide/hkpShape.h"

#include "havok\hkpcollide\hkpRemoveTerminalsMoppModifier.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Shape\\Compound\\Tree\\Mopp\\Modifiers\\hkpRemoveTerminalsMoppModifier.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(
    const hkpMoppCode * code, const hkpShapeContainer * container, const hkArray<unsigned int> & shapes)
{
    hkAabb bounds;
    {
        float tolerance = 0.0f;
        if (shapes.getSize() == 0)
            return;

        __declspec(align(16)) hkpShapeBuffer buffer;
        {
            unsigned int firstKey = shapes[0];
            const hkpShape * first = container->getChildShape(firstKey, buffer);
            first->getAabb(hkTransform::getIdentity(), tolerance, bounds);
            for (int i = 1; i < shapes.getSize(); ++i)
            {
                const hkpShape * shape;
                {
                    unsigned int key = shapes[i];
                    shape = container->getChildShape(key, buffer);
                }
                {
                    hkAabb childBounds;
                    shape->getAabb(hkTransform::getIdentity(), tolerance, childBounds);
                    bounds.m_min.setMin4(bounds.m_min, childBounds.m_min);
                    bounds.m_max.setMax4(bounds.m_max, childBounds.m_max);
                }
            }
        }
    }
    m_tempShapesToRemove = &shapes;
    hkMoppModifyVirtualMachine_queryAabb(code, bounds, this);
    m_tempShapesToRemove = 0;
}

hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(
    const hkpMoppCode * code, const hkAabb & bounds, const hkArray<unsigned int> & shapes)
{
    m_tempShapesToRemove = &shapes;
    hkMoppModifyVirtualMachine_queryAabb(code, bounds, this);
    m_tempShapesToRemove = 0;
}

hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier()
    : m_tempShapesToRemove(0)
{
}

hkpRemoveTerminalsMoppModifier::~hkpRemoveTerminalsMoppModifier()
{
}

// Each removal stores a 24-bit byte offset and the original instruction.
unsigned int getMoppOffset(unsigned int info)
{
    return (info & 0xffffff00) >> 8;
}

void setMoppInstruction(unsigned int & info, unsigned char instruction)
{
    info &= 0xffffff00;
    info |= instruction;
}

unsigned char getMoppInstruction(unsigned int info)
{
    return static_cast<unsigned char>(info & 0xff);
}

void setMoppOffset(unsigned int & info, unsigned int offset)
{
    unsigned int bits = offset << 8;
    info &= 0xff;
    info |= bits;
}

void hkpRemoveTerminalsMoppModifier::applyRemoveTerminals(hkpMoppCode * code)
{
    for (int i = 0; i < m_removeInfo.getSize(); ++i)
    {
        unsigned char * program = &code->m_data[0] + getMoppOffset(m_removeInfo[i]);
        setMoppInstruction(m_removeInfo[i], *program);
        *program = 0;
    }
}

void hkpRemoveTerminalsMoppModifier::undoRemoveTerminals(hkpMoppCode * code)
{
    for (int i = 0; i < m_removeInfo.getSize(); ++i)
    {
        unsigned char * program = &code->m_data[0] + getMoppOffset(m_removeInfo[i]);
#line 107
        HK_ASSERT2(0x317ca32c, *program == 0, "Inconsistent use of undoRemoveTerminals. Modifiers must be 'undone' in the reverse order to that in which they were 'applied', or perhaps this modifier's undo has been called twice?");
        *program = getMoppInstruction(m_removeInfo[i]);
    }
}

hkBool hkpRemoveTerminalsMoppModifier::shouldTerminalBeRemoved(unsigned int terminal, const unsigned int * properties)
{
    int index = m_tempShapesToRemove->indexOf(terminal);
    return index >= 0;
}

void hkpRemoveTerminalsMoppModifier::addTerminalRemoveInfo(int offset)
{
    unsigned int & info = m_removeInfo.expandOne();
    setMoppInstruction(info, 0);
    setMoppOffset(info, offset);
}

hkBool hkpRemoveTerminalsMoppModifier2::shouldTerminalBeRemoved(unsigned int terminal, const unsigned int * properties)
{
    int enabled = m_tempEnabled->get(terminal);
    return !enabled;
}

hkpRemoveTerminalsMoppModifier2::hkpRemoveTerminalsMoppModifier2(const hkpMoppCode * code, const hkBitField & enabled)
    : m_tempEnabled(&enabled)
{
    hkAabb bounds;
    bounds.m_max.setAll(1e10f);
    bounds.m_min.setAll(-1e10f);
    hkMoppModifyVirtualMachine_queryAabb(code, bounds, this);
    m_tempEnabled = 0;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/BitField/hkBitField.inl"

int hkBitField::get(int index) const
{
#line 79
    HK_ASSERT(0x48d17bd3, index >= 0 && index < getSize());
    int word = index >> 5;
    return (m_words[word] >> (index & 31)) & 1;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpRemoveTerminalsMoppModifier2::`vftable'{for `hkpMoppModifier'}; // "??_7hkpRemoveTerminalsMoppModifier2@@6BhkpMoppModifier@@@"
// const hkpRemoveTerminalsMoppModifier2::`vftable'{for `hkReferencedObject'}; // "??_7hkpRemoveTerminalsMoppModifier2@@6BhkReferencedObject@@@"
// const hkpRemoveTerminalsMoppModifier2::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkpRemoveTerminalsMoppModifier2@@6BhkReferencedObject@@@"
// hkpRemoveTerminalsMoppModifier2::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpRemoveTerminalsMoppModifier2@@8"
// hkpRemoveTerminalsMoppModifier2::`RTTI Base Class Array'; // "??_R2hkpRemoveTerminalsMoppModifier2@@8"
// hkpRemoveTerminalsMoppModifier2::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpRemoveTerminalsMoppModifier2@@8"
// const hkpRemoveTerminalsMoppModifier2::`RTTI Complete Object Locator'{for `hkpMoppModifier'}; // "??_R4hkpRemoveTerminalsMoppModifier2@@6BhkpMoppModifier@@@"
// class hkpRemoveTerminalsMoppModifier2::`RTTI Type Descriptor'; // "??_R0?AVhkpRemoveTerminalsMoppModifier2@@@8"

// public: hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(class hkpMoppCode const *, class hkpShapeContainer const *, class hkArray<unsigned int, struct hkContainerHeapAllocator> const &);
// public: hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(class hkpMoppCode const *, class hkAabb const &, class hkArray<unsigned int, struct hkContainerHeapAllocator> const &);
// public: virtual hkpRemoveTerminalsMoppModifier::~hkpRemoveTerminalsMoppModifier(void);
// public: void hkpRemoveTerminalsMoppModifier::applyRemoveTerminals(class hkpMoppCode *);
// unsigned int getMoppOffset(unsigned int);
// void setMoppInstruction(unsigned int &, unsigned char);
// public: void hkpRemoveTerminalsMoppModifier::undoRemoveTerminals(class hkpMoppCode *);
// unsigned char getMoppInstruction(unsigned int);
// protected: virtual class hkBool hkpRemoveTerminalsMoppModifier::shouldTerminalBeRemoved(unsigned int, unsigned int const *);
// protected: virtual void hkpRemoveTerminalsMoppModifier::addTerminalRemoveInfo(int);
// void setMoppOffset(unsigned int &, unsigned int);
// protected: virtual class hkBool hkpRemoveTerminalsMoppModifier2::shouldTerminalBeRemoved(unsigned int, unsigned int const *);
// public: hkpRemoveTerminalsMoppModifier2::hkpRemoveTerminalsMoppModifier2(class hkpMoppCode const *, class hkBitField const &);
// public: int hkBitField::get(int) const;
// protected: hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(void);
// merged_83FD2F78;
// public: virtual hkpRemoveTerminalsMoppModifier2::~hkpRemoveTerminalsMoppModifier2(void);
// public: unsigned int & hkArray<unsigned int, struct hkContainerHeapAllocator>::expandOne(void);
// public: int hkArrayBase<unsigned int>::indexOf(unsigned int const &, int, int) const;
// public: unsigned int & hkArrayBase<unsigned int>::_expandOne(class hkMemoryAllocator &);
// [thunk]: public: virtual void * hkpRemoveTerminalsMoppModifier2::`vector deleting destructor'(unsigned int);

//public: hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(class hkpMoppCode const *, class hkpShapeContainer const *, class hkArray<unsigned int, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpRemoveTerminalsMoppModifier@@QAA@PBVhkpMoppCode@@PBVhkpShapeContainer@@ABV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(class hkpMoppCode const *, class hkAabb const &, class hkArray<unsigned int, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkpRemoveTerminalsMoppModifier@@QAA@PBVhkpMoppCode@@ABVhkAabb@@ABV?$hkArray@IUhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual hkpRemoveTerminalsMoppModifier::~hkpRemoveTerminalsMoppModifier(void)
//{
//    mangled_ppc("??1hkpRemoveTerminalsMoppModifier@@UAA@XZ");
//};

//public: void hkpRemoveTerminalsMoppModifier::applyRemoveTerminals(class hkpMoppCode *)
//{
//    mangled_ppc("?applyRemoveTerminals@hkpRemoveTerminalsMoppModifier@@QAAXPAVhkpMoppCode@@@Z");
//};

//unsigned int getMoppOffset(unsigned int)
//{
//    mangled_ppc("?getMoppOffset@@YAII@Z");
//};

//void setMoppInstruction(unsigned int &, unsigned char)
//{
//    mangled_ppc("?setMoppInstruction@@YAXAAIE@Z");
//};

//public: void hkpRemoveTerminalsMoppModifier::undoRemoveTerminals(class hkpMoppCode *)
//{
//    mangled_ppc("?undoRemoveTerminals@hkpRemoveTerminalsMoppModifier@@QAAXPAVhkpMoppCode@@@Z");
//};

//unsigned char getMoppInstruction(unsigned int)
//{
//    mangled_ppc("?getMoppInstruction@@YAEI@Z");
//};

//protected: virtual class hkBool hkpRemoveTerminalsMoppModifier::shouldTerminalBeRemoved(unsigned int, unsigned int const *)
//{
//    mangled_ppc("?shouldTerminalBeRemoved@hkpRemoveTerminalsMoppModifier@@MAA?AVhkBool@@IPBI@Z");
//};

//protected: virtual void hkpRemoveTerminalsMoppModifier::addTerminalRemoveInfo(int)
//{
//    mangled_ppc("?addTerminalRemoveInfo@hkpRemoveTerminalsMoppModifier@@MAAXH@Z");
//};

//void setMoppOffset(unsigned int &, unsigned int)
//{
//    mangled_ppc("?setMoppOffset@@YAXAAII@Z");
//};

//protected: virtual class hkBool hkpRemoveTerminalsMoppModifier2::shouldTerminalBeRemoved(unsigned int, unsigned int const *)
//{
//    mangled_ppc("?shouldTerminalBeRemoved@hkpRemoveTerminalsMoppModifier2@@MAA?AVhkBool@@IPBI@Z");
//};

//public: hkpRemoveTerminalsMoppModifier2::hkpRemoveTerminalsMoppModifier2(class hkpMoppCode const *, class hkBitField const &)
//{
//    mangled_ppc("??0hkpRemoveTerminalsMoppModifier2@@QAA@PBVhkpMoppCode@@ABVhkBitField@@@Z");
//};

//public: int hkBitField::get(int) const
//{
//    mangled_ppc("?get@hkBitField@@QBAHH@Z");
//};

//protected: hkpRemoveTerminalsMoppModifier::hkpRemoveTerminalsMoppModifier(void)
//{
//    mangled_ppc("??0hkpRemoveTerminalsMoppModifier@@IAA@XZ");
//};

//merged_83FD2F78
//{
//    mangled_ppc("merged_83FD2F78");
//};

//public: virtual hkpRemoveTerminalsMoppModifier2::~hkpRemoveTerminalsMoppModifier2(void)
//{
//    mangled_ppc("??1hkpRemoveTerminalsMoppModifier2@@UAA@XZ");
//};

//public: unsigned int & hkArray<unsigned int, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@IUhkContainerHeapAllocator@@@@QAAAAIXZ");
//};

//public: int hkArrayBase<unsigned int>::indexOf(unsigned int const &, int, int) const
//{
//    mangled_ppc("?indexOf@?$hkArrayBase@I@@QBAHABIHH@Z");
//};

//public: unsigned int & hkArrayBase<unsigned int>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@I@@QAAAAIAAVhkMemoryAllocator@@@Z");
//};

//[thunk]: public: virtual void * hkpRemoveTerminalsMoppModifier2::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkpRemoveTerminalsMoppModifier2@@W7AAPAXI@Z");
//};

