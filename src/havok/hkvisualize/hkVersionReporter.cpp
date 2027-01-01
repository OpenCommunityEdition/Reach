/* ---------- headers */

#define HK_LIBRARY_BUILD
#include "havok\hkvisualize\hkVersionReporter.h"

#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkvisualize/hkDisplaySerializeOStream.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

int hkVersionReporter::m_protocolMinimumCompatible = 2300;
int hkVersionReporter::m_protocolVersion = 7001;

/* ---------- public code */

hkResult hkVersionReporter::sendVersionInformation(hkStreamWriter * writer)
{
    hkArray<char> data;
    hkDisplaySerializeOStream packet(data);
    packet.write8u(0x90);
    packet.write32(m_protocolVersion);
    packet.write32(m_protocolMinimumCompatible);

    char const * platform = "XBOX360";
    int len = hkString::strLen(platform);
    if (len > 0xffff)
        len = 0xffff;
    packet.write16u(static_cast<unsigned short>(len));
    packet.writeRaw(platform, len);

    hkStringBuf compilerString;
    compilerString.printf("%s:%i", "MSVC", _MSC_VER);
    len = compilerString.getLength();
    if (len > 0xffff)
        len = 0xffff;
    packet.write16u(static_cast<unsigned short>(len));
    packet.writeRaw(compilerString.cString(), len);

    hkDisplaySerializeOStream out(writer);
    out.write32(data.getSize());
    out.writeRaw(data.begin(), data.getSize());
    return HK_SUCCESS;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static int hkVersionReporter::m_protocolMinimumCompatible; // "?m_protocolMinimumCompatible@hkVersionReporter@@2HA"
// public: static int hkVersionReporter::m_protocolVersion; // "?m_protocolVersion@hkVersionReporter@@2HA"

// public: static enum hkResult hkVersionReporter::sendVersionInformation(class hkStreamWriter *);
// public: virtual hkDisplaySerializeOStream::~hkDisplaySerializeOStream(void);

//public: static enum hkResult hkVersionReporter::sendVersionInformation(class hkStreamWriter *)
//{
//    mangled_ppc("?sendVersionInformation@hkVersionReporter@@SA?AW4hkResult@@PAVhkStreamWriter@@@Z");
//};

//public: virtual hkDisplaySerializeOStream::~hkDisplaySerializeOStream(void)
//{
//    mangled_ppc("??1hkDisplaySerializeOStream@@UAA@XZ");
//};

