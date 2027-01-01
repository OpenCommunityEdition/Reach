#pragma once

#include "havok/hkbase/hkArrayUtil.h"

class hkTypeInfoRegistry;

class hkResource : public hkReferencedObject
{
public:
    struct Export
    {
        char const * m_name;
        void * m_data;
    };

    struct Import
    {
        char const * m_name;
        void ** location;
    };

    hkResource();
    virtual ~hkResource();
    virtual char const * getName() const = 0;
    virtual void callDestructors();
    virtual void getImportsExports(hkArray<Import> & imports, hkArray<Export> & exports) const = 0;
    virtual void * getContentsPointer(char const * typeName, hkTypeInfoRegistry const * registry) const = 0;
    virtual char const * getContentsTypeName() const = 0;
};
