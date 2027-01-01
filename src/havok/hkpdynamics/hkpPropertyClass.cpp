/* ---------- headers */

#include "havok\hkpdynamics\hkpPropertyClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

#include <stddef.h>

static hkInternalClassMember const hkpPropertyValueClass_Members[] =
{
    { "data", 0, 0, 10, 0, 0, 0, offsetof(hkpPropertyValue, m_data), 0 }
};

hkClass const hkpPropertyValueClass(
    "hkpPropertyValue", 0, sizeof(hkpPropertyValue), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPropertyValueClass_Members), 1,
    0, 0, 0, 0);

hkClass const & hkpPropertyValue::staticClass()
{
    return hkpPropertyValueClass;
}

void cleanupLoadedObjecthkpPropertyValue(void * object)
{
    static_cast<hkpPropertyValue *>(object)->~hkpPropertyValue();
}

hkTypeInfo const hkpPropertyValueTypeInfo("hkpPropertyValue", 0, cleanupLoadedObjecthkpPropertyValue, 0);

static hkInternalClassMember const hkpPropertyClass_Members[] =
{
    { "key", 0, 0, 8, 0, 0, 0, offsetof(hkpProperty, m_key), 0 },
    { "alignmentPadding", 0, 0, 8, 0, 0, 0, offsetof(hkpProperty, m_alignmentPadding), 0 },
    { "value", &hkpPropertyValueClass, 0, 25, 0, 0, 0, offsetof(hkpProperty, m_value), 0 }
};

hkClass const hkpPropertyClass(
    "hkpProperty", 0, sizeof(hkpProperty), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkpPropertyClass_Members), 3,
    0, 0, 0, 0);

hkClass const & hkpProperty::staticClass()
{
    return hkpPropertyClass;
}

void finishLoadedObjecthkpProperty(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkpProperty(flag);
}

void cleanupLoadedObjecthkpProperty(void * object)
{
    static_cast<hkpProperty *>(object)->~hkpProperty();
}

hkTypeInfo const hkpPropertyTypeInfo("hkpProperty", finishLoadedObjecthkpProperty, cleanupLoadedObjecthkpProperty, 0);

/* ---------- reverse engineering */

// class hkClass const hkpPropertyValueClass; // "?hkpPropertyValueClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPropertyValueTypeInfo; // "?hkpPropertyValueTypeInfo@@3VhkTypeInfo@@B"
// class hkClass const hkpPropertyClass; // "?hkpPropertyClass@@3VhkClass@@B"
// class hkTypeInfo const hkpPropertyTypeInfo; // "?hkpPropertyTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpPropertyValue::staticClass(void);
// public: static class hkClass const & hkpProperty::staticClass(void);
// void cleanupLoadedObjecthkpPropertyValue(void *);
// void finishLoadedObjecthkpProperty(void *, int);
// void cleanupLoadedObjecthkpProperty(void *);
// public: static void * hkpProperty::operator new(unsigned int, void *);
// public: hkpProperty::hkpProperty(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkpPropertyValue::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpPropertyValue@@SAABVhkClass@@XZ");
//};

//public: static class hkClass const & hkpProperty::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpProperty@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpPropertyValue(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpPropertyValue@@YAXPAX@Z");
//};

//void finishLoadedObjecthkpProperty(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkpProperty@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkpProperty(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpProperty@@YAXPAX@Z");
//};

//public: static void * hkpProperty::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpProperty@@SAPAXIPAX@Z");
//};

//public: hkpProperty::hkpProperty(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkpProperty@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

