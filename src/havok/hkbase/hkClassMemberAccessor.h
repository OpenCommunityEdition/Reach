#pragma once
#ifndef __HKCLASSMEMBERACCESSOR_H__
#define __HKCLASSMEMBERACCESSOR_H__

/* ---------- headers */

#include "havok\hkbase\hkClassMember.h"
#include "havok\hkbase\hkStringPtr.h"

/* ---------- constants */

/* ---------- definitions */

class hkClassMemberAccessor;

class hkClassAccessor
{
public:
    hkClassAccessor(void * object, hkClass const * klass);
    explicit hkClassAccessor(hkVariant & v);
    hkClassMemberAccessor member(char const * name) const;
    hkClass const & getClass() const { return *m_variant.m_class; }
    void * getAddress() const { return m_variant.m_object; }

private:
    hkVariant m_variant;
};

class hkClassMemberAccessor
{
public:
    struct Vector4 { float m_data[4]; };
    struct Matrix3 { Vector4 m_columns[3]; };
    struct Transform { Matrix3 m_rotation; Vector4 m_translation; };
    struct SimpleArray { void * m_data; int m_size; };
    struct HomogeneousArray { hkClass const * m_class; void * m_data; int m_size; };

    hkClassMemberAccessor() {}
    hkClassMemberAccessor(void * obj, hkClassMember const * mem);
    hkClassMemberAccessor(hkVariant const & v, char const * memberName);
    hkClassMemberAccessor(void * obj, hkClass const & klass, char const * memberName);
    hkBool isOk() const;
    void * asRaw() const;
    void * getAddress() const;
    void * & asPointer(int index = 0) const;
    char * & asCstring(int index = 0) const;
    hkStringPtr & asStringPtr(int index = 0) const;
    hkBool & asBool(int index = 0) const;
    float & asReal(int index = 0) const;
    hkHalf & asHalf(int index = 0) const;
    int & asInt32(int index = 0) const;
    unsigned int & asUint32(int index = 0) const;
    __int64 & asInt64(int index = 0) const;
    unsigned __int64 & asUint64(int index = 0) const;
    unsigned long & asUlong(int index = 0) const;
    short & asInt16(int index = 0) const;
    unsigned short & asUint16(int index = 0) const;
    signed char & asInt8(int index = 0) const;
    unsigned char & asUint8(int index = 0) const;
    Vector4 & asVector4(int index = 0) const;
    Matrix3 & asMatrix3(int index = 0) const;
    Transform & asTransform(int index = 0) const;
    Matrix3 & asRotation(int index = 0) const;
    SimpleArray & asSimpleArray(int index = 0) const;
    HomogeneousArray & asHomogeneousArray(int index = 0) const;
    hkVariant & asVariant(int index = 0) const;
    hkClassMember const & getClassMember() const;
    hkClassMemberAccessor member(char const * name) const;
    hkClassAccessor object() const;

private:
    void connect(void * obj, hkClassMember const * mem);
    void connect(void * obj, hkClass const & klass, char const * memberName);

    void * m_address;
    hkClassMember const * m_member;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline hkClassMemberAccessor hkClassAccessor::member(char const * name) const
{
    return hkClassMemberAccessor(m_variant, name);
}

#endif // __HKCLASSMEMBERACCESSOR_H__

