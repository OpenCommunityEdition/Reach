#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkserialize/hkRootLevelContainerClass.h"
#include "havok/hkbase/hkString.h"

#define __FILE_HAVOK__ ".\\Util\\hkRootLevelContainer.cpp"

hkRootLevelContainer::NamedVariant::NamedVariant(char const * name, void * object, hkClass const * klass)
{
    set(name, object, klass);
}

hkRootLevelContainer::NamedVariant::NamedVariant(char const * name, hkVariant const & variant)
{
    set(name, variant);
}

hkRootLevelContainer::NamedVariant::NamedVariant(hkFinishLoadedObjectFlag flag)
    : m_name(flag), m_className(flag), m_variant(flag)
{
}

hkRootLevelContainer::hkRootLevelContainer(hkFinishLoadedObjectFlag flag)
    : m_namedVariants(flag)
{
}

void * hkRootLevelContainer::findObjectByType(char const * typeName, void const * prevObject) const
{
#line 32
    HK_ASSERT(0x07649ef4, typeName);
    int start = 0;
    while (prevObject && start < m_namedVariants.getSize() && m_namedVariants[start++].getObject() != prevObject)
    {
    }
    for (int i = start; i < m_namedVariants.getSize(); ++i)
    {
        if (m_namedVariants[i].getTypeName() && hkString::strCmp(typeName, m_namedVariants[i].getTypeName()) == 0)
        {
            return m_namedVariants[i].getObject();
        }
    }
    return HK_NULL;
}

void * hkRootLevelContainer::findObjectByName(char const * objectName, void const * prevObject) const
{
#line 48
    HK_ASSERT(0x07649ef5, objectName);
    int start = 0;
    while (prevObject && start < m_namedVariants.getSize() && m_namedVariants[start++].getObject() != prevObject)
    {
    }
    for (int i = start; i < m_namedVariants.getSize(); ++i)
    {
        if (m_namedVariants[i].getName() && hkString::strCmp(objectName, m_namedVariants[i].getName()) == 0)
        {
            return m_namedVariants[i].getObject();
        }
    }
    return HK_NULL;
}

void hkRootLevelContainer::NamedVariant::set(char const * name, hkVariant const & variant)
{
    m_name = name;
    m_variant = variant;
    m_className = m_variant.getClass() ? m_variant.getClass()->getName() : HK_NULL;
}

char const * hkRootLevelContainer::NamedVariant::getTypeName() const
{
    return m_variant.getClass() ? m_variant.getClass()->getName() : static_cast<char const *>(m_className);
}

void * hkRootLevelContainer::NamedVariant::getObject() const
{
    return m_variant.m_object.val();
}

char const * hkRootLevelContainer::NamedVariant::getName() const
{
    return m_name;
}

hkRefVariant::hkRefVariant(hkFinishLoadedObjectFlag flag)
    : m_object(flag)
{
}

void hkRefVariant::operator=(hkRefVariant const & other)
{
    if (this != &other)
    {
        m_object = static_cast<hkReferencedObject *>(other.m_object);
    }
}
