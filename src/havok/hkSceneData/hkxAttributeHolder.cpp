#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkSceneData/hkxAttributeHolder.h"
#include "havok/hkbase/hkString.h"

hkxAttributeHolder::hkxAttributeHolder(hkxAttributeHolder const & other)
    : hkReferencedObject(other)
{
    m_attributeGroups = other.m_attributeGroups;
}

hkxAttributeHolder::~hkxAttributeHolder()
{
}

hkxAttributeGroup const * hkxAttributeHolder::findAttributeGroupByName(char const * name) const
{
    if (!name)
    {
        return HK_NULL;
    }
    for (int i = 0; i < m_attributeGroups.getSize(); ++i)
    {
        hkxAttributeGroup const & group = m_attributeGroups[i];
        if (group.m_name && hkString::strCasecmp(group.m_name, name) == 0)
        {
            return &group;
        }
    }
    return HK_NULL;
}

hkRefVariant hkxAttributeHolder::findAttributeVariantByName(char const * name) const
{
    if (name)
    {
        for (int i = 0; i < m_attributeGroups.getSize(); ++i)
        {
            hkxAttributeGroup const & group = m_attributeGroups[i];
            hkRefVariant variant = group.findAttributeVariantByName(name);
            if (variant.m_object)
            {
                return variant;
            }
        }
    }
    hkVariant empty = { HK_NULL, HK_NULL };
    return empty;
}

hkReferencedObject * hkxAttributeHolder::findAttributeObjectByName(char const * name, hkClass const * klass) const
{
    if (!name)
    {
        return HK_NULL;
    }
    hkRefVariant variant = findAttributeVariantByName(name);
    if (variant.m_object && (!klass || hkString::strCasecmp(klass->getName(), variant.getClass()->getName()) == 0))
    {
        return variant.m_object.val();
    }
    return HK_NULL;
}

hkRefVariant::hkRefVariant(hkRefVariant const & other)
    : m_object(other.m_object)
{
}

hkxAttributeGroup::hkxAttributeGroup(hkxAttributeGroup const & other)
{
    *this = other;
}
