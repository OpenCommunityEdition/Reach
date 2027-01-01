/* ---------- headers */

#include "havok\hkserialize\hkStructureLayout.h"

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkPointerMap.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Util\\hkStructureLayout.cpp"

/* ---------- definitions */

/* ---------- prototypes */

typedef hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> ClassMap;

void retargetClassInplace(hkClass & topLevelClass, hkStructureLayout::LayoutRules const & rules, ClassMap & classesDone, int recursive);
int computeMemberSize(hkClassMember const & member, hkStructureLayout::LayoutRules const & rules, hkClassMember::Type type);
int getLayoutAlignment(hkClassMember const & member, hkClassMember::Type type, int pointerSize);

/* ---------- globals */

static hkUint8 const endianTest[4] = { 1, 0, 0, 0 };

hkStructureLayout::LayoutRules const hkStructureLayout::HostLayoutRules =
{
    sizeof(void *),
    *reinterpret_cast<unsigned int const *>(endianTest) == 1,
    0,
    1
};

/* ---------- public code */

hkStructureLayout::hkStructureLayout()
    : m_rules(HostLayoutRules)
{
}

hkStructureLayout::hkStructureLayout(LayoutRules const & rules)
{
    m_rules = rules;
}

void hkStructureLayout::computeMemberOffsetsInplace(hkClass & klass, ClassMap & classesDone, int recursive) const
{
    if (classesDone.hasKey(&klass) == false)
    {
        retargetClassInplace(klass, m_rules, classesDone, recursive);
    }
}

void retargetClassInplace(hkClass & topLevelClass, hkStructureLayout::LayoutRules const & rules, ClassMap & classesDone, int recursive)
{
#line 292
    HK_ASSERT(0x8301838b, classesDone.hasKey( &topLevelClass ) == false);
    classesDone.insert(&topLevelClass, 0);
    if (recursive)
    {
        int numMembers = topLevelClass.getNumMembers();
        for (int i = 0; i < numMembers; ++i)
        {
            hkClassMember & member = topLevelClass.getMember(i);
            if (member.hasClass() && classesDone.hasKey(&member.getStructClass()) == false)
            {
                retargetClassInplace(const_cast<hkClass &>(member.getStructClass()), rules, classesDone, recursive);
            }
        }
    }
    hkArray<hkClass *, hkContainerTempAllocator> hier;
    {
        hkClass const * parent = &topLevelClass;
        while (parent)
        {
            hier.insertAt(0, const_cast<hkClass *>(parent));
            parent = parent->getParent();
        }
    }
#line 324
    HK_ASSERT2(0x55e6397d, topLevelClass.hasVtable() == false || hkSerializerHostDetection::vtableAlwaysFirst || hier[0]->getNumMembers() == 0, "The vtable for " << topLevelClass.getName() << " is not at the start of the class.");
#line 326
    HK_ASSERT2(0x45797d50, topLevelClass.hasVtable() == hier[0]->hasVtable(), "Virtual class inheriting from nonvirtual class not supported");

    int currentOffset = 0;
    int alignment = 1;
    int pointerSize = rules.m_bytesInPointer;
    int vtableSize = rules.m_bytesInPointer;
    for (int i = 0; i < hier.getSize(); ++i)
    {
        hkClass & klass = *hier[i];
        for (int j = 0; j < klass.getNumDeclaredInterfaces(); ++j)
        {
            if (currentOffset % pointerSize)
            {
                currentOffset -= currentOffset % pointerSize;
                currentOffset += pointerSize;
            }
            currentOffset += vtableSize;
            if (pointerSize > alignment)
            {
                alignment = pointerSize;
            }
        }
        for (int j = 0; j < klass.getNumDeclaredMembers(); ++j)
        {
            hkClassMember & member = const_cast<hkClassMember &>(klass.getDeclaredMember(j));
            if (currentOffset == 0 && i != 0 && !rules.m_emptyBaseClassOptimization)
            {
                currentOffset = 1;
            }
            int align = getLayoutAlignment(member, member.getType(), rules.m_bytesInPointer);
            if (align > alignment)
            {
                alignment = align;
            }
            if (currentOffset % align)
            {
                currentOffset -= currentOffset % align;
                currentOffset += align;
            }
            if (member.getOffset() != currentOffset)
            {
                member.setOffset(currentOffset);
            }
            currentOffset += computeMemberSize(member, rules, member.getType());
        }
        int paddedSize = currentOffset;
        if (paddedSize % alignment)
        {
            paddedSize -= paddedSize % alignment;
            paddedSize += alignment;
        }
        int newSize = paddedSize ? paddedSize : 1;
        if (klass.getObjectSize() != newSize)
        {
            klass.setObjectSize(newSize);
        }
        if (!rules.m_reusePaddingOptimization)
        {
            currentOffset = paddedSize;
        }
    }
}

int computeMemberSize(hkClassMember const & member, hkStructureLayout::LayoutRules const & rules, hkClassMember::Type type)
{
    int size = 0;
    switch (type)
    {
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
        size = member.getSizeInBytes();
        break;
    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_CSTRING:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_STRINGPTR:
        size = rules.m_bytesInPointer;
        size *= member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
        break;
    case hkClassMember::TYPE_VARIANT:
        size = 2 * rules.m_bytesInPointer;
        break;
    case hkClassMember::TYPE_ARRAY:
        size = 4;
        // Fall through for the shared data pointer and size.
    case hkClassMember::TYPE_SIMPLEARRAY:
        size += rules.m_bytesInPointer + 4;
        break;
    case hkClassMember::TYPE_STRUCT:
    {
        hkClass const & klass = member.getStructClass();
        size = klass.getObjectSize();
        size *= member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
        break;
    }
    case hkClassMember::TYPE_ZERO:
        size = computeMemberSize(member, rules, member.getSubType());
        break;
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        size = 2 * rules.m_bytesInPointer + 4;
        break;
    case hkClassMember::TYPE_INPLACEARRAY:
#line 192
        HK_ASSERT2(0x50a18b57, 0, "Inplace Array not currently handled in structure layout computations.");
        break;
    default:
    {
        char buf[512];
        hkErrStream stream(buf, sizeof(buf));
        stream << "Unknown class member type in structureLayout::getMemberSize().";
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x50a18b58, buf, __FILE_HAVOK__, 197))
        {
            __debugbreak();
        }
    }
    }
    return size;
}

int getLayoutAlignment(hkClassMember const & member, hkClassMember::Type type, int pointerSize)
{
    int align = -1;
    switch (type)
    {
    case hkClassMember::TYPE_VOID:
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
        align = member.getAlignment();
        break;
    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_CSTRING:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_STRINGPTR:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
    case hkClassMember::TYPE_VARIANT:
        align = pointerSize;
        break;
    case hkClassMember::TYPE_ZERO:
        align = getLayoutAlignment(member, member.getSubType(), pointerSize);
        break;
    case hkClassMember::TYPE_STRUCT:
    {
#line 255
        HK_ASSERT(0x2a66fb73, member.hasClass());
        int alignment = 1;
        hkClass const & klass = member.getStructClass();
        for (int i = 0; i < klass.getNumMembers(); ++i)
        {
            hkClassMember const & field = klass.getMember(i);
            int align = getLayoutAlignment(field, field.getType(), pointerSize);
            if (align > alignment)
            {
                alignment = align;
            }
        }
        align = alignment;
        break;
    }
    case hkClassMember::TYPE_INPLACEARRAY:
    case hkClassMember::TYPE_MAX:
#line 273
        HK_ASSERT(0x4a8dd63d, 0);
    }
#line 277
    HK_ASSERT(0x6b0ba3d6, align != -1);
    {
        int alignmentFlags = member.getFlags().get(hkClassMember::ALIGN_8 | hkClassMember::ALIGN_16);
        if (alignmentFlags)
        {
            align = hkMath::max2(alignmentFlags == hkClassMember::ALIGN_16 ? 16 : 8, align);
        }
    }
    return align;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::MsvcWin32LayoutRules; // "?MsvcWin32LayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::MsvcXboxLayoutRules; // "?MsvcXboxLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::MsvcAmd64LayoutRules; // "?MsvcAmd64LayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::CwPs2LayoutRules; // "?CwPs2LayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::CwNgcLayoutRules; // "?CwNgcLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::CwPspLayoutRules; // "?CwPspLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::CwWiiLayoutRules; // "?CwWiiLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Gcc32Ps2LayoutRules; // "?Gcc32Ps2LayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Gcc151PspLayoutRules; // "?Gcc151PspLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Gcc295LinuxLayoutRules; // "?Gcc295LinuxLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Gcc33LinuxLayoutRules; // "?Gcc33LinuxLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Gcc33Amd64LinuxLayoutRules; // "?Gcc33Amd64LinuxLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Sn31Ps2LayoutRules; // "?Sn31Ps2LayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Sn10PspLayoutRules; // "?Sn10PspLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Sn393NgcLayoutRules; // "?Sn393NgcLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Xbox360LayoutRules; // "?Xbox360LayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::GccPs3LayoutRules; // "?GccPs3LayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Gcc40MacPpcLayoutRules; // "?Gcc40MacPpcLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::Gcc40MacIntelLayoutRules; // "?Gcc40MacIntelLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"
// public: static struct hkStructureLayout::LayoutRules const hkStructureLayout::HostLayoutRules; // "?HostLayoutRules@hkStructureLayout@@2ULayoutRules@1@B"

// public: hkStructureLayout::hkStructureLayout(void);
// public: hkStructureLayout::hkStructureLayout(struct hkStructureLayout::LayoutRules const &);
// public: void hkStructureLayout::computeMemberOffsetsInplace(class hkClass &, class hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator> &, int) const;
// void retargetClassInplace(class hkClass &, struct hkStructureLayout::LayoutRules const &, class hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator> &, int);
// int computeMemberSize(class hkClassMember const &, struct hkStructureLayout::LayoutRules const &, enum hkClassMember::Type);
// int getLayoutAlignment(class hkClassMember const &, enum hkClassMember::Type, int);
// public: unsigned short hkFlags<enum hkClassMember::FlagValues, unsigned short>::get(unsigned short) const;
// public: int hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>::insert(class hkClass const *, int);
// public: class hkBool hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>::hasKey(class hkClass const *) const;
// public: hkArray<class hkClass *, struct hkContainerTempAllocator>::hkArray<class hkClass *, struct hkContainerTempAllocator>(void);
// public: void hkArray<class hkClass *, struct hkContainerTempAllocator>::insertAt(int, class hkClass *const &);
// public: hkArrayBase<class hkClass *>::hkArrayBase<class hkClass *>(void);
// public: class hkClass *& hkArrayBase<class hkClass *>::operator[](int);
// public: int hkArrayBase<class hkClass *>::getSize(void) const;
// public: void hkArrayBase<class hkClass *>::_insertAt(class hkMemoryAllocator &, int, class hkClass *const &);
// public: hkArray<class hkClass *, struct hkContainerTempAllocator>::~hkArray<class hkClass *, struct hkContainerTempAllocator>(void);
// public: hkArrayBase<class hkClass *>::~hkArrayBase<class hkClass *>(void);
// public: void hkArray<class hkClass *, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkClass *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<class hkClass *>::_insertAt(class hkMemoryAllocator &, int, class hkClass *const *, int);
// public: int hkArrayBase<class hkClass *>::getCapacity(void) const;
// public: void hkArrayBase<class hkClass *>::clear(void);
// public: void hkArrayBase<class hkClass *>::_spliceInto(class hkMemoryAllocator &, int, int, class hkClass *const *, int);
// public: void hkArrayBase<class hkClass *>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<class hkClass *>(class hkClass **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithArray<class hkClass *>(class hkClass **, int, class hkClass *const *, struct hkTraitBool<1>);
// public: void hkClassMember::setOffset(int);

//public: hkStructureLayout::hkStructureLayout(void)
//{
//    mangled_ppc("??0hkStructureLayout@@QAA@XZ");
//};

//public: hkStructureLayout::hkStructureLayout(struct hkStructureLayout::LayoutRules const &)
//{
//    mangled_ppc("??0hkStructureLayout@@QAA@ABULayoutRules@0@@Z");
//};

//public: void hkStructureLayout::computeMemberOffsetsInplace(class hkClass &, class hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator> &, int) const
//{
//    mangled_ppc("?computeMemberOffsetsInplace@hkStructureLayout@@QBAXAAVhkClass@@AAV?$hkPointerMap@PBVhkClass@@HUhkContainerHeapAllocator@@@@H@Z");
//};

//void retargetClassInplace(class hkClass &, struct hkStructureLayout::LayoutRules const &, class hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator> &, int)
//{
//    mangled_ppc("?retargetClassInplace@@YAXAAVhkClass@@ABULayoutRules@hkStructureLayout@@AAV?$hkPointerMap@PBVhkClass@@HUhkContainerHeapAllocator@@@@H@Z");
//};

//int computeMemberSize(class hkClassMember const &, struct hkStructureLayout::LayoutRules const &, enum hkClassMember::Type)
//{
//    mangled_ppc("?computeMemberSize@@YAHABVhkClassMember@@ABULayoutRules@hkStructureLayout@@W4Type@1@@Z");
//};

//int getLayoutAlignment(class hkClassMember const &, enum hkClassMember::Type, int)
//{
//    mangled_ppc("?getLayoutAlignment@@YAHABVhkClassMember@@W4Type@1@H@Z");
//};

//public: unsigned short hkFlags<enum hkClassMember::FlagValues, unsigned short>::get(unsigned short) const
//{
//    mangled_ppc("?get@?$hkFlags@W4FlagValues@hkClassMember@@G@@QBAGG@Z");
//};

//public: int hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>::insert(class hkClass const *, int)
//{
//    mangled_ppc("?insert@?$hkPointerMap@PBVhkClass@@HUhkContainerHeapAllocator@@@@QAAHPBVhkClass@@H@Z");
//};

//public: class hkBool hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator>::hasKey(class hkClass const *) const
//{
//    mangled_ppc("?hasKey@?$hkPointerMap@PBVhkClass@@HUhkContainerHeapAllocator@@@@QBA?AVhkBool@@PBVhkClass@@@Z");
//};

//public: hkArray<class hkClass *, struct hkContainerTempAllocator>::hkArray<class hkClass *, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAVhkClass@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: void hkArray<class hkClass *, struct hkContainerTempAllocator>::insertAt(int, class hkClass *const &)
//{
//    mangled_ppc("?insertAt@?$hkArray@PAVhkClass@@UhkContainerTempAllocator@@@@QAAXHABQAVhkClass@@@Z");
//};

//public: hkArrayBase<class hkClass *>::hkArrayBase<class hkClass *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAVhkClass@@@@QAA@XZ");
//};

//public: class hkClass *& hkArrayBase<class hkClass *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkClass@@@@QAAAAPAVhkClass@@H@Z");
//};

//public: int hkArrayBase<class hkClass *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkClass@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkClass *>::_insertAt(class hkMemoryAllocator &, int, class hkClass *const &)
//{
//    mangled_ppc("?_insertAt@?$hkArrayBase@PAVhkClass@@@@QAAXAAVhkMemoryAllocator@@HABQAVhkClass@@@Z");
//};

//public: hkArray<class hkClass *, struct hkContainerTempAllocator>::~hkArray<class hkClass *, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAVhkClass@@UhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkClass *>::~hkArrayBase<class hkClass *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAVhkClass@@@@QAA@XZ");
//};

//public: void hkArray<class hkClass *, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAVhkClass@@UhkContainerTempAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkClass *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAVhkClass@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<class hkClass *>::_insertAt(class hkMemoryAllocator &, int, class hkClass *const *, int)
//{
//    mangled_ppc("?_insertAt@?$hkArrayBase@PAVhkClass@@@@QAAXAAVhkMemoryAllocator@@HPBQAVhkClass@@H@Z");
//};

//public: int hkArrayBase<class hkClass *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkClass@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkClass *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAVhkClass@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkClass *>::_spliceInto(class hkMemoryAllocator &, int, int, class hkClass *const *, int)
//{
//    mangled_ppc("?_spliceInto@?$hkArrayBase@PAVhkClass@@@@QAAXAAVhkMemoryAllocator@@HHPBQAVhkClass@@H@Z");
//};

//public: void hkArrayBase<class hkClass *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PAVhkClass@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<class hkClass *>(class hkClass **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAVhkClass@@@hkArrayUtil@@SAXPAPAVhkClass@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithArray<class hkClass *>(class hkClass **, int, class hkClass *const *, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithArray@PAVhkClass@@@hkArrayUtil@@SAXPAPAVhkClass@@HPBQAV1@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkClassMember::setOffset(int)
//{
//    mangled_ppc("?setOffset@hkClassMember@@QAAXH@Z");
//};

