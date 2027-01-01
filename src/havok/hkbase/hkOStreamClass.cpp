/* ---------- headers */
#include <stddef.h>


#include "havok\hkbase\hkOStreamClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */
hkInternalClassMember const hkOstream::Members[] =
{
    { "writer", &hkStreamWriterClass, 0, 20, 25, 0, 0, offsetof(hkOstream, m_writer), 0 }
};

hkClass const hkOstreamClass(
    "hkOstream", &hkReferencedObjectClass, sizeof(hkOstream), 0, 0, 0, 0,
    reinterpret_cast<hkClassMember const *>(hkOstream::Members), 1, 0, 0, 1, 0);


/* ---------- public code */
hkClass const & hkOstream::staticClass()
{
    return hkOstreamClass;
}

void finishLoadedObjecthkOstream(void * object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkOstream(flag);
}

void cleanupLoadedObjecthkOstream(void * object)
{
    static_cast<hkOstream *>(object)->~hkOstream();
}

void const * getVtablehkOstream()
{
    hkFinishLoadedObjectFlag flag;
    __declspec(align(16)) union
    {
        void const * vtable;
        char bytes[sizeof(hkOstream)];
    } storage;
    new (storage.bytes) hkOstream(flag);
    return storage.vtable;
}

hkTypeInfo const hkOstreamTypeInfo(
    "hkOstream", finishLoadedObjecthkOstream, cleanupLoadedObjecthkOstream, getVtablehkOstream());


/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkInternalClassMember const *const const hkOstream::Members; // "?Members@hkOstream@@2QBUhkInternalClassMember@@B"
// class hkClass const hkOstreamClass; // "?hkOstreamClass@@3VhkClass@@B"
// class hkTypeInfo const hkOstreamTypeInfo; // "?hkOstreamTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkOstream::staticClass(void);
// void finishLoadedObjecthkOstream(void *, int);
// void cleanupLoadedObjecthkOstream(void *);
// void const * getVtablehkOstream(void);
// public: static void * hkOstream::operator new(unsigned int, void *);
// public: hkOstream::hkOstream(class hkFinishLoadedObjectFlag);

//public: static class hkClass const & hkOstream::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkOstream@@SAABVhkClass@@XZ");
//};

//void finishLoadedObjecthkOstream(void *, int)
//{
//    mangled_ppc("?finishLoadedObjecthkOstream@@YAXPAXH@Z");
//};

//void cleanupLoadedObjecthkOstream(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkOstream@@YAXPAX@Z");
//};

//void const * getVtablehkOstream(void)
//{
//    mangled_ppc("?getVtablehkOstream@@YAPBXXZ");
//};

//public: static void * hkOstream::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkOstream@@SAPAXIPAX@Z");
//};

//public: hkOstream::hkOstream(class hkFinishLoadedObjectFlag)
//{
//    mangled_ppc("??0hkOstream@@QAA@VhkFinishLoadedObjectFlag@@@Z");
//};

