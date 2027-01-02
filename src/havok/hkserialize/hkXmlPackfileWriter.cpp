/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_XML_PACKFILE_WRITER_INTERNAL
#include "havok\hkserialize\hkXmlPackfileWriter.h"

#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkOArchive.h"
#include "havok/hkbase/hkClassEnumClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Packfile\\Xml\\hkXmlPackfileWriter.cpp"

static int s_fileVersion = 7;

/* ---------- public code */

hkXmlPackfileWriter::hkXmlPackfileWriter()
{
    addSection(SECTION_TAG_TYPES);
    setSectionForClass(hkClassClass, SECTION_TAG_TYPES);
    setSectionForClass(hkClassMemberClass, SECTION_TAG_TYPES);
    setSectionForClass(hkClassEnumClass, SECTION_TAG_TYPES);
    setSectionForClass(hkClassEnumItemClass, SECTION_TAG_TYPES);
}

int PackfileNameFromAddress::nameFromAddress(void const * addr, char * buf, int bufSize)
{
    int id = 0;
    if (addr != HK_NULL)
    {
        while (void const * replacement = m_replacements.getWithDefault(addr, HK_NULL))
        {
            addr = replacement;
        }
        char const * importName = m_imports.getWithDefault(addr, HK_NULL);
        if (importName != HK_NULL)
        {
            hkString::strNcpy(buf, "@", bufSize);
            hkString::strNcpy(buf + 1, importName, bufSize - 1);
            return hkString::strLen(buf);
        }
        id = m_names.getWithDefault(addr, -1);
        if (id == -1)
        {
            if (m_knownObjects.getWithDefault(addr, 0) == -1)
            {
                id = 0;
            }
            else
            {
                id = m_names.getSize() + 1;
                m_names.insert(addr, id);
            }
        }
    }
    if (id != 0)
    {
        return hkString::snprintf(buf, bufSize, "#%04i", id);
    }
    else
    {
        hkString::strNcpy(buf, "null", bufSize);
        return 4;
    }
}

int savePendingData(
    hkXmlObjectWriter & writer,
    hkStreamWriter * stream,
    hkOstream & ostream,
    hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator> & pendingWrites,
    int index,
    int sectionIndex,
    hkSerializeMultiMap<void const *, int> & references,
    hkPointerMap<void const *, char const *, hkContainerHeapAllocator> & exports,
    PackfileNameFromAddress & nameFromAddress,
    hkPointerMap<unsigned long, int, hkContainerHeapAllocator> & saved)
{
    if (saved.hasKey(index))
    {
        return 1;
    }
    hkPackfileWriter::PendingWrite & pending = pendingWrites[index];
    char name[256];
    nameFromAddress.nameFromAddress(pending.m_originalObject, name, sizeof(name));
    if (pending.m_sectionIndex == sectionIndex)
    {
        saved.insert(index, 1);
        int refIndex = references.getFirstIndex(pending.m_originalObject);
        while (refIndex != -1)
        {
            int targetIndex = references.getValue(refIndex);
            char targetName[256];
            nameFromAddress.nameFromAddress(pendingWrites[targetIndex].m_originalObject, targetName, sizeof(targetName));
            if (savePendingData(writer, stream, ostream, pendingWrites, targetIndex, sectionIndex, references, exports, nameFromAddress, saved))
            {
                refIndex = references.removeByIndex(pending.m_originalObject, refIndex);
            }
            else
            {
                refIndex = references.getNextIndex(refIndex);
            }
        }
        char sigStr[11];
        hkString::snprintf(sigStr, sizeof(sigStr), "%#08x", pending.m_class->getSignature(0));
        char const * attrs[5];
        int nAttrs = 0;
        attrs[nAttrs++] = "signature";
        attrs[nAttrs++] = sigStr;
        {
            char const * exportName = exports.getWithDefault(pending.m_object, HK_NULL);
            if (exportName != HK_NULL)
            {
                attrs[nAttrs++] = "export";
                attrs[nAttrs++] = exportName;
            }
        }
        attrs[nAttrs++] = HK_NULL;
        writer.writeObjectWithElement(stream, pending.m_object, *pending.m_class, name, attrs);
        ostream.printf("\n");
        return 1;
    }
    else if (hkString::strCmp(name, "null") == 0)
    {
        saved.insert(index, 0);
        return 1;
    }
    return 0;
}

hkResult hkXmlPackfileWriter::save(hkStreamWriter * stream, Options const & options)
{
    PackfileNameFromAddress packNames(m_knownObjects, m_replacements, m_imports);
    hkXmlObjectWriter writer(packNames);
    int secIdx = sectionTagToIndex(SECTION_TAG_TYPES);
    if (options.m_writeMetaInfo == false)
    {
        for (int pendingIndex = 0; pendingIndex < m_pendingWrites.getSize(); ++pendingIndex)
        {
            PendingWrite & pw = m_pendingWrites[pendingIndex];
            if (pw.m_sectionIndex == secIdx)
            {
                if (!(m_contentsIndex != pendingIndex) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x56f54de3, "m_contentsPtrPWIndex != pendingIndex", __FILE_HAVOK__, 131))
                {
                    __debugbreak();
                }
                packNames.ignore(pw.m_originalObject);
                if (pw.m_originalObject != pw.m_object)
                {
                    packNames.ignore(pw.m_object);
                }
            }
        }
    }
    hkOstream out(stream);
    out.printf("<?xml version=\"1.0\" encoding=\"ascii\"?>\n");
    {
        char versionBuffer[32];
        char const * vStr = options.m_contentsVersion;
        if (vStr == HK_NULL)
        {
            getCurrentVersion(versionBuffer, sizeof(versionBuffer));
            vStr = versionBuffer;
        }
        if (!(m_contentsIndex >= 0 && m_contentsIndex < m_pendingWrites.getSize() && m_pendingWrites[m_contentsIndex].m_originalObject != HK_NULL) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x56f54de2, "m_contentsPtrPWIndex >=0 && m_contentsPtrPWIndex < m_pendingWrites.getSize() && m_pendingWrites[m_contentsPtrPWIndex].m_origPointer != HK_NULL", __FILE_HAVOK__, 153))
        {
            __debugbreak();
        }
        char objectName[256];
        packNames.nameFromAddress(m_pendingWrites[m_contentsIndex].m_originalObject, objectName, sizeof(objectName));
        out.printf("<hkpackfile classversion=\"%d\" contentsversion=\"%s\" toplevelobject=\"%s\">\n",
            s_fileVersion, vStr, objectName);
    }
    writer.adjustIndent(1);
    for (int i = 0; i < m_skippedObjects.getSize(); ++i)
    {
        hkVariant & v = m_skippedObjects[i];
        out.printf("\t<!-- Skipped %s at address %p -->\n", v.m_class->getName(), v.m_object);
    }
    hkPointerMap<unsigned long, int> written;
    for (int sectionIndex = 0; sectionIndex < m_sectionTags.getSize(); ++sectionIndex)
    {
        if (options.m_writeMetaInfo || sectionIndex != secIdx)
        {
            out.printf("\n\t<hksection name=\"%s\">\n", m_sectionTags[sectionIndex]);
            writer.adjustIndent(1);
            for (int pendingIndex = m_pendingWrites.getSize() - 1; pendingIndex >= 0; --pendingIndex)
            {
                savePendingData(writer, stream, out, m_pendingWrites, pendingIndex, sectionIndex, m_references, m_exports, packNames, written);
            }
            writer.adjustIndent(-1);
            out.printf("\n\t</hksection>");
        }
    }
    writer.adjustIndent(-1);
    out.printf("\n\n</hkpackfile>\n");
    return HK_SUCCESS;
}

/* ---------- private code */
