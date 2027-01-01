#pragma once

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkStringPtr.h"

class hkxTextureInplace : public hkReferencedObject
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxTextureInplace * object = static_cast<hkxTextureInplace *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkxTextureInplace(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_data(flag), m_name(flag), m_originalFilename(flag)
    {
    }

    char m_fileType[4];
    hkArray<unsigned char> m_data;
    hkStringPtr m_name;
    hkStringPtr m_originalFilename;
};
