#define HK_LIBRARY_BUILD
#define HK_SERIALIZE_UTIL_INTERNAL

#include "havok/hkbase/hkMapInline.h"

template<typename Value, typename Allocator>
class hkPointerMap<unsigned __int64, Value, Allocator>
{
public:
    typedef Dummy * Iterator;

    hkPointerMap() {}
    ~hkPointerMap() {}

    int insert(unsigned __int64 key, Value value)
    {
        return m_map.insert(key, value);
    }

    hkBool hasKey(unsigned __int64 key) const
    {
        return m_map.hasKey(key);
    }

    Value getWithDefault(unsigned __int64 key, Value fallback) const
    {
        return static_cast<Value>(m_map.getWithDefault(key, fallback));
    }

    int getSize() const
    {
        return m_map.getSize();
    }

    void clear()
    {
        m_map.clear();
    }

private:
    hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, Allocator> m_map;
};

#include "havok/hkserialize/hkSerializeUtil.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkIStream.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkTypeInfoRegistry.h"
#include "havok/hkserialize/hkBinaryPackfileReader.h"
#include "havok/hkserialize/hkBinaryPackfileWriter.h"
#include "havok/hkserialize/hkBinaryTagfileReader.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkDataObjectDict.h"
#include "havok/hkserialize/hkDataObjectNative.h"
#include "havok/hkserialize/hkDataObjectUtil.h"
#include "havok/hkserialize/hkObjectResource.h"
#include "havok/hkserialize/hkPackfileData.h"
#include "havok/hkserialize/hkPackfileHeaderClass.h"
#include "havok/hkserialize/hkPackfileReader.h"
#include "havok/hkserialize/hkPackfileWriter.h"
#include "havok/hkserialize/hkResource.h"
#include "havok/hkserialize/hkStructureLayout.h"
#include "havok/hkserialize/hkTagfileReader.h"
#include "havok/hkserialize/hkTagfileWriter.h"
#include "havok/hkserialize/hkVersionPatchManager.h"
#include "havok/hkserialize/hkVersionRegistry.h"
#include "havok/hkserialize/hkVersionUtil.h"
#include "havok/hkserialize/hkXmlPackfileReader.h"
#include "havok/hkserialize/hkXmlPackfileWriter.h"

template<>
inline hkVersionRegistry & hkSingleton<hkVersionRegistry>::getInstance()
{
    return *s_instance;
}

template<>
inline hkVersionPatchManager & hkSingleton<hkVersionPatchManager>::getInstance()
{
    return *s_instance;
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Util\\hkSerializeUtil.cpp"

namespace
{
    int checkBinaryPackfilePlatform(hkBinaryPackfileReader * reader, hkStreamReader * streamIn, hkStringBuf & contentsVersion, hkSerializeUtil::ErrorDetails & detailsOut)
    {
#line 59
        HK_ASSERT(0x10c7adfe, reader && streamIn);
#line 61
        HK_ASSERT(0x3634cd2d, streamIn->seekTellSupported());
        int startPos = streamIn->tell();
        hkPackfileHeader header;
        if (reader->loadFileHeader(streamIn, &header) != HK_SUCCESS)
        {
            detailsOut.m_id = hkSerializeUtil::ErrorDetails::ERRORID_UNSUPPORTED_FORMAT;
            detailsOut.m_defaultMessage = "Could not load Havok binary header. Not a proper Havok binary file.";
#line 70
            HK_WARN(0x29b9f81c, detailsOut.m_defaultMessage.cString());
            return 0;
        }

        if (header.m_layoutRules[0] != hkStructureLayout::HostLayoutRules.m_bytesInPointer ||
            header.m_layoutRules[1] != hkStructureLayout::HostLayoutRules.m_littleEndian ||
            header.m_layoutRules[2] != hkStructureLayout::HostLayoutRules.m_reusePaddingOptimization ||
            header.m_layoutRules[3] != hkStructureLayout::HostLayoutRules.m_emptyBaseClassOptimization)
        {
            detailsOut.m_id = hkSerializeUtil::ErrorDetails::ERRORID_PACKFILE_PLATFORM;
            hkStringBuf msg;
            msg.printf(
                "Trying to load a Havok binary file that is not for this platform, the binary is [L%d%d%d%d], but this machine is [L%d%d%d%d].",
                header.m_layoutRules[0],
                header.m_layoutRules[1],
                header.m_layoutRules[2],
                header.m_layoutRules[3],
                hkStructureLayout::HostLayoutRules.m_bytesInPointer,
                hkStructureLayout::HostLayoutRules.m_littleEndian,
                hkStructureLayout::HostLayoutRules.m_reusePaddingOptimization,
                hkStructureLayout::HostLayoutRules.m_emptyBaseClassOptimization);
            detailsOut.m_defaultMessage = msg;
#line 88
            HK_WARN(0x7c28fe47, detailsOut.m_defaultMessage.cString());
            return 0;
        }

        contentsVersion = reader->getContentsVersion();
        streamIn->seek(startPos, hkStreamReader::STREAM_SET);
        return 1;
    }

    char const * skipSpaces(char const * s)
    {
        while (*s != '\0' && *s == ' ')
        {
            ++s;
        }
        return s;
    }

    int findTextValue(char const * text, char const * key, hkStringBuf & valueOut)
    {
        char const * pos = hkString::strStr(text, key);
        if (!pos)
        {
            return 0;
        }
        pos += hkString::strLen(key);
        pos = skipSpaces(pos);
        if (*pos != '=')
        {
            return 0;
        }
        ++pos;
        pos = skipSpaces(pos);
        if (*pos != '"')
        {
            return 0;
        }
        ++pos;
        char const * end = hkString::strChr(pos, '"');
        if (!end)
        {
            return 0;
        }
        valueOut.set(pos, static_cast<int>(end - pos));
        return 1;
    }

    int checkXmlPackfile(hkXmlPackfileReader * reader, hkStreamReader * streamIn, hkStringBuf & contentsVersion, hkSerializeUtil::ErrorDetails & detailsOut)
    {
#line 134
        HK_ASSERT(0x5bc66ef4, reader && streamIn);
        streamIn->setMark(128);
        char buf[128];
        streamIn->read(buf, 128);
        if (hkString::strStr(buf, "<hkpackfile ") || hkString::strStr(buf, "<hkpackfile>"))
        {
            hkStringBuf header(hkString::strStr(buf, "<hkpackfile"));
            hkStringBuf version;
            if (findTextValue(header.cString(), "classversion", version))
            {
                int classVersion = hkString::atoi(version.cString(), 0);
                switch (classVersion)
                {
                case 1:
                    contentsVersion = hkString::strDup("Havok-3.0.0");
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    if (!findTextValue(header.cString(), "contentsversion", contentsVersion))
                    {
                        contentsVersion = "Havok-3.1.0";
                    }
                    break;
                default:
                    detailsOut.m_id = hkSerializeUtil::ErrorDetails::ERRORID_UNSUPPORTED_FORMAT;
                    detailsOut.m_defaultMessage.printf("Could not load Havok binary header. Unsupported metadata version %d.", classVersion);
#line 170
                    HK_WARN(0x4842bb9b, detailsOut.m_defaultMessage.cString());
                    return 0;
                }
            }
            else
            {
                contentsVersion = "Havok-3.0.0";
            }
        }
        else
        {
            detailsOut.m_id = hkSerializeUtil::ErrorDetails::ERRORID_UNSUPPORTED_FORMAT;
            detailsOut.m_defaultMessage = "Could not load Havok binary header. Not a proper Havok XML file.";
#line 184
            HK_WARN(0x1bbdbb90, detailsOut.m_defaultMessage.cString());
            return 0;
        }

        if (streamIn->rewindToMark() != HK_SUCCESS)
        {
            detailsOut.m_id = hkSerializeUtil::ErrorDetails::ERRORID_READ_FAILED;
            detailsOut.m_defaultMessage = "Could not rewind after peeking at file header.";
#line 191
            HK_WARN(0x7c551f40, detailsOut.m_defaultMessage.cString());
            return 0;
        }
        return 1;
    }

    int checkPackfileVersion(char const * version)
    {
        char const * currentVersion = hkVersionUtil::getCurrentVersion();
        return version && (
            (!hkString::strStr(version, "-$$") && !hkString::strStr(currentVersion, "-$$")) ||
            hkString::strCmp(version, currentVersion) <= 0);
    }

    int checkPackfile(hkEnum<hkPackfileReader::FormatType, int> format, hkPackfileReader * reader, hkStreamReader * streamIn, hkSerializeUtil::ErrorDetails & detailsOut)
    {
#line 199
        HK_ASSERT(0x1374537f, reader && streamIn);
        hkStringBuf contentsVersion;
        if (format == hkPackfileReader::FORMAT_BINARY)
        {
            if (!checkBinaryPackfilePlatform(static_cast<hkBinaryPackfileReader *>(reader), streamIn, contentsVersion, detailsOut))
            {
                return 0;
            }
        }
        else if (format == hkPackfileReader::FORMAT_XML)
        {
            if (!checkXmlPackfile(static_cast<hkXmlPackfileReader *>(reader), streamIn, contentsVersion, detailsOut))
            {
                return 0;
            }
        }
        else
        {
#line 217
            HK_ASSERT(0x44529e59, false);
        }

        if (!checkPackfileVersion(contentsVersion.cString()))
        {
            detailsOut.m_id = hkSerializeUtil::ErrorDetails::ERRORID_VERSIONING_FAILED;
            detailsOut.m_defaultMessage.printf("Unsupported file version '%s'", contentsVersion.cString());
#line 223
            HK_WARN(0x2e9db16f, detailsOut.m_defaultMessage.cString());
            return 0;
        }
        return 1;
    }

    hkResource * loadPackfile(hkStreamReader * streamIn, hkEnum<hkPackfileReader::FormatType, int> format, hkSerializeUtil::ErrorDetails * detailsOut, hkClassNameRegistry const * classReg)
    {
#line 231
        HK_ASSERT(0x3ee48647, streamIn);
        hkRefPtr<hkPackfileReader> reader;
        switch (format)
        {
        case hkPackfileReader::FORMAT_BINARY:
            reader = new hkBinaryPackfileReader();
            break;
        case hkPackfileReader::FORMAT_XML:
            reader = new hkXmlPackfileReader();
            break;
        default:
#line 243
            HK_ASSERT2(0x6fe881f8, false, "Unknown stream format.");
            return HK_NULL;
        }
        reader->removeReference();

        HK_MONITOR_TIMER_LIST("LtLoadPackfile", "Stread objects");
        if (detailsOut)
        {
            if (!checkPackfile(format, reader, streamIn, *detailsOut))
            {
                HK_MONITOR_TIMER("lt");
                return HK_NULL;
            }
        }

        if (reader->loadEntireFile(streamIn) == HK_SUCCESS)
        {
            HK_MONITOR_TIMER("Stapply versioning");
            hkRefPtr<hkVersionRegistry> versionRegistry(&hkVersionRegistry::getInstance());
            if (classReg)
            {
                versionRegistry = new hkVersionRegistry();
                versionRegistry->removeReference();
#line 265
                HK_ASSERT(0x37e21c49, hkString::strCmp(hkVersionUtil::getCurrentVersion(), classReg->getName()) == 0);
                hkDynamicClassNameRegistry * reg = versionRegistry->getDynamicClassNameRegistry(hkVersionUtil::getCurrentVersion());
                if (reg)
                {
                    reg->merge(ValidatedClassNameRegistry(classReg));
                }
            }

            if (hkVersionUtil::updateToCurrentVersion(*reader, *versionRegistry) != HK_SUCCESS)
            {
                char const * msg = "Unable to version contents.";
                if (detailsOut)
                {
                    detailsOut->m_id = hkSerializeUtil::ErrorDetails::ERRORID_VERSIONING_FAILED;
                    detailsOut->m_defaultMessage = msg;
                }
#line 281
                HK_WARN(0x2ba02a15, msg);
                HK_MONITOR_TIMER("lt");
                return HK_NULL;
            }

            HK_MONITOR_TIMER("Stto resource");
            hkResource * res = reader->getPackfileData();
            res->addReference();
            return res;
        }
        else
        {
            char const * msg = "Unable to load from stream.";
            if (detailsOut)
            {
                detailsOut->m_id = hkSerializeUtil::ErrorDetails::ERRORID_READ_FAILED;
                detailsOut->m_defaultMessage = msg;
            }
#line 302
            HK_WARN(0x5ef4a321, msg);
        }

        HK_MONITOR_TIMER("lt");
        return HK_NULL;
    }

    void initVtablesOnly(hkArray<hkVariant> const & objects, hkTypeInfoRegistry const * typeReg)
    {
#line 310
        HK_ASSERT(0x2ba10d38, typeReg);
        for (int i = 0; i < objects.getSize(); ++i)
        {
            hkVariant const & v = objects[i];
#line 314
            HK_ASSERT(0x152146de, v.m_class && v.m_object);
            if (v.m_class->hasVtable())
            {
                hkTypeInfo const * ti = typeReg->getTypeInfo(v.m_class->getName());
                if (ti)
                {
                    hkTypeInfo::FinishFunction f = ti->getFinishFunction();
                    if (f)
                    {
                        f(v.m_object, 0);
                    }
                }
                else
                {
#line 326
                    HK_ASSERT2(0x46e961d7, false, "Found unregistered type '" << v.m_class->getName() << "'.");
                }
            }
        }
    }

    hkObjectResource * loadPackfileOnHeap(hkStreamReader * streamIn, hkEnum<hkPackfileReader::FormatType, int> format, hkSerializeUtil::ErrorDetails * detailsOut, hkClassNameRegistry const * classReg, hkTypeInfoRegistry const * typeReg)
    {
#line 334
        HK_ASSERT(0x7ffb037a, streamIn && typeReg);
        hkRefPtr<hkPackfileReader> reader;
        switch (format)
        {
        case hkPackfileReader::FORMAT_BINARY:
            reader = new hkBinaryPackfileReader();
            break;
        case hkPackfileReader::FORMAT_XML:
            reader = new hkXmlPackfileReader();
            break;
        default:
#line 346
            HK_ASSERT2(0x6fe881f8, false, "Unknown stream format.");
            return HK_NULL;
        }
        reader->removeReference();

        if (detailsOut)
        {
            if (!checkPackfile(format, reader, streamIn, *detailsOut))
            {
                return HK_NULL;
            }
        }

        if (reader->loadEntireFile(streamIn) == HK_SUCCESS)
        {
            hkRefPtr<hkVersionRegistry> versionRegistry(&hkVersionRegistry::getInstance());
            if (classReg)
            {
                versionRegistry = new hkVersionRegistry();
                versionRegistry->removeReference();
#line 365
                HK_ASSERT(0x37e21c49, hkString::strCmp(hkVersionUtil::getCurrentVersion(), classReg->getName()) == 0);
                hkDynamicClassNameRegistry * reg = versionRegistry->getDynamicClassNameRegistry(hkVersionUtil::getCurrentVersion());
                if (reg)
                {
                    reg->merge(ValidatedClassNameRegistry(classReg));
                }
            }
            else
            {
                classReg = hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry();
            }

            if (hkVersionUtil::updateToCurrentVersion(*reader, *versionRegistry) != HK_SUCCESS)
            {
                char const * msg = "Unable to version contents.";
                if (detailsOut)
                {
                    detailsOut->m_id = hkSerializeUtil::ErrorDetails::ERRORID_VERSIONING_FAILED;
                    detailsOut->m_defaultMessage = msg;
                }
#line 385
                HK_WARN(0x2ba02a15, msg);
                return HK_NULL;
            }

            hkPackfileData * data = reader->getPackfileData();
            char const * topLevelClassName = data->getContentsTypeName();
#line 393
            HK_ASSERT(0x523918b7, topLevelClassName);
#line 395
            HK_ASSERT(0x2293602a, classReg);
            hkVariant packfileObject;
            packfileObject.m_class = classReg->getClassByName(topLevelClassName);
#line 397
            HK_ASSERT(0x7a53efd4, packfileObject.m_class);
            packfileObject.m_object = data->getContentsPointer(topLevelClassName, HK_NULL);
#line 400
            HK_ASSERT(0x339540fe, packfileObject.m_object);

            initVtablesOnly(reader->getLoadedObjects(), typeReg);

            hkDataWorldNative world;
            world.setClassRegistry(classReg);
            world.setContents(packfileObject.m_object, *packfileObject.m_class);
            hkObjectResource * res = hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg);
            return res;
        }
        else
        {
            char const * msg = "Unable to load from stream.";
            if (detailsOut)
            {
                detailsOut->m_id = hkSerializeUtil::ErrorDetails::ERRORID_READ_FAILED;
                detailsOut->m_defaultMessage = msg;
            }
#line 417
            HK_WARN(0x5ef4a321, msg);
        }

        return HK_NULL;
    }

    int checkTagfileWorld(hkDataWorldDict & world, hkSerializeUtil::ErrorDetails & detailsOut, hkVersionPatchManager const & patchManager, hkClassNameRegistry const * classReg)
    {
        patchManager.recomputePatchDependencies();
        hkArray<hkDataClassImpl *> classes;
        world.findAllClasses(classes);
        for (int i = 0; i < classes.getSize(); ++i)
        {
            char const * name = classes[i]->getName();
            int version = classes[i]->getVersion();
            hkClass const * k = classReg->getClassByName(name);
            if (!k || k->getDescribedVersion() != version)
            {
                unsigned __int64 uid = patchManager.getUid(name, version);
                if (patchManager.getPatchIndex(uid) == -1)
                {
                    detailsOut.m_id = hkSerializeUtil::ErrorDetails::ERRORID_VERSIONING_FAILED;
                    detailsOut.m_defaultMessage.printf("Unable to version data of class %s, version 0x%p.", name, version);
#line 439
                    HK_WARN(0x371d81e7, detailsOut.m_defaultMessage.cString());
                    return 0;
                }
            }
        }
        return 1;
    }

    hkResource * loadTagfile(hkStreamReader * streamIn, hkEnum<hkTagfileReader::FormatType, int> format, hkSerializeUtil::ErrorDetails * detailsOut, hkClassNameRegistry const * classReg)
    {
#line 449
        HK_ASSERT(0x54f5ca1f, streamIn && classReg);
        hkRefPtr<hkTagfileReader> reader;
        switch (format)
        {
        case hkTagfileReader::FORMAT_BINARY:
            reader = new hkBinaryTagfileReader();
            break;
        default:
#line 458
            HK_ASSERT2(0x6fe881f9, false, "Unknown stream format.");
            return HK_NULL;
        }
        reader->removeReference();

        HK_MONITOR_TIMER_LIST("LtLoadTagfile", "Stread dataobjects");
        hkDataWorldDict world;
        reader->load(streamIn, world);
        HK_MONITOR_TIMER("Stapply patches");
        if (detailsOut)
        {
            if (!checkTagfileWorld(world, *detailsOut, hkSingleton<hkVersionPatchManager>::getInstance(), classReg))
            {
                HK_MONITOR_TIMER("lt");
                return HK_NULL;
            }
        }
        hkSingleton<hkVersionPatchManager>::getInstance().applyPatches(world, classReg);
        hkDataObject root = world.getContents();
        HK_MONITOR_TIMER("Stto resource");
        hkResource * res = hkDataObjectUtil::toResourceWithRegistry(root, classReg);
        HK_MONITOR_TIMER("lt");
        return res;
    }

    hkObjectResource * loadTagfileOnHeap(hkStreamReader * streamIn, hkEnum<hkTagfileReader::FormatType, int> format, hkSerializeUtil::ErrorDetails * detailsOut, hkClassNameRegistry const * classReg, hkTypeInfoRegistry const * typeReg)
    {
#line 485
        HK_ASSERT(0x73acde39, streamIn && classReg && typeReg);
        hkRefPtr<hkTagfileReader> reader;
        switch (format)
        {
        case hkTagfileReader::FORMAT_BINARY:
            reader = new hkBinaryTagfileReader();
            break;
        default:
#line 494
            HK_ASSERT2(0x3717afae, false, "Unknown stream format.");
            return HK_NULL;
        }
        reader->removeReference();

        hkDataWorldDict world;
        reader->load(streamIn, world);
        if (detailsOut)
        {
            if (!checkTagfileWorld(world, *detailsOut, hkSingleton<hkVersionPatchManager>::getInstance(), classReg))
            {
                return HK_NULL;
            }
        }
        hkSingleton<hkVersionPatchManager>::getInstance().applyPatches(world, classReg);
        hkDataObject root = world.getContents();
        hkObjectResource * res = hkDataObjectUtil::toObjectWithRegistry(root, classReg, typeReg);
        return res;
    }
}

ForwardingPackfileListerer::ForwardingPackfileListerer(hkPackfileWriter::AddObjectListener * listener, hkDataWorldNative & world)
    : m_listener(listener)
    , m_world(world)
{
}

hkDataObject ForwardingPackfileListerer::wrapObject(void * obj, hkClass const & klass) const
{
    if (obj)
    {
        return hkDataObject(m_world.wrapObject(obj, klass));
    }
    return hkDataObject(HK_NULL);
}

hkDataObject ForwardingPackfileListerer::addDataObjectCallback(hkDataObject const & obj)
{
    if (m_listener && !obj.isNull())
    {
        hkDataClass dataClass = obj.getClass();
        hkClass const * classFromRegistry = hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry()->getClassByName(dataClass.getName());
#line 535
        HK_ASSERT(0x7cf7a5d5, classFromRegistry->getDescribedVersion() == dataClass.getVersion());

        hkDataObject::Handle h = obj.getHandle();
        void * objPtr = const_cast<void *>(h.p0);
#line 538
        HK_ASSERT(0x18a97b2c, objPtr);
        hkClass const * klass = h.p1 ? reinterpret_cast<hkClass const *>(h.p1) : classFromRegistry;
        hkClass const * classPtr = klass;
#line 541
        HK_ASSERT(0x291e0e54, classPtr);

        m_listener->addObjectCallback(const_cast<void const * &>(objPtr), classPtr);
        if (objPtr != h.p0 || classPtr != klass)
        {
            return wrapObject(objPtr, *classPtr);
        }
    }
    return obj;
}

hkResource * hkSerializeUtil::load(hkStreamReader * stream)
{
    hkEnum<hkTagfileReader::FormatType, int> tagfileFormat = hkTagfileReader::detectFormat(stream);
    if (tagfileFormat > hkTagfileReader::FORMAT_UNKNOWN)
    {
        return loadTagfile(stream, tagfileFormat, HK_NULL, hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry());
    }
    else
    {
        hkEnum<hkPackfileReader::FormatType, int> packfileFormat = hkPackfileReader::detectFormat(stream);
        if (packfileFormat > hkPackfileReader::FORMAT_UNKNOWN)
        {
            return loadPackfile(stream, packfileFormat, HK_NULL, HK_NULL);
        }
    }
#line 575
    HK_WARN(0x5ef4a322, "Unable to detect format from stream.");
    return HK_NULL;
}

hkObjectResource * hkSerializeUtil::loadOnHeap(hkStreamReader * stream)
{
    hkEnum<hkTagfileReader::FormatType, int> tagfileFormat = hkTagfileReader::detectFormat(stream);
    if (tagfileFormat > hkTagfileReader::FORMAT_UNKNOWN)
    {
        return loadTagfileOnHeap(
            stream,
            tagfileFormat,
            HK_NULL,
            hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry(),
            hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry());
    }
    else
    {
        hkEnum<hkPackfileReader::FormatType, int> packfileFormat = hkPackfileReader::detectFormat(stream);
        if (packfileFormat > hkPackfileReader::FORMAT_UNKNOWN)
        {
            return loadPackfileOnHeap(
                stream,
                packfileFormat,
                HK_NULL,
                HK_NULL,
                hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry());
        }
    }
#line 594
    HK_WARN(0x4ff7204e, "Unable to detect format from stream.");
    return HK_NULL;
}

hkResource * hkSerializeUtil::loadWithDetails(hkStreamReader * stream, ErrorDetails & details, hkClassNameRegistry const * classReg)
{
    hkEnum<hkTagfileReader::FormatType, int> tagfileFormat = hkTagfileReader::detectFormat(stream);
    if (!classReg)
    {
        classReg = hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry();
    }
    if (tagfileFormat > hkTagfileReader::FORMAT_UNKNOWN)
    {
        return loadTagfile(stream, tagfileFormat, &details, classReg);
    }
    else
    {
        hkEnum<hkPackfileReader::FormatType, int> packfileFormat = hkPackfileReader::detectFormat(stream);
        if (packfileFormat > hkPackfileReader::FORMAT_UNKNOWN)
        {
            return loadPackfile(stream, packfileFormat, &details, classReg);
        }
    }
    details.m_id = ErrorDetails::ERRORID_UNSUPPORTED_FORMAT;
    details.m_defaultMessage = "Unable to detect format from stream.";
#line 619
    HK_WARN(0x5ef4a323, details.m_defaultMessage.cString());
    return HK_NULL;
}

hkObjectResource * hkSerializeUtil::loadOnHeapWithDetails(hkStreamReader * stream, ErrorDetails & details, hkClassNameRegistry const * classReg, hkTypeInfoRegistry const * typeReg)
{
    if (!classReg)
    {
        classReg = hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry();
    }
    if (!typeReg)
    {
        typeReg = hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry();
    }

    hkObjectResource * res = HK_NULL;
    hkEnum<hkPackfileReader::FormatType, int> packfileFormat = hkPackfileReader::FORMAT_UNKNOWN;
    hkEnum<hkTagfileReader::FormatType, int> tagfileFormat = hkTagfileReader::detectFormat(stream);
    if (tagfileFormat > hkTagfileReader::FORMAT_UNKNOWN)
    {
        res = loadTagfileOnHeap(stream, tagfileFormat, &details, classReg, typeReg);
    }
    else
    {
        packfileFormat = hkPackfileReader::detectFormat(stream);
        if (packfileFormat > hkPackfileReader::FORMAT_UNKNOWN)
        {
            res = loadPackfileOnHeap(stream, packfileFormat, &details, classReg, typeReg);
        }
    }

    if (tagfileFormat == hkTagfileReader::FORMAT_UNKNOWN && packfileFormat == hkPackfileReader::FORMAT_UNKNOWN)
    {
        details.m_id = ErrorDetails::ERRORID_UNSUPPORTED_FORMAT;
        details.m_defaultMessage = "Unable to detect format from stream.";
#line 652
        HK_WARN(0x6cdcf2cb, details.m_defaultMessage.cString());
        return HK_NULL;
    }

    if (!res)
    {
        details.m_id = ErrorDetails::ERRORID_NONHEAP_OBJECT;
        details.m_defaultMessage = "Found object with members that cannot clean up memory when destroyed.";
#line 659
        HK_WARN(0x32449b7c, details.m_defaultMessage.cString());
    }
    return res;
}

hkResource * hkSerializeUtil::load(char const * filename)
{
    hkIstream stream(filename);
    if (!stream.isOk())
    {
        return HK_NULL;
    }
    return load(stream.getStreamReader());
}

hkResource * hkSerializeUtil::load(void const * buf, int buflen)
{
    hkIstream stream(buf, buflen);
    return load(stream.getStreamReader());
}

hkObjectResource * hkSerializeUtil::loadOnHeap(char const * filename)
{
    hkIstream stream(filename);
    if (!stream.isOk())
    {
        return HK_NULL;
    }
    return loadOnHeap(stream.getStreamReader());
}

hkObjectResource * hkSerializeUtil::loadOnHeap(void const * buf, int buflen)
{
    hkIstream stream(buf, buflen);
    return loadOnHeap(stream.getStreamReader());
}

hkResult hkSerializeUtil::savePackfile(void const * object, hkClass const & klass, hkStreamWriter * writer, hkPackfileWriter::Options const & options, int binary, hkPackfileWriter::AddObjectListener * userListener)
{
    if (writer)
    {
        hkRefPtr<hkPackfileWriter> pw;
        if (binary)
        {
            pw = new hkBinaryPackfileWriter();
        }
        else
        {
            pw = new hkXmlPackfileWriter();
        }
        pw->removeReference();
        pw->setContents(object, klass, userListener);
        return pw->save(writer, options);
    }
    return HK_FAILURE;
}

hkResult hkSerializeUtil::saveTagfile(void const * object, hkClass const & klass, hkStreamWriter * writer, int binary, hkPackfileWriter::AddObjectListener * userListener)
{
    if (writer)
    {
        hkRefPtr<hkTagfileWriter> writerRef;
        if (binary)
        {
            writerRef = new hkBinaryTagfileWriter();
        }
        else
        {
            writerRef = new hkTextTagfileWriter();
        }
        writerRef->removeReference();
        hkDataWorldNative world;
        world.setContents(const_cast<void *>(object), klass);
        ForwardingPackfileListerer listener(userListener, world);
        return writerRef->save(world.getContents(), writer, &listener);
    }
    return HK_FAILURE;
}

hkResult hkSerializeUtil::saveTagfile(hkDataObject const & object, hkStreamWriter * writer, int binary)
{
    if (writer)
    {
        hkRefPtr<hkTagfileWriter> tw;
        if (binary)
        {
            tw = new hkBinaryTagfileWriter();
        }
        else
        {
            tw = new hkTextTagfileWriter();
        }
        tw->removeReference();
        return tw->save(object, writer, HK_NULL);
    }
    return HK_FAILURE;
}

#pragma pop_macro("__FILE_HAVOK__")
