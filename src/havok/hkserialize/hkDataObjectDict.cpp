/* ---------- headers */
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define __FILE_HAVOK__ ".\\Data\\Dict\\hkDataObjectDict.cpp"

#include "havok/hkbase/hkError.h"
#undef HK_ASSERT
#define HK_ASSERT(id, cond) \
    do { \
        if (!(cond)) \
        { \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, __FILE_HAVOK__, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)
#include "havok/hkserialize/hkDataObjectDict.h"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemUtil.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringMap.h"
#include "havok/hkserialize/hkDataObjectUtil.h"
#include "havok/hkserialize/hkSerializeMultiMap.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Data\\Dict\\hkDataObjectDict.cpp"

#undef HK_ASSERT
#define HK_ASSERT(id, cond) \
    do { \
        if (!(cond)) \
        { \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, __FILE_HAVOK__, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

/* ---------- constants */

/* ---------- definitions */

#define HK_DATAOBJECTDICT_INTERNAL
#include "havok/hkserialize/hkDataObjectDictInternal.h"

template<>
inline void hkRefPtr<hkDataClassDict const>::operator=(hkRefPtr<hkDataClassDict const> const & other)
{
    if (other.m_pntr)
        other.m_pntr->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = other.m_pntr;
}
template<>
inline hkRefPtr<hkDataClassDict const>::~hkRefPtr()
{
    if (m_pntr)
    {
        m_pntr->removeReference();
    }
    m_pntr = HK_NULL;
}
template<>
inline void hkRefPtr<hkDataClassDict>::operator=(hkRefPtr<hkDataClassDict> const & other)
{
    if (other.m_pntr)
        other.m_pntr->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = other.m_pntr;
}
template<>
inline hkRefPtr<hkDataClassDict>::~hkRefPtr()
{
    if (m_pntr)
    {
        m_pntr->removeReference();
    }
    m_pntr = HK_NULL;
}
template<>
inline void hkRefPtr<hkDataClassImpl const>::operator=(hkRefPtr<hkDataClassImpl const> const & other)
{
    if (other.m_pntr)
        other.m_pntr->addReference();
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = other.m_pntr;
}
template<>
inline hkRefPtr<hkDataClassImpl const>::~hkRefPtr()
{
    if (m_pntr)
    {
        m_pntr->removeReference();
    }
    m_pntr = HK_NULL;
}

/* ---------- prototypes */

hkDataArrayImpl * hkDataArrayDict_create(hkDataObject::Type t, hkDataClassDict const * klass, int tc);

/* ---------- globals */

/* ---------- public code */

hkDataWorldDict::ObjectTracker::ObjectTracker()
    : m_topLevelObject(HK_NULL)
{
}

hkDataWorldDict::ObjectTracker::~ObjectTracker()
{
    hkLocalArray<hkDataObjectDict *> objects(512);
    hkLocalArray<hkDataClassDict *> classes(64);
    m_derivedFromParent.clear();
    m_topLevelObject = HK_NULL;
    for (hkStringMap<hkDataClassDict *>::Iterator it = m_classes.getIterator(); m_classes.isValid(it); it = m_classes.getNext(it))
    {
        hkDataClassDict * c = m_classes.getValue(it);
        classes.pushBack(c);
        int idx = m_objectsFromClass.getFirstIndex(c);
        if (idx != -1)
        {
            for (; idx != -1; idx = m_objectsFromClass.getNextIndex(idx))
            {
                hkDataObjectDict * obj = m_objectsFromClass.getValue(idx);
#line 1770
                HK_ASSERT(0x150c822b, obj);
                objects.pushBack(obj);
            }
            m_objectsFromClass.removeKey(c);
        }
    }
    for (int i = 0; i < objects.getSize(); ++i)
    {
        if (objects[i]->getExternalReferenceCount() > 0)
        {
#line 1781
            HK_WARN(0x760d3795, "The object of class " << objects[i]->getClass()->getName() << " is about to be removed and all references to it will be invalid.\nHowever, the object is referenced (" << objects[i]->getExternalReferenceCount() << ") from outside the world and it will lead to unexpected behavior or crash.");
        }
        objects[i]->selfDestruct();
    }
    for (int i = 0; i < objects.getSize(); ++i)
    {
        objects[i]->removeReference();
    }
    for (int i = 0; i < classes.getSize(); ++i)
    {
#line 1792
        HK_ASSERT(0x40728ed0, m_arraysFromClass.getFirstIndex(classes[i]) == -1);
        classes[i]->removeReference();
    }
    for (hkStringMap<InternedStringRefCounted *>::Iterator it = m_internedClassNames.getIterator(); m_internedClassNames.isValid(it); it = m_internedClassNames.getNext(it))
    {
        m_internedClassNames.getValue(it)->removeReference();
    }
    for (hkStringMap<char *>::Iterator it = m_internedStrings.getIterator(); m_internedStrings.isValid(it); it = m_internedStrings.getNext(it))
    {
        hkString::strFree(m_internedStrings.getValue(it));
    }
}

hkDataWorldDict::hkDataWorldDict()
{
    m_tracker = new ObjectTracker();
}

hkDataWorldDict::~hkDataWorldDict()
{
    delete m_tracker;
}

hkDataObject hkDataWorldDict::getContents() const
{
    return hkDataObject(m_tracker->getTopLevelObject());
}

hkDataObjectImpl * hkDataWorldDict::newObject(hkDataClass const & klass) const
{
    hkDataObjectDict * obj = new hkDataObjectDict(static_cast<hkDataClassDict const *>(klass.getImplementation()));
    obj->addReference();
    m_tracker->trackObject(obj);
    return obj;
}

hkDataArrayImpl * hkDataArrayDict_create(hkDataObject::Type t, hkDataClassDict const * klass, int tupleCount)
{
#line 1707
    HK_ASSERT(0x292c1f6c, (t & hkDataObject::TYPE_ARRAY) == 0);
    if (t & hkDataObject::TYPE_TUPLE)
    {
        hkDataArrayImpl * arr = hkDataArrayDict_create(static_cast<hkDataObject::Type>(t & ~hkDataObject::TYPE_TUPLE), klass, 0);
        return new ArrayOfTuplesImplementation(arr, tupleCount);
    }
    int isTuple = t & hkDataObject::TYPE_TUPLE;
#line 1715
    HK_ASSERT(0x1aedf9bb, ((tupleCount == 0) && (isTuple==false)) || ( (tupleCount != 0) && isTuple));
    int basicType = t & hkDataObject::TYPE_BASIC_MASK;
    switch (basicType)
    {
    case hkDataObject::TYPE_BYTE: return new ByteArrayImplementation();
    case hkDataObject::TYPE_INT: return new IntArrayImplementation();
    case hkDataObject::TYPE_REAL: return new RealArrayImplementation();
    case hkDataObject::TYPE_VEC_4: return new VecArrayImplementation(4);
    case hkDataObject::TYPE_VEC_12: return new VecArrayImplementation(12);
    case hkDataObject::TYPE_VEC_16: return new VecArrayImplementation(16);
    case hkDataObject::TYPE_OBJECT: return new PointerArrayImplementation(klass);
    case hkDataObject::TYPE_STRUCT: return new StructArrayImplementation(klass);
    case hkDataObject::TYPE_CSTRING: return new CstringArrayImplementation();
    default:
#line 1738
        HK_ASSERT(0x6917ff3b, 0);
        return HK_NULL;
    }
}

hkDataClassImpl * hkDataWorldDict::newClass(ClassCinfo const & cinfo)
{
#line 2197
    HK_ASSERT(0x1171a8e8, m_tracker->findTrackedClass(cinfo.name) == HK_NULL);
    hkDataClassDict * c = new hkDataClassDict(this, cinfo.name, cinfo.version);
    if (cinfo.parent)
    {
#line 2202
        HK_ASSERT(0x1171a8a9, m_tracker->findTrackedClass(cinfo.parent->getName()) != HK_NULL);
        c->setParent(static_cast<hkDataClassDict *>(cinfo.parent));
    }
    c->addReference();
    m_tracker->trackClass(c);
    for (int i = 0; i < cinfo.members.getSize(); ++i)
    {
        ClassCinfo::Member const & m = cinfo.members[i];
        c->addMember(m_tracker->intern(m.name), m.type, m_tracker->internClassNameHandle(m.className), m.tupleSize);
    }
    return c;
}

hkDataArrayImpl * hkDataWorldDict::newArray(hkDataObject & obj, hkDataClass::MemberInfo const & minfo) const
{
    int arrayCount;
    hkDataArrayImpl * impl;
    int nItems;
    hkDataObject::Type t;
    if (minfo.m_type & hkDataObject::TYPE_ARRAY)
    {
        t = static_cast<hkDataObject::Type>(minfo.m_type & ~hkDataObject::TYPE_ARRAY);
        nItems = minfo.m_tupleCount;
        arrayCount = 0;
    }
    else
    {
        t = static_cast<hkDataObject::Type>(minfo.m_type & ~hkDataObject::TYPE_TUPLE);
        arrayCount = minfo.m_tupleCount;
        nItems = 0;
#line 2233
        HK_ASSERT(0x5fe4ee90, minfo.m_tupleCount);
    }
    impl = hkDataArrayDict_create(t, static_cast<hkDataClassDict const *>(minfo.m_class), nItems);
    impl->setSize(arrayCount);
    obj.getImplementation()->assign(minfo.m_name, impl);
    return impl;
}

hkEnum<hkDataWorld::DataWorldType, int> hkDataWorldDict::getType() const
{
    return hkEnum<hkDataWorld::DataWorldType, int>(TYPE_DICTIONARY);
}

void hkDataWorldDict::findAllClasses(hkArray<hkDataClassImpl *> & classesOut) const
{
    m_tracker->findTrackedClasses(classesOut);
}

static char const * s_dataObjectTypeAttr = "hk.DataObjectType";

hkDataClassImpl * hkDataWorldDict::wrapClass(hkClass const & klass)
{
#line 2254
    HK_ASSERT(0x1171a8e9, m_tracker->findTrackedClass(klass.getName()) == HK_NULL);
    hkDataClassDict * c = new hkDataClassDict(this, klass.getName(), klass.getDescribedVersion());
    if (klass.getParent())
    {
        hkDataClassDict * p = m_tracker->findTrackedClass(klass.getParent()->getName());
        if (!p)
        {
            p = static_cast<hkDataClassDict *>(wrapClass(*klass.getParent()));
        }
#line 2264
        HK_ASSERT(0x29a593fc, p);
        c->setParent(p);
    }
    c->addReference();
    m_tracker->trackClass(c);
    for (int i = 0; i < klass.getNumDeclaredMembers(); ++i)
    {
        hkClassMember const & m = klass.getDeclaredMember(i);
        hkDataObject::Type t = hkDataObject::TYPE_VOID;
        InternedStringHandle typeName;
        if (!m.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
        {
            t = hkDataObjectUtil::getTypeFromMemberType(m.getType(), m.getSubType(), m.getClass(), m.getCstyleArraySize());
            if (m.getClass())
            {
                if (hkVariant const * attr = m.getAttribute(s_dataObjectTypeAttr))
                {
                    hkClassMemberAccessor acc(*attr, "typeName");
                    typeName = m_tracker->internClassNameHandle(acc.asCstring());
                }
                else if (hkVariant const * attr2 = m.getClass()->getAttribute(s_dataObjectTypeAttr))
                {
                    hkClassMemberAccessor acc(*attr2, "typeName");
                    typeName = m_tracker->internClassNameHandle(acc.asCstring());
                }
                else
                {
                    typeName = m_tracker->internClassNameHandle(m.getClass()->getName());
                }
#line 2295
                HK_ASSERT(0x4f4911f8, typeName.getString());
            }
        }
        c->addMember(m_tracker->intern(m.getName()), t, typeName, m.getCstyleArraySize());
    }
    return c;
}

hkDataClassImpl * hkDataWorldDict::copyClassFromWorld(char const * name, hkDataWorld const & worldFrom)
{
    hkDataClassImpl * copied = findClass(name);
    if (copied)
    {
        return copied;
    }
    hkDataClass c = worldFrom.findClass(name);
#line 2311
    HK_ASSERT(0x30a91877, !c.isNull());
    ClassCinfo cinfo;
    cinfo.name = c.getName();
    cinfo.version = c.getVersion();
    hkDataClass parent = c.getParent();
    if (parent.isNull())
    {
        cinfo.parent = HK_NULL;
    }
    else
    {
        cinfo.parent = copyClassFromWorld(parent.getName(), worldFrom);
        copied = findClass(cinfo.name);
        if (copied)
        {
            return copied;
        }
    }
    copied = newClass(cinfo);
#line 2331
    HK_ASSERT(0x413a06e1, copied);
    hkArray<hkDataClass::MemberInfo, hkContainerTempAllocator> minfos(c.getNumDeclaredMembers());
    c.getAllDeclaredMemberInfo(minfos);
    cinfo.members.reserve(minfos.getSize());
    hkDataClass newClass(copied);
    for (int i = 0; i < minfos.getSize(); ++i)
    {
        char const * typeName;
        hkDataClass::MemberInfo & minfo = minfos[i];
        typeName = HK_NULL;
        if (minfo.m_class)
        {
            typeName = minfo.m_class->getName();
            copyClassFromWorld(typeName, worldFrom);
        }
        addClassMember(newClass, minfo.m_name, minfo.m_type, typeName, minfo.m_tupleCount);
    }
    return copied;
}

hkDataClassImpl * hkDataWorldDict::findClass(char const * name) const
{
    return m_tracker->findTrackedClass(name);
}

hkDataObject hkDataWorldDict::findObject(hkDataObject::Handle const & handle) const
{
    return hkDataObject(static_cast<hkDataObjectImpl *>(const_cast<void *>(handle.p0)));
}

void hkDataWorldDict::renameClass(hkDataClass & klass, char const * newName)
{
    InternedString oldName = m_tracker->intern(klass.getName());
#line 2363
    HK_ASSERT(0x33441d9a, m_tracker->findTrackedClass(oldName.getString()));
    m_tracker->retrackRenamedClass(oldName.getString(), newName);
}

void hkDataWorldDict::removeClass(hkDataClass & klass)
{
#line 2369
    HK_ASSERT(0x33441d9b, m_tracker->findTrackedClass(klass.getName()));
    hkDataClassDict * c = static_cast<hkDataClassDict *>(klass.getImplementation());
    klass = HK_NULL;
    m_tracker->untrackClass(c);
    c->removeReference();
}

void hkDataWorldDict::setClassVersion(hkDataClass & klass, int newVersion)
{
#line 2378
    HK_ASSERT(0x33441d9c, m_tracker->findTrackedClass(klass.getName()));
    static_cast<hkDataClassDict *>(klass.getImplementation())->setVersion(newVersion);
}

void hkDataWorldDict::setClassParent(hkDataClass & klass, hkDataClass & parent)
{
#line 2384
    HK_ASSERT(0x33441d9d, m_tracker->findTrackedClass(klass.getName()));
    hkDataClassDict * oldParent = static_cast<hkDataClassDict *>(klass.getImplementation()->getParent());
#line 2386
    HK_ASSERT(0x1230d0a7, !oldParent || m_tracker->findTrackedClass(oldParent->getName()));
    static_cast<hkDataClassDict *>(klass.getImplementation())->setParent(static_cast<hkDataClassDict *>(parent.getImplementation()));
    m_tracker->retrackDerivedClass(oldParent, static_cast<hkDataClassDict *>(klass.getImplementation()));
}

void hkDataWorldDict::addClassMember(hkDataClass & klass, char const * name, hkDataObject::Type type, char const * typeName, int tupleCount)
{
#line 2394
    HK_ASSERT(0x33441d9e, m_tracker->findTrackedClass(klass.getName()));
    hkDataClassDict * c = static_cast<hkDataClassDict *>(klass.getImplementation());
#line 2396
    HK_ASSERT(0x5e2ce30c, c->getMemberIndexByName(name) == -1);
    InternedString n = m_tracker->intern(name);
    c->addMember(n, type, m_tracker->internClassNameHandle(typeName), tupleCount);
}

void hkDataWorldDict::renameClassMember(hkDataClass & klass, char const * oldName, char const * newName)
{
#line 2403
    HK_ASSERT(0x33441d9f, m_tracker->findTrackedClass(klass.getName()));
    hkDataClassDict * c = static_cast<hkDataClassDict *>(klass.getImplementation());
#line 2405
    HK_ASSERT(0x5e2ce30d, c->getMemberIndexByName(oldName) != -1);
    InternedString oldN = m_tracker->intern(oldName);
    InternedString newN = m_tracker->intern(newName);
    hkArray<hkDataObjectImpl *> objs;
    m_tracker->getTrackedObjects(klass.getName(), 1, 0, objs);
    for (int i = 0; i < objs.getSize(); ++i)
    {
        static_cast<hkDataObjectDict *>(objs[i])->renameMember(oldN, newN);
    }
    hkArray<hkDataArrayImpl *> structArrays;
    m_tracker->getTrackedStructArrays(c, 1, structArrays);
    for (int i = 0; i < structArrays.getSize(); ++i)
    {
        static_cast<StructArrayImplementation *>(structArrays[i])->renameMember(oldN, newN);
    }
    c->renameMember(oldN, newN);
}

void hkDataWorldDict::removeClassMember(hkDataClass & klass, char const * name)
{
#line 2426
    HK_ASSERT(0x33441e02, m_tracker->findTrackedClass(klass.getName()));
    hkDataClassDict * c = static_cast<hkDataClassDict *>(klass.getImplementation());
#line 2428
    HK_ASSERT(0x5e2ce30f, c->getMemberIndexByName(name) != -1);
    InternedString internedName = m_tracker->intern(name);
    hkArray<hkDataObjectImpl *> objs;
    m_tracker->getTrackedObjects(klass.getName(), 1, 0, objs);
    for (int i = 0; i < objs.getSize(); ++i)
    {
        static_cast<hkDataObjectDict *>(objs[i])->removeMember(internedName);
    }
    hkArray<hkDataArrayImpl *> arrays;
    m_tracker->getTrackedStructArrays(c, 1, arrays);
    for (int i = 0; i < arrays.getSize(); ++i)
    {
        static_cast<StructArrayImplementation *>(arrays[i])->removeMember(internedName);
    }
    c->removeMember(internedName);
}

void hkDataWorldDict::castObject(hkDataObject & obj, hkDataClass const & castClass)
{
#line 2449
    HK_ASSERT(0x33441e03, m_tracker->findTrackedClass(obj.getClass().getName()));
#line 2450
    HK_ASSERT(0x33441e04, m_tracker->findTrackedClass(castClass.getName()));
    hkDataObjectDict * o = static_cast<hkDataObjectDict *>(obj.getImplementation());
    hkDataClassDict * c = static_cast<hkDataClassDict *>(const_cast<hkDataClassImpl *>(castClass.getImplementation()));
    m_tracker->retractCastedObject(o, c);
}

void hkDataWorldDict::findObjectsByExactClass(char const * className, hkArray<hkDataObjectImpl *> & objectsOut) const
{
    m_tracker->getTrackedObjects(className, 0, 1, objectsOut);
}

void hkDataWorldDict::findObjectsByBaseClass(char const * baseClassName, hkArray<hkDataObjectImpl *> & objectsOut) const
{
    m_tracker->getTrackedObjects(baseClassName, 1, 1, objectsOut);
}

hkDataObjectDict::hkDataObjectDict(hkDataClassDict const * klass)
    : m_class(klass)
{
}

hkDataObjectDict::~hkDataObjectDict()
{
    selfDestruct();
}

void hkDataObjectDict::selfDestruct()
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        clear(i);
    }
    m_members.clear();
}

void hkDataObjectDict::clear(int i)
{
    hkDataClassDict::MemberInfo const * minfo = m_class->getMemberInfoByName(m_members[i].m_name);
    if (minfo)
    {
        Union & val = m_members[i].m_value;
        val.clear(minfo->m_type);
    }
}

hkDataObject::Handle hkDataObjectDict::getHandle() const
{
    hkDataObject::Handle h;
    h.p0 = this;
    h.p1 = HK_NULL;
    return h;
}

hkDataClassImpl const * hkDataObjectDict::getClass() const
{
    return m_class;
}

int hkDataObjectDict::getMemberIterator() const
{
    return 0;
}

int hkDataObjectDict::isValid(int it) const
{
    return it < m_members.getSize();
}

int hkDataObjectDict::getNextMember(int it) const
{
    return it + 1;
}

char const * hkDataObjectDict::getMemberName(int it) const
{
    return m_members[it].m_name.getString();
}

hkDataObject::Value const hkDataObjectDict::getMemberValue(int it) const
{
    return hkDataObject::Value(const_cast<hkDataObjectDict *>(this), m_members[it].m_name.getString());
}

InternedString hkDataObjectDict::intern(char const * s) const
{
    return m_class->intern(s);
}

int hkDataObjectDict::_hasMember(InternedString name) const
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        if (m_members[i].m_name == name)
        {
            return 1;
        }
    }
    return 0;
}

int hkDataObjectDict::hasMember(char const * name) const
{
    return _hasMember(intern(name));
}

hkDataObject::Value hkDataObjectDict::accessByName(char const * name)
{
    InternedString internedName = intern(name);
#line 867
    HK_ASSERT(0x2c4f9fd1, m_class->getMemberInfoByName(internedName));
    return hkDataObject::Value(this, internedName.getString());
}

hkDataObjectDict::MemberAccess hkDataObjectDict::_readAccess(InternedString name, hkDataObject::Type type)
{
    hkDataClassDict::MemberInfo const * minfo = m_class->getMemberInfoByName(name);
    if (minfo)
    {
#line 771
        HK_ASSERT2(0x5310a16d, typesCompatible(minfo->m_type,type), "Type mismatch");
        int index = -1;
        for (int i = 0; i < m_members.getSize(); ++i)
        {
            if (m_members[i].m_name == name)
            {
                index = i;
            }
        }
        if (index == -1)
        {
            index = m_members.getSize();
            MemberData & md = m_members.expandOne();
            md.m_name = name;
            if (minfo->m_type & hkDataObject::TYPE_ARRAY)
            {
                hkDataObject::Type bt = static_cast<hkDataObject::Type>(minfo->m_type & ~hkDataObject::TYPE_ARRAY);
                hkDataClassDict const * klass = static_cast<hkDataClassDict const *>(m_class->m_world->findClass(minfo->m_typeName.getString()));
                md.m_value.m_array = hkDataArrayDict_create(bt, klass, 0);
                md.m_value.m_array->addReference();
            }
            else if (minfo->m_type & hkDataObject::TYPE_TUPLE)
            {
                hkDataObject::Type bt = static_cast<hkDataObject::Type>(minfo->m_type & ~hkDataObject::TYPE_TUPLE);
                hkDataClassDict const * klass = static_cast<hkDataClassDict const *>(m_class->m_world->findClass(minfo->m_typeName.getString()));
                md.m_value.m_array = hkDataArrayDict_create(bt, klass, 0);
                md.m_value.m_array->setSize(minfo->m_tupleCount);
                md.m_value.m_array->addReference();
            }
            else if (minfo->m_type == hkDataObject::TYPE_OBJECT)
            {
                md.m_value.m_object = HK_NULL;
            }
            else
            {
                md.m_value.m_int = 0;
            }
        }
        return MemberAccess(minfo, index);
    }
    else
    {
#line 816
        HK_ASSERT2(0x59d990e8, 0, "Member " << name.getString() << " not found in " << m_class->getName());
        return MemberAccess(HK_NULL, -1);
    }
}

hkDataObjectDict::MemberAccess hkDataObjectDict::_writeAccess(InternedString name, hkDataObject::Type type)
{
    hkDataClassDict::MemberInfo const * minfo = m_class->getMemberInfoByName(name);
    if (minfo)
    {
#line 825
        HK_ASSERT2(0x3a26aa87, typesCompatible(minfo->m_type,type), "Type mismatch");
        for (int i = 0; i < m_members.getSize(); ++i)
        {
            if (m_members[i].m_name == name)
            {
                m_members[i].m_value.clear(minfo->m_type);
                return MemberAccess(minfo, i);
            }
        }
        int idx = m_members.getSize();
        MemberData & md = m_members.expandOne();
        md.m_name = name;
        md.m_value.m_int = 0;
        return MemberAccess(minfo, idx);
    }
    else
    {
#line 843
        HK_ASSERT2(0x59d990e8, 0, "Member " << name.getString() << " not found in " << m_class->getName());
        return MemberAccess(HK_NULL, -1);
    }
}

hkDataArrayImpl * hkDataObjectDict::asArray(char const * nameIn)
{
#line 875
    HK_ASSERT(0x63bf5fba, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _readAccess(name, hkDataObject::TYPE_ARRAY);
    Union & u = m_members[mem.index].m_value;
    return u.m_array;
}

char const * hkDataObjectDict::asString(char const * nameIn)
{
#line 884
    HK_ASSERT(0x63bf5fb6, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _readAccess(name, hkDataObject::TYPE_CSTRING);
    Union & u = m_members[mem.index].m_value;
    return u.m_string;
}

__int64 hkDataObjectDict::asInt(char const * nameIn)
{
#line 893
    HK_ASSERT(0x63bf5fb5, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _readAccess(name, hkDataObject::TYPE_VOID);
    Union & u = m_members[mem.index].m_value;
    switch (mem.info->m_type)
    {
    case hkDataObject::TYPE_BYTE:
    case hkDataObject::TYPE_INT:
        return u.m_int;
    default:
#line 901
        HK_ASSERT(0x24e845e5, 0);
        return 0;
    }
}

hkDataObjectImpl * hkDataObjectDict::asObject(char const * nameIn)
{
#line 907
    HK_ASSERT(0x63bf5fb4, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _readAccess(name, hkDataObject::TYPE_OBJECT);
    return m_members[mem.index].m_value.m_object;
}

float const * hkDataObjectDict::asVec(char const * nameIn, int n)
{
#line 915
    HK_ASSERT(0x63bf5fb3, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _readAccess(name, typeFromNumReal(n));
    return m_members[mem.index].m_value.m_vec;
}

float hkDataObjectDict::asReal(char const * nameIn)
{
#line 923
    HK_ASSERT(0x63bf5fb2, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _readAccess(name, hkDataObject::TYPE_REAL);
    return m_members[mem.index].m_value.m_real;
}

void hkDataObjectDict::assign(char const * nameIn, hkDataObject::Value const & value)
{
#line 932
    HK_ASSERT(0x63bf5fb3, intern(value.m_name).getString() == value.m_name);
    hkDataObjectDict * other = static_cast<hkDataObjectDict *>(value.m_impl);
    MemberAccess srcAccess = other->_readAccess(value.m_name, hkDataObject::TYPE_VOID);
    Union val = other->m_members[srcAccess.index].m_value;
    if (srcAccess.info->m_type & (hkDataObject::TYPE_OBJECT | hkDataObject::TYPE_ARRAY))
    {
        if (val.m_object)
        {
            val.m_object->addReference();
        }
    }
    MemberAccess dst = _writeAccess(nameIn, srcAccess.info->m_type);
    m_members[dst.index].m_value = other->m_members[srcAccess.index].m_value;
}

void hkDataObjectDict::assign(char const * nameIn, hkDataObjectImpl * value)
{
#line 947
    HK_ASSERT(0x63bf5fb1, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    if (value)
    {
        value->addReference();
    }
    MemberAccess mem = _writeAccess(name, hkDataObject::TYPE_OBJECT);
    m_members[mem.index].m_value.m_object = value;
}

void hkDataObjectDict::assign(char const * nameIn, hkDataArrayImpl * value)
{
#line 959
    HK_ASSERT(0x7cbaa60b, value);
#line 960
    HK_ASSERT(0x63bf5fb0, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    value->addReference();
    MemberAccess mem = _writeAccess(name, static_cast<hkDataObject::Type>(value->getType() | hkDataObject::TYPE_ARRAY));
    m_members[mem.index].m_value.m_array = value;
}

void hkDataObjectDict::assign(char const * nameIn, char const * value)
{
#line 969
    HK_ASSERT(0x63bf5fbf, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _writeAccess(name, hkDataObject::TYPE_CSTRING);
    m_members[mem.index].m_value.m_string = value ? hkString::strDup(value) : HK_NULL;
}

void hkDataObjectDict::assign(char const * nameIn, float value)
{
#line 977
    HK_ASSERT(0x63bf5fbc, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _writeAccess(name, hkDataObject::TYPE_REAL);
    m_members[mem.index].m_value.m_real = value;
}

void hkDataObjectDict::assign(char const * nameIn, hkHalf value)
{
#line 985
    HK_ASSERT(0x63bf5fbd, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _writeAccess(name, hkDataObject::TYPE_REAL);
    m_members[mem.index].m_value.m_real = value;
}

void hkDataObjectDict::assign(char const * nameIn, float const * value, int n)
{
#line 993
    HK_ASSERT(0x63bf5fbe, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _writeAccess(name, typeFromNumReal(n));
    float * dst = hkAllocateChunk<float>(n, 6);
    hkString::memCpy(dst, value, n * sizeof(float));
    m_members[mem.index].m_value.m_vec = dst;
}

void hkDataObjectDict::assign(char const * nameIn, __int64 value)
{
#line 1003
    HK_ASSERT(0x63bf5fbb, intern(nameIn).getString() == nameIn);
    InternedString name(nameIn);
    MemberAccess mem = _writeAccess(name, hkDataObject::TYPE_VOID);
#line 1006
    HK_ASSERT(0x75389b1a, mem.info && mem.index != -1);
    MemberData & md = m_members[mem.index];
    switch (mem.info->m_type)
    {
    case hkDataObject::TYPE_BYTE:
    case hkDataObject::TYPE_INT:
        md.m_value.m_int = value;
        break;
    case hkDataObject::TYPE_REAL:
        md.m_value.m_real = static_cast<float>(value);
        break;
    default:
#line 1018
        HK_ASSERT2(0x23b750e2, 0, "Mismatched types");
        break;
    }
}

void hkDataObjectDict::renameMember(InternedString oldName, InternedString newName)
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        if (m_members[i].m_name == oldName)
        {
            m_members[i].m_name = newName;
            break;
        }
    }
}

void hkDataObjectDict::removeMember(InternedString name)
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        if (m_members[i].m_name == name)
        {
            clear(i);
            m_members.removeAt(i);
            break;
        }
    }
}

ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataArrayImpl * arr, int tc)
    : m_impl(arr), m_tupleCount(tc)
{
    m_impl->addReference();
    m_view.addReference();
    m_view.m_owner = this;
#line 1140
    HK_ASSERT(0x50fb134b, (arr->getType() & hkDataObject::TYPE_TUPLE) == 0);
#line 1141
    HK_ASSERT(0x50fb134c, tc > 0);
}

ArrayOfTuplesImplementation::~ArrayOfTuplesImplementation()
{
    m_impl->removeReference();
}

hkDataObject::Type ArrayOfTuplesImplementation::getType() const
{
    return static_cast<hkDataObject::Type>(m_impl->getType() | hkDataObject::TYPE_TUPLE);
}

hkDataClassImpl const * ArrayOfTuplesImplementation::getClass() const
{
    return m_impl->getClass();
}

void ArrayOfTuplesImplementation::clear()
{
    m_impl->clear();
}

void ArrayOfTuplesImplementation::reserve(int n)
{
    m_impl->reserve(n * m_tupleCount);
}

void ArrayOfTuplesImplementation::setSize(int n)
{
    m_impl->setSize(n * m_tupleCount);
}

int ArrayOfTuplesImplementation::getSize() const
{
    return m_impl->getSize() / m_tupleCount;
}

hkDataArrayImpl * ArrayOfTuplesImplementation::asArray(int index) const
{
    ArrayOfTuplesImplementation & self = *const_cast<ArrayOfTuplesImplementation *>(this);
#line 1176
    HK_ASSERT(0x2e1c8325, self.m_view.getReferenceCount() == 1);
    self.m_view.init(index * self.m_tupleCount);
    return &self.m_view;
}

void ArrayOfTuplesImplementation::setArray(int index, hkDataArrayImpl * arr)
{
    ArrayOfTuplesImplementation & self = *this;
#line 1184
    HK_ASSERT(0x2e1c8326, self.m_view.getReferenceCount() == 1);
    self.m_view.init(index * self.m_tupleCount);
    switch (arr->getType())
    {
    case hkDataObject::TYPE_BYTE:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setInt(i, arr->asInt(i));
        break;
    case hkDataObject::TYPE_INT:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setInt64(i, arr->asInt64(i));
        break;
    case hkDataObject::TYPE_REAL:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setReal(i, arr->asReal(i));
        break;
    case hkDataObject::TYPE_VEC_4:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setVec(i, arr->asVec(i));
        break;
    case hkDataObject::TYPE_VEC_8:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setVec(i, arr->asVec(i));
        break;
    case hkDataObject::TYPE_VEC_12:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setVec(i, arr->asVec(i));
        break;
    case hkDataObject::TYPE_VEC_16:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setVec(i, arr->asVec(i));
        break;
    case hkDataObject::TYPE_OBJECT:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setObject(i, arr->asObject(i));
        break;
    case hkDataObject::TYPE_STRUCT:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setObject(i, arr->asObject(i));
        break;
    case hkDataObject::TYPE_CSTRING:
        for (int i = 0; i < self.m_tupleCount; ++i) self.m_view.setString(i, arr->asString(i));
        break;
    default:
#line 1209
        HK_ASSERT(0x100e179a, 0);
        break;
    }
}

ArrayOfTuplesImplementation::View::View()
{
}

hkDataObject::Type ArrayOfTuplesImplementation::View::getType() const
{
    return static_cast<hkDataObject::Type>(m_owner->getType() ^ hkDataObject::TYPE_TUPLE);
}

hkDataClassImpl const * ArrayOfTuplesImplementation::View::getClass() const
{
    return m_owner->getClass();
}

void ArrayOfTuplesImplementation::View::clear()
{
    m_owner->m_impl->clear();
}

void ArrayOfTuplesImplementation::View::reserve(int n)
{
#line 1093
    HK_ASSERT(0x692ae952, n < m_owner->m_tupleCount);
}

void ArrayOfTuplesImplementation::View::setSize(int n)
{
#line 1097
    HK_ASSERT(0x29fd8d43, n == m_owner->m_tupleCount);
}

int ArrayOfTuplesImplementation::View::getSize() const
{
    return m_owner->m_tupleCount;
}

void ArrayOfTuplesImplementation::View::setAll(unsigned char const * values, int n)
{
#line 1105
    HK_ASSERT(0x6f81aeef, m_owner->m_impl->getSize() >= (m_baseIndex + n));
    for (int i = 0; i < n; ++i)
    {
        m_owner->m_impl->setInt(m_baseIndex + i, values[i]);
    }
}

void ArrayOfTuplesImplementation::View::setAll(float const * values, int n)
{
#line 1113
    HK_ASSERT(0x6f81aeef, m_owner->m_impl->getSize() >= (m_baseIndex + n));
    for (int i = 0; i < n; ++i)
    {
        m_owner->m_impl->setReal(m_baseIndex + i, values[i]);
    }
}

float const * ArrayOfTuplesImplementation::View::asVec(int i) const { return m_owner->m_impl->asVec(m_baseIndex + i); }
void ArrayOfTuplesImplementation::View::setVec(int i, float const * v) { m_owner->m_impl->setVec(m_baseIndex + i, v); }
char const * ArrayOfTuplesImplementation::View::asString(int i) const { return m_owner->m_impl->asString(m_baseIndex + i); }
void ArrayOfTuplesImplementation::View::setString(int i, char const * v) { m_owner->m_impl->setString(m_baseIndex + i, v); }
float ArrayOfTuplesImplementation::View::asReal(int i) const { return m_owner->m_impl->asReal(m_baseIndex + i); }
void ArrayOfTuplesImplementation::View::setReal(int i, float v) { m_owner->m_impl->setReal(m_baseIndex + i, v); }
int ArrayOfTuplesImplementation::View::asInt(int i) const { return m_owner->m_impl->asInt(m_baseIndex + i); }
void ArrayOfTuplesImplementation::View::setInt(int i, int v) { m_owner->m_impl->setInt(m_baseIndex + i, v); }
__int64 ArrayOfTuplesImplementation::View::asInt64(int i) const { return m_owner->m_impl->asInt64(m_baseIndex + i); }
void ArrayOfTuplesImplementation::View::setInt64(int i, __int64 v) { m_owner->m_impl->setInt64(m_baseIndex + i, v); }
hkDataObjectImpl * ArrayOfTuplesImplementation::View::asObject(int i) const { return m_owner->m_impl->asObject(m_baseIndex + i); }
void ArrayOfTuplesImplementation::View::setObject(int i, hkDataObjectImpl * v) { m_owner->m_impl->setObject(m_baseIndex + i, v); }
hkDataArrayImpl * ArrayOfTuplesImplementation::View::asArray(int i) const { return m_owner->m_impl->asArray(m_baseIndex + i); }
void ArrayOfTuplesImplementation::View::setArray(int i, hkDataArrayImpl * v) { m_owner->m_impl->setArray(m_baseIndex + i, v); }

VecArrayImplementation::VecArrayImplementation(int nreals)
    : m_nreals(nreals)
{
}

float const * VecArrayImplementation::asVec(int index) const
{
    return &m_reals[index * m_nreals];
}

void VecArrayImplementation::setVec(int index, float const * value)
{
    for (int i = 0; i < m_nreals; ++i)
    {
        m_reals[i + index * m_nreals] = value[i];
    }
}

hkDataObject::Type VecArrayImplementation::getType() const
{
    switch (m_nreals)
    {
    case 4: return hkDataObject::TYPE_VEC_4;
    case 12: return hkDataObject::TYPE_VEC_12;
    case 16: return hkDataObject::TYPE_VEC_16;
    default:
#line 1279
        HK_ASSERT(0x6c403d78, 0);
        return hkDataObject::TYPE_VOID;
    }
}

hkDataClassImpl const * VecArrayImplementation::getClass() const { return HK_NULL; }
void VecArrayImplementation::clear() { m_reals.clear(); }
void VecArrayImplementation::reserve(int n) { m_reals.reserve(n * m_nreals); }
void VecArrayImplementation::setSize(int n) { float z = 0.0f; m_reals.setSize(n * m_nreals, z); }
int VecArrayImplementation::getSize() const { return m_reals.getSize() / m_nreals; }

PointerArrayImplementation::PointerArrayImplementation(hkDataClassImpl const * klass)
    : m_class(klass)
{
}

PointerArrayImplementation::~PointerArrayImplementation()
{
    for (int i = 0; i < m_items.getSize(); ++i)
    {
        if (m_items[i]) m_items[i]->removeReference();
    }
}

hkDataClassImpl const * PointerArrayImplementation::getClass() const { return m_class; }
hkDataObjectImpl * PointerArrayImplementation::asObject(int index) const { return m_items[index]; }

void PointerArrayImplementation::setObject(int index, hkDataObjectImpl * value)
{
    if (value) value->addReference();
    if (m_items[index]) m_items[index]->removeReference();
    m_items[index] = value;
}

StructArrayImplementation::StructArrayImplementation(hkDataClassDict const * klass)
    : m_class(klass), m_size(0)
{
    for (int i = 0; i < m_class->getNumMembers(); ++i)
    {
        _addMember(m_class->getMemberInfoByIndex(i));
    }
    m_class->getWorld()->m_tracker->trackStructArray(this);
}

StructArrayImplementation::~StructArrayImplementation()
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        m_members[i].m_impl->removeReference();
    }
    m_class->getWorld()->m_tracker->untrackStructArray(this);
}

int StructArrayImplementation::_addMember(hkDataClassDict::MemberInfo const & minfo)
{
    if (minfo.m_type == hkDataObject::TYPE_VOID)
    {
        return -1;
    }
    MemberData & md = m_members.expandOne();
    md.m_name = minfo.m_name;
    hkDataClassDict * dc = m_class->getWorld()->m_tracker->findTrackedClass(minfo.m_typeName.getString());
    if (minfo.m_typeName.getString())
    {
#line 1396
        HK_ASSERT(0x12e9cea0, dc);
    }
    md.m_impl = hkDataArrayDict_create(minfo.m_type, dc, minfo.m_tupleCount);
    md.m_impl->addReference();
    return m_members.getSize() - 1;
}

InternedString StructArrayImplementation::intern(char const * s) const
{
    return m_class->intern(s);
}

int StructArrayImplementation::_find(char const * nameIn) const
{
    return _find(intern(nameIn));
}

int StructArrayImplementation::_find(InternedString nameIn) const
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        if (m_members[i].m_name == nameIn)
        {
            return i;
        }
    }
    return -1;
}

int StructArrayImplementation::_findOrAdd(char const * nameIn)
{
    return _findOrAdd(intern(nameIn));
}

int StructArrayImplementation::_findOrAdd(InternedString nameIn)
{
    int idx = _find(nameIn);
    if (idx != -1) return idx;
    return addMember(nameIn);
}

int StructArrayImplementation::addMember(InternedString nameIn)
{
#line 1405
    HK_ASSERT(0x44665f3e, _find( nameIn ) == -1);
    int i = m_class->getMemberIndexByName(nameIn.getString());
#line 1407
    HK_ASSERT2(0x2dbf1122, i != -1, "Class " << m_class->getName() << " does not have a member " << nameIn.getString());
    int idx = _addMember(m_class->getMemberInfoByIndex(i));
    if (idx != -1)
    {
        MemberData & md = m_members[idx];
        md.m_impl->setSize(getSize());
    }
    return idx;
}

void StructArrayImplementation::renameMember(InternedString oldName, InternedString newName)
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        MemberData & md = m_members[i];
        if (md.m_name == oldName)
        {
            md.m_name = newName;
            break;
        }
    }
}

void StructArrayImplementation::removeMember(InternedString name)
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        MemberData & md = m_members[i];
        if (md.m_name == name)
        {
            md.m_impl->removeReference();
            m_members.removeAtAndCopy(i);
            break;
        }
    }
}

hkDataClassImpl const * StructArrayImplementation::getClass() const { return m_class; }

hkDataObjectImpl * StructArrayImplementation::asObject(int index) const
{
    return new Object(const_cast<StructArrayImplementation *>(this), index);
}

void StructArrayImplementation::setObject(int index, hkDataObjectImpl * val)
{
#line 1644
    HK_ASSERT(0x36054842, 0 <= index && index < m_size);
#line 1645
    HK_ASSERT(0x34053172, val->getClass() == m_class);
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        MemberData & md = m_members[i];
        md.m_impl->set(index, val->accessByName(md.m_name.getString()));
    }
}

hkDataObject::Type StructArrayImplementation::getType() const { return hkDataObject::TYPE_STRUCT; }

void StructArrayImplementation::clear()
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        m_members[i].m_impl->clear();
    }
    m_size = 0;
}

void StructArrayImplementation::reserve(int n)
{
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        m_members[i].m_impl->reserve(n);
    }
}

void StructArrayImplementation::setSize(int n)
{
    m_size = n;
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        m_members[i].m_impl->setSize(n);
    }
}

int StructArrayImplementation::getSize() const
{
    int size = 0;
    for (int i = 0; i < m_members.getSize(); ++i)
    {
        int s = m_members[i].m_impl->getSize();
        if (s != 0)
        {
#line 1689
            HK_ASSERT(0x1a062752, size == 0 || size == s);
            size = s;
        }
    }
#line 1693
    HK_ASSERT(0x3f49089b, size == m_size);
    return m_size;
}

hkDataArrayImpl * StructArrayImplementation::swizzleObjectMember(char const * name) const
{
    int idx = _find(name);
    return m_members[idx].m_impl;
}

StructArrayImplementation::Object::Object(StructArrayImplementation * array, int index)
    : m_array(array), m_index(index)
{
}

hkDataObject::Handle StructArrayImplementation::Object::getHandle() const
{
    hkDataObject::Handle h = { this, HK_NULL };
    return h;
}
hkDataClassImpl const * StructArrayImplementation::Object::getClass() const { return m_array->getClass(); }
hkDataObject::Value StructArrayImplementation::Object::accessByName(char const * name) { return hkDataObject::Value(this, name); }
int StructArrayImplementation::Object::hasMember(char const * name) const
{
    InternedString n = intern(name);
    for (int i = 0; i < m_array->m_members.getSize(); ++i)
    {
        if (n == m_array->m_members[i].m_name) return 1;
    }
    return 0;
}
int StructArrayImplementation::Object::getMemberIterator() const { return 0; }
int StructArrayImplementation::Object::isValid(int it) const { return it < m_array->m_members.getSize(); }
int StructArrayImplementation::Object::getNextMember(int it) const { return it + 1; }
char const * StructArrayImplementation::Object::getMemberName(int it) const { return m_array->m_members[it].m_name.getString(); }
hkDataObject::Value const StructArrayImplementation::Object::getMemberValue(int it) const
{
    return hkDataObject::Value(const_cast<Object *>(this), m_array->m_members[it].m_name.getString());
}
InternedString StructArrayImplementation::Object::intern(char const * name) const { return m_array->intern(name); }
void StructArrayImplementation::Object::selfDestruct() {}
float const * StructArrayImplementation::Object::asVec(char const * name, int)
{
    int i = m_array->_find(name);
    return m_array->m_members[i].m_impl->asVec(m_index);
}
char const * StructArrayImplementation::Object::asString(char const * name)
{
    int i = m_array->_find(name);
    return m_array->m_members[i].m_impl->asString(m_index);
}
hkDataArrayImpl * StructArrayImplementation::Object::asArray(char const * name)
{
    int i = m_array->_find(name);
    return m_array->m_members[i].m_impl->asArray(m_index);
}
__int64 StructArrayImplementation::Object::asInt(char const * name)
{
    int i = m_array->_find(name);
    return m_array->m_members[i].m_impl->asInt(m_index);
}
float StructArrayImplementation::Object::asReal(char const * name)
{
    int i = m_array->_find(name);
    return m_array->m_members[i].m_impl->asReal(m_index);
}
hkHalf StructArrayImplementation::Object::asHalf(char const * name)
{
    int i = m_array->_find(name);
    return m_array->m_members[i].m_impl->asHalf(m_index);
}
hkDataObjectImpl * StructArrayImplementation::Object::asObject(char const * name)
{
    int i = m_array->_find(name);
    return m_array->m_members[i].m_impl->asObject(m_index);
}

void StructArrayImplementation::Object::assign(char const * name, hkDataObject::Value const & val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1552
    HK_ASSERT(0x50319efd, memIdx != -1);
    m_array->m_members[memIdx].m_impl->set(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, hkDataObjectImpl * val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1558
    HK_ASSERT(0x50319efd, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setObject(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, hkDataArrayImpl * val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1564
    HK_ASSERT(0x6e34ce53, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setArray(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, char const * val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1570
    HK_ASSERT(0x28b4ef8a, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setString(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, float val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1576
    HK_ASSERT(0x3f7b277f, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setReal(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, hkHalf val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1582
    HK_ASSERT(0x3f7b2770, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setHalf(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, float const * val, int)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1588
    HK_ASSERT(0x4b5d69ce, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setVec(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, signed char val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1594
    HK_ASSERT(0x464f1414, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setInt(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, short val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1600
    HK_ASSERT(0x5e0b6cdc, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setInt(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, int val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1606
    HK_ASSERT(0x64b21f5b, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setInt(m_index, val);
}
void StructArrayImplementation::Object::assign(char const * name, __int64 val)
{
    int memIdx = m_array->_findOrAdd(name);
#line 1612
    HK_ASSERT(0x3751e6fa, memIdx != -1);
    m_array->m_members[memIdx].m_impl->setInt64(m_index, val);
}

ByteArrayImplementation::ByteArrayImplementation() {}
int ByteArrayImplementation::asInt(int index) const { return m_items[index]; }
void ByteArrayImplementation::setInt(int index, int value) { m_items[index] = static_cast<unsigned char>(value); }
void ByteArrayImplementation::setAll(unsigned char const * values, int count)
{
    m_items.setSize(count);
    hkString::memCpy(m_items.begin(), values, count);
}

IntArrayImplementation::IntArrayImplementation() {}
int IntArrayImplementation::asInt(int index) const { return static_cast<int>(m_items[index]); }
void IntArrayImplementation::setInt(int index, int value) { m_items[index] = value; }
__int64 IntArrayImplementation::asInt64(int index) const { return m_items[index]; }
void IntArrayImplementation::setInt64(int index, __int64 value) { m_items[index] = value; }
void IntArrayImplementation::setAll(hkBool const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<int>(values[i].operator bool()); }
void IntArrayImplementation::setAll(char const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<int>(values[i]); }
void IntArrayImplementation::setAll(signed char const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<int>(values[i]); }
void IntArrayImplementation::setAll(unsigned char const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<unsigned int>(values[i]); }
void IntArrayImplementation::setAll(short const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<int>(values[i]); }
void IntArrayImplementation::setAll(unsigned short const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<unsigned int>(values[i]); }
void IntArrayImplementation::setAll(int const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<int>(values[i]); }
void IntArrayImplementation::setAll(unsigned int const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<int>(values[i]); }
void IntArrayImplementation::setAll(__int64 const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<int>(values[i]); }
void IntArrayImplementation::setAll(unsigned __int64 const * values, int count) { m_items.setSize(count); for (int i = 0; i < count; ++i) m_items[i] = static_cast<int>(values[i]); }
void IntArrayImplementation::setAll(float const *, int)
{
#line 1241
    HK_ASSERT(0x65aa7328, false);
}

RealArrayImplementation::RealArrayImplementation() {}
float RealArrayImplementation::asReal(int index) const { return m_items[index]; }
void RealArrayImplementation::setReal(int index, float value) { m_items[index] = value; }
void RealArrayImplementation::setAll(float const * values, int count)
{
    m_items.setSize(count);
    hkString::memCpy(m_items.begin(), values, count * sizeof(float));
}

CstringArrayImplementation::CstringArrayImplementation() {}
CstringArrayImplementation::~CstringArrayImplementation()
{
    for (int i = 0; i < m_items.getSize(); ++i)
    {
        hkString::strFree(m_items[i]);
    }
}
char const * CstringArrayImplementation::asString(int index) const { return m_items[index]; }
void CstringArrayImplementation::setString(int index, char const * value)
{
    hkString::strFree(m_items[index]);
    m_items[index] = value ? hkString::strDup(value) : HK_NULL;
}

hkDataClassDict::hkDataClassDict(hkDataWorldDict * world, char const * name, int version)
    : m_world(world), m_name(internClassNameHandle(name)), m_version(version), m_parent(HK_NULL)
{
}

hkDataClassDict::~hkDataClassDict()
{
    selfDestruct();
}

void hkDataClassDict::selfDestruct()
{
    m_memberInfo.clear();
    for (int i = 0; i < m_enums.getSize(); ++i)
    {
        delete m_enums[i];
    }
    m_enums.clear();
    m_name.clear();
}

InternedString hkDataClassDict::intern(char const * s) const
{
    return m_world->m_tracker->intern(s);
}

InternedStringHandle hkDataClassDict::internClassNameHandle(char const * s) const
{
#line 350
    HK_ASSERT(0x234143a8, m_world);
    return m_world->m_tracker->internClassNameHandle(s);
}

hkDataWorldDict * hkDataClassDict::getWorld() const { return m_world; }
char const * hkDataClassDict::getName() const { return m_name.getString(); }
int hkDataClassDict::getVersion() const { return m_version; }
hkDataClassImpl * hkDataClassDict::getParent() const { return m_parent; }

hkBool hkDataClassDict::isSuperClass(hkDataClassImpl const * other) const
{
    hkDataClassImpl const * c = other;
    while (c)
    {
        InternedString name = intern(c->getName());
        if (name.getString() == m_name.getString())
        {
            return true;
        }
        c = c->getParent();
    }
    return false;
}

int hkDataClassDict::getNumDeclaredMembers() const { return m_memberInfo.getSize(); }

int hkDataClassDict::getDeclaredMemberIndexByName(char const * name) const
{
    InternedString n = intern(name);
    for (int i = 0; i < m_memberInfo.getSize(); ++i)
    {
        if (m_memberInfo[i].m_name == n)
        {
            return i;
        }
    }
    return -1;
}

void hkDataClassDict::getDeclaredMemberInfo(int memberIndex, hkDataClass::MemberInfo & out) const
{
    MemberInfo const & mi = m_memberInfo[memberIndex];
    out.m_name = mi.m_name.getString();
    out.m_owner = this;
    out.m_class = m_world->m_tracker->findTrackedClass(mi.m_typeName.getString());
    out.m_type = mi.m_type;
    out.m_tupleCount = mi.m_tupleCount;
}

int hkDataClassDict::getNumMembers() const
{
    hkDataClassDict const * cur = m_parent;
    int num = m_memberInfo.getSize();
    while (cur)
    {
        num += cur->m_memberInfo.getSize();
        cur = cur->m_parent;
    }
    return num;
}

int hkDataClassDict::getMemberIndexByName(char const * name) const
{
    InternedString n = intern(name);
    hkDataClassDict const * c = this;
    while (c)
    {
        for (int i = 0; i < c->m_memberInfo.getSize(); ++i)
        {
            if (c->m_memberInfo[i].m_name == n)
            {
                return c->getNumMembers() - c->getNumDeclaredMembers() + i;
            }
        }
        c = c->m_parent;
    }
    return -1;
}

void hkDataClassDict::getMemberInfo(int memberIndex, hkDataClass::MemberInfo & out) const
{
    int offset;
    int numMembers = getNumMembers();
#line 515
    HK_ASSERT(0x275d8b19, memberIndex >= 0 && memberIndex < numMembers);
    hkDataClassDict const * c = this;
    offset = memberIndex - numMembers;
    while (c)
    {
        offset += c->m_memberInfo.getSize();
        if (offset >= 0)
        {
            MemberInfo const & mi = c->m_memberInfo[offset];
            out.m_name = mi.m_name.getString();
            out.m_owner = this;
            out.m_type = mi.m_type;
            out.m_class = m_world->m_tracker->findTrackedClass(mi.m_typeName.getString());
            out.m_tupleCount = mi.m_tupleCount;
            return;
        }
        c = c->m_parent;
    }
#line 533
    HK_ASSERT2(0x1036239f, 0, "notreached");
}

hkDataClassDict::MemberInfo const * hkDataClassDict::getMemberInfoByName(InternedString name) const
{
    hkDataClassDict const * c = this;
    while (c)
    {
        for (int i = 0; i < c->m_memberInfo.getSize(); ++i)
        {
            if (c->m_memberInfo[i].m_name == name)
            {
                return c->m_memberInfo.begin() + i;
            }
        }
        c = c->m_parent;
    }
    return HK_NULL;
}

hkDataClassDict::MemberInfo const & hkDataClassDict::getMemberInfoByIndex(int memberIndex) const
{
    int numMembers = getNumMembers();
#line 600
    HK_ASSERT(0x275d8b19, memberIndex >= 0 && memberIndex < numMembers);
    int subIdx = memberIndex - numMembers;
    hkDataClassDict const * c = this;
    while (c)
    {
        subIdx += c->m_memberInfo.getSize();
        if (subIdx >= 0)
        {
            return c->m_memberInfo[subIdx];
        }
        c = c->m_parent;
    }
#line 612
    HK_ASSERT2(0x1036239f, 0, "notreached");
    return m_memberInfo[-1];
}

void hkDataClassDict::addMember(InternedString name, hkDataObject::Type type, InternedStringHandle const & typeName, int tupleCount)
{
    MemberInfo m;
    m.m_name = name;
    m.m_type = type;
    m.m_value.m_int = 0;
    m.m_typeName = typeName;
    m.m_tupleCount = tupleCount;
#line 562
    HK_ASSERT2(0x2d59ca84, _findDeclaredMemberByName(m.m_name, m_memberInfo) == -1, "already have member");
    m_memberInfo.pushBack(m);
}

hkResult hkDataClassDict::removeMember(InternedString name)
{
    int memIndex = _findDeclaredMemberByName(name, m_memberInfo);
#line 569
    HK_ASSERT2(0x2d59ca84, memIndex != -1, "dont have member to remove");
    m_memberInfo.removeAtAndCopy(memIndex);
    return getMemberInfoByName(name) ? HK_FAILURE : HK_SUCCESS;
}

void hkDataClassDict::renameMember(InternedString oldName, InternedString newName)
{
    int idx = _findDeclaredMemberByName(oldName, m_memberInfo);
#line 593
    HK_ASSERT(0x57417ae0, idx >= 0);
    m_memberInfo[idx].m_name = newName;
}

int hkDataClassDict::_findDeclaredMemberByName(InternedString name, hkArray<MemberInfo> & members)
{
    for (int i = members.getSize() - 1; i >= 0; --i)
    {
        if (members[i].m_name == name)
        {
            return i;
        }
    }
    return -1;
}

void hkDataClassDict::setParent(hkDataClassDict * parent)
{
    m_parent = parent;
}

void hkDataClassDict::setVersion(int version)
{
    m_version = version;
}

hkDataClassDict * hkDataWorldDict::ObjectTracker::findTrackedClass(char const * name) const
{
    return name ? m_classes.getWithDefault(name, HK_NULL) : HK_NULL;
}

void hkDataWorldDict::ObjectTracker::findTrackedClasses(hkArray<hkDataClassImpl *> & classesOut) const
{
    for (hkStringMap<hkDataClassDict *>::Iterator it = m_classes.getIterator(); m_classes.isValid(it); it = m_classes.getNext(it))
    {
        hkDataClassDict * c = m_classes.getValue(it);
        classesOut.pushBack(c);
    }
}

void hkDataWorldDict::ObjectTracker::trackObject(hkDataObjectDict * obj)
{
    hkDataClassDict * c = const_cast<hkDataClassDict *>(static_cast<hkDataClassDict const *>(obj->getClass()));
#line 1810
    HK_ASSERT(0x378deb57, findTrackedClass(obj->getClass()->getName()));
    m_objectsFromClass.insert(c, obj);
    if (!m_topLevelObject)
    {
        m_topLevelObject = obj;
    }
}

void hkDataWorldDict::ObjectTracker::trackStructArray(hkDataArrayImpl * arr)
{
    int i;
    hkDataClassDict * klass = const_cast<hkDataClassDict *>(static_cast<hkDataClassDict const *>(arr->getClass()));
    for (i = m_arraysFromClass.getFirstIndex(klass); i != -1; i = m_arraysFromClass.getNextIndex(i))
    {
        if (arr == m_arraysFromClass.getValue(i))
        {
#line 1827
            HK_ASSERT(0x154a4eef, false);
        }
    }
    m_arraysFromClass.insert(klass, arr);
}

void hkDataWorldDict::ObjectTracker::untrackStructArray(hkDataArrayImpl * arr)
{
    hkDataClassDict * klass = const_cast<hkDataClassDict *>(static_cast<hkDataClassDict const *>(arr->getClass()));
    int i = m_arraysFromClass.getFirstIndex(klass);
    for (; i != -1; i = m_arraysFromClass.getNextIndex(i))
    {
        if (arr == m_arraysFromClass.getValue(i))
        {
            m_arraysFromClass.removeByIndex(klass, i);
            break;
        }
    }
#line 1847
    HK_ASSERT(0x37d5d256, i != -1);
}

void hkDataWorldDict::ObjectTracker::trackClass(hkDataClassDict * klass)
{
    hkDataClassDict * parent = static_cast<hkDataClassDict *>(klass->getParent());
#line 1868
    HK_ASSERT(0x68c0f9b2, !parent || m_classes.hasKey(parent->getName()));
    if (m_classes.hasKey(klass->getName()) == false)
    {
        m_classes.insert(klass->getName(), klass);
        if (parent)
        {
            for (int i = m_derivedFromParent.getFirstIndex(parent); i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
#line 1877
                HK_ASSERT(0x6cdc47ea, m_derivedFromParent.getValue(i) != klass);
            }
            m_derivedFromParent.insert(parent, klass);
        }
    }
    else
    {
#line 1885
        HK_ASSERT(0x2bb058f7, findTrackedClass(klass->getName())->getVersion() == klass->getVersion());
    }
}

void hkDataWorldDict::ObjectTracker::removeClassContent(hkDataClassDict * klass)
{
    char const * name = klass->getName();
    hkDataClassDict * c = findTrackedClass(name);
#line 1948
    HK_ASSERT(0x35167233, c && c == klass);
    for (int i = m_derivedFromParent.getFirstIndex(klass); i != -1; i = m_derivedFromParent.getNextIndex(i))
    {
        hkDataClassDict * derived = m_derivedFromParent.getValue(i);
#line 1954
        HK_ASSERT(0x24585fd2, m_classes.hasKey(derived->getName()));
        removeClassContent(derived);
    }
    int oi = m_objectsFromClass.getFirstIndex(c);
    if (oi != -1)
    {
        hkLocalArray<hkDataObjectDict *> objects(512);
        for (; oi != -1; oi = m_objectsFromClass.getNextIndex(oi))
        {
            hkDataObjectDict * obj = m_objectsFromClass.getValue(oi);
#line 1966
            HK_ASSERT(0x150c822b, obj);
            objects.pushBack(obj);
        }
        for (int i = 0; i < objects.getSize(); ++i)
        {
            if (m_topLevelObject == objects[i])
            {
                m_topLevelObject = HK_NULL;
            }
            if (objects[i]->getExternalReferenceCount() > 0)
            {
#line 1978
                HK_WARN(0x760d3794, "The object of class " << objects[i]->getClass()->getName() << " is about to be removed and all references to it will be invalid.\nHowever, the object is referenced (" << objects[i]->getExternalReferenceCount() << ") from outside the world and it will lead to unexpected behavior or crash.");
            }
            objects[i]->selfDestruct();
        }
        for (int i = 0; i < objects.getSize(); ++i)
        {
            objects[i]->removeReference();
        }
        m_objectsFromClass.removeKey(c);
    }
#line 1988
    HK_ASSERT(0x76dce7de, m_arraysFromClass.getFirstIndex(c) == -1);
}

void hkDataWorldDict::ObjectTracker::untrackClass(hkDataClassDict * klass)
{
    InternedStringRefCounted * internedName;
    char const * name = klass->getName();
    hkDataClassDict * c = findTrackedClass(name);
#line 1995
    HK_ASSERT(0x35167233, c && c == klass);
    removeClassContent(klass);
    if (hkDataClassDict * parent = static_cast<hkDataClassDict *>(c->getParent()))
    {
        m_derivedFromParent.removeByValue(parent, klass);
    }
    klass->selfDestruct();
    {
        hkLocalArray<hkDataClassDict *> derivedClasses(64);
        int i = m_derivedFromParent.getFirstIndex(klass);
        bool hasDerived = (i != -1);
        if (hasDerived)
        {
            for (; i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
                hkDataClassDict * derived = m_derivedFromParent.getValue(i);
#line 2017
                HK_ASSERT(0x24585fd2, m_classes.hasKey(derived->getName()));
                derivedClasses.pushBack(derived);
            }
        }
        for (i = 0; i < derivedClasses.getSize(); ++i)
        {
            untrackClass(derivedClasses[i]);
            derivedClasses[i]->removeReference();
        }
        if (hasDerived)
        {
#line 2028
            HK_ASSERT(0x22d91b6a, m_derivedFromParent.getFirstIndex(klass) == -1);
            m_derivedFromParent.removeKey(klass);
        }
    }
    internedName = m_internedClassNames.getWithDefault(name, HK_NULL);
#line 2034
    HK_ASSERT(0x588044c1, internedName);
#line 2036
    HK_ASSERT2(0x506a9c53, internedName->getReferenceCount() == 1, "The class name '" << name << "' has " << (internedName->getReferenceCount() - 1) << " external reference(s).");
    m_internedClassNames.remove(name);
    internedName->removeReference();
    m_classes.remove(name);
}

void hkDataWorldDict::ObjectTracker::retrackDerivedClass(hkDataClassDict * oldParent, hkDataClassDict * klass)
{
    hkDataClassDict * p;
    if (oldParent)
    {
#line 2059
        HK_ASSERT(0x5184302f, m_classes.hasKey(oldParent->getName()));
        int i;
        bool found = false;
        for (i = m_derivedFromParent.getFirstIndex(oldParent); i != -1; i = m_derivedFromParent.getNextIndex(i))
        {
            if (m_derivedFromParent.getValue(i) == klass)
            {
                m_derivedFromParent.removeByIndex(oldParent, i);
                found = true;
                break;
            }
        }
#line 2070
        HK_ASSERT(0x523caf26, found);
    }
    p = static_cast<hkDataClassDict *>(klass->getParent());
    if (p)
    {
        m_derivedFromParent.insert(p, klass);
    }
}

void hkDataWorldDict::ObjectTracker::retrackRenamedClass(char const * oldName, char const * newName)
{
    hkDataClassDict * c = findTrackedClass(oldName);
#line 2082
    HK_ASSERT(0x51889343, findTrackedClass(oldName));
#line 2083
    HK_ASSERT(0x41462f60, findTrackedClass(newName) == HK_NULL);
    char const * newInterned = intern(newName).getString();
    replaceClassNameInInternHandle(oldName, newInterned);
    m_classes.remove(oldName);
#line 2087
    HK_ASSERT(0x3e0f64cc, hkString::strCmp(newName, c->getName()) == 0);
    m_classes.insert(newInterned, c);
}

void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(char const * oldName, char const * newName)
{
#line 2158
    HK_ASSERT(0x12bc4e82, oldName && newName);
#line 2159
    HK_ASSERT(0x69fd96e0, intern(newName).getString() == newName);
    if (oldName != newName)
    {
        InternedStringRefCounted * interned = m_internedClassNames.getWithDefault(oldName, HK_NULL);
#line 2163
        HK_ASSERT(0x6c0631ae, interned);
#line 2165
        HK_ASSERT2(0x190bdbe4, m_internedClassNames.getWithDefault(newName, HK_NULL) == HK_NULL, "Cannot rename '" << oldName << "' to '" << newName << "'.\nThe class name '" << newName << "' is still in use.");
        m_internedClassNames.remove(oldName);
        interned->m_string = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

void hkDataWorldDict::ObjectTracker::retractCastedObject(hkDataObjectDict * obj, hkDataClassDict * newClass)
{
#line 2098
    HK_ASSERT(0x339215d5, findTrackedClass(obj->getClass()->getName()));
#line 2099
    HK_ASSERT(0x2b1c9763, findTrackedClass(newClass->getName()));
    hkDataClassDict * c = const_cast<hkDataClassDict *>(static_cast<hkDataClassDict const *>(obj->getClass()));
    for (int i = m_objectsFromClass.getFirstIndex(c); c && i != -1; i = m_objectsFromClass.getNextIndex(i))
    {
        hkDataObjectDict * o = m_objectsFromClass.getValue(i);
#line 2104
        HK_ASSERT(0x150c822b, o);
        if (obj == o)
        {
            m_objectsFromClass.removeByIndex(c, i);
            m_objectsFromClass.insert(newClass, obj);
            c = HK_NULL;
        }
    }
#line 2112
    HK_ASSERT(0x59bde522, c == HK_NULL);
}

void hkDataWorldDict::ObjectTracker::getTrackedStructArrays(hkDataClassDict * klass, int findDerived, hkArray<hkDataArrayImpl *> & arraysOut)
{
    for (int i = m_arraysFromClass.getFirstIndex(klass); i != -1; i = m_arraysFromClass.getNextIndex(i))
    {
        arraysOut.pushBack(m_arraysFromClass.getValue(i));
    }
    if (findDerived)
    {
        for (int i = m_derivedFromParent.getFirstIndex(klass); i != -1; i = m_derivedFromParent.getNextIndex(i))
        {
            getTrackedStructArrays(m_derivedFromParent.getValue(i), findDerived, arraysOut);
        }
    }
}

void hkDataWorldDict::ObjectTracker::getTrackedObjects(char const * className, int findDerived, int findStructArrayElements, hkArray<hkDataObjectImpl *> & objectsOut) const
{
    objectsOut.clear();
    findTrackedObjectsByBase(className, findDerived, findStructArrayElements, objectsOut);
}

void hkDataWorldDict::ObjectTracker::findTrackedObjectsByBase(char const * name, int findDerived, int findStructArrayElements, hkArray<hkDataObjectImpl *> & objectsOut) const
{
    hkDataClassDict * klass = findTrackedClass(name);
    if (klass)
    {
        for (int i = m_objectsFromClass.getFirstIndex(klass); i != -1; i = m_objectsFromClass.getNextIndex(i))
        {
            objectsOut.pushBack(m_objectsFromClass.getValue(i));
        }
        if (findStructArrayElements)
        {
            for (int i = m_arraysFromClass.getFirstIndex(klass); i != -1; i = m_arraysFromClass.getNextIndex(i))
            {
                hkDataArrayImpl * arr = m_arraysFromClass.getValue(i);
                for (int j = 0; j < arr->getSize(); ++j)
                {
                    objectsOut.pushBack(arr->asObject(j));
                }
            }
        }
        if (findDerived)
        {
            for (int i = m_derivedFromParent.getFirstIndex(klass); i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
                findTrackedObjectsByBase(m_derivedFromParent.getValue(i)->getName(), findDerived, findStructArrayElements, objectsOut);
            }
        }
    }
}

InternedString hkDataWorldDict::ObjectTracker::intern(char const * s)
{
    if (s)
    {
        char * ret = m_internedStrings.getWithDefault(s, HK_NULL);
        if (!ret)
        {
            ret = hkString::strDup(s);
            m_internedStrings.insert(ret, ret);
        }
        return InternedString(ret);
    }
    else
    {
        return InternedString();
    }
}

InternedStringHandle hkDataWorldDict::ObjectTracker::internClassNameHandle(char const * s)
{
    InternedStringHandle h;
    if (s)
    {
        InternedStringRefCounted * r = m_internedClassNames.getWithDefault(s, HK_NULL);
        if (!r)
        {
            r = new InternedStringRefCounted(intern(s));
            m_internedClassNames.insert(r->getString(), r);
        }
        h.m_stringRef = r;
    }
    return h;
}

/* ---------- private code */
