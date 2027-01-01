#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
/* ---------- headers */

#include "havok\hkserialize\hkBinaryTagfileReader.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Tagfile\\Binary\\hkBinaryTagfileReader.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */


/* ---------- globals */


/* ---------- public code */

hkBinaryTagfileReader::hkBinaryTagfileReader()
{
}

hkDataObject hkBinaryTagfileReader::load(hkStreamReader * stream, hkDataWorld & world)
{
    Reader reader(stream, world);
    return reader.readObjectTree();
}

Reader::Reader(hkStreamReader * stream, hkDataWorld & world)
    : m_archive(stream, true), m_world(world), m_ownedWorld(HK_NULL)
{
    m_classes.pushBack(HK_NULL);
    m_strings.pushBack("");
    m_strings.pushBack(HK_NULL);
}

Reader::~Reader()
{
    delete m_ownedWorld;
    for (int i = 2; i < m_strings.getSize(); ++i)
    {
        hkDeallocate(m_strings[i]);
    }
}

template<typename T>
T Reader::readInt()
{
    unsigned __int64 byte = m_archive.read8u();
    unsigned __int64 result = (byte & ~0x80) >> 1;
    __int64 value;
    {
        int sign = int(byte) & 1;
        unsigned int shift = 6;
        while (byte & 0x80)
        {
            byte = m_archive.read8u();
            result |= (byte & ~0x80) << shift;
            shift += 7;
        }
        value = sign ? -result : result;
    }
    return static_cast<T>(value);
}

hkDataObject Reader::readObjectTree()
{
    int magic0 = m_archive.read32();
    int magic1 = m_archive.read32();
    if (magic0 != int(0xcab00d1e) || magic1 != int(0xd011face))
    {
#line 457
        HK_WARN(0x2ab6036f, "This does not look like a binary tagfile (magic number mismatch)");
        return hkDataObject(HK_NULL);
    }
    for (int tag = readInt<int>(); tag != -1; tag = readInt<int>())
    {
        switch (tag)
        {
        case TAG_FILE_INFO:
        {
            int version = readInt<int>();
            switch (version)
            {
            case 0:
                break;
            default:
#line 477
                HK_WARN(0x2ab6036f, "Unrecognised tagfile version.");
                return hkDataObject(HK_NULL);
            }
            break;
        }
        case TAG_METADATA:
            if (readClass() == HK_FAILURE)
            {
                return hkDataObject(HK_NULL);
            }
            break;
        case TAG_OBJECT:
        case TAG_OBJECT_REMEMBER:
        case TAG_OBJECT_NULL:
            return readObject(tag);
        default:
#line 499
            HK_ASSERT(0x1aa61754, 0);
            return hkDataObject(HK_NULL);
        }
    }
    return hkDataObject(HK_NULL);
}

hkDataObject Reader::readObject(int tag)
{
    if (tag == -1)
    {
        tag = readInt<int>();
    }
    if (tag == TAG_OBJECT_BACKREF)
    {
        int index = readInt<int>();
        return hkDataObject(m_objects[index]);
    }
    else if (tag == TAG_OBJECT_NULL)
    {
        return hkDataObject(HK_NULL);
    }
    int classIndex = readInt<int>();
    hkDataClass klass(m_classes[classIndex]);
    int numMembers = klass.getNumMembers();
    hkDataObject object(m_world.newObject(klass));
    switch (tag)
    {
    case TAG_OBJECT:
        break;
    case TAG_OBJECT_REMEMBER:
        m_objects.pushBack(object.getImplementation());
        break;
    default:
    {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "corrupt file";
#line 380
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x484994d5, buf, __FILE_HAVOK__, __LINE__))
        {
            __debugbreak();
        }
    }
    }
    hkLocalArray<hkUint8> isSet(128);
    readBitfield(numMembers, isSet);
    hkLocalArray<hkDataClass::MemberInfo> minfos(numMembers);
    minfos.setSizeUnchecked(numMembers);
    klass.getAllMemberInfo(minfos);
    for (int i = 0; i < numMembers; ++i)
    {
        hkDataClass::MemberInfo const & member = minfos[i];
        if (isSet[i])
        {
            readBinaryValue(object[member.m_name], member);
        }
    }
    return object;
}

void Reader::readBitfield(int count, hkLocalArray<hkUint8> & bout)
{
    int alignedSize = (count + 7) & ~7;
    int bitFieldNumBytes = alignedSize / 8;
    bout.setSize(alignedSize);
    hkUint8 b[64];
#line 130
    HK_ASSERT(0x17213b79, bitFieldNumBytes < (int)sizeof(b));
    m_archive.readArray8u(b, bitFieldNumBytes);
    for (int i = 0; i < bitFieldNumBytes; ++i)
    {
        unsigned int byte = b[i];
        for (int j = 0; j < 8; ++j)
        {
            bout[8 * i + j] = static_cast<hkUint8>(byte & 1);
            byte >>= 1;
        }
    }
    for (int i = count; i < alignedSize; ++i)
    {
#line 143
        HK_ASSERT(0x6c2c0450, bout[i] == 0);
    }
    bout.setSize(count);
}

char const * Reader::readString()
{
    int len = readInt<int>();
    if (len > 0)
    {
        char * str = hkAllocate<char>(len + 1, 6);
        m_archive.readRaw(str, len);
        str[len] = 0;
        m_strings.pushBack(str);
        return str;
    }
    else
    {
        return m_strings[-len];
    }
}

float Reader::readFloat()
{
    return m_archive.readFloat32();
}

hkResult Reader::readClass()
{
    hkDataWorld::ClassCinfo cinfo;
    cinfo.name = readString();
    cinfo.version = readInt<int>();
    if (m_world.getType() == hkDataWorld::TYPE_NATIVE)
    {
#line 413
        HK_ASSERT2(0x530f818c, false, "hkDataWorldNative is not supported to load tagfile. Use hkDataWorldDict instead.");
        return HK_FAILURE;
    }
    int parentIndex = readInt<int>();
    cinfo.parent = parentIndex >= 0 ? m_classes[parentIndex] : HK_NULL;
    cinfo.members.setSize(readInt<int>());
    for (int i = 0; i < cinfo.members.getSize(); ++i)
    {
        hkDataWorld::ClassCinfo::Member & member = cinfo.members[i];
        member.name = readString();
        member.type = readInt<hkDataObject::Type>();
        member.tupleSize = (member.type & hkDataObject::TYPE_TUPLE) ? readInt<int>() : 0;
        int type = member.type & hkDataObject::TYPE_BASIC_MASK;
        member.className = (type == hkDataObject::TYPE_STRUCT || type == hkDataObject::TYPE_OBJECT) ? readString() : HK_NULL;
        if (member.className && !m_world.findClass(member.className))
        {
#line 438
            HK_ASSERT2(0x3f64fd57, m_world.getType() != hkDataWorld::TYPE_NATIVE, "The class " << member.className << " is not registered in the provided native data world.\nDid you set class name and type name registries for the world?");
        }
    }
    m_classes.pushBack(m_world.newClass(cinfo));
    return HK_SUCCESS;
}

void Reader::readBinaryValue(hkDataObject::Value value, hkDataClass::MemberInfo const & member)
{
    if (member.m_type & hkDataObject::TYPE_TUPLE)
    {
        hkDataObject parent(value.m_impl);
        hkDataArray arr(m_world.newArray(parent, member));
        _readArrayItems(arr, member.m_tupleSize);
        return;
    }
    else if (member.m_type & hkDataObject::TYPE_ARRAY)
    {
        hkDataClass::MemberInfo info = member;
        int size = readInt<int>();
        if (value.getType() == (hkDataObject::TYPE_ARRAY | hkDataObject::TYPE_STRUCT) && !member.m_class)
        {
            int index = readInt<int>();
            info.m_class = m_classes[index];
        }
        hkDataObject parent(value.m_impl);
        hkDataArray arr(m_world.newArray(parent, info));
        arr.setSize(size);
        _readArrayItems(arr, size);
        return;
    }

    switch (member.m_type)
    {
    case hkDataObject::TYPE_BYTE:
    {
        int byte = m_archive.read8u();
        value = byte;
        break;
    }
    case hkDataObject::TYPE_INT:
    {
        __int64 integer = readInt<__int64>();
        value = integer;
        break;
    }
    case hkDataObject::TYPE_REAL:
    {
        float real = readFloat();
        value = real;
        break;
    }
    case hkDataObject::TYPE_VEC_4:
    case hkDataObject::TYPE_VEC_12:
    case hkDataObject::TYPE_VEC_16:
    {
        int numReals = hkDataObject::getNumRealsFromType(member.m_type);
        float vec[16];
        for (int i = 0; i < numReals; ++i)
        {
            vec[i] = readFloat();
        }
        value.setVec(vec, numReals);
        break;
    }
    case hkDataObject::TYPE_OBJECT:
    case hkDataObject::TYPE_STRUCT:
    {
        hkDataObject parent = readObject();
        value = parent;
        break;
    }
    case hkDataObject::TYPE_CSTRING:
    {
        char const * str = readString();
        value = str;
        break;
    }
    default:
#line 342
        HK_ASSERT(0x4c3c5273, 0);
    }
}

void Reader::_readArrayItems(hkDataArray & array, int count)
{
    switch (array.getType())
    {
    case hkDataObject::TYPE_BYTE:
    {
        hkArray<hkUint8, hkContainerTempAllocator> bytes(count);
        bytes.reserve(count);
        m_archive.readArray8u(bytes.begin(), count);
        array.setAll(bytes.begin(), count);
        break;
    }
    case hkDataObject::TYPE_INT:
    {
        for (int i = 0; i < count; ++i)
        {
            array[i] = readInt<int>();
        }
        break;
    }
    case hkDataObject::TYPE_REAL:
    {
        hkArray<float, hkContainerTempAllocator> reals(count);
        reals.setSize(count);
        m_archive.readArrayFloat32(reals.begin(), reals.getSize());
        array.setAll(reals.begin(), reals.getSize());
        break;
    }
    case hkDataObject::TYPE_VEC_4:
    {
        int size = readInt<int>();
        float vec[4] = { 0, 0, 0, 0 };
        for (int i = 0; i < count; ++i)
        {
            m_archive.readArrayFloat32(vec, size);
            array[i].setVec(vec, 4);
        }
        break;
    }
    case hkDataObject::TYPE_VEC_12:
    case hkDataObject::TYPE_VEC_16:
    {
        hkDataObject::Type type = array.getType();
        int numReals = hkDataObject::getNumRealsFromType(type);
        for (int i = 0; i < count; ++i)
        {
            float vec[16];
            for (int j = 0; j < numReals; ++j)
            {
                vec[j] = readFloat();
            }
            array[i].setVec(vec, numReals);
        }
        break;
    }
    case hkDataObject::TYPE_OBJECT:
    {
        for (int i = 0; i < count; ++i)
        {
            array[i] = readObject();
        }
        break;
    }
    case hkDataObject::TYPE_CSTRING:
    {
        for (int i = 0; i < count; ++i)
        {
            array[i] = readString();
        }
        break;
    }
    case hkDataObject::TYPE_STRUCT:
    {
        array.setSize(count);
        hkDataClass klass = array.getClass();
        int numMembers = klass.getNumMembers();
        hkLocalArray<hkUint8> isSet(128);
        readBitfield(numMembers, isSet);
        hkLocalArray<hkDataClass::MemberInfo> minfos(numMembers);
        minfos.setSizeUnchecked(numMembers);
        klass.getAllMemberInfo(minfos);
        for (int i = 0; i < numMembers; ++i)
        {
            hkDataClass::MemberInfo const & member = minfos[i];
            if (isSet[i])
            {
                hkDataArray column = array.swizzleObjectMember(member.m_name);
                if (member.m_tupleSize == 0)
                {
                    _readArrayItems(column, count);
                }
                else
                {
                    for (int j = 0; j < count; ++j)
                    {
                        hkDataArray tuple = column[j].asArray();
                        _readArrayItems(tuple, member.m_tupleSize);
                    }
                }
            }
        }
        break;
    }
    default:
#line 257
        HK_ASSERT(0x618f9194, 0);
    }
}

int hkIArchive::read32()
{
    int value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

unsigned char hkIArchive::read8u()
{
    hkUint8 value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

float hkIArchive::readFloat32()
{
    float value;
    readArrayGeneric(&value, sizeof(value), 1);
    return value;
}

void hkIArchive::readArray8u(unsigned char * values, int count)
{
    readArrayGeneric(values, sizeof(*values), count);
}

void hkIArchive::readArrayFloat32(float * values, int count)
{
    readArrayGeneric(values, sizeof(*values), count);
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkBinaryTagfileReader::`RTTI Complete Object Locator'; // "??_R4hkBinaryTagfileReader@@6B@"
// hkBinaryTagfileReader::`RTTI Class Hierarchy Descriptor'; // "??_R3hkBinaryTagfileReader@@8"
// hkBinaryTagfileReader::`RTTI Base Class Array'; // "??_R2hkBinaryTagfileReader@@8"
// hkBinaryTagfileReader::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkBinaryTagfileReader@@8"
// hkTagfileReader::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkTagfileReader@@8"
// hkTagfileReader::`RTTI Class Hierarchy Descriptor'; // "??_R3hkTagfileReader@@8"
// hkTagfileReader::`RTTI Base Class Array'; // "??_R2hkTagfileReader@@8"
// const hkTagfileReader::`RTTI Complete Object Locator'; // "??_R4hkTagfileReader@@6B@"
// class hkBinaryTagfileReader::`RTTI Type Descriptor'; // "??_R0?AVhkBinaryTagfileReader@@@8"
// class hkTagfileReader::`RTTI Type Descriptor'; // "??_R0?AVhkTagfileReader@@@8"

// public: hkBinaryTagfileReader::hkBinaryTagfileReader(void);
// public: virtual class hkDataObject hkBinaryTagfileReader::load(class hkStreamReader *, class hkDataWorld &);
// merged_84744260;
// public: hkTagfileReader::hkTagfileReader(void);
// public: virtual hkBinaryTagfileReader::~hkBinaryTagfileReader(void);
// public: virtual hkTagfileReader::~hkTagfileReader(void);
// merged_84744338;
// public: Reader::Reader(class hkStreamReader *, class hkDataWorld &);
// public: Reader::~Reader(void);
// public: class hkDataObject Reader::readObjectTree(void);
// public: int hkIArchive::read32(void);
// public: class hkDataObject Reader::readObject(int);
// public: void Reader::readBitfield(int, class hkLocalArray<unsigned char> &);
// public: void hkIArchive::readArray8u(unsigned char *, int);
// public: void Reader::readBinaryValue(class hkDataObject::Value, struct hkDataClass::MemberInfo const &);
// public: unsigned char hkIArchive::read8u(void);
// public: char const * Reader::readString(void);
// public: float Reader::readFloat(void);
// public: float hkIArchive::readFloat32(void);
// public: void Reader::_readArrayItems(class hkDataArray &, int);
// public: void hkIArchive::readArrayFloat32(float *, int);
// public: enum hkResult Reader::readClass(void);
// public: void hkArray<struct hkDataWorld::ClassCinfo::Member, struct hkContainerHeapAllocator>::setSize(int);
// public: hkLocalArray<unsigned char>::hkLocalArray<unsigned char>(int);
// public: hkLocalArray<unsigned char>::~hkLocalArray<unsigned char>(void);
// public: void hkArray<unsigned char, struct hkContainerTempAllocator>::reserve(int);
// public: void hkArray<float, struct hkContainerTempAllocator>::setSize(int);
// public: hkLocalArray<struct hkDataClass::MemberInfo>::hkLocalArray<struct hkDataClass::MemberInfo>(int);
// public: hkLocalArray<struct hkDataClass::MemberInfo>::~hkLocalArray<struct hkDataClass::MemberInfo>(void);
// public: class hkBool hkEnum<enum hkDataWorld::DataWorldType, int>::operator==(enum hkDataWorld::DataWorldType) const;
// public: class hkBool hkEnum<enum hkDataWorld::DataWorldType, int>::operator!=(enum hkDataWorld::DataWorldType) const;
// public: class hkBool hkLocalArray<unsigned char>::wasReallocated(void) const;
// public: class hkBool hkLocalArray<struct hkDataClass::MemberInfo>::wasReallocated(void) const;
// public: hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>::hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>(void);
// public: struct hkDataWorld::ClassCinfo::Member & hkArrayBase<struct hkDataWorld::ClassCinfo::Member>::operator[](int);
// public: void hkArrayBase<struct hkDataWorld::ClassCinfo::Member>::_setSize(class hkMemoryAllocator &, int);
// public: int Reader::readInt<int>(void);
// public: hkArray<unsigned char, struct hkContainerTempAllocator>::hkArray<unsigned char, struct hkContainerTempAllocator>(int);
// public: hkArray<unsigned char, struct hkContainerTempAllocator>::~hkArray<unsigned char, struct hkContainerTempAllocator>(void);
// public: hkArray<float, struct hkContainerTempAllocator>::hkArray<float, struct hkContainerTempAllocator>(int);
// public: hkArray<float, struct hkContainerTempAllocator>::~hkArray<float, struct hkContainerTempAllocator>(void);
// public: void hkArrayBase<struct hkDataClass::MemberInfo>::setSizeUnchecked(int);
// public: hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>::~hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>(void);
// public: __int64 Reader::readInt<__int64>(void);
// public: enum hkDataObject::Type Reader::readInt<enum hkDataObject::Type>(void);
// struct hkDataClass::MemberInfo * hkAllocateStack<struct hkDataClass::MemberInfo>(int, char const *);
// void hkDeallocateStack<struct hkDataClass::MemberInfo>(struct hkDataClass::MemberInfo *);
// public: void hkArray<unsigned char, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// public: void hkArray<float, struct hkContainerTempAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: static void hkArrayUtil::construct<struct hkDataWorld::ClassCinfo::Member>(struct hkDataWorld::ClassCinfo::Member *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<float>::setOwnedData(float *, int, int);

//public: hkBinaryTagfileReader::hkBinaryTagfileReader(void)
//{
//    mangled_ppc("??0hkBinaryTagfileReader@@QAA@XZ");
//};

//public: virtual class hkDataObject hkBinaryTagfileReader::load(class hkStreamReader *, class hkDataWorld &)
//{
//    mangled_ppc("?load@hkBinaryTagfileReader@@UAA?AVhkDataObject@@PAVhkStreamReader@@AAVhkDataWorld@@@Z");
//};

//merged_84744260
//{
//    mangled_ppc("merged_84744260");
//};

//public: hkTagfileReader::hkTagfileReader(void)
//{
//    mangled_ppc("??0hkTagfileReader@@QAA@XZ");
//};

//public: virtual hkBinaryTagfileReader::~hkBinaryTagfileReader(void)
//{
//    mangled_ppc("??1hkBinaryTagfileReader@@UAA@XZ");
//};

//public: virtual hkTagfileReader::~hkTagfileReader(void)
//{
//    mangled_ppc("??1hkTagfileReader@@UAA@XZ");
//};

//merged_84744338
//{
//    mangled_ppc("merged_84744338");
//};

//public: Reader::Reader(class hkStreamReader *, class hkDataWorld &)
//{
//    mangled_ppc("??0Reader@@QAA@PAVhkStreamReader@@AAVhkDataWorld@@@Z");
//};

//public: Reader::~Reader(void)
//{
//    mangled_ppc("??1Reader@@QAA@XZ");
//};

//public: class hkDataObject Reader::readObjectTree(void)
//{
//    mangled_ppc("?readObjectTree@Reader@@QAA?AVhkDataObject@@XZ");
//};

//public: int hkIArchive::read32(void)
//{
//    mangled_ppc("?read32@hkIArchive@@QAAHXZ");
//};

//public: class hkDataObject Reader::readObject(int)
//{
//    mangled_ppc("?readObject@Reader@@QAA?AVhkDataObject@@H@Z");
//};

//public: void Reader::readBitfield(int, class hkLocalArray<unsigned char> &)
//{
//    mangled_ppc("?readBitfield@Reader@@QAAXHAAV?$hkLocalArray@E@@@Z");
//};

//public: void hkIArchive::readArray8u(unsigned char *, int)
//{
//    mangled_ppc("?readArray8u@hkIArchive@@QAAXPAEH@Z");
//};

//public: void Reader::readBinaryValue(class hkDataObject::Value, struct hkDataClass::MemberInfo const &)
//{
//    mangled_ppc("?readBinaryValue@Reader@@QAAXVValue@hkDataObject@@ABUMemberInfo@hkDataClass@@@Z");
//};

//public: unsigned char hkIArchive::read8u(void)
//{
//    mangled_ppc("?read8u@hkIArchive@@QAAEXZ");
//};

//public: char const * Reader::readString(void)
//{
//    mangled_ppc("?readString@Reader@@QAAPBDXZ");
//};

//public: float Reader::readFloat(void)
//{
//    mangled_ppc("?readFloat@Reader@@QAAMXZ");
//};

//public: float hkIArchive::readFloat32(void)
//{
//    mangled_ppc("?readFloat32@hkIArchive@@QAAMXZ");
//};

//public: void Reader::_readArrayItems(class hkDataArray &, int)
//{
//    mangled_ppc("?_readArrayItems@Reader@@QAAXAAVhkDataArray@@H@Z");
//};

//public: void hkIArchive::readArrayFloat32(float *, int)
//{
//    mangled_ppc("?readArrayFloat32@hkIArchive@@QAAXPAMH@Z");
//};

//public: enum hkResult Reader::readClass(void)
//{
//    mangled_ppc("?readClass@Reader@@QAA?AW4hkResult@@XZ");
//};

//public: void hkArray<struct hkDataWorld::ClassCinfo::Member, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UMember@ClassCinfo@hkDataWorld@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: hkLocalArray<unsigned char>::hkLocalArray<unsigned char>(int)
//{
//    mangled_ppc("??0?$hkLocalArray@E@@QAA@H@Z");
//};

//public: hkLocalArray<unsigned char>::~hkLocalArray<unsigned char>(void)
//{
//    mangled_ppc("??1?$hkLocalArray@E@@QAA@XZ");
//};

//public: void hkArray<unsigned char, struct hkContainerTempAllocator>::reserve(int)
//{
//    mangled_ppc("?reserve@?$hkArray@EUhkContainerTempAllocator@@@@QAAXH@Z");
//};

//public: void hkArray<float, struct hkContainerTempAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@MUhkContainerTempAllocator@@@@QAAXH@Z");
//};

//public: hkLocalArray<struct hkDataClass::MemberInfo>::hkLocalArray<struct hkDataClass::MemberInfo>(int)
//{
//    mangled_ppc("??0?$hkLocalArray@UMemberInfo@hkDataClass@@@@QAA@H@Z");
//};

//public: hkLocalArray<struct hkDataClass::MemberInfo>::~hkLocalArray<struct hkDataClass::MemberInfo>(void)
//{
//    mangled_ppc("??1?$hkLocalArray@UMemberInfo@hkDataClass@@@@QAA@XZ");
//};

//public: class hkBool hkEnum<enum hkDataWorld::DataWorldType, int>::operator==(enum hkDataWorld::DataWorldType) const
//{
//    mangled_ppc("??8?$hkEnum@W4DataWorldType@hkDataWorld@@H@@QBA?AVhkBool@@W4DataWorldType@hkDataWorld@@@Z");
//};

//public: class hkBool hkEnum<enum hkDataWorld::DataWorldType, int>::operator!=(enum hkDataWorld::DataWorldType) const
//{
//    mangled_ppc("??9?$hkEnum@W4DataWorldType@hkDataWorld@@H@@QBA?AVhkBool@@W4DataWorldType@hkDataWorld@@@Z");
//};

//public: class hkBool hkLocalArray<unsigned char>::wasReallocated(void) const
//{
//    mangled_ppc("?wasReallocated@?$hkLocalArray@E@@QBA?AVhkBool@@XZ");
//};

//public: class hkBool hkLocalArray<struct hkDataClass::MemberInfo>::wasReallocated(void) const
//{
//    mangled_ppc("?wasReallocated@?$hkLocalArray@UMemberInfo@hkDataClass@@@@QBA?AVhkBool@@XZ");
//};

//public: hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>::hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UMemberInfo@hkDataClass@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: struct hkDataWorld::ClassCinfo::Member & hkArrayBase<struct hkDataWorld::ClassCinfo::Member>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UMember@ClassCinfo@hkDataWorld@@@@QAAAAUMember@ClassCinfo@hkDataWorld@@H@Z");
//};

//public: void hkArrayBase<struct hkDataWorld::ClassCinfo::Member>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UMember@ClassCinfo@hkDataWorld@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: int Reader::readInt<int>(void)
//{
//    mangled_ppc("??$readInt@H@Reader@@QAAHXZ");
//};

//public: hkArray<unsigned char, struct hkContainerTempAllocator>::hkArray<unsigned char, struct hkContainerTempAllocator>(int)
//{
//    mangled_ppc("??0?$hkArray@EUhkContainerTempAllocator@@@@QAA@H@Z");
//};

//public: hkArray<unsigned char, struct hkContainerTempAllocator>::~hkArray<unsigned char, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@EUhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: hkArray<float, struct hkContainerTempAllocator>::hkArray<float, struct hkContainerTempAllocator>(int)
//{
//    mangled_ppc("??0?$hkArray@MUhkContainerTempAllocator@@@@QAA@H@Z");
//};

//public: hkArray<float, struct hkContainerTempAllocator>::~hkArray<float, struct hkContainerTempAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@MUhkContainerTempAllocator@@@@QAA@XZ");
//};

//public: void hkArrayBase<struct hkDataClass::MemberInfo>::setSizeUnchecked(int)
//{
//    mangled_ppc("?setSizeUnchecked@?$hkArrayBase@UMemberInfo@hkDataClass@@@@QAAXH@Z");
//};

//public: hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>::~hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UMemberInfo@hkDataClass@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: __int64 Reader::readInt<__int64>(void)
//{
//    mangled_ppc("??$readInt@_J@Reader@@QAA_JXZ");
//};

//public: enum hkDataObject::Type Reader::readInt<enum hkDataObject::Type>(void)
//{
//    mangled_ppc("??$readInt@W4Type@hkDataObject@@@Reader@@QAA?AW4Type@hkDataObject@@XZ");
//};

//struct hkDataClass::MemberInfo * hkAllocateStack<struct hkDataClass::MemberInfo>(int, char const *)
//{
//    mangled_ppc("??$hkAllocateStack@UMemberInfo@hkDataClass@@@@YAPAUMemberInfo@hkDataClass@@HPBD@Z");
//};

//void hkDeallocateStack<struct hkDataClass::MemberInfo>(struct hkDataClass::MemberInfo *)
//{
//    mangled_ppc("??$hkDeallocateStack@UMemberInfo@hkDataClass@@@@YAXPAUMemberInfo@hkDataClass@@@Z");
//};

//public: void hkArray<unsigned char, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@EUhkContainerTempAllocator@@@@QAAXXZ");
//};

//public: void hkArray<float, struct hkContainerTempAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@MUhkContainerTempAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkDataClass::MemberInfo, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UMemberInfo@hkDataClass@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::construct<struct hkDataWorld::ClassCinfo::Member>(struct hkDataWorld::ClassCinfo::Member *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UMember@ClassCinfo@hkDataWorld@@@hkArrayUtil@@SAXPAUMember@ClassCinfo@hkDataWorld@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<float>::setOwnedData(float *, int, int)
//{
//    mangled_ppc("?setOwnedData@?$hkArrayBase@M@@QAAXPAMHH@Z");
//};

