#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassMemberClass.h"
#include "havok/hkbase/hkClassVersion1Class.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\Reflection\\hkClassUpdate.cpp"

namespace
{
    enum UpdateFlags
    {
        UPDATE_VERSION_1 = 1,
        UPDATE_POINTER_CHAR = 2,
        UPDATE_CONSTRAINT_300 = 4,
        UPDATE_ENUM_SIZE_AND_TYPE_ZERO = 8
    };

    void walkMembers(hkClass * c, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & updatedAlready, int flag, void (*func)(hkClassMember &));
    void updatePointerCharToCString(hkClassMember & member);
    void updateClassVersion1Inplace(hkClass * c, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & updatedAlready);
    void updateConstraintInstance300(hkClass const * c, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & updatedAlready);
    void updateEnumSizeAndTypeZero(hkClassMember & member);
}

void hkClass::updateMetadataInplace(hkClass * c, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & updatedAlready, int sourceVersion)
{
    if (sourceVersion == 1)
    {
        updateClassVersion1Inplace(c, updatedAlready);
        updateConstraintInstance300(c, updatedAlready);
    }
    if (sourceVersion < 4)
    {
        walkMembers(c, updatedAlready, UPDATE_POINTER_CHAR, updatePointerCharToCString);
    }
    if (sourceVersion < 5)
    {
        walkMembers(c, updatedAlready, UPDATE_ENUM_SIZE_AND_TYPE_ZERO, updateEnumSizeAndTypeZero);
    }
}

namespace
{
    void walkMembers(hkClass * c, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & updatedAlready, int flag, void (*func)(hkClassMember &))
    {
        int flags = updatedAlready.getWithDefault(c, 0);
        if ((flags & flag) == 0)
        {
            updatedAlready.insert(c, flags | flag);
            for (int i = 0; i < c->getNumDeclaredMembers(); ++i)
            {
                hkClassMember const & mem = c->getDeclaredMember(i);
                hkClass const * mc = mem.getClass();
                if (mc != HK_NULL)
                {
                    walkMembers(const_cast<hkClass *>(mc), updatedAlready, flag, func);
                }
                func(const_cast<hkClassMember &>(mem));
            }
            if (c->getParent() != HK_NULL)
            {
                walkMembers(c->getParent(), updatedAlready, flag, func);
            }
        }
    }

    void updatePointerCharToCString(hkClassMember & member)
    {
        if (member.getType() == hkClassMember::TYPE_POINTER && member.getSubType() == hkClassMember::TYPE_CHAR)
        {
            member.setType(hkClassMember::TYPE_CSTRING);
            member.setSubType(hkClassMember::TYPE_VOID);
        }
    }

    void updateClassVersion1Inplace(hkClass * c, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & updatedAlready)
    {
        int flags = updatedAlready.getWithDefault(c, 0);
        if ((flags & UPDATE_VERSION_1) == 0)
        {
            updatedAlready.insert(c, flags | UPDATE_VERSION_1);
            int hasVtableOffset = hkClassVersion1Class.getMemberByName("hasVtable")->getOffset();
            hkClass * baseClass = c;
            while (baseClass->getParent() != HK_NULL)
            {
                *reinterpret_cast<int *>(reinterpret_cast<char *>(baseClass) + hasVtableOffset) = 0;
                baseClass = baseClass->getParent();
            }
            hkBool hasVtable = *(reinterpret_cast<char *>(baseClass) + hasVtableOffset) != 0;
            if (hasVtable)
            {
                int numInterfacesOffset = hkClassVersion1Class.getMemberByName("numImplementedInterfaces")->getOffset();
                *reinterpret_cast<int *>(reinterpret_cast<char *>(baseClass) + numInterfacesOffset) += 1;
            }
            *reinterpret_cast<int *>(reinterpret_cast<char *>(baseClass) + hasVtableOffset) = 0;
            for (int i = 0; i < c->getNumDeclaredMembers(); ++i)
            {
                hkClassMember const & mem = c->getDeclaredMember(i);
                if (mem.hasClass())
                {
                    updateClassVersion1Inplace(const_cast<hkClass *>(&mem.getStructClass()), updatedAlready);
                }
            }
            if (c->getParent() != HK_NULL)
            {
                updateClassVersion1Inplace(c->getParent(), updatedAlready);
            }
        }
    }

    void updateConstraintInstance300(hkClass const * c, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & updatedAlready)
    {
        int flags = updatedAlready.getWithDefault(c, 0);
        if ((flags & UPDATE_CONSTRAINT_300) == 0)
        {
            updatedAlready.insert(c, flags | UPDATE_CONSTRAINT_300);
            if (hkString::strCmp(c->getName(), "hkpConstraintInstance") == 0)
            {
                hkClassMember const & mem = c->getDeclaredMember(2);
#line 115
                HK_ASSERT(0x448b0625, hkString::strCmp("entities", mem.getName()) == 0);
                char * memberBytes = reinterpret_cast<char *>(const_cast<hkClassMember *>(&mem));
                memberBytes[hkClassMemberClass.getMember(4).getOffset()] = hkClassMember::TYPE_STRUCT;
            }
        }
    }

    void updateEnumSizeAndTypeZero(hkClassMember & member)
    {
        if (member.getType() == hkClassMember::TYPE_ZERO)
        {
            member.setType(member.getSubType());
            member.setSubType(hkClassMember::TYPE_VOID);
            member.getFlags().orWith(hkClassMember::SERIALIZE_IGNORED);
        }
        if (member.getType() == hkClassMember::TYPE_ENUM || member.getType() == hkClassMember::TYPE_FLAGS)
        {
            short map[3][2] =
            {
                { hkClassMember::DEPRECATED_SIZE_8, hkClassMember::TYPE_UINT8 },
                { hkClassMember::DEPRECATED_SIZE_16, hkClassMember::TYPE_UINT16 },
                { hkClassMember::DEPRECATED_SIZE_32, hkClassMember::TYPE_UINT32 }
            };
            for (int i = 0; i < 3; ++i)
            {
                if (member.getFlags().get(map[i][0]))
                {
                    member.setSubType(static_cast<hkClassMember::Type>(map[i][1]));
                    member.getFlags().andWith(static_cast<unsigned short>(~map[i][0]));
                }
            }
        }
    }
}

void hkClass::updateMetadataInplace(hkClass ** classes, int sourceVersion)
{
    hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> updatedAlready;
    for (int i = 0; classes[i] != HK_NULL; ++i)
    {
        updateMetadataInplace(classes[i], updatedAlready, sourceVersion);
    }
}
