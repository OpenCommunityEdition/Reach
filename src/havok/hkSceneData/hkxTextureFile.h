#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkStringPtr.h"

class hkxTextureFile : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxTextureFile * object = static_cast<hkxTextureFile *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxTextureFile(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_filename(flag), m_name(flag), m_originalFilename(flag)
    {
    }

    hkStringPtr m_filename;
    hkStringPtr m_name;
    hkStringPtr m_originalFilename;
};
