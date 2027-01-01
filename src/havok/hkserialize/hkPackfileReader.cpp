#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkserialize\hkPackfileReader.h"

#include "havok/hkserialize/hkPackfileHeaderClass.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkVersionUtil.h"
#include "havok/hkbase/hkStreamReader.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkMemoryRouter.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Packfile\\hkPackfileReader.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */


/* ---------- globals */


/* ---------- public code */

hkPackfileReader::hkPackfileReader() : m_contentsVersion(HK_NULL)
{
}

hkPackfileReader::~hkPackfileReader()
{
    hkDeallocate(m_contentsVersion);
}

void * hkPackfileReader::getContents(char const * className)
{
    return getContentsWithRegistry(className, hkBuiltinTypeRegistry::getInstance().getLoadedObjectRegistry());
}

void hkPackfileReader::updateMetaDataInplace(hkClass * klass, int classVersion, char const *, hkPointerMap<hkClass const *, int> & classesDone)
{
    hkClass::updateMetadataInplace(klass, classesDone, classVersion);
}

hkEnum<hkPackfileReader::FormatType, int> hkPackfileReader::detectFormat(hkStreamReader * stream)
{
    char header[sizeof(hkPackfileHeader)];
    stream->setMark(sizeof(header));
    if (stream->read(header, sizeof(header)) != sizeof(header))
    {
        return FORMAT_ERROR;
    }
    if (stream->rewindToMark() != HK_SUCCESS)
    {
#line 65
        HK_WARN(0x2fbceba8, "Could not rewind after peeking at file header.");
    }

    hkPackfileHeader buffer;
    hkPackfileHeader const * fileHeader = reinterpret_cast<hkPackfileHeader const *>(header);
    if (fileHeader->m_magic[0] == buffer.m_magic[0] && fileHeader->m_magic[1] == buffer.m_magic[1])
    {
        return FORMAT_BINARY;
    }

    char const * p = header;
    char const * end = p + sizeof(header);
    for (; p != end && *p != '<'; ++p)
    {
    }
    if (p != end)
    {
        char const * tags[] = { "<?xml", "<hkpackfile", "<hksection", HK_NULL };
        for (int i = 0; tags[i]; ++i)
        {
            int len = hkString::strLen(tags[i]);
            len = len < end - p ? len : end - p;
            if (hkString::strNcmp(p, tags[i], len) == 0)
            {
                return FORMAT_XML;
            }
        }
    }
    return FORMAT_UNKNOWN;
}

char const * hkPackfileReader::getContentsVersion() const
{
    return m_contentsVersion;
}

void hkPackfileReader::setContentsVersion(char const * version)
{
    hkDeallocate(m_contentsVersion);
    m_contentsVersion = hkString::strDup(version);
}

int hkPackfileReader::isVersionUpToDate() const
{
    return hkString::strCmp(m_contentsVersion, hkVersionUtil::getCurrentVersion()) == 0;
}

void hkPackfileReader::warnIfNotUpToDate() const
{
    if (!isVersionUpToDate())
    {
#line 118
        HK_WARN(0x7aef6c06, "Loaded data contains version " << m_contentsVersion << " but the current version is " << hkVersionUtil::getCurrentVersion() << ". Did you call hkVersionUtil::updateToCurrentVersion() or did it fail?");
    }
}

void hkPackfileReader::operator delete(void * p)
{
    hkPackfileReader * reader = static_cast<hkPackfileReader *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, reader->m_memSizeAndFlags);
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkPackfileReader::`RTTI Complete Object Locator'; // "??_R4hkPackfileReader@@6B@"
// hkPackfileReader::`RTTI Class Hierarchy Descriptor'; // "??_R3hkPackfileReader@@8"
// hkPackfileReader::`RTTI Base Class Array'; // "??_R2hkPackfileReader@@8"
// hkPackfileReader::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkPackfileReader@@8"
// class hkPackfileReader::`RTTI Type Descriptor'; // "??_R0?AVhkPackfileReader@@@8"

// public: hkPackfileReader::hkPackfileReader(void);
// public: virtual hkPackfileReader::~hkPackfileReader(void);
// public: virtual void * hkPackfileReader::getContents(char const *);
// public: static void hkPackfileReader::updateMetaDataInplace(class hkClass *, int, char const *, class hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator> &);
// public: static class hkEnum<enum hkPackfileReader::FormatType, int> hkPackfileReader::detectFormat(class hkStreamReader *);
// public: virtual char const * hkPackfileReader::getContentsVersion(void) const;
// public: virtual void hkPackfileReader::setContentsVersion(char const *);
// public: int hkPackfileReader::isVersionUpToDate(void) const;
// public: void hkPackfileReader::warnIfNotUpToDate(void) const;
// merged_8470A7D8;
// public: static void hkPackfileReader::operator delete(void *);

//public: hkPackfileReader::hkPackfileReader(void)
//{
//    mangled_ppc("??0hkPackfileReader@@QAA@XZ");
//};

//public: virtual hkPackfileReader::~hkPackfileReader(void)
//{
//    mangled_ppc("??1hkPackfileReader@@UAA@XZ");
//};

//public: virtual void * hkPackfileReader::getContents(char const *)
//{
//    mangled_ppc("?getContents@hkPackfileReader@@UAAPAXPBD@Z");
//};

//public: static void hkPackfileReader::updateMetaDataInplace(class hkClass *, int, char const *, class hkPointerMap<class hkClass const *, int, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?updateMetaDataInplace@hkPackfileReader@@SAXPAVhkClass@@HPBDAAV?$hkPointerMap@PBVhkClass@@HUhkContainerHeapAllocator@@@@@Z");
//};

//public: static class hkEnum<enum hkPackfileReader::FormatType, int> hkPackfileReader::detectFormat(class hkStreamReader *)
//{
//    mangled_ppc("?detectFormat@hkPackfileReader@@SA?AV?$hkEnum@W4FormatType@hkPackfileReader@@H@@PAVhkStreamReader@@@Z");
//};

//public: virtual char const * hkPackfileReader::getContentsVersion(void) const
//{
//    mangled_ppc("?getContentsVersion@hkPackfileReader@@UBAPBDXZ");
//};

//public: virtual void hkPackfileReader::setContentsVersion(char const *)
//{
//    mangled_ppc("?setContentsVersion@hkPackfileReader@@UAAXPBD@Z");
//};

//public: int hkPackfileReader::isVersionUpToDate(void) const
//{
//    mangled_ppc("?isVersionUpToDate@hkPackfileReader@@QBAHXZ");
//};

//public: void hkPackfileReader::warnIfNotUpToDate(void) const
//{
//    mangled_ppc("?warnIfNotUpToDate@hkPackfileReader@@QBAXXZ");
//};

//merged_8470A7D8
//{
//    mangled_ppc("merged_8470A7D8");
//};

//public: static void hkPackfileReader::operator delete(void *)
//{
//    mangled_ppc("??3hkPackfileReader@@SAXPAX@Z");
//};

