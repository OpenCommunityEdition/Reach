#pragma once
#ifndef __HKDATAOBJECTDICT_H__
#define __HKDATAOBJECTDICT_H__

/* ---------- headers */

#include "havok/hkserialize/hkDataObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkDataWorldDict : public hkDataWorld
{
public:
    hkDataWorldDict();
    virtual ~hkDataWorldDict();

    virtual hkDataObject getContents() const;
    virtual hkDataObjectImpl * newObject(hkDataClass const & klass) const;
    virtual hkDataClassImpl * newClass(ClassCinfo const & cinfo);
    virtual hkDataArrayImpl * newArray(hkDataObject & obj, hkDataClass::MemberInfo const & minfo) const;
    virtual hkEnum<DataWorldType, int> getType() const;
    virtual void findAllClasses(hkArray<hkDataClassImpl *, hkContainerHeapAllocator> & classesOut) const;
    virtual hkDataClassImpl * findClass(char const * name) const;
    virtual hkDataObject findObject(hkDataObject::Handle const & handle) const;

    class ObjectTracker;
    ObjectTracker * m_tracker;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDATAOBJECTDICT_H__
