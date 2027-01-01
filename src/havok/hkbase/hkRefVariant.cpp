#include "havok/hkbase/hkRefVariant.h"
#include "havok/hkbase/hkVtableClassRegistry.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\Types\\hkRefVariant.cpp"

static void checkObject(void const * object, hkClass const * k)
{
    if (!object)
    {
        return;
    }

    hkVtableClassRegistry & vtableClassRegistry = hkSingleton<hkVtableClassRegistry>::getInstance();
    hkClass const * realClass = vtableClassRegistry.getClassFromVirtualInstance(object);
#line 25
    HK_ASSERT2(0x204578f6, realClass, "Object at 0x" << object << " is not reference counted or '" << k->getName() << "' is not registered.\nhkRefVariant can be used with reference counted objects only.");
    HK_ASSERT2(0x4183e922, k, "Cannot set variant with hkClass pointer HK_NULL. Object must be HK_NULL too.");

    HK_ASSERT2(0x28cc2069, k->isSuperClass(*realClass), "The given class '" << k->getName() << "' is different from object's class '" << realClass->getName() << "'.");
}

hkRefVariant::hkRefVariant(void * object, hkClass const * klass)
    : m_object(static_cast<hkReferencedObject *>(object))
{
    checkObject(object, klass);
}

hkRefVariant::hkRefVariant(hkVariant const & variant)
    : m_object(static_cast<hkReferencedObject *>(variant.m_object))
{
    checkObject(variant.m_object, variant.m_class);
}

void hkRefVariant::set(void * object, hkClass const * klass)
{
    checkObject(object, klass);
    m_object = static_cast<hkReferencedObject *>(object);
}

hkClass const * hkRefVariant::getClass() const
{
    if (m_object.val())
    {
        hkVtableClassRegistry & vtableClassRegistry = hkSingleton<hkVtableClassRegistry>::getInstance();
        hkClass const * realClass = vtableClassRegistry.getClassFromVirtualInstance(m_object.val());
#line 56
        HK_ASSERT(0x4c746264, realClass);
        return realClass;
    }
    return HK_NULL;
}
