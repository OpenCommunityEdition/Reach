#pragma once
#ifndef __HKATTRIBUTES_H__
#define __HKATTRIBUTES_H__
/* ---------- headers */
#ifdef HK_LIBRARY_BUILD
#include "havok/hkbase/hkError.h"
#else
#include "omaha/physics/havok_listeners.h"
#endif
#include "havok/hkbase/hkClass.h"
/* ---------- definitions */
class hkCustomAttributes {
public:
    struct Attribute {
        static hkClass const & staticClass();
        char const * name;
        void const * object;
        hkClass const * klass;
    };
    hkVariant const * getAttribute(char const * name) const;
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];
    Attribute const * m_attributes;
    int m_numAttributes;
};
class hkUiAttribute {
public:
    static hkClass const & staticClass();
    enum HideInModeler
    {
        NONE = 0, MAX = 1, MAYA = 2,
        SHOW = 0
    };
    hkBool m_visible;
    hkEnum<HideInModeler, signed char> m_hideInModeler;
    char const * m_label;
    char const * m_group;
    char const * m_tooltip;
    hkBool m_hideBaseClassMembers;
    hkBool m_enable;
    hkBool m_update;
};
class hkRangeRealAttribute
{
public:
    static hkClass const & staticClass();
    hkRangeRealAttribute(float absmin, float absmax, float softmin, float softmax);

    float m_absmin;
    float m_absmax;
    float m_softmin;
    float m_softmax;
};

class hkRangeInt32Attribute
{
public:
    static hkClass const & staticClass();
    hkRangeInt32Attribute(int absmin, int absmax, int softmin, int softmax)
        : m_absmin(absmin), m_absmax(absmax), m_softmin(softmin), m_softmax(softmax)
    {
#define HK_FILE "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Reflection/Attributes/hkAttributes.h"
        HK_ASSERT2(0x2fd9e4a8, m_absmin <= m_absmax, "Make sure that absmin is less or equal than absmax.");
        HK_ASSERT2(0x2fd9e4a9, m_softmin <= m_softmax, "Make sure that softmin is less or equal than softmax.");
        HK_ASSERT2(0x2fd9e4b0, m_absmin <= m_softmin && m_softmax <= m_absmax, "Make sure that softmin and softmax are within [absmin,absmax] range.");
#undef HK_FILE
    }

    int m_absmin;
    int m_absmax;
    int m_softmin;
    int m_softmax;
};

class hkGizmoAttribute
{
public:
    static hkClass const & staticClass();

    enum GizmoType
    {
        POINT = 0,
        SPHERE = 1,
        PLANE = 2,
        ARROW = 3
    };

    hkBool m_visible;
    char const * m_label;
    hkEnum<GizmoType, signed char> m_type;
};

class hkModelerNodeTypeAttribute
{
public:
    static hkClass const & staticClass();

    enum ModelerType
    {
        DEFAULT = 0,
        LOCATOR = 1
    };

    hkEnum<ModelerType, signed char> m_type;
};

class hkLinkAttribute
{
public:
    static hkClass const & staticClass();

    enum Link
    {
        NONE = 0,
        DIRECT_LINK = 1,
        CHILD = 2,
        MESH = 3,
        PARENT_NAME = 4
    };

    hkEnum<Link, signed char> m_type;
};

class hkSemanticsAttribute
{
public:
    static hkClass const & staticClass();

    enum Semantics
    {
        UNKNOWN = 0,
        DISTANCE = 1,
        ANGLE = 2,
        NORMAL = 3,
        POSITION = 4
    };

    hkEnum<Semantics, signed char> m_type;
};

class hkDescriptionAttribute
{
public:
    static hkClass const & staticClass();

    char const * m_string;
};

class hkArrayTypeAttribute
{
public:
    static hkClass const & staticClass();

    enum ArrayType
    {
        NONE = 0,
        POINTSOUP = 1,
        ENTITIES = 2
    };

    hkEnum<ArrayType, signed char> m_type;
};

class hkDataObjectTypeAttribute
{
public:
    static hkClass const & staticClass();

    char const * m_typeName;
};

class hkDocumentationAttribute
{
public:
    static hkClass const & staticClass();

    char const * m_docsSectionTag;
};

#endif // __HKATTRIBUTES_H__
