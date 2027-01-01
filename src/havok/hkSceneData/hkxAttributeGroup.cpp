#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkSceneData/hkxAttributeGroup.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkSceneData/hkxSparselyAnimatedBoolClass.h"
#include "havok/hkSceneData/hkxSparselyAnimatedIntClass.h"
#include "havok/hkSceneData/hkxSparselyAnimatedEnumClass.h"
#include "havok/hkSceneData/hkxSparselyAnimatedStringClass.h"
#include "havok/hkSceneData/hkxAnimatedFloatClass.h"
#include "havok/hkSceneData/hkxAnimatedVectorClass.h"
#include "havok/hkSceneData/hkxAnimatedQuaternionClass.h"
#include "havok/hkSceneData/hkxAnimatedMatrixClass.h"

#define __FILE_HAVOK__ ".\\Attributes\\hkxAttributeGroup.cpp"

hkxAttributeGroup & hkxAttributeGroup::operator=(hkxAttributeGroup const & other)
{
    m_name = other.m_name;
    m_attributes.setSize(0);
    if (other.m_attributes.getSize())
    {
        m_attributes.insertAt(0, other.m_attributes.begin(), other.m_attributes.getSize());
    }
    return *this;
}

hkResult hkxAttributeGroup::getBoolValue(char const * name, bool warn, hkBool & value) const
{
    hkxSparselyAnimatedBool * attribute = findBoolAttributeByName(name);
    if (attribute)
    {
        value = attribute->m_bools[0];
        return HK_SUCCESS;
    }
    hkxSparselyAnimatedInt * integer = findIntAttributeByName(name);
    if (integer)
    {
        value = integer->m_ints[0] != 0;
        return HK_SUCCESS;
    }
    if (warn)
    {
#line 50
        HK_WARN(0xabbaab81, "Bool attribute " << name << " not found in " << m_name << " attribute group");
    }
    return HK_FAILURE;
}

hkResult hkxAttributeGroup::getIntValue(char const * name, bool warn, int & value) const
{
    hkxSparselyAnimatedInt * attribute = findIntAttributeByName(name);
    if (attribute)
    {
        value = attribute->m_ints[0];
        return HK_SUCCESS;
    }
    hkxSparselyAnimatedBool * flag = findBoolAttributeByName(name);
    if (flag)
    {
        value = flag->m_bools[0] ? 1 : 0;
        return HK_SUCCESS;
    }
    hkxSparselyAnimatedEnum * enumeration = findEnumAttributeByName(name);
    if (enumeration)
    {
        value = enumeration->m_ints[0];
        return HK_SUCCESS;
    }
    if (warn)
    {
#line 90
        HK_WARN(0xabbaab81, "Integer attribute " << name << " not found in " << m_name << " attribute group");
    }
    return HK_FAILURE;
}

hkResult hkxAttributeGroup::getIntValue(char const * name, bool warn, unsigned int & value) const
{
    return getIntValue(name, warn, reinterpret_cast<int &>(value));
}

hkResult hkxAttributeGroup::getStringValue(char const * name, bool warn, char const * & value) const
{
    hkxSparselyAnimatedString * attribute = findStringAttributeByName(name);
    if (attribute)
    {
        value = attribute->m_strings[0].cString();
        return HK_SUCCESS;
    }
    hkxSparselyAnimatedEnum * enumAttribute = findEnumAttributeByName(name);
    if (enumAttribute)
    {
        int enumValue = enumAttribute->m_ints[0];
        enumAttribute->m_enum->getNameOfValue(enumValue, &value);
        return HK_SUCCESS;
    }
    if (warn)
    {
#line 128
        HK_WARN(0xabbaab81, "String attribute " << name << " not found in " << m_name << " attribute group");
    }
    return HK_FAILURE;
}

hkResult hkxAttributeGroup::getFloatValue(char const * name, bool warn, float & value) const
{
    hkxAnimatedFloat * attribute = findFloatAttributeByName(name);
    if (attribute)
    {
        value = attribute->m_floats[0];
        return HK_SUCCESS;
    }
    if (warn)
    {
#line 145
        HK_WARN(0xabbaab81, "Float attribute " << name << " not found in " << m_name << " attribute group");
    }
    return HK_FAILURE;
}

hkResult hkxAttributeGroup::getVectorValue(char const * name, bool warn, hkVector4 & value) const
{
    hkxAnimatedVector * attribute = findVectorAttributeByName(name);
    if (attribute)
    {
        value = attribute->m_vectors[0];
        return HK_SUCCESS;
    }
    if (warn)
    {
#line 162
        HK_WARN(0xabbaab81, "Float attribute " << name << " not found in " << m_name << " attribute group");
    }
    return HK_FAILURE;
}

hkResult hkxAttributeGroup::getQuaternionValue(char const * name, bool warn, hkQuaternion & value) const
{
    hkxAnimatedQuaternion * attribute = findQuaternionAttributeByName(name);
    if (attribute)
    {
        value = attribute->m_quaternions[0];
        return HK_SUCCESS;
    }
    if (warn)
    {
#line 179
        HK_WARN(0xabbaab81, "Quaternion attribute " << name << " not found in " << m_name << " attribute group");
    }
    return HK_FAILURE;
}

hkResult hkxAttributeGroup::getMatrixValue(char const * name, bool warn, hkMatrix4 & value) const
{
    hkxAnimatedMatrix * attribute = findMatrixAttributeByName(name);
    if (attribute)
    {
        value = attribute->m_matrices[0];
        return HK_SUCCESS;
    }
    if (warn)
    {
#line 196
        HK_WARN(0xabbaab81, "Matrix attribute " << name << " not found in " << m_name << " attribute group");
    }
    return HK_FAILURE;
}

int hkxAttributeGroup::findAttributeIndexByName(char const * name) const
{
    for (int i = 0; i < m_attributes.getSize(); ++i)
    {
        if (hkString::strCasecmp(m_attributes[i].m_name, name) == 0)
        {
            return i;
        }
    }
    return -1;
}

hkRefVariant hkxAttributeGroup::findAttributeVariantByName(char const * name) const
{
    int slot = findAttributeIndexByName(name);
    hkVariant empty = { HK_NULL, HK_NULL };
    return slot < 0 ? hkRefVariant(empty) : m_attributes[slot].m_value;
}

hkReferencedObject * hkxAttributeGroup::findAttributeObjectByName(char const * name, hkClass const * klass) const
{
    hkRefVariant variant = findAttributeVariantByName(name);
    if (variant.m_object && (!klass || hkString::strCasecmp(klass->getName(), variant.getClass()->getName()) == 0))
    {
        return variant.m_object;
    }
    return HK_NULL;
}

hkxSparselyAnimatedBool * hkxAttributeGroup::findBoolAttributeByName(char const * name) const
{
    return static_cast<hkxSparselyAnimatedBool *>(findAttributeObjectByName(name, &hkxSparselyAnimatedBoolClass));
}

hkxSparselyAnimatedInt * hkxAttributeGroup::findIntAttributeByName(char const * name) const
{
    return static_cast<hkxSparselyAnimatedInt *>(findAttributeObjectByName(name, &hkxSparselyAnimatedIntClass));
}

hkxSparselyAnimatedEnum * hkxAttributeGroup::findEnumAttributeByName(char const * name) const
{
    return static_cast<hkxSparselyAnimatedEnum *>(findAttributeObjectByName(name, &hkxSparselyAnimatedEnumClass));
}

hkxSparselyAnimatedString * hkxAttributeGroup::findStringAttributeByName(char const * name) const
{
    return static_cast<hkxSparselyAnimatedString *>(findAttributeObjectByName(name, &hkxSparselyAnimatedStringClass));
}

hkxAnimatedFloat * hkxAttributeGroup::findFloatAttributeByName(char const * name) const
{
    return static_cast<hkxAnimatedFloat *>(findAttributeObjectByName(name, &hkxAnimatedFloatClass));
}

hkxAnimatedVector * hkxAttributeGroup::findVectorAttributeByName(char const * name) const
{
    return static_cast<hkxAnimatedVector *>(findAttributeObjectByName(name, &hkxAnimatedVectorClass));
}

hkxAnimatedQuaternion * hkxAttributeGroup::findQuaternionAttributeByName(char const * name) const
{
    return static_cast<hkxAnimatedQuaternion *>(findAttributeObjectByName(name, &hkxAnimatedQuaternionClass));
}

hkxAnimatedMatrix * hkxAttributeGroup::findMatrixAttributeByName(char const * name) const
{
    return static_cast<hkxAnimatedMatrix *>(findAttributeObjectByName(name, &hkxAnimatedMatrixClass));
}
