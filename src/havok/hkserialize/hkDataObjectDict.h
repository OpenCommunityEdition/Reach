#pragma once
#ifndef __HKDATAOBJECTDICT_H__
#define __HKDATAOBJECTDICT_H__

/* ---------- headers */

#include "havok/hkserialize/hkDataObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkClass;

class hkDataWorldDict : public hkDataWorld
{
public:
    hkDataWorldDict();
    virtual ~hkDataWorldDict();

    virtual hkDataClassImpl * newClass(ClassCinfo const & cinfo);
    virtual hkDataObjectImpl * newObject(hkDataClass const & klass) const;
    virtual hkDataArrayImpl * newArray(hkDataObject & obj, hkDataClass::MemberInfo const & minfo) const;
    virtual hkEnum<DataWorldType, int> getType() const;
    virtual hkDataObject getContents() const;
    virtual void findAllClasses(hkArray<hkDataClassImpl *> & classesOut) const;
    virtual hkDataClassImpl * findClass(char const * name) const;
    virtual hkDataObject findObject(hkDataObject::Handle const & handle) const;

    hkDataClassImpl * wrapClass(hkClass const & klass);
    hkDataClassImpl * copyClassFromWorld(char const * name, hkDataWorld const & worldFrom);
    void renameClass(hkDataClass & klass, char const * newName);
    void removeClass(hkDataClass & klass);

    void setClassVersion(hkDataClass & klass, int newVersion);
    void setClassParent(hkDataClass & klass, hkDataClass & parent);

    void addClassMember(hkDataClass & klass, char const * name, hkDataObject::Type type, char const * typeName, int tupleCount);
    void renameClassMember(hkDataClass & klass, char const * oldName, char const * newName);
    void removeClassMember(hkDataClass & klass, char const * name);

    void castObject(hkDataObject & obj, hkDataClass const & newClass);
    void findObjectsByBaseClass(char const * baseClassName, hkArray<hkDataObjectImpl *> & objectsOut) const;
    void findObjectsByExactClass(char const * className, hkArray<hkDataObjectImpl *> & objectsOut) const;

    class ObjectTracker;
    ObjectTracker * m_tracker;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDATAOBJECTDICT_H__
