#pragma once

#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkResult.h"

class hkTypedUnion
{
public:
    union Storage
    {
        hkVariant m_object;
        struct EnumValue
        {
            int value;
            hkClassEnum const * enumeration;
        } m_enum;
        __declspec(align(16)) float m_matrix[4][4];
    };

    hkTypedUnion() : m_type(hkClassMember::TYPE_VOID) {}
    Storage const & getStorage() const { return m_value; }

    void setObject(void const * object, hkClass const * cls);
    void setEnum(int value, hkClassEnum const * enumeration);
    hkResult setSimple(void const * value, hkClassMember::Type type);

private:
    hkEnum<hkClassMember::Type, int> m_type;
    Storage m_value;
};
