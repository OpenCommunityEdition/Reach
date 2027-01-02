/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkserialize/hkDeepCopier.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkOStream.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkTypeInfoRegistry.h"
#include "havok/hkbase/hkVtableClassRegistry.h"
#include "havok/hkserialize/hkObjectCopier.h"
#include "havok/hkserialize/hkRelocationInfo.h"
#include "havok/hkserialize/hkStructureLayout.h"

/* ---------- constants */

/* ---------- definitions */

namespace
{
    struct Copy
    {
        Copy(int o, void * p, char const * c)
            : offset(o)
            , ptr(p)
            , className(c)
        {
        }

        int offset;
        void * ptr;
        char const * className;
    };
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void * hkDeepCopier::deepCopy(
    void const * dataIn,
    hkClass const & klassIn,
    hkPointerMap<void const *, void *> * previousCopies,
    hkVtableClassRegistry * vtableClassRegistry,
    hkTypeInfoRegistry * loadedObjectRegistry,
    hkObjectCopier::Flags flags)
{
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Copier\\hkDeepCopier.cpp"
#line 37
    HK_ASSERT(0x67a10c3b, previousCopies == HK_NULL || previousCopies->hasKey(dataIn) == false);
#pragma pop_macro("__FILE_HAVOK__")

    hkArray<char> buffer;
    hkOstream os(buffer);
    hkRelocationInfo reloc;
    hkArray<hkVariant> todo;
    {
        hkVariant root = { const_cast<void *>(dataIn), &klassIn };
        todo.pushBack(root);
    }
    hkPointerMap<void *, int> done;
    hkArray<Copy> copies;
    hkObjectCopier copier(
        hkStructureLayout::HostLayoutRules,
        hkStructureLayout::HostLayoutRules,
        flags);

    for (int i = 0; i < todo.getSize(); ++i)
    {
        void * ptr = todo[i].m_object;
        hkClass const * klass = todo[i].m_class;
        done.insert(ptr, buffer.getSize());
        int startGlobal = reloc.m_global.getSize();

        if (klass->hasVtable())
        {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Copier\\hkDeepCopier.cpp"
#line 68
            HK_ASSERT(0x9a2b381c, vtableClassRegistry != HK_NULL);
#pragma pop_macro("__FILE_HAVOK__")
            hkClass const * actualKlass = vtableClassRegistry->getClassFromVirtualInstance(ptr);
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Copier\\hkDeepCopier.cpp"
#line 70
            HK_ASSERT(0x40a12b56, actualKlass != HK_NULL);
#pragma pop_macro("__FILE_HAVOK__")
            klass = actualKlass;
        }

        copies.pushBack(Copy(buffer.getSize(), ptr, klass->getName()));
        copier.copyObject(ptr, *klass, os.getStreamWriter(), *klass, reloc);

        for (int j = startGlobal; j < reloc.m_global.getSize(); ++j)
        {
            void * toAddr = reloc.m_global[j].m_toAddress;
            if (toAddr != HK_NULL && reloc.m_global[j].m_toClass != HK_NULL)
            {
                hkVariant var = { toAddr, reloc.m_global[j].m_toClass };
                void * prev = previousCopies ? previousCopies->getWithDefault(var.m_object, HK_NULL) : HK_NULL;
                if (prev != HK_NULL)
                {
                    reloc.m_global[j].m_toAddress = prev;
                }
                else if (done.hasKey(var.m_object) == false)
                {
                    todo.pushBack(var);
                }
            }
        }
    }

    if (buffer.getSize() != 0)
    {
        char * dest = hkAllocate<char>(buffer.getSize(), 5);
        hkString::memCpy(dest, buffer.begin(), buffer.getSize());
        hkArray<hkRelocationInfo::Local> & local = reloc.m_local;
        for (int i = 0; i < local.getSize(); ++i)
        {
            *reinterpret_cast<void **>(dest + local[i].m_fromOffset) = dest + local[i].m_toOffset;
        }
        hkArray<hkRelocationInfo::Global> & global = reloc.m_global;
        for (int i = 0; i < global.getSize(); ++i)
        {
            void * oldPtr = global[i].m_toAddress;
            void * newPtr = oldPtr;
            int offset = done.getWithDefault(oldPtr, -1);
            if (offset != -1)
            {
                newPtr = dest + offset;
            }
            void ** slot = reinterpret_cast<void **>(dest + global[i].m_fromOffset);
            *slot = newPtr;
        }
        if (previousCopies)
        {
            for (int i = 0; i < copies.getSize(); ++i)
            {
                Copy & c = copies[i];
                previousCopies->insert(c.ptr, dest + c.offset);
            }
        }
        if (loadedObjectRegistry)
        {
            for (int i = 0; i < copies.getSize(); ++i)
            {
                Copy & c = copies[i];
                loadedObjectRegistry->finishLoadedObject(dest + c.offset, c.className);
            }
        }
        return dest;
    }

    return HK_NULL;
}

/* ---------- private code */
