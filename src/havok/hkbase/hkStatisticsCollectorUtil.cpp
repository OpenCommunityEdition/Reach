#include "havok/hkbase/hkStatisticsCollectorUtil.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\DebugUtil\\StatisticsCollector\\Util\\hkStatisticsCollectorUtil.cpp"

extern hkClass const hkReferencedObjectClass;

hkFlags<hkClassMember::FlagValues, unsigned short> const & hkClassMember::getFlags() const
{
    return m_flags;
}

void hkStatisticsCollectorUtil::_addCstring(hkClassMember const & member, char const * string, hkStatisticsCollector * collector)
{
    if (!string)
        return;
    int size = hkString::strLen(string) + 1;
    int allocated = hkMemoryRouter::getInstance().heap().getAllocatedSize(string, size);
    collector->addChunk(hkStatisticsCollector::MEMORY_NORMAL, member.getName(), string, size, allocated);
}

void hkStatisticsCollectorUtil::_addObject(char const * name, void const * object, hkClass const & cls, hkStatisticsCollector * collector)
{
    if (!object)
        return;
    if (cls.hasVtable())
    {
        hkReferencedObject const * ref = static_cast<hkReferencedObject const *>(object);
        collector->addReferencedObject(name, ref, 0);
    }
    else
    {
        collector->addObject(cls, name, object, 0);
    }
}

int hkStatisticsCollectorUtil::_getArrayElementSize(hkClassMember const & member)
{
    if (member.getSubType() == hkClassMember::TYPE_VOID)
        return -1;
    hkClassMember::TypeProperties const & properties = hkClassMember::getClassMemberTypeProperties(member.getSubType());
    if (properties.m_size > 0)
        return properties.m_size;
    if (properties.m_type == hkClassMember::TYPE_STRUCT)
    {
        hkClass const & cls = member.getStructClass();
        return cls.getObjectSize();
    }
    return -1;
}

void hkStatisticsCollectorUtil::_addArrayData(char const * name, void * data, int size, int capacity, int elementSize, hkStatisticsCollector * collector)
{
    int allocated = hkMemoryRouter::getInstance().heap().getAllocatedSize(data, capacity * elementSize);
    collector->addChunk(hkStatisticsCollector::MEMORY_ARRAY, name, data, size * elementSize, allocated);
}

void hkStatisticsCollectorUtil::_addHomogeneousArrayContents(char const * name, hkClass const & cls, void * data, int size, hkStatisticsCollector * collector)
{
    if (!size || isClassSimple(cls))
        return;

    char * ptr = static_cast<char *>(data);
    int stride = cls.getObjectSize();
    if (cls.hasVtable())
    {
        for (int i = 0; i < size; ++i)
        {
            hkReferencedObject * ref = reinterpret_cast<hkReferencedObject *>(ptr);
            collector->addReferencedObject(name, ref, hkStatisticsCollector::OBJECT_IS_EMBEDDED);
            ptr += stride;
        }
    }
    else
    {
        for (int i = 0; i < size; ++i)
        {
            collector->addObject(cls, name, ptr, hkStatisticsCollector::OBJECT_IS_EMBEDDED);
            ptr += stride;
        }
    }
}

char const * _findObjectName(void const * object, hkClass const & cls)
{
    int numMembers = cls.getNumDeclaredMembers();
    for (int i = 0; i < numMembers; ++i)
    {
        hkClassMember const & member = cls.getDeclaredMember(i);
        if (hkString::strCmp(member.getName(), "name") == 0)
        {
            hkClassMemberAccessor accessor(const_cast<void *>(object), &member);
            switch (member.getType())
            {
                case hkClassMember::TYPE_CSTRING:
                {
                    char const * name = accessor.asCstring();
                    return name ? name : "unnamed";
                }
                case hkClassMember::TYPE_STRINGPTR:
                {
                    char const * name = accessor.asStringPtr();
                    return name ? name : "unnamed";
                }
            }
        }
    }
    return HK_NULL;
}

void hkStatisticsCollectorUtil::_addArrayContents(hkClassMember const & member, void * data, int size, hkStatisticsCollector * collector)
{
    if (size <= 0)
        return;

    switch (member.getSubType())
    {
        case hkClassMember::TYPE_POINTER:
        {
            hkClass const * cls = &member.getStructClass();
            if (!cls)
                break;
            void ** objects = static_cast<void **>(data);
            for (int i = 0; i < size; ++i)
            {
                char const * name = _findObjectName(objects[i], *cls);
                _addObject(name ? name : member.getName(), objects[i], *cls, collector);
            }
            break;
        }
        case hkClassMember::TYPE_STRUCT:
        {
            hkClass const * cls = &member.getStructClass();
            if (!cls)
                break;
            _addHomogeneousArrayContents(member.getName(), *cls, data, size, collector);
            break;
        }
        case hkClassMember::TYPE_CSTRING:
            for (int i = 0; i < size; ++i)
            {
                char const * string = static_cast<char **>(data)[i];
                _addCstring(member, string, collector);
            }
            break;
        case hkClassMember::TYPE_STRINGPTR:
            for (int i = 0; i < size; ++i)
            {
                hkStringPtr const & string = static_cast<hkStringPtr *>(data)[i];
                collector->addStringPtr(member.getName(), string);
            }
            break;
    }
}

void hkStatisticsCollectorUtil::_addObjectContents(char const * name, void const * object, hkClass const & cls, hkStatisticsCollector * collector)
{
    if (!object)
        return;

    hkReferencedObject const * ref = HK_NULL;
    if (cls.hasVtable())
    {
        ref = static_cast<hkReferencedObject const *>(object);
        collector->addReferencedObject(name, ref, hkStatisticsCollector::OBJECT_IS_EMBEDDED);
    }
    else
    {
        collector->addObject(cls, name, object, hkStatisticsCollector::OBJECT_IS_EMBEDDED);
    }
}

hkBool hkStatisticsCollectorUtil::isMemberSimple(hkClassMember const & member)
{
    if (member.getFlags().anyIsSet(hkClassMember::NOT_OWNED))
        return true;

    switch (member.getType())
    {
        case hkClassMember::TYPE_BOOL:
        case hkClassMember::TYPE_CHAR:
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16:
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_ULONG:
        case hkClassMember::TYPE_FLAGS:
        case hkClassMember::TYPE_HALF:
            return true;
        case hkClassMember::TYPE_STRUCT:
            return isClassSimple(member.getStructClass());
        case hkClassMember::TYPE_ZERO:
        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_INPLACEARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY:
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        case hkClassMember::TYPE_VARIANT:
        case hkClassMember::TYPE_CSTRING:
        case hkClassMember::TYPE_STRINGPTR:
            return false;
        default:
#line 305
            HK_ASSERT(0x23432, "Unknown type");
            return false;
    }
}

hkBool hkStatisticsCollectorUtil::_isClassSimple(hkClass const & cls)
{
    int numMembers = cls.getNumDeclaredMembers();
    for (int i = 0; i < numMembers; ++i)
    {
        if (!isMemberSimple(cls.getDeclaredMember(i)))
            return false;
    }
    return true;
}

hkBool hkStatisticsCollectorUtil::isClassSimple(hkClass const & cls)
{
    hkClass const * current = &cls;
    do
    {
        if (!_isClassSimple(*current))
            return false;
        current = current->getParent();
    } while (current);
    return true;
}

void hkStatisticsCollectorUtil::addClassContentsAll(void const * object, hkClass const & cls, hkStatisticsCollector * collector)
{
    if (!object)
        return;
    hkClass const * current = &cls;
    do
    {
        addClassContents(object, *current, collector);
        current = current->getParent();
    } while (current);
}

void hkStatisticsCollectorUtil::defaultCalcStatistics(void const * object, hkClass const & cls, hkStatisticsCollector * collector)
{
    _addObjectContents(HK_NULL, object, cls, collector);
}

void hkStatisticsCollectorUtil::defaultCalcStatistics(hkReferencedObject const * object, hkStatisticsCollector * collector)
{
    hkClass const * cls = collector->findClassType(object);
    if (!cls)
    {
#line 545
        HK_WARN(0x3242423, "Cannot determine type of object");
        return;
    }
    _addObjectContents(HK_NULL, object, *cls, collector);
}

void hkStatisticsCollectorUtil::addClassContentsAll(hkReferencedObject const * object, hkStatisticsCollector * collector)
{
    hkClass const * cls = collector->findClassType(object);
    if (!cls)
    {
#line 558
        HK_WARN(0x3242423, "Cannot determine type of object");
        return;
    }
    addClassContentsAll(object, *cls, collector);
}

hkBool hkStatisticsCollectorUtil::hasContents(hkClass const & cls)
{
    hkClass const * current = &cls;
    while (current && current != &hkReferencedObjectClass)
    {
        int numMembers = current->getNumDeclaredMembers();
        if (numMembers > 0)
            return true;
        current = current->getParent();
    }
    return false;
}

void hkStatisticsCollectorUtil::addClassContents(void const * object, hkClass const & cls, hkStatisticsCollector * collector)
{
    if (!object)
        return;

    char * data = static_cast<char *>(const_cast<void *>(object));
    int numMembers = cls.getNumDeclaredMembers();
    for (int i = 0; i < numMembers; ++i)
    {
        hkClassMember const & member = cls.getDeclaredMember(i);
        if (member.getFlags().anyIsSet(hkClassMember::NOT_OWNED))
            continue;

        switch (member.getType())
        {
            case hkClassMember::TYPE_CSTRING:
            {
                hkClassMemberAccessor accessor(const_cast<void *>(object), &member);
                int size = member.getCstyleArraySize();
                if (size <= 1)
                    _addCstring(member, accessor.asCstring(), collector);
                else
                {
                    for (int j = 0; j < size; ++j)
                        _addCstring(member, accessor.asCstring(j), collector);
                }
                break;
            }
            case hkClassMember::TYPE_STRINGPTR:
            {
                hkClassMemberAccessor accessor(const_cast<void *>(object), &member);
                int size = member.getCstyleArraySize();
                if (size <= 1)
                    collector->addStringPtr(member.getName(), accessor.asStringPtr());
                else
                {
                    for (int j = 0; j < size; ++j)
                        collector->addStringPtr(member.getName(), accessor.asStringPtr(j));
                }
                break;
            }
            case hkClassMember::TYPE_ARRAY:
            {
                hkArrayBase<char> const & array = *reinterpret_cast<hkArrayBase<char> *>(data + member.getOffset());
                if ((array.getCapacityAndFlags() & hkArrayBase<char>::DONT_DEALLOCATE_FLAG) && !collector->m_useClassSize)
                    break;

                int numElems = array.getSize();
                int arrayCapacity = array.getCapacity();
                int stride = _getArrayElementSize(member);
                if (stride < 0)
                {
#line 415
                    HK_WARN(0x324234, "Unable to determine array element size");
                    break;
                }
                unsigned char pushDir = member.getSubType() == hkClassMember::TYPE_POINTER;
                char const * arrayName;
                if (pushDir)
                {
                    collector->pushDir(member.getName());
                    arrayName = "array";
                }
                else
                {
                    arrayName = member.getName();
                }
                _addArrayData(arrayName, const_cast<char *>(array.begin()), numElems, arrayCapacity, stride, collector);
                _addArrayContents(member, const_cast<char *>(array.begin()), numElems, collector);
                if (pushDir)
                    collector->popDir();
                break;
            }
            case hkClassMember::TYPE_SIMPLEARRAY:
            {
                hkClassMemberAccessor accessor(const_cast<void *>(object), &member);
                hkClassMemberAccessor::SimpleArray array = accessor.asSimpleArray();
                int stride = _getArrayElementSize(member);
                if (stride < 0)
                {
#line 453
                    HK_WARN(0x3424234, "Unable to determine array element size");
                    break;
                }
                collector->pushDir(member.getName());
                _addArrayData(member.getName(), array.m_data, array.m_size, array.m_size, stride, collector);
                _addArrayContents(member, array.m_data, array.m_size, collector);
                collector->popDir();
                break;
            }
            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            {
                hkClassMemberAccessor accessor(const_cast<void *>(object), &member);
                hkClassMemberAccessor::HomogeneousArray array = accessor.asHomogeneousArray();
                if (array.m_size > 0 && array.m_class && array.m_data)
                {
                    collector->pushDir(member.getName());
                    _addArrayData(member.getName(), array.m_data, array.m_size, array.m_size, array.m_class->getObjectSize(), collector);
                    _addHomogeneousArrayContents(member.getName(), *array.m_class, array.m_data, array.m_size, collector);
                    collector->popDir();
                }
                break;
            }
            case hkClassMember::TYPE_POINTER:
                if (member.getSubType() == hkClassMember::TYPE_STRUCT)
                {
                    void * ptr = *reinterpret_cast<void **>(data + member.getOffset());
                    _addObject(member.getName(), ptr, member.getStructClass(), collector);
                    break;
                }
                break;
            case hkClassMember::TYPE_VARIANT:
            {
                hkVariant const & variant = *reinterpret_cast<hkVariant *>(data + member.getOffset());
                if (variant.m_object && variant.m_class)
                    _addObject(member.getName(), variant.m_object, *variant.m_class, collector);
                break;
            }
            case hkClassMember::TYPE_STRUCT:
            {
                void * ptr = data + member.getOffset();
                _addObjectContents(member.getName(), ptr, member.getStructClass(), collector);
                break;
            }
        }
    }
}
