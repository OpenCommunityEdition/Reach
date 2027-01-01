#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkClassEnum.h"
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok/hkbase/hkCrc32StreamWriter.h"
#include "havok/hkbase/hkOArchive.h"
#include "havok/hkbase/hkString.h"
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Reflection/Attributes/hkAttributes.h"
#include "havok/hkbase/hkAttributes.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Reflection\\hkClassEnum.cpp"

hkResult hkClassEnum::decomposeFlags(int flags, hkArray<char const *> & names, int & remainder) const
{
    names.clear();
    for (int i = m_numItems - 1; i >= 0 && flags; --i)
    {
        int value = m_items[i].getValue();
        if ((value & flags) == value)
        {
            names.pushBack(m_items[i].getName());
            flags &= ~value;
        }
    }
    remainder = flags;
    if (remainder)
    {
        for (int i = m_numItems - 1; i >= 0 && flags; --i)
        {
            int value = m_items[i].getValue();
            if (value & flags)
            {
#line 39
                HK_WARN(0x0e7254d4, "Incompletely defined bits - either you have an invalid value or you need to add more flag combinations to the enum declaration.");
            }
        }
    }
    return remainder ? HK_FAILURE : HK_SUCCESS;
}

hkResult hkClassEnum::getNameOfValue(int value, char const ** name) const
{
    for (int i = 0; i < m_numItems; ++i)
    {
        if (m_items[i].getValue() == value)
        {
            *name = m_items[i].getName();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}

hkResult hkClassEnum::getValueOfName(char const * name, int * value) const
{
    for (int i = 0; i < m_numItems; ++i)
    {
        if (hkString::strCasecmp(name, m_items[i].getName()) == 0)
        {
            *value = m_items[i].getValue();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}

unsigned int hkClassEnum::getSignature() const
{
    hkCrc32StreamWriter writer;
    writeSignature(&writer);
    return writer.getCrc32();
}

void hkClassEnum::writeSignature(hkStreamWriter * stream) const
{
    hkOArchive archive(stream, true);
    archive.writeRaw(getName(), hkString::strLen(getName()));
    int numItems = getNumItems();
    for (int i = 0; i < numItems; ++i)
    {
        Item const & item = getItem(i);
        archive.writeRaw(item.getName(), hkString::strLen(item.getName()));
        int value = item.getValue();
        archive.write32(value);
    }
    archive.write32(numItems);
}

char const * hkClassEnum::Item::getName() const
{
    return m_name;
}

int hkClassEnum::Item::getValue() const
{
    return m_value;
}

int hkClassEnum::getNumItems() const
{
    return m_numItems;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Reflection/hkClassEnum.inl"

hkClassEnum::Item const & hkClassEnum::getItem(int i) const
{
#line 30
    HK_ASSERT(0x75c7fff1, i >= 0 && i < m_numItems);
    return m_items[i];
}

hkVariant const * hkClassEnum::getAttribute(char const * name) const
{
    return m_attributes ? m_attributes->getAttribute(name) : HK_NULL;
}
