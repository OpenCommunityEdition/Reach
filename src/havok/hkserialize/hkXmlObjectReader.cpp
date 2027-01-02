/* ---------- headers */

#define HK_LIBRARY_BUILD
#include "havok\hkserialize\hkXmlObjectReader.h"

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkIStream.h"
#include "havok/hkbase/hkStreamReader.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkserialize/hkRelocationInfo.h"
#include "havok/hkserialize/hkXmlParser.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Serialize\\Xml\\hkXmlObjectReader.cpp"

#define HK_XML_ASSERT2(id, cond, condStr, msg) \
    do { \
        if (!(cond)) \
        { \
            char buf[512]; \
            hkErrStream ostr(buf, sizeof(buf)); \
            ostr << condStr << "\n"; \
            ostr << msg; \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, buf, __FILE_HAVOK__, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

/* ---------- definitions */

namespace
{
    void * addByteOffset(void * p, int offset)
    {
        return static_cast<char *>(p) + offset;
    }

    struct Buffer
    {
        enum Pad
        {
            PAD_1 = 1,
            PAD_4 = 4,
            PAD_16 = 16
        };

        Buffer(hkArray<char> & buf)
            : m_buf(buf)
        {
        }

        int reserve(int numBytes, Pad pad)
        {
            int offset = m_buf.getSize();
            int size = (offset + numBytes + (pad - 1)) & ~(pad - 1);
            m_buf.setSize(size, 0);
            m_buf.setSizeUnchecked(offset);
            return offset;
        }

        void advance(int numBytes, Pad pad)
        {
            int size = (m_buf.getSize() + numBytes + (pad - 1)) & ~(pad - 1);
#line 74
            HK_ASSERT2(0x12402f4c, size <= m_buf.getCapacity(), "Overflowing XML write buffer capacity, will cause resize.");
            m_buf.setSizeUnchecked(size);
        }

        void * pointerAt(int offset)
        {
#line 80
            HK_ASSERT2(0x6c591289, offset <= m_buf.getSize(), "Offset of pointer not within XML buffer range.");
            return m_buf.begin() + offset;
        }

        hkArray<char> & m_buf;
    };

    struct XmlObjectReader_DummyArray
    {
        void * m_data;
        int m_size;
        int m_capacityAndFlags;
    };

    struct XmlObjectReader_DummyHomogeneousArray
    {
        hkClass const * m_type;
        void * m_data;
        int m_size;
    };

    template<typename T>
    T & lookupMember(void * p)
    {
        return *static_cast<T *>(p);
    }
}

/* ---------- prototypes */

hkResult readClassBody(
    hkClass const & klass,
    int baseOffset,
    Buffer & buffer,
    hkXmlParser::StartElement * startElement,
    hkXmlParser & parser,
    hkStreamReader * reader,
    hkRelocationInfo & reloc,
    hkStringMap<void *> * nameToObject);

hkResult extractCstring(
    int offset,
    hkStringBuf const & text,
    Buffer & buffer,
    hkRelocationInfo & reloc);

hkBool isSpace(int c);
int getNumElementsInMember(hkClassMember const & member);
hkResult readSinglePodMember(hkClassMember::Type type, void * data, hkIstream & stream);
int extractText(hkXmlParser & parser, hkStreamReader * reader, hkXmlParser::StartElement * start, bool canonicalize, hkStringBuf & text);
hkResult consumeEndElement(hkXmlParser & parser, hkStreamReader * reader, hkXmlParser::StartElement * start);
int loadSimpleArray(hkClassMember const & member, hkStringBuf const & text, Buffer & buffer, hkRelocationInfo & reloc);
void skipDataForPartialReflected(hkClass const & klass, hkClassMember const * member, hkXmlParser & parser, hkXmlParser::StartElement * start, hkStreamReader * reader);
int readEmbeddedHomogeneousClass(
    hkXmlParser & parser,
    hkStreamReader * reader,
    hkXmlParser::StartElement * start,
    Buffer & classBuffer,
    Buffer & dataBuffer,
    hkRelocationInfo & reloc,
    hkStringMap<void *> * nameToObject);
void eatMarker(hkStreamReader * reader, char const * marker);

/* ---------- globals */

/* ---------- public code */

hkXmlObjectReader::hkXmlObjectReader(hkXmlParser * parser, hkStringMap<void *> * nameToObject)
    : m_parser(parser),
      m_nameToObject(nameToObject)
{
    if (parser != HK_NULL)
    {
        m_parser->addReference();
    }
    else
    {
        m_parser = new hkXmlParser();
    }
}

hkXmlObjectReader::~hkXmlObjectReader()
{
    m_parser->removeReference();
}

int hkXmlObjectReader::readObject(hkStreamReader * reader, void * buf, int bufLen, hkClass const & klass, hkRelocationInfo & reloc)
{
    hkArray<char> array;
    array.reserve(bufLen);
    if (readObject(reader, array, klass, reloc) == HK_SUCCESS && array.getSize() <= bufLen)
    {
        hkString::memCpy(buf, array.begin(), array.getSize());
        return array.getSize();
    }
    return -1;
}

hkResult hkXmlObjectReader::readObject(hkStreamReader * reader, hkArray<char> & buf, hkClass const & klass, hkRelocationInfo & reloc)
{
#line 998
    HK_ASSERT2(0x5412ce0d, reader->markSupported(), "Stream needs to support marking");
    Buffer buffer(buf);
    hkResult result = HK_FAILURE;
    hkXmlParser::Node * node;
    while (m_parser->nextNode(&node, reader) == HK_SUCCESS)
    {
        if (hkXmlParser::StartElement * start = node->asStart())
        {
            if (start->m_name == "hkobject")
            {
                int startOffset = buffer.reserve(klass.getObjectSize(), Buffer::PAD_16);
                buffer.advance(klass.getObjectSize(), Buffer::PAD_16);
                reloc.addFinish(startOffset, klass.getName());
                result = readClassBody(klass, startOffset, buffer, start, *m_parser, reader, reloc, m_nameToObject);
            }
            else
            {
#line 1016
                HK_ASSERT2(0x5ae0b569, 0, "Unknown tag " << start->m_name);
            }
        }
        else if (hkXmlParser::Characters * characters = node->asCharacters())
        {
            characters->canonicalize(HK_NULL);
#line 1022
            HK_XML_ASSERT2(0x742a0073, characters->m_text.getLength() == 0, "characters->text.getLength()==0", "unexpected characters" << start->m_name);
        }
        else if (hkXmlParser::EndElement * end = node->asEnd())
        {
#line 1027
            HK_ASSERT2(0x46a5a10e, 0, "unexpected end node" << end->m_name);
        }
        else
        {
#line 1031
            HK_ERROR(0x6a858ec3, "Unknown element type returned from XML parser.");
        }
        delete node;
        break;
    }
    return result;
}

hkResult readClassBody(
    hkClass const & klass,
    int baseOffset,
    Buffer & buffer,
    hkXmlParser::StartElement * startElement,
    hkXmlParser & parser,
    hkStreamReader * reader,
    hkRelocationInfo & reloc,
    hkStringMap<void *> * nameToObject)
{
    hkXmlParser::Node * node;
    while (parser.nextNode(&node, reader) == HK_SUCCESS)
    {
        if (hkXmlParser::StartElement * start = node->asStart())
        {
#line 493
            HK_XML_ASSERT2(0x3acc8f13, start->m_name == "hkparam", "startElement->name == \"hkparam\"", "XML element starts with " << start->m_name << ", not with the expected 'hkparam'.");
            char const * paramName = start->getAttribute("name", HK_NULL);
#line 495
            HK_ASSERT2(0x3bbb5581, paramName != HK_NULL, "XML element missing 'name' attribute.");
            hkClassMember const * member = klass.getMemberByName(paramName);
            if (member == HK_NULL)
            {
#line 500
                HK_WARN(0x28cd8bfc, "Unknown member '" << klass.getName() << "::" << paramName << "'. Ignoring it.");
                hkXmlParser::Tree tree;
                parser.expandNode(start, tree, reader);
                continue;
            }
            switch (member->getType())
            {
                case hkClassMember::TYPE_BOOL:
                case hkClassMember::TYPE_CHAR:
                case hkClassMember::TYPE_INT8:
                case hkClassMember::TYPE_UINT8:
                case hkClassMember::TYPE_INT16:
                case hkClassMember::TYPE_UINT16:
                case hkClassMember::TYPE_INT32:
                case hkClassMember::TYPE_UINT32:
                case hkClassMember::TYPE_INT64:
                case hkClassMember::TYPE_UINT64:
                case hkClassMember::TYPE_REAL:
                case hkClassMember::TYPE_VECTOR4:
                case hkClassMember::TYPE_QUATERNION:
                case hkClassMember::TYPE_MATRIX3:
                case hkClassMember::TYPE_ROTATION:
                case hkClassMember::TYPE_QSTRANSFORM:
                case hkClassMember::TYPE_MATRIX4:
                case hkClassMember::TYPE_TRANSFORM:
                case hkClassMember::TYPE_ULONG:
                case hkClassMember::TYPE_HALF:
                {
                    hkStringBuf text;
                    extractText(parser, reader, start, true, text);
                    hkIstream istream(text.cString(), text.getLength());
                    void * ptr = buffer.pointerAt(baseOffset + member->getOffset());
                    int numAdded = getNumElementsInMember(*member);
                    int memberSize = member->getSizeInBytes() / numAdded;
                    for (int k = 0; k < numAdded; ++k)
                    {
                        readSinglePodMember(member->getType(), ptr, istream);
                        ptr = addByteOffset(ptr, memberSize);
                    }
                    break;
                }
                case hkClassMember::TYPE_ZERO:
                {
                    break;
                }
                case hkClassMember::TYPE_CSTRING:
                case hkClassMember::TYPE_STRINGPTR:
                {
                    hkStringBuf text;
                    if (extractText(parser, reader, start, false, text))
                    {
                        extractCstring(baseOffset + member->getOffset(), text, buffer, reloc);
                    }
                    break;
                }
                case hkClassMember::TYPE_POINTER:
                case hkClassMember::TYPE_FUNCTIONPOINTER:
                {
                    if (member->getType() == hkClassMember::TYPE_POINTER && member->getSubType() == hkClassMember::TYPE_CHAR)
                    {
                        hkStringBuf text;
                        if (extractText(parser, reader, start, false, text))
                        {
                            extractCstring(baseOffset + member->getOffset(), text, buffer, reloc);
                        }
                    }
                    else
                    {
                        hkStringBuf text;
                        extractText(parser, reader, start, true, text);
                        int numAdded = 0;
                        int numElements = getNumElementsInMember(*member);
                        int elemSize = member->getSizeInBytes() / numElements;
                        int memberOffset = baseOffset + member->getOffset();
                        int begin = 0;
                        int j;
                        for (j = 0; numAdded < numElements && j < text.getLength(); ++j)
                        {
                            if (isSpace(text[j]))
                            {
                                if (begin != j)
                                {
                                    hkLocalArray<char> token(j - begin + 1);
                                    hkString::memCpy(token.begin(), text.cString() + begin, j - begin);
                                    token.setSize(j - begin + 1);
                                    token[j - begin] = '\0';
                                    reloc.addImport(memberOffset + numAdded * elemSize, token.begin());
                                    numAdded++;
                                }
                                begin = j + 1;
                                continue;
                            }
                        }
                        if (begin != text.getLength())
                        {
                            if (numAdded < numElements)
                            {
                                reloc.addImport(memberOffset + numAdded * elemSize, text.cString() + begin);
                                numAdded++;
                            }
                            else
                            {
#line 601
                                HK_WARN(0x7635e7cf, "Too many initializers for " << klass.getName() << "::" << member->getName());
                            }
                        }
                    }
                    break;
                }
                case hkClassMember::TYPE_ARRAY:
                case hkClassMember::TYPE_INPLACEARRAY:
                case hkClassMember::TYPE_SIMPLEARRAY:
                {
                    int numElements = -1;
                    int arrayDataOffset = buffer.reserve(0, Buffer::PAD_1);
                    if (member->getSubType() == hkClassMember::TYPE_STRUCT)
                    {
                        char const * numElementsString = start->getAttribute("numelements", HK_NULL);
#line 617
                        HK_ASSERT2(0x3cbc5582, numElementsString != 0, "Could not find 'numelements' attribute in an array of structs.");
                        numElements = hkString::atoi(numElementsString, 0);
                        {
                            hkClass const * elemClass = member->getClass();
                            if (elemClass != HK_NULL)
                            {
                                int elemSize = elemClass->getObjectSize();
                                buffer.reserve(elemSize * numElements, Buffer::PAD_16);
                                buffer.advance(elemSize * numElements, Buffer::PAD_16);
                                for (int i = 0; i < numElements; ++i)
                                {
                                    hkXmlParser::Node * snode = HK_NULL;
                                    parser.nextNode(&snode, reader);
                                    readClassBody(*elemClass, arrayDataOffset + i * elemSize, buffer, snode->asStart(), parser, reader, reloc, nameToObject);
                                    delete snode;
                                }
                            }
                            else
                            {
                                skipDataForPartialReflected(klass, member, parser, start, reader);
                            }
                        }
                    }
                    else if (member->getSubType() == hkClassMember::TYPE_ENUM || member->getSubType() == hkClassMember::TYPE_FLAGS)
                    {
#line 641
                        HK_ASSERT2(0x3cbc5583, 0, "Arrays of enums/flags not supported in XML reader yet.");
                    }
                    else if (member->getArrayType() == hkClassMember::TYPE_CSTRING || member->getArrayType() == hkClassMember::TYPE_STRINGPTR)
                    {
                        char const * numElementsString = start->getAttribute("numelements", HK_NULL);
#line 647
                        HK_ASSERT2(0x3cbc5582, numElementsString != 0, "Could not find 'numelements' attribute in an array of c-strings.");
                        numElements = hkString::atoi(numElementsString, 0);
                        buffer.reserve(numElements * 4, Buffer::PAD_16);
                        buffer.advance(numElements * 4, Buffer::PAD_16);
                        for (int i = 0; i < numElements; ++i)
                        {
                            hkXmlParser::Node * snode = HK_NULL;
                            parser.nextNode(&snode, reader);
#line 655
                            HK_XML_ASSERT2(0x3acc8f13, snode->asStart() && snode->asStart()->m_name == "hkcstring", "snode->asStart() && snode->asStart()->name == \"hkcstring\"", "Expected <hkcstring>");
                            hkStringBuf text;
                            if (extractText(parser, reader, start, false, text))
                            {
                                extractCstring(arrayDataOffset + i * 4, text, buffer, reloc);
                            }
                            delete snode;
                            parser.nextNode(&snode, reader);
#line 665
                            HK_XML_ASSERT2(0x3acc8f13, snode->asEnd() && snode->asEnd()->m_name == "hkcstring", "snode->asEnd() && snode->asEnd()->name == \"hkcstring\"", "Expected </hkcstring>");
                            delete snode;
                        }
                    }
                    else if (member->getSubType() == hkClassMember::TYPE_VOID)
                    {
                        skipDataForPartialReflected(klass, member, parser, start, reader);
                        numElements = 0;
                    }
                    else
                    {
                        bool canonicalize = member->getSubType() != hkClassMember::TYPE_STRUCT;
                        hkStringBuf text;
                        extractText(parser, reader, start, canonicalize, text);
                        numElements = loadSimpleArray(*member, text, buffer, reloc);
                    }
#line 681
                    HK_ASSERT(0x7ede835a, numElements >= 0);
                    XmlObjectReader_DummyArray & dummy = lookupMember<XmlObjectReader_DummyArray>(buffer.pointerAt(baseOffset + member->getOffset()));
                    dummy.m_data = HK_NULL;
                    dummy.m_size = numElements;
                    if (numElements > 0)
                    {
                        reloc.addLocal(baseOffset + member->getOffset(), arrayDataOffset);
                    }
                    if (member->getType() != hkClassMember::TYPE_SIMPLEARRAY)
                    {
                        dummy.m_capacityAndFlags = numElements | 0x80000000;
                    }
                    break;
                }
                case hkClassMember::TYPE_ENUM:
                {
                    hkStringBuf text;
                    extractText(parser, reader, start, false, text);
                    if (text.getLength() != 0)
                    {
                        hkClassEnum const & eType = member->getEnumType();
                        int enumVal = 0;
                        if (eType.getValueOfName(text.cString(), &enumVal) != HK_SUCCESS)
                        {
#line 708
                            HK_WARN(0x555b54ab, "Invalid enum string '" << text.cString() << "' found for '" << eType.getName() << "' in member '" << member->getName());
                        }
                        member->setEnumValue(buffer.pointerAt(baseOffset + member->getOffset()), enumVal);
                    }
                    break;
                }
                case hkClassMember::TYPE_STRUCT:
                {
                    for (int i = 0; i < getNumElementsInMember(*member); ++i)
                    {
                        hkXmlParser::Node * snode = HK_NULL;
                        parser.nextNode(&snode, reader);
                        hkXmlParser::StartElement * structStart = snode->asStart();
                        if (structStart != HK_NULL)
                        {
#line 723
                            HK_XML_ASSERT2(0x48b01b1e, structStart != HK_NULL && (structStart->m_name == "struct" || structStart->m_name == "hkobject"), "structStart != HK_NULL && (structStart->name == \"struct\" || structStart->name == \"hkobject\")", "Parse error, expected <struct> or <hkobject> after " << start->m_name);
                            {
                                hkClass const * structClass = member->getClass();
                                if (structClass != HK_NULL)
                                {
                                    int structOffset = baseOffset + member->getOffset() + i * member->getStructClass().getObjectSize();
                                    readClassBody(member->getStructClass(), structOffset, buffer, structStart, parser, reader, reloc, nameToObject);
                                    delete snode;
                                }
                                else
                                {
                                    skipDataForPartialReflected(klass, member, parser, structStart, reader);
                                }
                            }
                        }
                        else
                        {
                            parser.putBack(snode);
                            break;
                        }
                    }
                    break;
                }
                case hkClassMember::TYPE_HOMOGENEOUSARRAY:
                {
                    int numElements = -1;
                    char const * numElementsString = start->getAttribute("numelements", HK_NULL);
#line 748
                    HK_ASSERT2(0x3cbc5582, numElementsString != HK_NULL, "Could not find 'numelements' attribute in homogenous array.");
                    numElements = hkString::atoi(numElementsString, 0);
                    hkXmlParser::Node * snode = HK_NULL;
                    hkResult res = parser.nextNode(&snode, reader);
#line 752
                    HK_ASSERT2(0x076ed43d, res == HK_SUCCESS, "Xml parser error, expected homogeneous array data in node '" << start->m_name << "'.");
#line 755
                    HK_XML_ASSERT2(0x076ed43e, (numElements > 0 && snode->m_type != hkXmlParser::END_ELEMENT) || (numElements == 0 && snode->m_type == hkXmlParser::END_ELEMENT), "(numElements > 0 && snode->type != hkXmlParser::END_ELEMENT) || (numElements == 0 && snode->type == hkXmlParser::END_ELEMENT)", "Xml parser error, expected homogeneous array of " << numElements << " items in node '" << start->m_name << "'.");
                    parser.putBack(snode);
                    if (snode->m_type == hkXmlParser::END_ELEMENT)
                    {
#line 759
                        HK_ASSERT2(0x076ed43d, numElements == 0, "Xml parser error, expected homogeneous array data of " << numElements << " items in node '" << start->m_name << "'.");
                        break;
                    }
#line 762
                    HK_ASSERT2(0x076ed43e, numElements > 0, "Xml parser error, expect no homogeneous array data in node '" << start->m_name << "'.");
                    hkClass const * cls = HK_NULL;
                    hkLocalArray<char> localArr(1024);
                    Buffer elemBuf(localArr);
                    if (snode->m_type == hkXmlParser::START_ELEMENT)
                    {
                        int classOffset = readEmbeddedHomogeneousClass(parser, reader, start, elemBuf, buffer, reloc, nameToObject);
                        cls = static_cast<hkClass const *>(elemBuf.pointerAt(0));
                        reloc.addLocal(baseOffset + member->getOffset(), classOffset);
                    }
                    else if (snode->m_type == hkXmlParser::CHARACTERS)
                    {
                        hkStringBuf id;
                        extractText(parser, reader, start, true, id);
#line 780
                        HK_ASSERT(0x456de543, nameToObject && nameToObject->hasKey(id.cString()));
                        cls = static_cast<hkClass const *>(nameToObject->getWithDefault(id.cString(), HK_NULL));
                        reloc.addImport(baseOffset + member->getOffset(), id.cString());
                    }
                    else
                    {
#line 786
                        HK_ASSERT2(0x076ed43f, false, "Xml parser error, found unknown node type. Expected homogeneous array data of " << numElements << " items in node '" << start->m_name << "'.");
                    }
                    int memberSize = cls->getObjectSize();
                    int arrOff = buffer.reserve(0, Buffer::PAD_1);
                    buffer.reserve(memberSize * numElements, Buffer::PAD_16);
                    buffer.advance(memberSize * numElements, Buffer::PAD_16);
                    for (int i = 0; i < numElements; ++i)
                    {
                        hkXmlParser::Node * enode = HK_NULL;
                        parser.nextNode(&enode, reader);
                        readClassBody(*cls, arrOff + i * memberSize, buffer, enode->asStart(), parser, reader, reloc, nameToObject);
                        delete enode;
                    }
                    XmlObjectReader_DummyHomogeneousArray & arrData = lookupMember<XmlObjectReader_DummyHomogeneousArray>(buffer.pointerAt(baseOffset + member->getOffset()));
                    arrData.m_type = HK_NULL;
                    arrData.m_data = HK_NULL;
                    arrData.m_size = numElements;
                    if (numElements > 0)
                    {
                        reloc.addLocal(baseOffset + member->getOffset() + 4, arrOff);
                    }
                    break;
                }
                case hkClassMember::TYPE_VARIANT:
                {
                    hkStringBuf text;
                    extractText(parser, reader, start, true, text);
                    int spaceIdx = text.indexOf(' ');
                    if (spaceIdx != -1)
                    {
                        int offset = baseOffset + member->getOffset();
                        hkStringBuf slice(text);
                        slice.slice(0, spaceIdx);
                        reloc.addImport(offset, slice.cString());
                        slice = text;
                        slice.chompStart(spaceIdx + 1);
                        reloc.addImport(offset + 4, slice.cString());
                    }
                    break;
                }
                case hkClassMember::TYPE_FLAGS:
                {
                    hkStringBuf text;
                    extractText(parser, reader, start, false, text);
                    if (text.getLength() != 0)
                    {
                        hkClassEnum const & enType = member->getEnumType();
                        hkArray<char> flagsBuf;
                        flagsBuf.setSize(text.getLength() + 1);
                        hkString::strNcpy(flagsBuf.begin(), text.cString(), text.getLength() + 1);
                        char * cur = flagsBuf.begin();
                        int mask = 0;
                        while (cur != HK_NULL)
                        {
                            char * next = HK_NULL;
                            char * sep = const_cast<char *>(hkString::strChr(cur, '|'));
                            if (sep != HK_NULL)
                            {
                                *sep = '\0';
                                next = sep + 1;
                            }
                            if (*cur >= '0' && *cur <= '9')
                            {
                                int rawBits = hkString::atoi(cur, 0);
                                if (rawBits != 0)
                                {
                                    char const * suffix = "'.";
                                    for (int i = 0; i < enType.getNumItems(); ++i)
                                    {
                                        if (enType.getItem(i).getValue() & rawBits)
                                        {
                                            suffix = "'. Some bits conflict with reflected bits.";
                                            break;
                                        }
                                    }
#line 863
                                    HK_WARN(0x555b54ac, "Unreflected bits found in flags - using them anyway. '" << cur << "' found for '" << enType.getName() << "' in member '" << member->getName() << suffix);
                                }
                                mask |= rawBits;
                            }
                            else
                            {
                                int bitVal = 0;
                                if (enType.getValueOfName(cur, &bitVal) == HK_SUCCESS)
                                {
                                    mask |= bitVal;
                                }
                                else
                                {
#line 878
                                    HK_WARN(0x555b54ab, "Invalid flag string '" << cur << "' found for '" << enType.getName() << "' in member '" << member->getName());
                                }
                            }
                            cur = next;
                        }
                        member->setEnumValue(buffer.pointerAt(baseOffset + member->getOffset()), mask);
                    }
                    break;
                }
                default:
                {
#line 889
                    HK_ASSERT2(0x58b01b1f, 0, "Found unknown (or unhandled) class member type in XML read.");
                    break;
                }
            }
            if (consumeEndElement(parser, reader, start) == HK_FAILURE)
            {
                delete node;
                break;
            }
        }
        else
        {
            hkXmlParser::EndElement * end = node->asEnd();
            if (end != HK_NULL && startElement != HK_NULL && end->m_name == startElement->m_name)
            {
                delete node;
                return HK_SUCCESS;
            }
        }
        delete node;
    }
    return HK_FAILURE;
}

hkResult extractCstring(int offset, hkStringBuf const & text, Buffer & buffer, hkRelocationInfo & reloc)
{
    if (text.getLength() != 1 || text[0] != '\0')
    {
        int size = text.getLength() + 1;
        int bufOffset = buffer.reserve(size, Buffer::PAD_16);
        hkString::memCpy(buffer.pointerAt(bufOffset), text.cString(), size);
        reloc.addLocal(offset, bufOffset);
        buffer.advance(size, Buffer::PAD_16);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkBool isSpace(int c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

int getNumElementsInMember(hkClassMember const & member)
{
    int count = member.getCstyleArraySize();
    return count ? count : 1;
}

hkResult readSinglePodMember(hkClassMember::Type type, void * data, hkIstream & stream)
{
    switch (type)
    {
        case hkClassMember::TYPE_BOOL:
        {
            hkBool * b = static_cast<hkBool *>(data);
            stream >> *b;
            break;
        }
        case hkClassMember::TYPE_CHAR:
        {
            char * c = static_cast<char *>(data);
            stream.read(c, 1);
            break;
        }
        case hkClassMember::TYPE_INT8:
        {
            hkInt8 * ptr = static_cast<hkInt8 *>(data);
            int value;
            stream >> value;
            *ptr = static_cast<hkInt8>(value);
            break;
        }
        case hkClassMember::TYPE_UINT8:
        {
            hkUint8 * ptr = static_cast<hkUint8 *>(data);
            int value;
            stream >> value;
            *ptr = static_cast<hkUint8>(value);
            break;
        }
        case hkClassMember::TYPE_INT16:
        {
            hkInt16 * p = static_cast<hkInt16 *>(data);
            stream >> *p;
            break;
        }
        case hkClassMember::TYPE_UINT16:
        {
            hkUint16 * p = static_cast<hkUint16 *>(data);
            stream >> *p;
            break;
        }
        case hkClassMember::TYPE_INT32:
        {
            int * p = static_cast<int *>(data);
            stream >> *p;
            break;
        }
        case hkClassMember::TYPE_UINT32:
        {
            unsigned int * p = static_cast<unsigned int *>(data);
            stream >> *p;
            break;
        }
        case hkClassMember::TYPE_INT64:
        {
            __int64 * p = static_cast<__int64 *>(data);
            stream >> *p;
            break;
        }
        case hkClassMember::TYPE_UINT64:
        {
            unsigned __int64 * p = static_cast<unsigned __int64 *>(data);
            stream >> *p;
            break;
        }
        case hkClassMember::TYPE_ULONG:
        {
            unsigned __int64 v;
            stream >> v;
            *static_cast<hkUlong *>(data) = static_cast<hkUlong>(v);
            break;
        }
        case hkClassMember::TYPE_REAL:
        {
            float * p = static_cast<float *>(data);
            stream >> *p;
            break;
        }
        case hkClassMember::TYPE_HALF:
        {
            hkHalf * ptr = static_cast<hkHalf *>(data);
            float value;
            stream >> value;
            *ptr = value;
            break;
        }
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        {
            float * v = static_cast<float *>(data);
            stream >> v[0] >> v[1] >> v[2] >> v[3];
            break;
        }
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        {
            float * m = static_cast<float *>(data);
            hkString::memSet(m, 0, 48);
            stream >> m[0] >> m[1] >> m[2];
            stream >> m[4] >> m[5] >> m[6];
            stream >> m[8] >> m[9] >> m[10];
            break;
        }
        case hkClassMember::TYPE_QSTRANSFORM:
        {
            float * q = static_cast<float *>(data);
            stream >> q[0] >> q[1] >> q[2];
            stream >> q[4] >> q[5] >> q[6] >> q[7];
            stream >> q[8] >> q[9] >> q[10];
            q[11] = 0.0f;
            q[3] = 0.0f;
            break;
        }
        case hkClassMember::TYPE_MATRIX4:
        {
            float * m = static_cast<float *>(data);
            stream >> m[0] >> m[1] >> m[2] >> m[3];
            stream >> m[4] >> m[5] >> m[6] >> m[7];
            stream >> m[8] >> m[9] >> m[10] >> m[11];
            stream >> m[12] >> m[13] >> m[14] >> m[15];
            break;
        }
        case hkClassMember::TYPE_TRANSFORM:
        {
            float * t = static_cast<float *>(data);
            stream >> t[0] >> t[1] >> t[2];
            stream >> t[4] >> t[5] >> t[6];
            stream >> t[8] >> t[9] >> t[10];
            stream >> t[12] >> t[13] >> t[14];
            t[11] = 0.0f;
            t[7] = 0.0f;
            t[3] = 0.0f;
            t[15] = 1.0f;
            break;
        }
        default:
        {
#line 279
            HK_ERROR(0x19fca9ad, "Class member unknown / unhandled: " << type);
            break;
        }
    }
    return stream.isOk() ? HK_SUCCESS : HK_FAILURE;
}

int extractText(hkXmlParser & parser, hkStreamReader * reader, hkXmlParser::StartElement * start, bool canonicalize, hkStringBuf & text)
{
    int ret = 1;
    hkXmlParser::Node * node = HK_NULL;
    parser.nextNode(&node, reader);
    if (hkXmlParser::Characters * chars = node->asCharacters())
    {
        if (canonicalize)
        {
            chars->canonicalize("(),");
        }
        text = static_cast<char const *>(chars->m_text);
        ret = chars->m_text.cString() != HK_NULL;
        delete node;
    }
    else if (node->asEnd())
    {
        parser.putBack(node);
    }
    else
    {
#line 307
        HK_ASSERT2(0x6cc04e1a, 0, "Parse error, expected characters after " << start->m_name);
    }
    return ret;
}

hkResult consumeEndElement(hkXmlParser & parser, hkStreamReader * reader, hkXmlParser::StartElement * start)
{
    hkResult ret = HK_SUCCESS;
    hkXmlParser::Node * endNode = HK_NULL;
    parser.nextNode(&endNode, reader);
    hkXmlParser::EndElement * endElem = endNode->asEnd();
    if (endElem == HK_NULL || endElem->m_name != start->m_name)
    {
#line 320
        HK_XML_ASSERT2(0x4cadab61, endElem != HK_NULL, "end != HK_NULL", "Parse error, expected end element for " << start->m_name);
#line 321
        HK_XML_ASSERT2(0x2c0e93cf, endElem->m_name == start->m_name, "end->name == start->name", "Mismatched end element for " << start->m_name);
        ret = HK_FAILURE;
    }
    delete endNode;
    return ret;
}

int loadSimpleArray(hkClassMember const & member, hkStringBuf const & text, Buffer & buffer, hkRelocationInfo & reloc)
{
    int numElements = 0;
    hkClassMember::Type type = member.getArrayType();
    switch (type)
    {
        case hkClassMember::TYPE_BOOL:
        case hkClassMember::TYPE_CHAR:
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16:
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ULONG:
        case hkClassMember::TYPE_HALF:
        {
            int elemSize = member.getArrayMemberSize();
            hkIstream istream(text.cString(), text.getLength());
            int off = buffer.reserve(elemSize, Buffer::PAD_1);
            while (readSinglePodMember(type, buffer.pointerAt(off), istream) == HK_SUCCESS)
            {
                numElements++;
                buffer.advance(elemSize, Buffer::PAD_1);
                off = buffer.reserve(elemSize, Buffer::PAD_1);
            }
            break;
        }
        case hkClassMember::TYPE_ZERO:
        {
            break;
        }
        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        case hkClassMember::TYPE_VARIANT:
        {
            int wordStart = 0;
            for (int i = 0; i < text.getLength(); ++i)
            {
                if (isSpace(text[i]))
                {
                    if (wordStart != i)
                    {
                        hkLocalArray<char> token(i - wordStart + 1);
                        hkString::memCpy(token.begin(), text.cString() + wordStart, i - wordStart);
                        token.setSize(i - wordStart + 1);
                        token[i - wordStart] = '\0';
                        int offset = buffer.reserve(4, Buffer::PAD_1);
                        reloc.addImport(offset, token.begin());
                        buffer.advance(4, Buffer::PAD_1);
                        numElements++;
                    }
                    wordStart = i + 1;
                    continue;
                }
            }
            if (wordStart != text.getLength())
            {
                int offset = buffer.reserve(4, Buffer::PAD_1);
                reloc.addImport(offset, text.cString() + wordStart);
                buffer.advance(4, Buffer::PAD_1);
                numElements++;
            }
            if (type == hkClassMember::TYPE_VARIANT)
            {
#line 408
                HK_ASSERT2(0x3bfa0c3d, (numElements & 1) == 0, "Corrupt variant array");
                numElements /= 2;
            }
            break;
        }
        default:
        {
#line 423
            HK_ASSERT2(0x6cc0400a, 0, "Load simple array called on a member that is not a simple array.");
            break;
        }
    }
    buffer.reserve(0, Buffer::PAD_16);
    buffer.advance(0, Buffer::PAD_16);
    return numElements;
}

void skipDataForPartialReflected(hkClass const & klass, hkClassMember const * member, hkXmlParser & parser, hkXmlParser::StartElement * start, hkStreamReader * reader)
{
    int nesting = 1;
    int warned = 0;
    hkXmlParser::Node * node = HK_NULL;
    while (parser.nextNode(&node, reader) == HK_SUCCESS && node != HK_NULL)
    {
        switch (node->m_type)
        {
            case hkXmlParser::START_ELEMENT:
            {
                nesting++;
                break;
            }
            case hkXmlParser::END_ELEMENT:
            {
                nesting--;
                if (nesting == 0)
                {
                    parser.putBack(node);
                    return;
                }
                break;
            }
            case hkXmlParser::CHARACTERS:
            {
                if (!warned)
                {
#line 459
                    HK_WARN(0x28cd8bfd, "Found data for non-reflected '" << klass.getName() << "::" << member->getName() << "'. Ignoring it.");
                    warned = 1;
                }
                break;
            }
            default:
            {
#line 466
                HK_ASSERT(0x18cb354d, 0);
                break;
            }
        }
        delete node;
        node = HK_NULL;
    }
#line 472
    HK_WARN(0x28cd8bfe, "Parse error?");
}

int readEmbeddedHomogeneousClass(
    hkXmlParser & parser,
    hkStreamReader * reader,
    hkXmlParser::StartElement * start,
    Buffer & classBuffer,
    Buffer & dataBuffer,
    hkRelocationInfo & reloc,
    hkStringMap<void *> * nameToObject)
{
    int objOffset = -1;
    hkXmlParser::Node * classNode = HK_NULL;
    parser.nextNode(&classNode, reader);
    hkXmlParser::StartElement * elemStart = classNode->asStart();
    char const * nameId = elemStart ? elemStart->getAttribute("class", HK_NULL) : HK_NULL;
    {
#line 922
        HK_XML_ASSERT2(0x0576de34, elemStart && nameId && hkString::strCmp("hkClass", nameId) == 0, "classStart && klassName && hkString::strCmp(\"hkClass\", klassName) == 0", "Parse error, expected homogeneous class object.");
        hkRelocationInfo classReloc;
        classBuffer.reserve(hkClassClass.getObjectSize(), Buffer::PAD_16);
        classBuffer.advance(hkClassClass.getObjectSize(), Buffer::PAD_16);
        hkResult result = readClassBody(hkClassClass, 0, classBuffer, elemStart, parser, reader, classReloc, nameToObject);
#line 929
        HK_ASSERT2(0x43e32345, result == HK_SUCCESS, "Unable to read embedded class for homogenous array");
        int itemSize = classBuffer.reserve(0, Buffer::PAD_16);
        objOffset = dataBuffer.reserve(itemSize, Buffer::PAD_16);
        dataBuffer.advance(itemSize, Buffer::PAD_16);
        hkString::memCpy(dataBuffer.pointerAt(objOffset), classBuffer.pointerAt(0), itemSize);
        {
            int i;
            for (i = 0; i < classReloc.m_local.getSize(); ++i)
            {
                hkRelocationInfo::Local & loc = classReloc.m_local[i];
                reloc.addLocal(loc.m_fromOffset + objOffset, loc.m_toOffset + objOffset);
            }
            for (i = 0; i < classReloc.m_global.getSize(); ++i)
            {
                hkRelocationInfo::Global & global = classReloc.m_global[i];
                void * target = global.m_toAddress;
                reloc.addGlobal(global.m_fromOffset + objOffset, target, global.m_toClass, false);
            }
            for (i = 0; i < classReloc.m_finish.getSize(); ++i)
            {
                hkRelocationInfo::Finish & fin = classReloc.m_finish[i];
                reloc.addFinish(fin.m_fromOffset + objOffset, fin.m_className);
            }
            for (i = 0; i < classReloc.m_imports.getSize(); ++i)
            {
                hkRelocationInfo::Import & imp = classReloc.m_imports[i];
                reloc.addImport(imp.m_fromOffset + objOffset, imp.m_identifier);
            }
        }
        classReloc.applyLocalAndGlobal(classBuffer.pointerAt(0));
        delete classNode;
    }
    return objOffset;
}

hkResult hkXmlObjectReader::readRaw(hkStreamReader * reader, void * buf, int bufLen)
{
    eatMarker(reader, "<![CDATA[");
    hkResult result = base64read(reader, buf, bufLen);
    if (result == HK_SUCCESS)
    {
        eatMarker(reader, "]]>");
    }
    return result;
}

void eatMarker(hkStreamReader * reader, char const * marker)
{
    char const * cur = marker;
    while (true)
    {
        int c = reader->readChar();
#line 1046
        HK_ASSERT(0x5e1b58b1, c != -1);
        if (!isSpace(c))
        {
#line 1049
            HK_ASSERT2(0x3d92ea88, c == *cur, "Eat marker broken in XML reader.");
            ++cur;
            break;
        }
    }
    while (*cur)
    {
        int c = reader->readChar();
#line 1057
        HK_ASSERT2(0x2f41c29e, c != -1, "Eat marker broken in XML reader.");
#line 1058
        HK_ASSERT2(0x3ceebe22, c == *cur, "Eat marker broken in XML reader.");
        ++cur;
    }
}

hkResult hkXmlObjectReader::base64read(hkStreamReader * sr, void * buf, int decodedLength)
{
#line 1076
    HK_ASSERT2(0x5412ce0d, sr->markSupported(), "Stream needs to support marking");
    static unsigned char const s_decodeTable[128] =
    {
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,  62, 255, 255, 255,  63,
         52,  53,  54,  55,  56,  57,  58,  59,  60,  61, 255, 255, 255, 255, 255, 255,
        255,   0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,
         15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25, 255, 255, 255, 255, 255,
        255,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,  36,  37,  38,  39,  40,
         41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51, 255, 255, 255, 255, 255,
    };

    unsigned char * dst = static_cast<unsigned char *>(buf);
    int remSize[3] = { 0, 2, 3 };
    int outLen[4] = { 0, 0, 1, 2 };
    int encodedLength = (decodedLength / 3) * 4 + remSize[decodedLength % 3];
    int inIdx = 0;
    unsigned char quad[4] = { 0 };
    while (encodedLength > 0)
    {
        unsigned char c;
        if (sr->read(&c, 1) != 1)
        {
            return HK_FAILURE;
        }
        if (s_decodeTable[c & 0x7f] != 0xffu)
        {
            encodedLength--;
            quad[inIdx++] = s_decodeTable[c];
            if (inIdx == 4)
            {
                inIdx = 0;
                dst[0] = static_cast<unsigned char>((quad[0] << 2) | (quad[1] >> 4));
                dst[1] = static_cast<unsigned char>((quad[1] << 4) | (quad[2] >> 2));
                dst[2] = static_cast<unsigned char>((quad[2] << 6) | quad[3]);
                dst += 3;
                quad[0] = quad[1] = quad[2] = quad[3] = 0;
            }
        }
    }
    while (sr->isOk())
    {
        sr->setMark(1);
        unsigned char c = 0;
        sr->read(&c, 1);
        if (c != '=')
        {
            sr->rewindToMark();
            break;
        }
    }
    if (inIdx != 0)
    {
        unsigned char out[3];
        out[0] = static_cast<unsigned char>((quad[0] << 2) | (quad[1] >> 4));
        out[1] = static_cast<unsigned char>((quad[1] << 4) | (quad[2] >> 2));
        out[2] = static_cast<unsigned char>((quad[2] << 6) | quad[3]);
        for (int i = 0; i < outLen[inIdx]; ++i)
        {
            dst[i] = out[i];
        }
    }
    return HK_SUCCESS;
}

/* ---------- private code */
