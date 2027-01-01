/* ---------- headers */

#define HK_LIBRARY_BUILD
#include "havok\hkserialize\hkXmlObjectWriter.h"

#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkOArchive.h"
#include "havok/hkserialize/hkRelocationInfo.h"
#include "havok/hkbase/hkRadixSort.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Serialize\\Xml\\hkXmlObjectWriter.cpp"

/* ---------- public code */

hkObjectWriter::hkObjectWriter()
{
}

void hkObjectWriter::operator delete(void * ptr)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(ptr);
    hkMemoryRouter::getInstance().heap().blockFree(ptr, object->m_memSizeAndFlags);
}

int hkXmlObjectWriter::SequentialNameFromAddress::nameFromAddress(void const * address, char * buffer, int size)
{
    int id = m_names.getWithDefault(address, 0);
    if (!id)
    {
        id = m_names.getSize();
        m_names.insert(address, m_names.getSize() + 1);
    }
    return hkString::snprintf(buffer, size, "#%04i", id);
}

hkXmlObjectWriter::hkXmlObjectWriter(NameFromAddress & names)
    : m_names(names)
{
    m_indent.pushBack(0);
    m_indent.popBack();
}

void adjustIndent(hkArray<char> & in, int delta)
{
#line 63
    HK_ASSERT2(0x766ac26b, in.getSize() + delta >= 0, "XML writer indentation underflowed.");
    in.setSize(in.getSize() + delta + 1, '\t');
    in.back() = 0;
    in.popBack();
}

void increaseIndent(hkArray<char> & in)
{
    adjustIndent(in, 1);
}

void decreaseIndent(hkArray<char> & in)
{
    adjustIndent(in, -1);
}

void hkXmlObjectWriter::adjustIndent(int delta)
{
    ::adjustIndent(m_indent, delta);
}

void hkXmlObjectWriter::beginElement(hkStreamWriter * writer, char const * name, char const * const * attributes, hkBool indent)
{
    if (indent)
    {
        writer->write("\n", 1);
        writer->write(m_indent.begin(), m_indent.getSize());
    }
    hkOstream stream(writer);
    stream.printf("<%s", name);
    if (attributes)
    {
        for (int i = 0; attributes[i]; i += 2)
        {
            stream.printf(" %s=\"%s\"", attributes[i], attributes[i + 1]);
        }
    }
    stream.printf(">");
    adjustIndent(1);
}

void hkXmlObjectWriter::endElement(hkStreamWriter * writer, char const * name, hkBool indent)
{
    adjustIndent(-1);
    if (indent)
    {
        writer->write("\n", 1);
        writer->write(m_indent.begin(), m_indent.getSize());
    }
    writer->write("</", 2);
    writer->write(name, hkString::strLen(name));
    writer->write(">", 1);
}

hkResult hkXmlObjectWriter::base64write(hkStreamWriter * writer, void const * data, int size)
{
    hkUint8 const * bytes = static_cast<hkUint8 const *>(data);
    char const base64[] =
    {
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q',
        'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h',
        'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y',
        'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/'
    };
    hkOArchive oa(writer, true);
    int lineCount = 19;
    while (size > 0)
    {
        hkUint8 input[3] = { 0 };
        char output[4];
        int numBytes = size >= 3 ? 3 : size;
        hkString::memCpy(input, bytes, numBytes);
        bytes += numBytes;
        size -= numBytes;
        output[0] = base64[input[0] >> 2];
        output[1] = base64[((input[0] << 4) & 0x30) | (input[1] >> 4)];
        output[2] = base64[((input[1] << 2) & 0x3c) | (input[2] >> 6)];
        output[3] = base64[input[2] & 0x3f];
        if (numBytes >= 3)
        {
            oa.writeRaw(output, 4);
        }
        else
        {
            switch (numBytes)
            {
            case 1:
                output[2] = output[3] = '=';
                oa.writeRaw(output, 4);
                break;
            case 2:
                output[3] = '=';
                oa.writeRaw(output, 4);
            }
            break;
        }
        if (--lineCount == 0)
        {
            oa.writeRaw("\n", 1);
            lineCount = 19;
        }
        if (writer->isOk() == false)
        {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}

hkResult hkXmlObjectWriter::writeRaw(hkStreamWriter * writer, void const * data, int size)
{
    hkOstream os(writer);
    os.printf("\n%s<hkrawdata size=\"%i\"><![CDATA[\n", m_indent.begin(), size);
    hkResult r = base64write(writer, data, size);
    os.printf("\n]]></hkrawdata>");
    return r;
}

hkResult hkXmlObjectWriter::writeObjectWithElement(hkStreamWriter * writer, void const * object, hkClass const & klass, char const * name, char const * const * attributes)
{
    int numAttributes = 0;
    if (attributes)
    {
        for (; attributes[numAttributes]; ++numAttributes)
        {
        }
    }
    hkArray<char const *> attrs;
    attrs.reserve(numAttributes + 5);
    if (name)
    {
        attrs.pushBackUnchecked("name");
        attrs.pushBackUnchecked(name);
    }
    attrs.pushBackUnchecked("class");
    attrs.pushBackUnchecked(klass.getName());
    if (attributes)
    {
        hkString::memCpy(attrs.expandByUnchecked(numAttributes), attributes, numAttributes * sizeof(char const *));
    }
    attrs.pushBackUnchecked(HK_NULL);
    beginElement(writer, "hkobject", attrs.begin(), true);
    hkRelocationInfo relocations;
    writeObject(writer, object, klass, relocations);
    endElement(writer, "hkobject", true);
    return writer->isOk() ? HK_SUCCESS : HK_FAILURE;
}

int xmlObjectWriter_getNumElementsInMember(hkClassMember const & member)
{
    int size = member.getCstyleArraySize();
    return size ? size : 1;
}

hkResult writeCstring(char const * string, hkOstream & stream)
{
    if (string)
    {
        char const * start = string;
        char const * p = start;
        while (*p)
        {
            if (*p <= 20 || *p >= 127)
            {
                stream.write(start, int(p - start));
                stream.printf("&#%u;", hkUint8(*p));
                start = p + 1;
            }
            else
            {
                switch (*p)
                {
                case '<':
                case '>':
                case '&':
                case '"':
                case '\'':
                {
                    stream.write(start, int(p - start));
                    start = p + 1;
                    char const * entities[] = { "<&lt;", ">&gt;", "&&amp;", "\"&quot;", "'&apos;", HK_NULL };
                    for (int i = 0; entities[i]; ++i)
                    {
                        if (entities[i][0] == *p)
                        {
                            char const * entity = entities[i] + 1;
                            stream.write(entity, hkString::strLen(entity));
                            break;
                        }
                    }
                }
                }
            }
            ++p;
        }
        stream.write(start, int(p - start));
    }
    else
    {
        stream << "&#9216;";
    }
    return HK_SUCCESS;
}

hkResult writeCstrings(char const * const * strings, int n, hkOstream & stream)
{
    for (int i = 0; i < n; ++i)
    {
        writeCstring(strings[i], stream);
    }
    return HK_SUCCESS;
}

hkResult writeCstringPtrs(hkStringPtr const * strings, int n, hkOstream & stream)
{
    for (int i = 0; i < n; ++i)
    {
        writeCstring(strings[i].cString(), stream);
    }
    return HK_SUCCESS;
}

template<typename T>
T const & lookupMember(void const * value)
{
    return *static_cast<T const *>(value);
}

void writePodMember(hkClassMember::Type type, void const * value, hkOstream & stream, hkXmlObjectWriter & writer)
{
    switch (type)
    {
    case hkClassMember::TYPE_BOOL:
    {
        hkBool b = lookupMember<hkBool>(value);
        stream << (b ? "true" : "false");
        break;
    }
    case hkClassMember::TYPE_CHAR:
    {
        char c = lookupMember<char>(value);
        stream.printf("%c", c);
        break;
    }
    case hkClassMember::TYPE_INT8:
    {
        int i = lookupMember<hkInt8>(value);
        stream.printf("%i", i);
        break;
    }
    case hkClassMember::TYPE_UINT8:
    {
        unsigned int i = lookupMember<hkUint8>(value);
        stream.printf("%u", i);
        break;
    }
    case hkClassMember::TYPE_INT16:
        stream.printf("%i", lookupMember<short>(value));
        break;
    case hkClassMember::TYPE_UINT16:
        stream.printf("%u", lookupMember<unsigned short>(value));
        break;
    case hkClassMember::TYPE_INT32:
        stream.printf("%i", lookupMember<int>(value));
        break;
    case hkClassMember::TYPE_UINT32:
        stream.printf("%u", lookupMember<unsigned int>(value));
        break;
    case hkClassMember::TYPE_INT64:
        stream.printf("%I64i", lookupMember<__int64>(value));
        break;
    case hkClassMember::TYPE_UINT64:
        stream.printf("%I64u", lookupMember<unsigned __int64>(value));
        break;
    case hkClassMember::TYPE_ULONG:
        stream.printf("%u", lookupMember<hkUlong>(value));
        break;
    case hkClassMember::TYPE_REAL:
        stream.printf("%f", lookupMember<float>(value));
        break;
    case hkClassMember::TYPE_HALF:
        stream.printf("%f", float(lookupMember<hkHalf>(value)));
        break;
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    {
        float const * v = static_cast<float const *>(value);
        stream.printf("(%f %f %f %f)", v[0], v[1], v[2], v[3]);
        break;
    }
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    {
        float const * v = static_cast<float const *>(value);
        stream.printf("(%f %f %f)", v[0], v[1], v[2]);
        stream.printf("(%f %f %f)", v[4], v[5], v[6]);
        stream.printf("(%f %f %f)", v[8], v[9], v[10]);
        break;
    }
    case hkClassMember::TYPE_QSTRANSFORM:
    {
        float const * v = static_cast<float const *>(value);
        stream.printf("(%f %f %f)", v[0], v[1], v[2]);
        stream.printf("(%f %f %f %f)", v[4], v[5], v[6], v[7]);
        stream.printf("(%f %f %f)", v[8], v[9], v[10]);
        break;
    }
    case hkClassMember::TYPE_MATRIX4:
    {
        float const * v = static_cast<float const *>(value);
        stream.printf("(%f %f %f %f)", v[0], v[1], v[2], v[3]);
        stream.printf("(%f %f %f %f)", v[4], v[5], v[6], v[7]);
        stream.printf("(%f %f %f %f)", v[8], v[9], v[10], v[11]);
        stream.printf("(%f %f %f %f)", v[12], v[13], v[14], v[15]);
        break;
    }
    case hkClassMember::TYPE_TRANSFORM:
    {
        float const * v = static_cast<float const *>(value);
        stream.printf("(%f %f %f)", v[0], v[1], v[2]);
        stream.printf("(%f %f %f)", v[4], v[5], v[6]);
        stream.printf("(%f %f %f)", v[8], v[9], v[10]);
        stream.printf("(%f %f %f)", v[12], v[13], v[14]);
        break;
    }
    case hkClassMember::TYPE_POINTER:
    {
        char buffer[256];
        int len = writer.nameFromAddress(lookupMember<void const *>(value), buffer, sizeof(buffer));
        stream.write(buffer, len);
        break;
    }
    case hkClassMember::TYPE_CSTRING:
        stream.printf("<hkcstring>");
        writeCstring(*static_cast<char const * const *>(value), stream);
        stream.printf("</hkcstring>");
        break;
    case hkClassMember::TYPE_STRINGPTR:
        stream.printf("<hkcstring>");
        writeCstring(static_cast<hkStringPtr const *>(value)->cString(), stream);
        stream.printf("</hkcstring>");
        break;
    default:
#line 408
        HK_ASSERT2(0x10cb67f0, 0, "Unhandled type '" << type << "'");
    }
}

void writeMember(hkArray<char> & indent, hkClassMember const & member, void const * object, hkOstream & stream, hkXmlObjectWriter & writer);

hkResult writeStruct(hkArray<char> & indent, hkClass const & klass, void const * object, hkOstream & stream, hkXmlObjectWriter & writer)
{
    stream.printf("\n%s<hkobject>", indent.begin());
    increaseIndent(indent);
    for (int i = 0; i < klass.getNumMembers(); ++i)
    {
        writeMember(indent, klass.getMember(i), object, stream, writer);
    }
    decreaseIndent(indent);
    stream.printf("\n%s</hkobject>", indent.begin());
    return HK_SUCCESS;
}

void writeArray(hkArray<char> & indent, hkClassMember const & member, void const * value, hkOstream & stream, hkXmlObjectWriter & writer)
{
    int stride = member.getArrayMemberSize();
    hkArrayBase<char> const & a = *static_cast<hkArrayBase<char> const *>(value);
    char const * p = a.begin();
    hkClassMember::Type elementType = member.getArrayType();
    if (a.getSize())
    {
        increaseIndent(indent);
        switch (elementType)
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
        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_CSTRING:
        case hkClassMember::TYPE_STRINGPTR:
        {
            int perLine;
            if (elementType >= hkClassMember::TYPE_VECTOR4 && elementType <= hkClassMember::TYPE_TRANSFORM)
            {
                perLine = 1;
            }
            else
            {
                perLine = 16;
            }
            for (int i = 0; i < a.getSize(); ++i)
            {
                if (i % perLine == 0 || elementType == hkClassMember::TYPE_CSTRING || elementType == hkClassMember::TYPE_STRINGPTR)
                {
                    stream.printf("\n%s", indent.begin());
                }
                else
                {
                    stream << ' ';
                }
                writePodMember(elementType, p, stream, writer);
                p += stride;
            }
            break;
        }
        case hkClassMember::TYPE_ZERO:
            stream.printf("<!-- zero array %s -->", member.getName());
            break;
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_INPLACEARRAY:
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_SIMPLEARRAY:
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        case hkClassMember::TYPE_FLAGS:
#line 488
            HK_ASSERT2(0x29772c5a, 0, "Array of this type not allowed");
            break;
        case hkClassMember::TYPE_STRUCT:
            for (int i = 0; i < a.getSize(); ++i)
            {
                writeStruct(indent, member.getStructClass(), p, stream, writer);
                p += stride;
            }
            break;
        case hkClassMember::TYPE_VARIANT:
            for (int i = 0; i < a.getSize(); ++i)
            {
                hkVariant const & variant = lookupMember<hkVariant>(p);
                char objectName[256];
                char className[256];
                writer.nameFromAddress(variant.m_object, objectName, sizeof(objectName));
                writer.nameFromAddress(variant.m_class, className, sizeof(className));
                stream.printf("(%s %s%s)", objectName, className, i + 1 < a.getSize() ? " " : "");
                p += stride;
            }
            break;
        default:
#line 518
            HK_ASSERT2(0x1099d8a5, 0, "Unhandled type '" << elementType << "'");
        }
        decreaseIndent(indent);
        stream.printf("\n%s", indent.begin());
    }
}

void writeMember(hkArray<char> & indent, hkClassMember const & member, void const * object, hkOstream & stream, hkXmlObjectWriter & writer)
{
    struct HomogeneousArray
    {
        hkClass const * m_class;
        void const * m_data;
        int m_size;
    };

    void const * value = static_cast<char const *>(object) + member.getOffset();
    if (member.getFlags().get(hkClassMember::SERIALIZE_IGNORED))
    {
        stream.printf("\n%s<!-- %s SERIALIZE_IGNORED -->", indent.begin(), member.getName());
        return;
    }
    if (member.getType() == hkClassMember::TYPE_POINTER && member.getSubType() == hkClassMember::TYPE_CHAR && !*static_cast<char const * const *>(value))
    {
        stream.printf("\n%s<!-- <hkparam name=\"%s\">(null)</hkparam> -->", indent.begin(), member.getName());
        return;
    }
    stream.printf("\n%s<hkparam name=\"%s\"", indent.begin(), member.getName());
    switch (member.getType())
    {
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_INPLACEARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
        stream.printf(" numelements=\"%i\"", static_cast<hkArrayBase<char> const *>(value)->m_size);
        break;
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        stream.printf(" numelements=\"%i\"", static_cast<HomogeneousArray const *>(value)->m_size);
    }
    stream.printf(">");
    switch (member.getType())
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
        int numElements = xmlObjectWriter_getNumElementsInMember(member);
        int stride = member.getSizeInBytes() / numElements;
        char const * p = static_cast<char const *>(value);
        for (int i = 0; i < numElements; ++i)
        {
            if (member.getType() == hkClassMember::TYPE_CHAR)
            {
                stream.printf("%c", *p);
            }
            else
            {
                if (i)
                {
                    stream.printf(i % 50 == 0 ? "\n" : " ");
                }
                writePodMember(member.getType(), p, stream, writer);
            }
            p += stride;
        }
        break;
    }
    case hkClassMember::TYPE_ZERO:
        stream.printf("<!-- zero %s -->", member.getName());
        break;
    case hkClassMember::TYPE_CSTRING:
    {
        int numElements = xmlObjectWriter_getNumElementsInMember(member);
        writeCstrings(static_cast<char const * const *>(value), numElements, stream);
        break;
    }
    case hkClassMember::TYPE_STRINGPTR:
    {
        int numElements = xmlObjectWriter_getNumElementsInMember(member);
        writeCstringPtrs(static_cast<hkStringPtr const *>(value), numElements, stream);
        break;
    }
    case hkClassMember::TYPE_POINTER:
    {
#line 649
        HK_ASSERT2(0x4ca4f06d, (member.getSubType() != hkClassMember::TYPE_CSTRING && member.getSubType() != hkClassMember::TYPE_STRINGPTR && member.getSubType() != hkClassMember::TYPE_POINTER), "The pointer to c-string and general pointers are unsupported.");
        int count = xmlObjectWriter_getNumElementsInMember(member);
        char const * const * ptr = static_cast<char const * const *>(value);
        if (member.getSubType() == hkClassMember::TYPE_CHAR)
        {
            writeCstrings(ptr, count, stream);
        }
        else
        {
            for (int i = 0; i < count; ++i)
            {
                if (ptr[i])
                {
                    char name[256];
                    writer.nameFromAddress(ptr[i], name, sizeof(name));
                    stream.printf("%s", name);
                }
                else
                {
                    stream << "null";
                }
                if (i < count - 1)
                {
                    stream << " ";
                }
            }
        }
        break;
    }
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    {
        int numElements = xmlObjectWriter_getNumElementsInMember(member);
        for (int i = 0; i < numElements; ++i)
        {
            stream << "null";
        }
        break;
    }
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_INPLACEARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
        writeArray(indent, member, value, stream, writer);
        break;
    case hkClassMember::TYPE_ENUM:
    {
        hkClassEnum const & e = member.getEnumType();
        int v = member.getEnumValue(value);
        char const * s = HK_NULL;
        if (e.getNameOfValue(v, &s) == HK_SUCCESS)
        {
            stream.printf(s);
        }
        else
        {
            stream.printf("INVALID_VALUE_%i", v);
        }
        break;
    }
    case hkClassMember::TYPE_STRUCT:
    {
        increaseIndent(indent);
        hkClass const & cl = member.getStructClass();
        int count = xmlObjectWriter_getNumElementsInMember(member);
        char const * p = static_cast<char const *>(value);
        int stride = cl.getObjectSize();
        for (int i = 0; i < count; ++i)
        {
            writeStruct(indent, cl, p, stream, writer);
            p += stride;
        }
        decreaseIndent(indent);
        stream << '\n' << indent.begin();
        break;
    }
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
    {
        hkClass const * klass = static_cast<HomogeneousArray const *>(value)->m_class;
        if (klass)
        {
            increaseIndent(indent);
            stream.printf("\n%s<!-- Homogeneous Class -->", indent.begin());
            char name[256];
            writer.nameFromAddress(klass, name, sizeof(name));
            stream.printf("%s", name);
            {
                HomogeneousArray const & arr = *static_cast<HomogeneousArray const *>(value);
                int objectSize = klass->getObjectSize();
                for (int i = 0; i < arr.m_size; ++i)
                {
                    writeStruct(indent, *klass, hkAddByteOffsetConst(arr.m_data, objectSize * i), stream, writer);
                }
            }
            decreaseIndent(indent);
        }
        break;
    }
    case hkClassMember::TYPE_VARIANT:
    {
        int numElements = xmlObjectWriter_getNumElementsInMember(member);
        hkVariant const * variants = static_cast<hkVariant const *>(value);
        for (int i = 0; i < numElements; ++i)
        {
            hkVariant const & variant = variants[i];
            if (variant.m_object && variant.m_class)
            {
                char objectName[256];
                char className[256];
                writer.nameFromAddress(variant.m_object, objectName, sizeof(objectName));
                writer.nameFromAddress(variant.m_class, className, sizeof(className));
                stream.printf("(%s %s%s)", objectName, className, i + 1 < numElements ? " " : "");
            }
        }
        break;
    }
    case hkClassMember::TYPE_FLAGS:
    {
        hkClassEnum const & e = member.getEnumType();
        int enumValue = member.getEnumValue(value);
        hkArray<char const *> names;
        {
            int remainder;
            e.decomposeFlags(enumValue, names, remainder);
            for (int i = 0; i < names.getSize(); ++i)
            {
                stream.printf("%s%s", i == 0 ? "" : "|", names[i]);
            }
            if (remainder)
            {
#line 786
                HK_WARN(0x1b912aea, "Unreflected bits " << remainder << " were set in " << member.getName());
                stream.printf("%s<!-- UNKNOWN BITS -->0x%x", names.getSize() == 0 ? "" : "|", remainder);
            }
            else if (!names.getSize())
            {
                stream.printf("0");
            }
        }
        break;
    }
    default:
#line 798
        HK_ERROR(0x40a18b57, "Unhandled member type found!");
    }
    stream.printf("</hkparam>");
}

hkResult hkXmlObjectWriter::writeObject(hkStreamWriter * writer, void const * object, hkClass const & klass, hkRelocationInfo & relocations)
{
    hkOstream stream(writer);
    for (int i = 0; i < klass.getNumMembers(); ++i)
    {
        writeMember(m_indent, klass.getMember(i), object, stream, *this);
    }
    return stream.isOk() ? HK_SUCCESS : HK_FAILURE;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkXmlObjectWriter::`RTTI Complete Object Locator'; // "??_R4hkXmlObjectWriter@@6B@"
// hkXmlObjectWriter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkXmlObjectWriter@@8"
// hkXmlObjectWriter::`RTTI Base Class Array'; // "??_R2hkXmlObjectWriter@@8"
// hkXmlObjectWriter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkXmlObjectWriter@@8"
// hkObjectWriter::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkObjectWriter@@8"
// hkObjectWriter::`RTTI Class Hierarchy Descriptor'; // "??_R3hkObjectWriter@@8"
// hkObjectWriter::`RTTI Base Class Array'; // "??_R2hkObjectWriter@@8"
// const hkObjectWriter::`RTTI Complete Object Locator'; // "??_R4hkObjectWriter@@6B@"
// class hkXmlObjectWriter::`RTTI Type Descriptor'; // "??_R0?AVhkXmlObjectWriter@@@8"
// class hkObjectWriter::`RTTI Type Descriptor'; // "??_R0?AVhkObjectWriter@@@8"

// public: virtual int hkXmlObjectWriter::SequentialNameFromAddress::nameFromAddress(void const *, char *, int);
// public: hkXmlObjectWriter::hkXmlObjectWriter(struct hkXmlObjectWriter::NameFromAddress &);
// public: void hkXmlObjectWriter::beginElement(class hkStreamWriter *, char const *, char const *const *, class hkBool);
// public: void hkXmlObjectWriter::endElement(class hkStreamWriter *, char const *, class hkBool);
// public: static enum hkResult hkXmlObjectWriter::base64write(class hkStreamWriter *, void const *, int);
// public: virtual enum hkResult hkXmlObjectWriter::writeObjectWithElement(class hkStreamWriter *, void const *, class hkClass const &, char const *, char const *const *);
// public: virtual enum hkResult hkXmlObjectWriter::writeObject(class hkStreamWriter *, void const *, class hkClass const &, class hkRelocationInfo &);
// void writeMember(class hkArray<char, struct hkContainerHeapAllocator> &, class hkClassMember const &, void const *, class hkOstream &, class hkXmlObjectWriter &);
// void increaseIndent(class hkArray<char, struct hkContainerHeapAllocator> &);
// void adjustIndent(class hkArray<char, struct hkContainerHeapAllocator> &, int);
// void decreaseIndent(class hkArray<char, struct hkContainerHeapAllocator> &);
// int xmlObjectWriter_getNumElementsInMember(class hkClassMember const &);
// enum hkResult writeCstrings(char const *const *, int, class hkOstream &);
// enum hkResult writeCstring(char const *, class hkOstream &);
// enum hkResult writeCstringPtrs(class hkStringPtr const *, int, class hkOstream &);
// void writePodMember(enum hkClassMember::Type, void const *, class hkOstream &, class hkXmlObjectWriter &);
// void writeArray(class hkArray<char, struct hkContainerHeapAllocator> &, class hkClassMember const &, void const *, class hkOstream &, class hkXmlObjectWriter &);
// enum hkResult writeStruct(class hkArray<char, struct hkContainerHeapAllocator> &, class hkClass const &, void const *, class hkOstream &, class hkXmlObjectWriter &);
// public: virtual enum hkResult hkXmlObjectWriter::writeRaw(class hkStreamWriter *, void const *, int);
// public: void hkXmlObjectWriter::adjustIndent(int);
// merged_846F96C8;
// public: static void hkObjectWriter::operator delete(void *);
// public: hkObjectWriter::hkObjectWriter(void);
// merged_846F97A8;
// public: int hkXmlObjectWriter::nameFromAddress(void const *, char *, int);
// public: void hkArray<char, struct hkContainerHeapAllocator>::pushBack(char const &);
// public: hkArray<char const *, struct hkContainerHeapAllocator>::hkArray<char const *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<char const *, struct hkContainerHeapAllocator>::reserve(int);
// public: hkInplaceArray<char, 16, struct hkContainerHeapAllocator>::hkInplaceArray<char, 16, struct hkContainerHeapAllocator>(int);
// class hkBool const & lookupMember<class hkBool>(void const *);
// char const & lookupMember<char>(void const *);
// signed char const & lookupMember<signed char>(void const *);
// unsigned char const & lookupMember<unsigned char>(void const *);
// short const & lookupMember<short>(void const *);
// unsigned short const & lookupMember<unsigned short>(void const *);
// int const & lookupMember<int>(void const *);
// unsigned int const & lookupMember<unsigned int>(void const *);
// __int64const & lookupMember<__int64>(void const *);
// unsigned __int64const & lookupMember<unsigned __int64>(void const *);
// unsigned long const & lookupMember<unsigned long>(void const *);
// float const & lookupMember<float>(void const *);
// class hkHalf const & lookupMember<class hkHalf>(void const *);
// void const *const & lookupMember<void const *>(void const *);
// struct hkVariant const & lookupMember<struct hkVariant>(void const *);
// public: void hkArrayBase<char const *>::pushBackUnchecked(char const *const &);
// public: void hkArrayBase<char const *>::_reserve(class hkMemoryAllocator &, int);
// public: char const ** hkArrayBase<char const *>::expandByUnchecked(int);
// public: char const ** hkArrayBase<char const *>::begin(void);
// public: static void hkArrayUtil::construct<char const *>(char const **, int, struct hkTraitBool<1>);

//public: virtual int hkXmlObjectWriter::SequentialNameFromAddress::nameFromAddress(void const *, char *, int)
//{
//    mangled_ppc("?nameFromAddress@SequentialNameFromAddress@hkXmlObjectWriter@@UAAHPBXPADH@Z");
//};

//public: hkXmlObjectWriter::hkXmlObjectWriter(struct hkXmlObjectWriter::NameFromAddress &)
//{
//    mangled_ppc("??0hkXmlObjectWriter@@QAA@AAUNameFromAddress@0@@Z");
//};

//public: void hkXmlObjectWriter::beginElement(class hkStreamWriter *, char const *, char const *const *, class hkBool)
//{
//    mangled_ppc("?beginElement@hkXmlObjectWriter@@QAAXPAVhkStreamWriter@@PBDPBQBDVhkBool@@@Z");
//};

//public: void hkXmlObjectWriter::endElement(class hkStreamWriter *, char const *, class hkBool)
//{
//    mangled_ppc("?endElement@hkXmlObjectWriter@@QAAXPAVhkStreamWriter@@PBDVhkBool@@@Z");
//};

//public: static enum hkResult hkXmlObjectWriter::base64write(class hkStreamWriter *, void const *, int)
//{
//    mangled_ppc("?base64write@hkXmlObjectWriter@@SA?AW4hkResult@@PAVhkStreamWriter@@PBXH@Z");
//};

//public: virtual enum hkResult hkXmlObjectWriter::writeObjectWithElement(class hkStreamWriter *, void const *, class hkClass const &, char const *, char const *const *)
//{
//    mangled_ppc("?writeObjectWithElement@hkXmlObjectWriter@@UAA?AW4hkResult@@PAVhkStreamWriter@@PBXABVhkClass@@PBDPBQBD@Z");
//};

//public: virtual enum hkResult hkXmlObjectWriter::writeObject(class hkStreamWriter *, void const *, class hkClass const &, class hkRelocationInfo &)
//{
//    mangled_ppc("?writeObject@hkXmlObjectWriter@@UAA?AW4hkResult@@PAVhkStreamWriter@@PBXABVhkClass@@AAVhkRelocationInfo@@@Z");
//};

//void writeMember(class hkArray<char, struct hkContainerHeapAllocator> &, class hkClassMember const &, void const *, class hkOstream &, class hkXmlObjectWriter &)
//{
//    mangled_ppc("?writeMember@@YAXAAV?$hkArray@DUhkContainerHeapAllocator@@@@ABVhkClassMember@@PBXAAVhkOstream@@AAVhkXmlObjectWriter@@@Z");
//};

//void increaseIndent(class hkArray<char, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?increaseIndent@@YAXAAV?$hkArray@DUhkContainerHeapAllocator@@@@@Z");
//};

//void adjustIndent(class hkArray<char, struct hkContainerHeapAllocator> &, int)
//{
//    mangled_ppc("?adjustIndent@@YAXAAV?$hkArray@DUhkContainerHeapAllocator@@@@H@Z");
//};

//void decreaseIndent(class hkArray<char, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?decreaseIndent@@YAXAAV?$hkArray@DUhkContainerHeapAllocator@@@@@Z");
//};

//int xmlObjectWriter_getNumElementsInMember(class hkClassMember const &)
//{
//    mangled_ppc("?xmlObjectWriter_getNumElementsInMember@@YAHABVhkClassMember@@@Z");
//};

//enum hkResult writeCstrings(char const *const *, int, class hkOstream &)
//{
//    mangled_ppc("?writeCstrings@@YA?AW4hkResult@@PBQBDHAAVhkOstream@@@Z");
//};

//enum hkResult writeCstring(char const *, class hkOstream &)
//{
//    mangled_ppc("?writeCstring@@YA?AW4hkResult@@PBDAAVhkOstream@@@Z");
//};

//enum hkResult writeCstringPtrs(class hkStringPtr const *, int, class hkOstream &)
//{
//    mangled_ppc("?writeCstringPtrs@@YA?AW4hkResult@@PBVhkStringPtr@@HAAVhkOstream@@@Z");
//};

//void writePodMember(enum hkClassMember::Type, void const *, class hkOstream &, class hkXmlObjectWriter &)
//{
//    mangled_ppc("?writePodMember@@YAXW4Type@hkClassMember@@PBXAAVhkOstream@@AAVhkXmlObjectWriter@@@Z");
//};

//void writeArray(class hkArray<char, struct hkContainerHeapAllocator> &, class hkClassMember const &, void const *, class hkOstream &, class hkXmlObjectWriter &)
//{
//    mangled_ppc("?writeArray@@YAXAAV?$hkArray@DUhkContainerHeapAllocator@@@@ABVhkClassMember@@PBXAAVhkOstream@@AAVhkXmlObjectWriter@@@Z");
//};

//enum hkResult writeStruct(class hkArray<char, struct hkContainerHeapAllocator> &, class hkClass const &, void const *, class hkOstream &, class hkXmlObjectWriter &)
//{
//    mangled_ppc("?writeStruct@@YA?AW4hkResult@@AAV?$hkArray@DUhkContainerHeapAllocator@@@@ABVhkClass@@PBXAAVhkOstream@@AAVhkXmlObjectWriter@@@Z");
//};

//public: virtual enum hkResult hkXmlObjectWriter::writeRaw(class hkStreamWriter *, void const *, int)
//{
//    mangled_ppc("?writeRaw@hkXmlObjectWriter@@UAA?AW4hkResult@@PAVhkStreamWriter@@PBXH@Z");
//};

//public: void hkXmlObjectWriter::adjustIndent(int)
//{
//    mangled_ppc("?adjustIndent@hkXmlObjectWriter@@QAAXH@Z");
//};

//merged_846F96C8
//{
//    mangled_ppc("merged_846F96C8");
//};

//public: static void hkObjectWriter::operator delete(void *)
//{
//    mangled_ppc("??3hkObjectWriter@@SAXPAX@Z");
//};

//public: hkObjectWriter::hkObjectWriter(void)
//{
//    mangled_ppc("??0hkObjectWriter@@QAA@XZ");
//};

//merged_846F97A8
//{
//    mangled_ppc("merged_846F97A8");
//};

//public: int hkXmlObjectWriter::nameFromAddress(void const *, char *, int)
//{
//    mangled_ppc("?nameFromAddress@hkXmlObjectWriter@@QAAHPBXPADH@Z");
//};

//public: void hkArray<char, struct hkContainerHeapAllocator>::pushBack(char const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@DUhkContainerHeapAllocator@@@@QAAXABD@Z");
//};

//public: hkArray<char const *, struct hkContainerHeapAllocator>::hkArray<char const *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PBDUhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<char const *, struct hkContainerHeapAllocator>::reserve(int)
//{
//    mangled_ppc("?reserve@?$hkArray@PBDUhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkInplaceArray<char, 16, struct hkContainerHeapAllocator>::hkInplaceArray<char, 16, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkInplaceArray@D$0BA@UhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//class hkBool const & lookupMember<class hkBool>(void const *)
//{
//    mangled_ppc("??$lookupMember@VhkBool@@@@YAABVhkBool@@PBX@Z");
//};

//char const & lookupMember<char>(void const *)
//{
//    mangled_ppc("??$lookupMember@D@@YAABDPBX@Z");
//};

//signed char const & lookupMember<signed char>(void const *)
//{
//    mangled_ppc("??$lookupMember@C@@YAABCPBX@Z");
//};

//unsigned char const & lookupMember<unsigned char>(void const *)
//{
//    mangled_ppc("??$lookupMember@E@@YAABEPBX@Z");
//};

//short const & lookupMember<short>(void const *)
//{
//    mangled_ppc("??$lookupMember@F@@YAABFPBX@Z");
//};

//unsigned short const & lookupMember<unsigned short>(void const *)
//{
//    mangled_ppc("??$lookupMember@G@@YAABGPBX@Z");
//};

//int const & lookupMember<int>(void const *)
//{
//    mangled_ppc("??$lookupMember@H@@YAABHPBX@Z");
//};

//unsigned int const & lookupMember<unsigned int>(void const *)
//{
//    mangled_ppc("??$lookupMember@I@@YAABIPBX@Z");
//};

//__int64const & lookupMember<__int64>(void const *)
//{
//    mangled_ppc("??$lookupMember@_J@@YAAB_JPBX@Z");
//};

//unsigned __int64const & lookupMember<unsigned __int64>(void const *)
//{
//    mangled_ppc("??$lookupMember@_K@@YAAB_KPBX@Z");
//};

//unsigned long const & lookupMember<unsigned long>(void const *)
//{
//    mangled_ppc("??$lookupMember@K@@YAABKPBX@Z");
//};

//float const & lookupMember<float>(void const *)
//{
//    mangled_ppc("??$lookupMember@M@@YAABMPBX@Z");
//};

//class hkHalf const & lookupMember<class hkHalf>(void const *)
//{
//    mangled_ppc("??$lookupMember@VhkHalf@@@@YAABVhkHalf@@PBX@Z");
//};

//void const *const & lookupMember<void const *>(void const *)
//{
//    mangled_ppc("??$lookupMember@PBX@@YAABQBXPBX@Z");
//};

//struct hkVariant const & lookupMember<struct hkVariant>(void const *)
//{
//    mangled_ppc("??$lookupMember@UhkVariant@@@@YAABUhkVariant@@PBX@Z");
//};

//public: void hkArrayBase<char const *>::pushBackUnchecked(char const *const &)
//{
//    mangled_ppc("?pushBackUnchecked@?$hkArrayBase@PBD@@QAAXABQBD@Z");
//};

//public: void hkArrayBase<char const *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PBD@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: char const ** hkArrayBase<char const *>::expandByUnchecked(int)
//{
//    mangled_ppc("?expandByUnchecked@?$hkArrayBase@PBD@@QAAPAPBDH@Z");
//};

//public: char const ** hkArrayBase<char const *>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@PBD@@QAAPAPBDXZ");
//};

//public: static void hkArrayUtil::construct<char const *>(char const **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$construct@PBD@hkArrayUtil@@SAXPAPBDHU?$hkTraitBool@$00@@@Z");
//};

