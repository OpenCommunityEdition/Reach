#define HK_LIBRARY_BUILD
/* ---------- headers */

#include "havok\hkserialize\hkTagfileReader.h"

#include "havok/hkbase/hkStreamReader.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\Tagfile\\hkTagfileReader.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */


/* ---------- globals */


/* ---------- public code */

unsigned int convertEndianU32(unsigned int value)
{
    unsigned int in = value;
    unsigned int out;
    reinterpret_cast<hkUint8 *>(&out)[0] = reinterpret_cast<hkUint8 *>(&in)[3];
    reinterpret_cast<hkUint8 *>(&out)[1] = reinterpret_cast<hkUint8 *>(&in)[2];
    reinterpret_cast<hkUint8 *>(&out)[2] = reinterpret_cast<hkUint8 *>(&in)[1];
    reinterpret_cast<hkUint8 *>(&out)[3] = reinterpret_cast<hkUint8 *>(&in)[0];
    return out;
}

hkEnum<hkTagfileReader::FormatType, int> hkTagfileReader::detectFormat(hkStreamReader * stream)
{
    hkUint8 buffer[16];
    stream->setMark(sizeof(buffer));
    if (stream->read(buffer, sizeof(buffer)) != sizeof(buffer))
    {
        return FORMAT_ERROR;
    }
    if (stream->rewindToMark() != HK_SUCCESS)
    {
#line 40
        HK_WARN(0x2fbceba8, "Could not rewind after peeking at file header.");
    }
    unsigned int const * magic = reinterpret_cast<unsigned int const *>(buffer);
    if ((magic[0] == 0xcab00d1e && magic[1] == 0xd011face) ||
        (convertEndianU32(magic[0]) == 0xcab00d1e && convertEndianU32(magic[1]) == 0xd011face))
    {
        return FORMAT_BINARY;
    }
    return FORMAT_UNKNOWN;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: static class hkEnum<enum hkTagfileReader::FormatType, int> hkTagfileReader::detectFormat(class hkStreamReader *);
// unsigned int convertEndianU32(unsigned int);
// public: hkEnum<enum hkTagfileReader::FormatType, int>::hkEnum<enum hkTagfileReader::FormatType, int>(enum hkTagfileReader::FormatType);

//public: static class hkEnum<enum hkTagfileReader::FormatType, int> hkTagfileReader::detectFormat(class hkStreamReader *)
//{
//    mangled_ppc("?detectFormat@hkTagfileReader@@SA?AV?$hkEnum@W4FormatType@hkTagfileReader@@H@@PAVhkStreamReader@@@Z");
//};

//unsigned int convertEndianU32(unsigned int)
//{
//    mangled_ppc("?convertEndianU32@@YAII@Z");
//};

//public: hkEnum<enum hkTagfileReader::FormatType, int>::hkEnum<enum hkTagfileReader::FormatType, int>(enum hkTagfileReader::FormatType)
//{
//    mangled_ppc("??0?$hkEnum@W4FormatType@hkTagfileReader@@H@@QAA@W4FormatType@hkTagfileReader@@@Z");
//};

