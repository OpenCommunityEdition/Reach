#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkTypedUnion.h"
#include "havok/hkbase/hkAttributes.h"
#include "havok/hkbase/hkCrc32StreamWriter.h"
#include "havok/hkbase/hkOArchive.h"
#include "havok/hkbase/hkString.h"

#define HK_FILE ".\\Reflection\\hkClass.cpp"

hkClass::hkClass(char const * name, hkClass const * parent, int size, hkClass const ** interfaces,
    int numInterfaces, hkClassEnum const * enums, int numEnums, hkClassMember const * members,
    int numMembers, void const * defaults, hkCustomAttributes const * attributes, unsigned int flags, unsigned int version)
    : m_name(name), m_parent(parent), m_objectSize(size), m_numImplementedInterfaces(numInterfaces),
      m_declaredEnums(enums), m_numDeclaredEnums(numEnums), m_declaredMembers(members),
      m_numDeclaredMembers(numMembers), m_defaults(defaults), m_attributes(attributes),
      m_flags(flags), m_describedVersion(version)
{
    for (int i = 1; i < numMembers; ++i)
    {
        if ((members[i].getOffset() || members[i-1].getOffset()) && members[i].getOffset() <= members[i-1].getOffset())
            __debugbreak();
    }
}

char const * hkClass::getName() const
{
    return m_name;
}

hkClass const * hkClass::getParent() const
{
    return m_parent;
}

hkClass * hkClass::getParent()
{
    return const_cast<hkClass *>(m_parent);
}

int hkClass::getInheritanceDepth() const
{
    int depth = 0;
    hkClass const * current = this;
    while (current)
    {
        ++depth;
        current = current->m_parent;
    }
    return depth;
}

hkBool hkClass::isSuperClass(hkClass const & cls) const
{
    hkClass const * current = &cls;
    while (current)
    {
        if (hkString::strCmp(current->getName(), getName()) == 0)
            return true;
        current = current->getParent();
    }
    return false;
}

// The class record stores only the interface count.
hkClass const * hkClass::getInterface(int index) const
{
    return HK_NULL;
}

hkClass const * hkClass::getDeclaredInterface(int index) const
{
    return HK_NULL;
}

int hkClass::getNumDeclaredInterfaces() const
{
    return m_numImplementedInterfaces;
}

int hkClass::getNumInterfaces() const
{
    hkClass const * parent = m_parent;
    int count = m_numImplementedInterfaces;
    while (parent)
    {
        count += parent->m_numImplementedInterfaces;
        parent = parent->m_parent;
    }
    return count;
}

int hkClass::getNumEnums() const
{
    hkClass const * parent = m_parent;
    int count = m_numDeclaredEnums;
    while (parent)
    {
        count += parent->m_numDeclaredEnums;
        parent = parent->m_parent;
    }
    return count;
}

int hkClass::getNumMembers() const
{
    hkClass const * parent = m_parent;
    int count = m_numDeclaredMembers;
    while (parent)
    {
        count += parent->m_numDeclaredMembers;
        parent = parent->m_parent;
    }
    return count;
}

hkClassEnum const & hkClass::getEnum(int enumIndex) const
{
    int numEnums = getNumEnums();
#line 145
    HK_ASSERT(0x275d8b19, enumIndex >= 0 && enumIndex < numEnums);
    hkClass const * c = this;
    int localIndex = enumIndex - numEnums;
    while (c)
    {
        localIndex += c->m_numDeclaredEnums;
        if (localIndex >= 0)
            return c->m_declaredEnums[localIndex];
        c = c->m_parent;
    }
#line 157
    HK_ASSERT2(0x1036239f, 0, "notreached");
    return m_declaredEnums[0];
}

int hkClass::getNumDeclaredEnums() const
{
    return m_numDeclaredEnums;
}

hkClassEnum const * hkClass::getEnumByName(char const * name) const
{
    for (int i = 0; i < getNumEnums(); ++i)
    {
        hkClassEnum const & item = getEnum(i);
        if (hkString::strCmp(item.getName(), name) == 0)
            return &item;
    }
    return HK_NULL;
}

hkClassEnum const * hkClass::getDeclaredEnumByName(char const * name) const
{
    for (int i = 0; i < getNumDeclaredEnums(); ++i)
    {
        hkClassEnum const & item = getDeclaredEnum(i);
        if (hkString::strCmp(item.getName(), name) == 0)
            return &item;
    }
    return HK_NULL;
}

hkClassMember const & hkClass::getMember(int memberIndex) const
{
    int numMembers = getNumMembers();
#line 206
    HK_ASSERT(0x275d8b19, memberIndex >= 0 && memberIndex < numMembers);
    hkClass const * c = this;
    int localIndex = memberIndex - numMembers;
    while (c)
    {
        localIndex += c->m_numDeclaredMembers;
        if (localIndex >= 0)
            return c->m_declaredMembers[localIndex];
        c = c->m_parent;
    }
#line 218
    HK_ASSERT2(0x1036239f, 0, "notreached");
    return m_declaredMembers[0];
}

int hkClass::getNumDeclaredMembers() const
{
    return m_numDeclaredMembers;
}

hkClassMember const * hkClass::getMemberByName(char const * name) const
{
    for (int i = 0; i < getNumMembers(); ++i)
    {
        hkClassMember const & item = getMember(i);
        if (hkString::strCmp(item.getName(), name) == 0)
            return &item;
    }
    return HK_NULL;
}

int hkClass::getMemberIndexByName(char const * name) const
{
    for (int i = 0; i < getNumMembers(); ++i)
    {
        hkClassMember const & item = getMember(i);
        if (hkString::strCmp(item.getName(), name) == 0)
            return i;
    }
    return -1;
}

hkClassMember const * hkClass::getDeclaredMemberByName(char const * name) const
{
    for (int i = 0; i < getNumDeclaredMembers(); ++i)
    {
        hkClassMember const & item = getDeclaredMember(i);
        if (hkString::strCmp(item.getName(), name) == 0)
            return &item;
    }
    return HK_NULL;
}

int hkClass::getDeclaredMemberIndexByName(char const * name) const
{
    for (int i = 0; i < getNumDeclaredMembers(); ++i)
    {
        hkClassMember const & item = getDeclaredMember(i);
        if (hkString::strCmp(item.getName(), name) == 0)
            return i;
    }
    return -1;
}

hkClassEnum const & hkClass::getDeclaredEnum(int enumIndex) const
{
#line 189
    HK_ASSERT(0x275d8b19, enumIndex >= 0 && enumIndex < getNumDeclaredEnums());
    return m_declaredEnums[enumIndex];
}

hkClassMember & hkClass::getMember(int index)
{
    hkClass const * cls = this;
    return const_cast<hkClassMember &>(cls->getMember(index));
}

hkClassMember const & hkClass::getDeclaredMember(int i) const
{
#line 235
    HK_ASSERT(0x39d720db, i>=0 && i < m_numDeclaredMembers);
    return m_declaredMembers[i];
}

int hkClass::getObjectSize() const
{
    return m_objectSize;
}

void hkClass::setObjectSize(int size)
{
    m_objectSize = size;
}

hkBool hkClass::hasVtable() const
{
    hkClass const * base = this;
    while (base->getParent())
        base = base->getParent();
    int v = getNumInterfaces();
    int i = base->m_numImplementedInterfaces;
#line 310
    HK_ASSERT2(0x279061ac, (i==0 && v==0) || (i!=0 && v!=0), "Vtable is not in base class.");
    return i != 0;
}

unsigned int hkClass::getSignature(int flags) const
{
    hkCrc32StreamWriter writer;
    bool recurse = !(flags & SIGNATURE_LOCAL);
    hkClass const * c = this;
    while (c)
    {
        c->writeSignature(&writer);
        c = recurse ? c->getParent() : HK_NULL;
    }
    return writer.getCrc32();
}

int hkClass::getDescribedVersion() const
{
    return m_describedVersion;
}

hkResult hkClass::retrieveMember(int memberIndex, void const * & data, hkClassMember const * & member) const
{
    int numMembers = getNumMembers();
#line 336
    HK_ASSERT(0x275d8b19, memberIndex >= 0 && memberIndex < numMembers);
    hkClass const * c = this;
    int localIndex = memberIndex - numMembers;
    while (c)
    {
        localIndex += c->m_numDeclaredMembers;
        if (localIndex >= 0)
        {
            if (c->m_defaults)
            {
                int offset = static_cast<int const *>(c->m_defaults)[localIndex];
                if (offset >= 0)
                {
                    data = static_cast<char const *>(c->m_defaults) + offset;
                    member = &c->m_declaredMembers[localIndex];
                    return HK_SUCCESS;
                }
            }
            break;
        }
        c = c->m_parent;
    }
    return HK_FAILURE;
}

int hkClass::hasDefault(int memberIndex) const
{
    void const * data;
    hkClassMember const * member;
    return retrieveMember(memberIndex, data, member) == HK_SUCCESS;
}

int hkClass::hasDeclaredDefault(int declaredIndex) const
{
#line 370
    HK_ASSERT(0x3f24c58c, 0 <= declaredIndex && declaredIndex < getNumDeclaredMembers());
    return m_defaults && static_cast<int const *>(m_defaults)[declaredIndex] >= 0;
}

hkResult hkClass::getDefault(int memberIndex, hkStreamWriter * stream) const
{
    void const * data;
    hkClassMember const * member;
    hkResult res = retrieveMember(memberIndex, data, member);
    if (res == HK_SUCCESS)
    {
#line 381
        HK_ASSERT2(0x3f24c18c, member->getType() != hkClassMember::TYPE_STRUCT, "struct not supported");
        stream->write(data, member->getSizeInBytes());
    }
    return res;
}

hkResult hkClass::getDeclaredDefault(int declaredIndex, hkStreamWriter * stream) const
{
#line 389
    HK_ASSERT(0x3f24c08c, 0 <= declaredIndex && declaredIndex < getNumDeclaredMembers());
    if (m_defaults)
    {
        int offset = static_cast<int const *>(m_defaults)[declaredIndex];
        if (offset >= 0)
        {
            void const * data = static_cast<char const *>(m_defaults) + offset;
            hkClassMember const & member = m_declaredMembers[declaredIndex];
#line 397
            HK_ASSERT2(0x3f24c28c, member.getType() != hkClassMember::TYPE_STRUCT, "struct not supported");
            stream->write(data, member.getSizeInBytes());
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}

hkResult hkClass::getDefault(int memberIndex, hkTypedUnion & value) const
{
    void const * data;
    hkClassMember const * member;
    hkResult res = retrieveMember(memberIndex, data, member);
    if (res == HK_SUCCESS)
    {
#line 413
        HK_ASSERT2(0x3f24c38c, member->getType() != hkClassMember::TYPE_STRUCT, "struct not supported");
        if (member->getType() == hkClassMember::TYPE_POINTER)
            value.setObject(data, member->getClass());
        else if (member->getType() == hkClassMember::TYPE_ENUM)
            value.setEnum(member->getEnumValue(data), &member->getEnumClass());
        else
            res = value.setSimple(data, member->getType());
    }
    return res;
}

hkResult hkClass::getDeclaredDefault(int declaredIndex, hkTypedUnion & value) const
{
#line 434
    HK_ASSERT(0x3f24c48c, 0 <= declaredIndex && declaredIndex < getNumDeclaredMembers());
    if (m_defaults)
    {
        int offset = static_cast<int const *>(m_defaults)[declaredIndex];
        if (offset >= 0)
        {
            hkResult res = HK_SUCCESS;
            void const * data = static_cast<char const *>(m_defaults) + offset;
            hkClassMember const & member = m_declaredMembers[declaredIndex];
#line 443
            HK_ASSERT2(0x3f24c88c, member.getType() != hkClassMember::TYPE_STRUCT, "struct not supported");
            if (member.getType() == hkClassMember::TYPE_POINTER)
                value.setObject(*static_cast<void const * const *>(data), member.getClass());
            else if (member.getType() == hkClassMember::TYPE_ENUM)
                value.setEnum(member.getEnumValue(data), &member.getEnumClass());
            else
                res = value.setSimple(data, member.getType());
            return res;
        }
    }
    return HK_FAILURE;
}

void hkClass::writeSignature(hkStreamWriter * stream) const
{
    hkOArchive archive(stream, true);
    int i;
    for (i = 0; i < m_numImplementedInterfaces; ++i)
    {
        // Interfaces contribute only their count to the signature.
    }
    archive.write32(m_numImplementedInterfaces);
    for (i = 0; i < m_numDeclaredEnums; ++i)
        m_declaredEnums[i].writeSignature(stream);
    archive.write32(m_numDeclaredEnums);
    for (i = 0; i < m_numDeclaredMembers; ++i)
    {
        hkClassMember const & member = m_declaredMembers[i];
        hkInternalClassMember info = reinterpret_cast<hkInternalClassMember const &>(member);
        if (info.type == hkClassMember::TYPE_ENUM || info.type == hkClassMember::TYPE_FLAGS)
        {
            int size = hkClassMember::getClassMemberTypeProperties(static_cast<hkClassMember::Type>(info.subtype)).m_size;
            info.flags ^= size << 3;
            info.subtype = hkClassMember::TYPE_VOID;
        }
        short extraType = 0;
        if (info.flags & hkClassMember::SERIALIZE_IGNORED)
        {
            info.flags ^= hkClassMember::SERIALIZE_IGNORED;
            if (info.subtype)
                extraType = info.subtype;
            info.subtype = info.type;
            info.type = hkClassMember::TYPE_ZERO;
        }
        if (info.klass && member.getType() != hkClassMember::TYPE_POINTER && member.getSubType() != hkClassMember::TYPE_POINTER)
        {
            hkClass const * cls = member.getClass();
            while (cls)
            {
                cls->writeSignature(stream);
                cls = cls->getParent();
            }
        }
        if (info.enumeration)
            member.getEnumClass().writeSignature(stream);
        archive.writeRaw(info.name, hkString::strLen(info.name));
        archive.write16(info.type);
        archive.write16(info.subtype);
        if (extraType)
            archive.write16(extraType);
        archive.write16(info.arraySize);
        archive.write16(info.flags);
    }
    archive.write32(m_numDeclaredMembers);
}

hkVariant const * hkClass::getAttribute(char const * name) const
{
    return m_attributes ? m_attributes->getAttribute(name) : HK_NULL;
}

hkFlags<hkClass::FlagValues, unsigned int> const & hkClass::getFlags() const
{
    return m_flags;
}

hkFlags<hkClass::FlagValues, unsigned int> & hkClass::getFlags()
{
    return m_flags;
}

int hkClassMember::getOffset() const
{
    return m_offset;
}

char const * hkClassEnum::getName() const
{
    return m_name;
}

char const * hkClassMember::getName() const
{
    return m_name;
}

hkClassMember::Type hkClassMember::getType() const
{
    return m_type;
}

hkClassMember::Type hkClassMember::getSubType() const
{
    return m_subtype;
}

hkVariant const * hkCustomAttributes::getAttribute(char const * name) const
{
    for (int i = 0; i < m_numAttributes; ++i)
    {
        if (!hkString::strCmp(m_attributes[i].name, name))
            return reinterpret_cast<hkVariant const *>(&m_attributes[i].object);
    }
    return HK_NULL;
}

void hkTypedUnion::setObject(void const * object, hkClass const * cls)
{
    m_type = hkClassMember::TYPE_POINTER;
    m_value.m_object.m_object = const_cast<void *>(object);
    m_value.m_object.m_class = cls;
}

void hkTypedUnion::setEnum(int value, hkClassEnum const * enumeration)
{
    m_type = hkClassMember::TYPE_ENUM;
    m_value.m_enum.value = value;
    m_value.m_enum.enumeration = enumeration;
}

#undef HK_FILE
#define HK_FILE "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Types/hkTypedUnion.inl"

hkResult hkTypedUnion::setSimple(void const * value, hkClassMember::Type type)
{
#line 171
    HK_ASSERT(0x773e3daa, (type >= hkClassMember::TYPE_BOOL && type <= hkClassMember::TYPE_TRANSFORM) || (type >= hkClassMember::TYPE_VARIANT && type <= hkClassMember::TYPE_STRINGPTR));
    hkClassMember::TypeProperties const & properties = hkClassMember::getClassMemberTypeProperties(type);
    if (properties.m_size <= sizeof(m_value))
    {
        m_type = type;
        hkString::memCpy(&m_value, value, properties.m_size);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
