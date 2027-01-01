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
class hkCustomAttributes
{
public:
    struct Attribute
    {
        char const * name;
        void const * object;
        hkClass const * klass;
    };

    hkVariant const * getAttribute(char const * name) const;
    Attribute const * m_attributes;
    int m_numAttributes;
};

class hkUiAttribute
{
public:
    enum HideInModeler
    {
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
    hkRangeRealAttribute(float absmin, float absmax, float softmin, float softmax);

    float m_absmin;
    float m_absmax;
    float m_softmin;
    float m_softmax;
};

class hkRangeInt32Attribute
{
public:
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

#endif // __HKATTRIBUTES_H__
