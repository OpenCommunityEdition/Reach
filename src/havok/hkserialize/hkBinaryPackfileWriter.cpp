#define HK_LIBRARY_BUILD
#define HK_BINARY_PACKFILE_WRITER_INTERNAL

#include "havok/hkserialize/hkBinaryPackfileWriter.h"
#include "havok/hkbase/hkClassEnumClass.h"
#include "havok/hkbase/hkOArchive.h"
#include "havok/hkbase/hkSubStreamWriter.h"
#include "havok/hkserialize/hkPackfileHeaderClass.h"
#include "havok/hkserialize/hkPackfileSectionHeaderClass.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Packfile\\Binary\\hkBinaryPackfileWriter.cpp"

char const * const hkBinaryPackfileWriter::SECTION_TAG_CLASSNAMES = "__classnames__";

static void padUp(hkStreamWriter * stream, int align)
{
    int pos = stream->tell();
    hkInplaceArray<char, 32> padding(0);
    padding.setSize(align, -1);
    if (pos & (align - 1))
    {
        stream->write(padding.begin(), align - (pos & (align - 1)));
    }
}

static void saveFileHeader(hkPlatformObjectWriter & writer, hkStreamWriter * stream, hkPackfileWriter::Options const & options, int numSections)
{
    hkPackfileHeader header;
    header.m_userTag = options.m_userTag;
    header.m_fileVersion = 7;
    hkString::memCpy(header.m_layoutRules, &options.m_layout, 4);
    header.m_numSections = numSections;
    hkString::memSet(header.m_pad, -1, sizeof(header.m_pad));
    if (options.m_contentsVersion == HK_NULL)
    {
        hkPackfileWriter::getCurrentVersion(header.m_contentsVersion, sizeof(header.m_contentsVersion));
    }
    else
    {
        hkString::strNcpy(header.m_contentsVersion, options.m_contentsVersion, sizeof(header.m_contentsVersion));
    }
    hkRelocationInfo reloc;
    writer.writeObject(stream, &header, hkPackfileHeaderClass, reloc);
}

hkBinaryPackfileWriter::hkBinaryPackfileWriter()
{
    addSection(SECTION_TAG_CLASSNAMES);
    setSectionForClass(hkClassClass, SECTION_TAG_TYPES);
    setSectionForClass(hkClassMemberClass, SECTION_TAG_TYPES);
    setSectionForClass(hkClassEnumClass, SECTION_TAG_TYPES);
    setSectionForClass(hkClassEnumItemClass, SECTION_TAG_TYPES);
}

hkBinaryPackfileWriter::~hkBinaryPackfileWriter()
{
}

void hkBinaryPackfileWriter::fillSectionTags(SaveContext & context)
{
    hkArray<hkPackfileSectionHeader> & headers = context.m_sectionHeaders;
    headers.setSize(m_sectionTags.getSize());
    hkString::memSet(headers.begin(), -1, getArraySizeInBytes(headers));
    for (int i = 0; i < m_sectionTags.getSize(); ++i)
    {
        hkString::strNcpy(headers[i].m_sectionTag, m_sectionTags[i], sizeof(headers[i].m_sectionTag));
    }
}

void hkBinaryPackfileWriter::writeClassName(SaveContext & context, hkClass const & klass, int sectionStart)
{
    hkUint32 sig = klass.getSignature();
    if (context.m_byteSwap)
    {
        hkUint32 s = sig;
        char t0 = reinterpret_cast<char *>(&s)[0];
        reinterpret_cast<char *>(&s)[0] = reinterpret_cast<char *>(&s)[3];
        reinterpret_cast<char *>(&s)[3] = t0;
        char t1 = reinterpret_cast<char *>(&s)[1];
        reinterpret_cast<char *>(&s)[1] = reinterpret_cast<char *>(&s)[2];
        reinterpret_cast<char *>(&s)[2] = t1;
        sig = s;
    }
    char sigAndTab[5];
    sigAndTab[4] = '\t';
    *reinterpret_cast<hkUint32 *>(sigAndTab) = sig;
    context.m_stream->write(sigAndTab, sizeof(sigAndTab));
    char const * name = klass.getName();
    context.m_classNameOffsets.insert(name, context.m_stream->tell() - sectionStart);
    context.m_stream->write(name, hkString::strLen(name) + 1);
}

void hkBinaryPackfileWriter::writeAllObjects(SaveContext & context)
{
    {
        hkPackfileSectionHeader & sectionHeader = context.m_sectionHeaders[0];
        sectionHeader.m_absoluteDataStart = context.m_stream->tell();

        hkStringMap<int> writtenNames;
        hkClass const * builtinClasses[4] =
        {
            &hkClassClass,
            &hkClassMemberClass,
            &hkClassEnumClass,
            &hkClassEnumItemClass
        };

        for (int i = 0; i < 4; ++i)
        {
            writtenNames.insert(builtinClasses[i]->getName(), 1);
            writeClassName(context, *builtinClasses[i], sectionHeader.m_absoluteDataStart);
        }

        for (int i = 0; i < m_pendingWrites.getSize(); ++i)
        {
#line 199
            HK_ASSERT(0x0897fde3, m_pendingWrites[i].m_klass);
            if (writtenNames.hasKey(m_pendingWrites[i].m_klass->getName()))
            {
                continue;
            }
            writtenNames.insert(m_pendingWrites[i].m_klass->getName(), 1);
            writeClassName(context, *m_pendingWrites[i].m_klass, sectionHeader.m_absoluteDataStart);
        }

        padUp(context.m_stream, 16);
        int classNamesSize = context.m_stream->tell() - sectionHeader.m_absoluteDataStart;
        sectionHeader.m_localFixupsOffset = classNamesSize;
        sectionHeader.m_globalFixupsOffset = classNamesSize;
        sectionHeader.m_virtualFixupsOffset = classNamesSize;
        sectionHeader.m_exportsOffset = classNamesSize;
        sectionHeader.m_importsOffset = classNamesSize;
        sectionHeader.m_endOffset = classNamesSize;
    }

    context.m_writeLocations.setSize(m_pendingWrites.getSize());
    context.m_relocations.setSize(context.m_sectionHeaders.getSize());
    int typesSectionIndex = sectionTagToIndex(SECTION_TAG_TYPES);

    for (int sectionIndex = 1; sectionIndex < context.m_sectionHeaders.getSize(); ++sectionIndex)
    {
        hkPackfileSectionHeader & header = context.m_sectionHeaders[sectionIndex];
        header.m_absoluteDataStart = context.m_stream->tell();
        hkRelocationInfo fixups;

        if (context.m_options.m_writeMetaInfo || sectionIndex != typesSectionIndex)
        {
            for (int i = 0; i < m_pendingWrites.getSize(); ++i)
            {
                PendingWrite & w = m_pendingWrites[i];
#line 235
                HK_ASSERT(0x309db72b, w.m_sectionIndex != 0);
                if (w.m_sectionIndex == sectionIndex)
                {
                    void const * ptr = w.m_object;
                    hkClass const * klass = w.m_klass;
                    context.m_writeLocations[i].m_sectionIndex = sectionIndex;
                    context.m_writeLocations[i].m_offset = context.m_stream->tell() - header.m_absoluteDataStart;
                    if (klass)
                    {
                        context.m_objectWriter.writeObject(context.m_stream, ptr, *klass, fixups);
                    }
                    else
                    {
#line 250
                        HK_ASSERT2(0x44d609be, 0, "No class in requested write to a packfile section. Raw write will have to be performed.");
                        context.m_stream->write(w.m_object, w.m_offset);
                    }
                }
            }
        }
        else
        {
            for (int i = 0; i < m_pendingWrites.getSize(); ++i)
            {
                PendingWrite & w = m_pendingWrites[i];
#line 261
                HK_ASSERT(0x7216e4d5, w.m_sectionIndex != 0);
                if (w.m_sectionIndex == typesSectionIndex)
                {
                    context.m_writeLocations[i].m_sectionIndex = -1;
                    context.m_writeLocations[i].m_offset = -1;
                }
            }
        }

        for (int i = 0; i < fixups.m_local.getSize(); ++i)
        {
            fixups.m_local[i].m_fromOffset -= header.m_absoluteDataStart;
            fixups.m_local[i].m_toOffset -= header.m_absoluteDataStart;
        }

        for (int i = fixups.m_global.getSize() - 1; i >= 0; --i)
        {
            char const * name = m_imports.getWithDefault(fixups.m_global[i].m_toAddress, HK_NULL);
            if (name != HK_NULL)
            {
                hkRelocationInfo::Global & g = fixups.m_global[i];
#line 286
                HK_ASSERT2(0x68eb4f33, m_knownObjects.getWithDefault(fixups.m_global[i].m_toAddress, -1) < 0, "Object marked as imported, but is in file " << g.m_toAddress << " " << g.m_toClass->getName());
                hkRelocationInfo::Import & imp = fixups.m_imports.expandOne();
                imp.m_fromOffset = g.m_fromOffset - header.m_absoluteDataStart;
                imp.m_identifier = name;
                fixups.m_global.removeAt(i);
            }
        }

        if (0)
        {
            int i = 0;
            int outIndex = 0;
            for (; i < fixups.m_global.getSize(); ++i)
            {
                void const * toAddress = fixups.m_global[i].m_toAddress;
                int index = 0;
                if (m_knownObjects.get(toAddress, &index) == HK_SUCCESS)
                {
                    if (index != INDEX_IGNORE)
                    {
                        if (sectionIndex == static_cast<int>(m_pendingWrites[index].m_sectionIndex))
                        {
                            int fromOff = fixups.m_global[i].m_fromOffset - header.m_absoluteDataStart;
                            int toOffset = context.m_writeLocations[index].m_offset;
                            fixups.addLocal(fromOff, toOffset);
                        }
                        else
                        {
                            fixups.m_global[outIndex] = fixups.m_global[i];
                            outIndex++;
                        }
                    }
                }
                else
                {
#line 328
                    HK_ASSERT2(0x44d609be, 0, "Found a rogue pointer while writing a packfile section.");
                }
            }
            fixups.m_global.setSize(outIndex);
        }

        hkOArchive oa(context.m_stream, context.m_byteSwap);
        header.m_localFixupsOffset = context.m_stream->tell() - header.m_absoluteDataStart;
        oa.writeArrayGeneric(fixups.m_local.begin(), sizeof(int), fixups.m_local.getSize() * 2);
        padUp(context.m_stream, 16);

        header.m_globalFixupsOffset = context.m_stream->tell() - header.m_absoluteDataStart;
        context.m_stream->seek(fixups.m_global.getSize() * 3 * static_cast<int>(sizeof(int)), hkStreamWriter::STREAM_CUR);
        context.m_relocations[sectionIndex].m_global.swap(fixups.m_global);
        padUp(context.m_stream, 16);

        header.m_virtualFixupsOffset = context.m_stream->tell() - header.m_absoluteDataStart;
        context.m_stream->seek(fixups.m_finish.getSize() * 3 * static_cast<int>(sizeof(int)), hkStreamWriter::STREAM_CUR);
        context.m_relocations[sectionIndex].m_finish.swap(fixups.m_finish);
        padUp(context.m_stream, 16);

        header.m_exportsOffset = context.m_stream->tell() - header.m_absoluteDataStart;
        {
            hkPointerMap<void const *, char const *>::Iterator it = m_exports.getIterator();
            bool wroteExport = false;
            for (; m_exports.isValid(it); it = m_exports.getNext(it))
            {
                void const * ptr = m_exports.getKey(it);
                int index = m_knownObjects.getWithDefault(ptr, -1);
                if (index >= 0 && static_cast<int>(m_pendingWrites[index].m_sectionIndex) == sectionIndex)
                {
                    wroteExport = true;
                    char const * name = m_exports.getValue(it);
                    int offset = context.m_writeLocations[index].m_offset;
                    oa.write32(offset);
                    oa.writeRaw(name, hkString::strLen(name) + 1);
                    padUp(context.m_stream, 4);
                }
            }
            if (wroteExport)
            {
                oa.write32(-1);
                padUp(context.m_stream, 16);
            }
        }

        header.m_importsOffset = context.m_stream->tell() - header.m_absoluteDataStart;
        for (int i = 0; i < fixups.m_imports.getSize(); ++i)
        {
            hkRelocationInfo::Import & imp = fixups.m_imports[i];
            oa.write32(imp.m_fromOffset);
            oa.writeRaw(imp.m_identifier, hkString::strLen(imp.m_identifier) + 1);
            padUp(context.m_stream, 4);
        }
        if (fixups.m_imports.getSize() != 0)
        {
            oa.write32(-1);
            context.m_relocations[sectionIndex].m_imports.swap(fixups.m_imports);
            padUp(context.m_stream, 16);
        }

        header.m_endOffset = context.m_stream->tell() - header.m_absoluteDataStart;
    }
}

void hkBinaryPackfileWriter::doDeferredWrites(SaveContext & context, int startOffset)
{
    hkOArchive oa(context.m_stream, context.m_byteSwap);

    for (int sectionIndex = 0; sectionIndex < context.m_sectionHeaders.getSize(); ++sectionIndex)
    {
        {
            hkPackfileSectionHeader & header = context.m_sectionHeaders[sectionIndex];
            hkArray<hkRelocationInfo::Global> const & globals = context.m_relocations[sectionIndex].m_global;
            hkArray<unsigned int> fixups;
            fixups.setSize(globals.getSize() * 3, static_cast<unsigned int>(-1));
            for (int gi = 0, fi = 0; gi < globals.getSize(); ++gi)
            {
                int dstIndex = m_knownObjects.getWithDefault(globals[gi].m_toAddress, INDEX_ERROR);
                if (dstIndex >= 0 && context.m_writeLocations[dstIndex].m_sectionIndex >= 0)
                {
                    fixups[fi] = globals[gi].m_fromOffset - header.m_absoluteDataStart;
                    fixups[fi + 1] = context.m_writeLocations[dstIndex].m_sectionIndex;
                    fixups[fi + 2] = context.m_writeLocations[dstIndex].m_offset;
                    fi += 3;
                }
            }
            context.m_stream->seek(header.m_absoluteDataStart + header.m_globalFixupsOffset, hkStreamWriter::STREAM_SET);
            oa.writeArray32u(fixups.begin(), fixups.getSize());
        }

        {
            hkPackfileSectionHeader & header = context.m_sectionHeaders[sectionIndex];
            hkArray<hkRelocationInfo::Finish> const & virtualFixups = context.m_relocations[sectionIndex].m_finish;
            hkArray<unsigned int> fixups;
            fixups.setSize(virtualFixups.getSize() * 3);
            for (int gi = 0, fi = 0; gi < virtualFixups.getSize(); ++gi, fi += 3)
            {
                fixups[fi] = virtualFixups[gi].m_fromOffset - header.m_absoluteDataStart;
                fixups[fi + 1] = 0;
                fixups[fi + 2] = context.m_classNameOffsets.getWithDefault(virtualFixups[gi].m_className, -1);
#line 445
                HK_ASSERT2(0x585dc0dc, fixups[fi+2] != hkUint32(-1), "A fixup is corrupt during packfile write.");
            }
            context.m_stream->seek(header.m_absoluteDataStart + header.m_virtualFixupsOffset, hkStreamWriter::STREAM_SET);
            oa.writeArray32u(fixups.begin(), fixups.getSize());
        }
    }

    context.m_stream->seek(startOffset, hkStreamWriter::STREAM_SET);
    for (int i = 0; i < context.m_sectionHeaders.getSize(); ++i)
    {
        hkRelocationInfo reloc;
        context.m_objectWriter.writeObject(context.m_stream, &context.m_sectionHeaders[i], hkPackfileSectionHeaderClass, reloc);
    }

    context.m_stream->seek(24, hkStreamWriter::STREAM_SET);
    hkStructureLayout const structLayout = context.m_objectWriter.getLayout();
    hkBool const doByteSwap = structLayout.getRules().m_littleEndian != hkStructureLayout::HostLayoutRules.m_littleEndian;
    hkOArchive hArchive(context.m_stream, doByteSwap);
    hArchive.write32(context.m_writeLocations[m_contentsIndex].m_sectionIndex);
    hArchive.write32(context.m_writeLocations[m_contentsIndex].m_offset);
#line 469
    HK_ASSERT(0x1961cd92, hkString::strCmp(m_pendingWrites[m_contentsClassPWIndex].m_klass->getName(),"hkClass") == 0);
    hkClass const * contentsClass = static_cast<hkClass const *>(m_pendingWrites[m_contentsClassPWIndex].m_object);
    hArchive.write32(0);
    hArchive.write32(context.m_classNameOffsets.getWithDefault(contentsClass->getName(), -1));
}

hkResult hkBinaryPackfileWriter::save(hkStreamWriter * writer, Options const & options)
{
    SaveContext context(options);
    hkSubStreamWriter subStream(writer);
    hkStreamWriter * stream = &subStream;
    context.m_stream = stream;

    fillSectionTags(context);
    saveFileHeader(context.m_objectWriter, context.m_stream, options, context.m_sectionHeaders.getSize());
    int sectionHeadersOffset = stream->tell();
    stream->seek(getArraySizeInBytes(context.m_sectionHeaders), hkStreamWriter::STREAM_CUR);

    writeAllObjects(context);
    int endOffset = stream->tell();
    doDeferredWrites(context, sectionHeadersOffset);
    stream->seek(endOffset, hkStreamWriter::STREAM_SET);
    return HK_SUCCESS;
}
