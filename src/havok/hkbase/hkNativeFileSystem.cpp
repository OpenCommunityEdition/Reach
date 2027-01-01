/* ---------- headers */
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#include "havok\hkbase\hkStringBuf.h"
#undef HK_SOURCE_ROOT


#include "havok\hkbase\hkNativeFileSystem.h"

/* ---------- constants */
#define __FILE_HAVOK__ ".\\System\\Io\\FileSystem\\hkNativeFileSystem.cpp"


/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */
char const * hkNativeFileSystem::nativeHavokToPlatformConvertPath(char const * path, hkStringBuf & result)
{
    hkStringBuf components(path);
    hkArray<char const *, hkContainerTempAllocator> tmp;
    components.split('/', tmp);
    int i = 0;
    const char dot = '.';
    while (i < tmp.getSize())
    {
        if (tmp[i][0] == dot)
        {
            if (tmp[i][1] == 0)
            {
                tmp.removeAtAndCopy(i);
                --i;
            }
            else if (tmp[i][1] == dot)
            {
                {
                    char buf[512];
                    hkErrStream ostr(buf, sizeof(buf));
                    ostr << "Can't open file below root directory";
                    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, i <= 0, buf, __FILE_HAVOK__, 35);
                }
                {
                    char buf[512];
                    hkErrStream ostr(buf, sizeof(buf));
                    ostr << "Invalid filename";
                    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING,
                        !(tmp[i][1] == dot && tmp[i][2] == 0), buf, __FILE_HAVOK__, 36);
                }
                tmp.removeAtAndCopy(i);
                --i;
                if (i >= 0)
                {
                    tmp.removeAtAndCopy(i);
                    --i;
                }
            }
        }
        ++i;
    }
    result.clear();
    for (i = 0; i < tmp.getSize(); ++i)
    {
        result += tmp[i];
        if (i != tmp.getSize() - 1)
        {
            result += "/";
        }
    }

    {
        char const * root = HK_NULL;
        hkBool absolute = true;
        root = "d:/";
        absolute = result.startsWith(root) || result.indexOf(':') != -1;
        if (absolute == false)
        {
            int start = 0;
            while (result[start] == dot || result[start] == '/')
            {
                ++start;
            }
            result.chompStart(start);
            result.prepend(root);
        }
    }
    result.replace('/', '\\', hkStringBuf::REPLACE_ALL);
    return result.cString();
}

char const * hkNativeFileSystem::nativePlatformToHavokConvertPath(char const * path, hkStringBuf & result)
{
    result = path;
    result.replace('\\', '/', hkStringBuf::REPLACE_ALL);
    result.replace("/./", "/", hkStringBuf::REPLACE_ALL);
    if (result.startsWith("./"))
    {
        result.chompStart(2);
    }
    return result.cString();
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: static enum hkResult (__cdecl *hkNativeFileSystem::s_listDirectory)(char const *, struct hkFileSystem::DirectoryListing &); // "?s_listDirectory@hkNativeFileSystem@@2P6A?AW4hkResult@@PBDAAUDirectoryListing@hkFileSystem@@@ZA"
// public: static char const * (__cdecl *hkNativeFileSystem::s_havokToPlatformConvert)(char const *, class hkStringBuf &); // "?s_havokToPlatformConvert@hkNativeFileSystem@@2P6APBDPBDAAVhkStringBuf@@@ZA"
// public: static char const * (__cdecl *hkNativeFileSystem::s_platformToHavokConvert)(char const *, class hkStringBuf &); // "?s_platformToHavokConvert@hkNativeFileSystem@@2P6APBDPBDAAVhkStringBuf@@@ZA"

// public: static char const * hkNativeFileSystem::nativeHavokToPlatformConvertPath(char const *, class hkStringBuf &);
// public: static char const * hkNativeFileSystem::nativePlatformToHavokConvertPath(char const *, class hkStringBuf &);
// public: hkArray<char const *, struct hkContainerTempAllocator>::hkArray<char const *, struct hkContainerTempAllocator>(void);
// public: hkArray<char const *, struct hkContainerTempAllocator>::~hkArray<char const *, struct hkContainerTempAllocator>(void);
// public: hkArrayBase<char const *>::hkArrayBase<char const *>(void);
// public: hkArrayBase<char const *>::~hkArrayBase<char const *>(void);
// public: char const *& hkArrayBase<char const *>::operator[](int);
// public: int hkArrayBase<char const *>::getSize(void) const;
// public: void hkArrayBase<char const *>::removeAtAndCopy(int);
// public: void hkArray<char const *, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<char const *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<char const *>(char const **, int, struct hkTraitBool<1>);
// public: int hkArrayBase<char const *>::getCapacity(void) const;
// public: void hkArrayBase<char const *>::clear(void);
// public: char hkStringBuf::operator[](int) const;

//public: static char const * hkNativeFileSystem::nativeHavokToPlatformConvertPath(char const *, class hkStringBuf &)
//{
//    mangled_ppc("?nativeHavokToPlatformConvertPath@hkNativeFileSystem@@SAPBDPBDAAVhkStringBuf@@@Z");
//};

//public: static char const * hkNativeFileSystem::nativePlatformToHavokConvertPath(char const *, class hkStringBuf &)
//{
//    mangled_ppc("?nativePlatformToHavokConvertPath@hkNativeFileSystem@@SAPBDPBDAAVhkStringBuf@@@Z");
//};

//public: hkArray<char const *, struct hkContainerTempAllocator>::hkArray<char const *, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PBDUhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkArray<char const *, struct hkContainerTempAllocator>::~hkArray<char const *, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PBDUhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<char const *>::hkArrayBase<char const *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PBD@@QAA@XZ");
//};

//public: hkArrayBase<char const *>::~hkArrayBase<char const *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PBD@@QAA@XZ");
//};

//public: char const *& hkArrayBase<char const *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PBD@@QAAAAPBDH@Z");
//};

//public: int hkArrayBase<char const *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PBD@@QBAHXZ");
//};

//public: void hkArrayBase<char const *>::removeAtAndCopy(int)
//{
//    mangled_ppc("?removeAtAndCopy@?$hkArrayBase@PBD@@QAAXH@Z");
//};

//public: void hkArray<char const *, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PBDUhkContainerTempAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<char const *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PBD@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<char const *>(char const **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PBD@hkArrayUtil@@SAXPAPBDHU?$hkTraitBool@$00@@@Z");
//};

//public: int hkArrayBase<char const *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PBD@@QBAHXZ");
//};

//public: void hkArrayBase<char const *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PBD@@QAAXXZ");
//};

//public: char hkStringBuf::operator[](int) const
//{
//    mangled_ppc("??AhkStringBuf@@QBADH@Z");
//};

