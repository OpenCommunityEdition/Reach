#include "havok/hkSceneData/hkxAttribute.h"

hkxAttribute::hkxAttribute()
{
}

hkxAttribute::hkxAttribute(hkFinishLoadedObjectFlag flag)
    : m_name(flag), m_value(flag)
{
}

void hkxAttribute::setValue(hkReferencedObject * object, hkClass const * klass)
{
    m_value.set(object, klass);
}
