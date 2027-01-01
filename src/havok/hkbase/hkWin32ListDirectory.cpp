/* ---------- headers */
#include <xtl.h>
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkNativeFileSystem.h"


#include "havok\hkbase\hkWin32ListDirectory.h"

/* ---------- constants */
#define __FILE_HAVOK__ ".\\System\\Io\\Directory\\Win32\\hkWin32ListDirectory.cpp"


/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */
hkResult hkWin32ListDirectory(char const * directory, hkFileSystem::DirectoryListing & listing)
{
    hkStringBuf path;
    {
        hkStringBuf tmp(directory);
#line 25
        HK_ASSERT(0x425a4621, tmp.getLength());
        if (tmp.getLength() > 0)
        {
            tmp.replace('\\', '/', hkStringBuf::REPLACE_ALL);
            if (!tmp.endsWith("/"))
            {
                tmp += "/";
            }
            hkNativeFileSystem::havokToPlatformConvertPath(tmp.cString(), path);
        }
    }

    DWORD dwAttrs = GetFileAttributesA(path);
    if (dwAttrs == static_cast<DWORD>(-1))
    {
        return HK_FAILURE;
    }
    bool isDirectory = (dwAttrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
    if (!isDirectory)
    {
        return HK_FAILURE;
    }

    if (path.getLength())
    {
        path += "*";
    }
    WIN32_FIND_DATAA ffd;
    HANDLE findHandle = FindFirstFileA(path, &ffd);
    hkBool search = findHandle != INVALID_HANDLE_VALUE;
    while (search)
    {
        if (hkString::strCmp(ffd.cFileName, ".") && hkString::strCmp(ffd.cFileName, ".."))
        {
            bool isDirectory = (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
            if (isDirectory)
            {
                listing.addDirectory(ffd.cFileName);
            }
            else
            {
                __int64 mtime;
                LARGE_INTEGER epoch = {0};
                epoch.QuadPart = 116444736000000000LL;
                mtime = (reinterpret_cast<LARGE_INTEGER &>(ffd.ftLastWriteTime).QuadPart - epoch.QuadPart) / 10000000;
                listing.addFile(ffd.cFileName, static_cast<unsigned int>(mtime));
            }
        }
        search = FindNextFileA(findHandle, &ffd) != 0;
    }
    CloseHandle(findHandle);
    return HK_SUCCESS;
}

hkStringBuf::operator char const *() const
{
    return m_string.begin();
}

void hkFileSystem::DirectoryListing::addDirectory(char const * name)
{
    addEntry(name, FLAG_DIRECTORY, 0);
}

void hkFileSystem::DirectoryListing::addEntry(char const * name, Flags flags, unsigned int mtime)
{
    Entry & entry = m_entries._expandOne(*m_allocator);
    entry.m_name = hkString::strDup(name, *m_allocator);
    entry.m_flags = flags;
    entry.m_mtime = mtime;
}

void hkFileSystem::DirectoryListing::addFile(char const * name, unsigned int mtime)
{
    addEntry(name, FLAG_FILE, mtime);
}


/* ---------- private code */

/* ---------- reverse engineering */

// enum hkResult hkWin32ListDirectory(char const *, struct hkFileSystem::DirectoryListing &);
// public: char const * hkStringBuf::operator char const *(void) const;
// public: void hkFileSystem::DirectoryListing::addDirectory(char const *);
// public: void hkFileSystem::DirectoryListing::addEntry(char const *, class hkFlags<enum hkFileSystem::FlagValues, unsigned int>, unsigned int);
// public: void hkFileSystem::DirectoryListing::addFile(char const *, unsigned int);
// public: hkFlags<enum hkFileSystem::FlagValues, unsigned int>::hkFlags<enum hkFileSystem::FlagValues, unsigned int>(unsigned int);
// public: struct hkFileSystem::Entry & hkArrayBase<struct hkFileSystem::Entry>::_expandOne(class hkMemoryAllocator &);
// public: int hkArrayBase<struct hkFileSystem::Entry>::getCapacity(void) const;
// public: static void hkArrayUtil::construct<struct hkFileSystem::Entry>(struct hkFileSystem::Entry *, int, struct hkTraitBool<1>);

//enum hkResult hkWin32ListDirectory(char const *, struct hkFileSystem::DirectoryListing &)
//{
//    mangled_ppc("?hkWin32ListDirectory@@YA?AW4hkResult@@PBDAAUDirectoryListing@hkFileSystem@@@Z");
//};

//public: char const * hkStringBuf::operator char const *(void) const
//{
//    mangled_ppc("??BhkStringBuf@@QBAPBDXZ");
//};

//public: void hkFileSystem::DirectoryListing::addDirectory(char const *)
//{
//    mangled_ppc("?addDirectory@DirectoryListing@hkFileSystem@@QAAXPBD@Z");
//};

//public: void hkFileSystem::DirectoryListing::addEntry(char const *, class hkFlags<enum hkFileSystem::FlagValues, unsigned int>, unsigned int)
//{
//    mangled_ppc("?addEntry@DirectoryListing@hkFileSystem@@QAAXPBDV?$hkFlags@W4FlagValues@hkFileSystem@@I@@I@Z");
//};

//public: void hkFileSystem::DirectoryListing::addFile(char const *, unsigned int)
//{
//    mangled_ppc("?addFile@DirectoryListing@hkFileSystem@@QAAXPBDI@Z");
//};

//public: hkFlags<enum hkFileSystem::FlagValues, unsigned int>::hkFlags<enum hkFileSystem::FlagValues, unsigned int>(unsigned int)
//{
//    mangled_ppc("??0?$hkFlags@W4FlagValues@hkFileSystem@@I@@QAA@I@Z");
//};

//public: struct hkFileSystem::Entry & hkArrayBase<struct hkFileSystem::Entry>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@UEntry@hkFileSystem@@@@QAAAAUEntry@hkFileSystem@@AAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<struct hkFileSystem::Entry>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UEntry@hkFileSystem@@@@QBAHXZ");
//};

//public: static void hkArrayUtil::construct<struct hkFileSystem::Entry>(struct hkFileSystem::Entry *, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@UEntry@hkFileSystem@@@hkArrayUtil@@SAXPAUEntry@hkFileSystem@@HU?$hkTraitBool@$00@@@Z");
//};

