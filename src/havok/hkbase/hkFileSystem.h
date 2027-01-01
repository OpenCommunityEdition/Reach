#pragma once
#ifndef __HKFILESYSTEM_H__
#define __HKFILESYSTEM_H__

/* ---------- headers */
#include "havok/hkbase/hkArrayUtil.h"


#include "havok/hkbase/hkResult.h"

/* ---------- constants */

/* ---------- definitions */
class hkFileSystem : public hkReferencedObject, public hkSingleton<hkFileSystem>
{
public:
    enum StdStream
    {
        STD_INPUT,
        STD_OUTPUT,
        STD_ERROR
    };

    virtual class hkStreamReader * openReader(char const * name) = 0;
    virtual class hkStreamWriter * openWriter(char const * name) = 0;

    enum FlagValues
    {
        FLAG_FILE = 1,
        FLAG_DIRECTORY = 2
    };

    typedef hkFlags<FlagValues, unsigned int> Flags;

    struct Entry
    {
        char * m_name;
        unsigned int m_mtime;
        Flags m_flags;
    };

    struct DirectoryListing
    {
        void addDirectory(char const * name);
        void addFile(char const * name, unsigned int mtime);
        void addEntry(char const * name, Flags flags, unsigned int mtime);

        hkArrayBase<Entry> m_entries;
        hkMemoryAllocator * m_allocator;
    };

    virtual hkResult listDirectory(char const * path, DirectoryListing & listing);
};

template<>
struct hkIsPodType<hkFileSystem::Entry> : public hkTraitBool<true>
{
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKFILESYSTEM_H__

