/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkserialize\hkObjectCopier.h"
#include "havok\hkbase\hkClassEnum.h"
#include "havok\hkbase\hkOArchive.h"
#include "havok\hkbase\hkRadixSort.h"
#include "havok\hkbase\hkString.h"
#include "havok\hkbase\hkStringPtr.h"
#include "havok\hkbase\hkUnionFind.h"
#include "havok\hkserialize\hkRelocationInfo.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Copier\\hkObjectCopier.cpp"

/* ---------- definitions */

namespace
{
    struct DArray
    {
        void * data;
        int size;
        int capacityAndFlags;
    };

    struct HArray
    {
        hkClass * klass;
        void * data;
        int size;
        int capacityAndFlags;
    };

    inline bool inRange(int x, int lo, int hi)
    {
        return x >= lo && x < hi;
    }

    template<typename T>
    inline T min2(T a, T b)
    {
        return (a < b) ? a : b;
    }
}

/* ---------- prototypes */

int objectCopier_calcCArraySize(hkClassMember const & member);
void writeUlongArray(hkOArchive & oa, int elemsize, int nelem, void const * data);
void writePodArray(hkOArchive & oa, hkClassMember::Type type, int elemsize, int nelem, void const * data);
hkResult applyDefaultsFor(hkClass const & klass, hkClassMember const & member, int memberIndex, hkStreamWriter * stream);
void objectCopierPadUp(hkStreamWriter * writer, int alignment);
hkResult saveCstring(char const * str, int fromOffset, hkOArchive & dataOut, hkRelocationInfo & reloc);

/* ---------- globals */

/* ---------- public code */

hkObjectCopier::hkObjectCopier(hkStructureLayout const & layoutIn, hkStructureLayout const & layoutOut, Flags flags)
    : m_layoutIn(layoutIn)
    , m_layoutOut(layoutOut)
    , m_flags(flags)
{
    m_byteSwap = (m_layoutIn.getRules().m_littleEndian != m_layoutOut.getRules().m_littleEndian);
#line 45
    HK_ASSERT(0x3BCC68E5, layoutIn.getRules().m_bytesInPointer == sizeof(void*));
}

hkObjectCopier::~hkObjectCopier()
{
}

void hkObjectCopier::writeZero(hkOArchive & oa, hkClassMember const & member)
{
    int size = 0;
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
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
        size = member.getSizeInBytes();
        break;

    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_ULONG:
        size = m_layoutOut.getRules().m_bytesInPointer * objectCopier_calcCArraySize(member);
        break;

    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        // fall through
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_INPLACEARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
        if (member.getType() == hkClassMember::TYPE_HOMOGENEOUSARRAY)
        {
            size += m_layoutOut.getRules().m_bytesInPointer;
        }
        size += m_layoutOut.getRules().m_bytesInPointer;
        size += sizeof(int);
        if (member.getType() == hkClassMember::TYPE_ARRAY)
        {
            char emptyBuf[12] = { 0 };
            oa.writeRaw(emptyBuf, size);
            oa.write32u(hkArrayBase<int>::DONT_DEALLOCATE_FLAG);
            return;
        }
        break;

    case hkClassMember::TYPE_STRUCT:
        {
            hkClass const & structClass = member.getStructClass();
            size = structClass.getObjectSize() * objectCopier_calcCArraySize(member);
        }
        break;

    case hkClassMember::TYPE_VARIANT:
        size = m_layoutOut.getRules().m_bytesInPointer * 2 * objectCopier_calcCArraySize(member);
        break;

    default:
#line 170
        HK_ERROR(0x5EF4E5A4, "Unknown class member type found!");
        break;
    }

#line 174
    HK_ASSERT2(0x5EF4E5A4, size != 0, "Incorrect size for class member calculated.");
    hkLocalArray<char> zeroBytes(size);
    zeroBytes.setSize(size, 0);
    oa.writeRaw(zeroBytes.begin(), size);
}

int objectCopier_calcCArraySize(hkClassMember const & member)
{
    return member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
}

int hkObjectCopier::areMembersCompatible(hkClassMember const & src, hkClassMember const & dst)
{
    return (src.getType() == dst.getType()) &&
        ((src.getSubType() == dst.getSubType()) || (src.getType() == hkClassMember::TYPE_ENUM));
}

int hkObjectCopier::saveBody(void const * dataIn, hkClass const & klassIn, hkOArchive & dataOut, hkClass const & klassOut)
{
    hkStreamWriter * writer = dataOut.getStreamWriter();
    int classStart = writer->tell();

    for (int memberIndex = 0; memberIndex < klassOut.getNumMembers(); ++memberIndex)
    {
        hkClassMember const & memberOut = klassOut.getMember(memberIndex);
        int outOffset = classStart + memberOut.getOffset();
        writer->seek(outOffset, hkStreamWriter::STREAM_SET);

        if (memberOut.getFlags().get(hkClassMember::SERIALIZE_IGNORED))
        {
            if (m_flags.get(FLAG_RESPECT_SERIALIZE_IGNORED))
            {
                writeZero(dataOut, memberOut);
                continue;
            }
            else if (m_flags.get(FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED))
            {
                applyDefaultsFor(klassOut, memberOut, memberIndex, writer);
                continue;
            }
        }

        hkClassMember const * memberInPtr = klassIn.getMemberByName(memberOut.getName());
        if (memberInPtr != HK_NULL)
        {
            hkClassMember const & memberIn = *memberInPtr;
            if (areMembersCompatible(memberIn, memberOut))
            {
                void const * memberPtr = static_cast<char const *>(dataIn) + memberIn.getOffset();

                switch (memberOut.getType())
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
                case hkClassMember::TYPE_HALF:
                    {
                        int nIn = objectCopier_calcCArraySize(memberIn);
                        int nOut = objectCopier_calcCArraySize(memberOut);
                        int nelem = min2(nIn, nOut);
                        int memSize = memberOut.getSizeInBytes();
                        writePodArray(dataOut, memberOut.getType(), memSize / nOut, nelem, memberPtr);
                    }
                    break;

                case hkClassMember::TYPE_ULONG:
                    {
                        int nIn = objectCopier_calcCArraySize(memberIn);
                        int nOut = objectCopier_calcCArraySize(memberOut);
                        int nelem = min2(nIn, nOut);
                        writeUlongArray(dataOut, m_layoutOut.getRules().m_bytesInPointer, nelem, memberPtr);
                    }
                    break;

                case hkClassMember::TYPE_ENUM:
                    if (!memberIn.hasEnumClass() || !memberOut.hasEnumClass())
                    {
                        break;
                    }
                    {
                        int cArrIn = objectCopier_calcCArraySize(memberIn);
                        int cArrOut = objectCopier_calcCArraySize(memberOut);
                        int nelem = min2(cArrIn, cArrOut);
                        hkClassEnum const & enumIn = memberIn.getEnumClass();
                        hkClassEnum const & enumDst = memberOut.getEnumClass();
                        int inSizeBytes = memberIn.getSizeInBytes() / cArrIn;
                        void const * ptr = memberPtr;
#line 377
                        HK_ASSERT(0xC585890E, nelem >= 0);
                        for (int i = 0; i < nelem; ++i)
                        {
                            int valIn = memberIn.getEnumValue(ptr);
                            int valOut = 0;
                            char const * name;
                            if (enumIn.getNameOfValue(valIn, &name) == HK_SUCCESS)
                            {
                                if (enumDst.getValueOfName(name, &valOut) == HK_SUCCESS)
                                {
                                }
                                else
                                {
#line 390
                                    HK_WARN(0x337D3F12, "couldn't convert " << klassOut.getName() << "::" << enumDst.getName() << " " << name << " to a value");
                                }
                            }
                            else if (valIn != 0)
                            {
#line 395
                                HK_WARN(0x337D3F13, "couldn't convert " << klassIn.getName() << "::" << enumIn.getName() << " " << valIn << " to a name");
                            }

                            switch (inSizeBytes)
                            {
                            case 1:
                                dataOut.write8(static_cast<signed char>(valOut));
                                break;
                            case 2:
                                dataOut.write16(static_cast<short>(valOut));
                                break;
                            case 4:
                                dataOut.write32(valOut);
                                break;
                            }
                            ptr = hkAddByteOffsetConst(ptr, inSizeBytes);
                        }
                    }
                    break;

                case hkClassMember::TYPE_ZERO:
#line 409
                    HK_ASSERT2(0x5E995008, false, "hkClassMember::TYPE_ZERO deprecated.");
                    break;

                case hkClassMember::TYPE_POINTER:
                case hkClassMember::TYPE_FUNCTIONPOINTER:
                case hkClassMember::TYPE_CSTRING:
                case hkClassMember::TYPE_STRINGPTR:
                    {
                        int n = objectCopier_calcCArraySize(memberOut);
                        unsigned __int64 zero = 0;
                        for (int i = 0; i < n; ++i)
                        {
                            dataOut.writeRaw(&zero, m_layoutOut.getRules().m_bytesInPointer);
                        }
                    }
                    break;

                case hkClassMember::TYPE_ARRAY:
                case hkClassMember::TYPE_SIMPLEARRAY:
                case hkClassMember::TYPE_HOMOGENEOUSARRAY:
                    {
                        int arraySize = -1;
                        if (memberOut.getType() == hkClassMember::TYPE_HOMOGENEOUSARRAY)
                        {
                            unsigned __int64 zero = 0;
                            dataOut.writeArrayGeneric(&zero, m_layoutOut.getRules().m_bytesInPointer, 1);
                            if (static_cast<HArray const *>(memberPtr)->klass != HK_NULL)
                            {
                                arraySize = static_cast<HArray const *>(memberPtr)->size;
                            }
                            else
                            {
#line 442
                                HK_WARN(0xABBA5A55, "Can't copy homogeneous array. No hkClass for " << klassIn.getName() << "::" << memberIn.getName() << ".");
                                arraySize = 0;
                            }
                        }
                        else if (memberOut.getSubType() == hkClassMember::TYPE_VOID)
                        {
                            arraySize = 0;
                        }
                        else
                        {
                            arraySize = static_cast<DArray const *>(memberPtr)->size;
                        }
#line 454
                        HK_ASSERT(0xC585890E, arraySize >= 0);

                        unsigned __int64 zero = 0;
                        dataOut.writeArrayGeneric(&zero, m_layoutOut.getRules().m_bytesInPointer, 1);
                        dataOut.write32(arraySize);
                        if (memberOut.getType() == hkClassMember::TYPE_ARRAY)
                        {
                            int cap = arraySize | hkArrayBase<int>::DONT_DEALLOCATE_FLAG;
                            dataOut.write32(cap);
                        }
                    }
                    break;

                case hkClassMember::TYPE_STRUCT:
                    {
                        hkClass const * klassInPtr = memberIn.getClass();
                        hkClass const * dstClass = memberOut.getClass();
                        if (klassInPtr != HK_NULL && dstClass != HK_NULL)
                        {
                            int nelem = min2(objectCopier_calcCArraySize(memberIn), objectCopier_calcCArraySize(memberOut));
                            for (int i = 0; i < nelem; ++i)
                            {
                                void const * elemPtr = static_cast<char const *>(memberPtr) + i * klassInPtr->getObjectSize();
                                saveBody(elemPtr, *klassInPtr, dataOut, *dstClass);
                            }
                        }
                    }
                    break;

                case hkClassMember::TYPE_VARIANT:
                    {
                        unsigned __int64 nullData[2] = { 0, 0 };
                        int nelem = min2(objectCopier_calcCArraySize(memberIn), objectCopier_calcCArraySize(memberOut));
                        for (int i = 0; i < nelem; ++i)
                        {
                            dataOut.writeArrayGeneric(nullData, m_layoutOut.getRules().m_bytesInPointer, 2);
                        }
                    }
                    break;

                case hkClassMember::TYPE_FLAGS:
                    if (!memberIn.hasEnumClass() || !memberOut.hasEnumClass())
                    {
                        break;
                    }
                    {
                        int nIn = objectCopier_calcCArraySize(memberIn);
                        int nOut = objectCopier_calcCArraySize(memberOut);
                        int nelem = min2(nIn, nOut);
                        hkClassEnum const & enumIn = memberIn.getEnumClass();
                        hkClassEnum const & enumDst = memberOut.getEnumClass();
                        int elemSize = memberIn.getSizeInBytes() / nIn;
                        void const * valPtr = memberPtr;
#line 506
                        HK_ASSERT(0xC585890E, nelem >= 0);
                        for (int i = 0; i < nelem; ++i)
                        {
                            int flagVal = memberIn.getEnumValue(valPtr);
                            hkArray<char const *> names;
                            int remFlag = 0;
                            enumIn.decomposeFlags(flagVal, names, remFlag);
                            int outValue = 0;
                            for (int j = 0; j < names.getSize(); ++j)
                            {
                                int bit;
                                if (enumDst.getValueOfName(names[j], &bit) == HK_SUCCESS)
                                {
                                    outValue |= bit;
                                }
                                else
                                {
#line 524
                                    HK_WARN(0x718F5BFD, "Flags " << klassIn.getName() << "::" << memberIn.getName() << "(" << names[j] << ") no longer a valid flag.");
                                    remFlag |= bit;
                                }
                            }
                            if (remFlag != 0)
                            {
                                int outRem = 0;
                                enumDst.decomposeFlags(remFlag, names, outRem);
                                outValue |= outRem;
#line 535
                                HK_WARN(0x718F5BFE, "Propagating unknown nonconflicting flag bits in " << klassIn.getName() << "::" << memberIn.getName() << "(" << outRem << ")");
                            }

                            switch (elemSize)
                            {
                            case 1:
                                dataOut.write8(static_cast<signed char>(outValue));
                                break;
                            case 2:
                                dataOut.write16(static_cast<short>(outValue));
                                break;
                            case 4:
                                dataOut.write32(outValue);
                                break;
                            }
                            valPtr = hkAddByteOffsetConst(valPtr, elemSize);
                        }
                    }
                    break;

                default:
#line 551
                    HK_ERROR(0x641E3E03, "Unknown class member found during write of data.");
                    break;
                }
                continue;
            }
        }
        applyDefaultsFor(klassOut, memberOut, memberIndex, writer);
    }

    dataOut.getStreamWriter()->seek(classStart + klassOut.getObjectSize(), hkStreamWriter::STREAM_SET);
    return classStart;
}

void writeUlongArray(hkOArchive & oa, int elemsize, int nelem, void const * data)
{
    if (elemsize == sizeof(hkUlong))
    {
        oa.writeArrayGeneric(data, elemsize, nelem);
    }
    else
    {
        typedef unsigned __int64 TargetUlong;
#line 195
        HK_ASSERT(0x57D9C255, elemsize == sizeof(TargetUlong));
        hkLocalBuffer<TargetUlong> tmp(nelem, HK_NULL);
        hkUlong const * ptr = static_cast<hkUlong const *>(data);
        for (int i = 0; i < nelem; ++i)
        {
            tmp[i] = ptr[i];
        }
        oa.writeArrayGeneric(tmp.begin(), elemsize, nelem);
    }
}

void writePodArray(hkOArchive & oa, hkClassMember::Type type, int elemsize, int nelem, void const * data)
{
    switch (type)
    {
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
        nelem *= static_cast<unsigned int>(elemsize) / sizeof(float);
        elemsize = sizeof(float);
        // fall through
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
    case hkClassMember::TYPE_HALF:
        oa.writeArrayGeneric(data, elemsize, nelem);
        break;

    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_INPLACEARRAY:
    case hkClassMember::TYPE_STRUCT:
    case hkClassMember::TYPE_SIMPLEARRAY:
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
    case hkClassMember::TYPE_VARIANT:
    case hkClassMember::TYPE_ULONG:
#line 249
        HK_ASSERT2(0x747E1E04, 0, "Write POD array called with non-pod type.");
        // fall through
    default:
#line 253
        HK_ERROR(0x747E1E03, "Unknown class member found during write of plain data array.");
        break;
    }
}

hkResult applyDefaultsFor(hkClass const & klass, hkClassMember const & member, int memberIndex, hkStreamWriter * stream)
{
    hkResult res = klass.getDefault(memberIndex, stream);
    if (member.getType() == hkClassMember::TYPE_STRUCT)
    {
        hkClass const * sub = member.getClass();
        if (sub != HK_NULL)
        {
            int csize = objectCopier_calcCArraySize(member);
            for (int c = 0; c < csize; ++c)
            {
                for (int i = 0; i < sub->getNumMembers(); ++i)
                {
                    hkClassMember const & m = sub->getMember(i);
                    if (applyDefaultsFor(*sub, m, i, stream) == HK_SUCCESS)
                    {
                        res = HK_SUCCESS;
                    }
                }
            }
        }
    }
    return res;
}

void hkObjectCopier::saveExtras(void const * dataIn, hkClass const & klassIn, hkOArchive & dataOut, hkClass const & klassOut, int classStart, hkRelocationInfo & fixups, int level)
{
    if (level == 0)
    {
        fixups.addFinish(classStart, klassOut.getName());
    }
    ++level;

    for (int memberIndex = 0; memberIndex < klassOut.getNumMembers(); ++memberIndex)
    {
        hkClassMember const & memberOut = klassOut.getMember(memberIndex);
        hkClassMember const * memberInPtr = klassIn.getMemberByName(memberOut.getName());
        if (memberInPtr != HK_NULL)
        {
            hkClassMember const & memberIn = *memberInPtr;
            void const * ptr = static_cast<char const *>(dataIn) + memberIn.getOffset();

            if (!areMembersCompatible(memberIn, memberOut))
            {
                continue;
            }
            if (m_flags.get(FLAG_RESPECT_SERIALIZE_IGNORED) && memberOut.getFlags().get(hkClassMember::SERIALIZE_IGNORED))
            {
                continue;
            }

            switch (memberOut.getType())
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
            case hkClassMember::TYPE_ENUM:
            case hkClassMember::TYPE_ULONG:
            case hkClassMember::TYPE_FLAGS:
            case hkClassMember::TYPE_HALF:
                break;

            case hkClassMember::TYPE_CSTRING:
                {
                    char const * str = *static_cast<char const * const *>(ptr);
                    if (str != HK_NULL)
                    {
                        saveCstring(str, classStart + memberOut.getOffset(), dataOut, fixups);
                    }
                }
                break;

            case hkClassMember::TYPE_STRINGPTR:
                {
                    hkStringPtr const * sp = static_cast<hkStringPtr const *>(ptr);
                    if (sp->cString() != HK_NULL)
                    {
                        saveCstring(*sp, classStart + memberOut.getOffset(), dataOut, fixups);
                    }
                }
                break;

            case hkClassMember::TYPE_POINTER:
                {
#line 657
                    HK_ASSERT2(0x4CA4F06D, (memberOut.getSubType() != hkClassMember::TYPE_CSTRING && memberOut.getSubType() != hkClassMember::TYPE_STRINGPTR && memberOut.getSubType() != hkClassMember::TYPE_POINTER), "The pointer to c-string and general pointers are unsupported.");
                    int nelem = min2(objectCopier_calcCArraySize(memberIn), objectCopier_calcCArraySize(memberOut));
                    int inElemSize = memberIn.getSizeInBytes() / objectCopier_calcCArraySize(memberIn);
                    for (int i = 0; i < nelem; ++i)
                    {
                        void * const * ptrAddr = static_cast<void * const *>(static_cast<void const *>(static_cast<char const *>(ptr) + i * inElemSize));
                        void * elemPtr = *ptrAddr;
                        if (elemPtr != HK_NULL)
                        {
                            int off = memberOut.getOffset() + i * m_layoutOut.getRules().m_bytesInPointer;
                            if (memberOut.getSubType() == hkClassMember::TYPE_CHAR)
                            {
                                saveCstring(static_cast<char const *>(elemPtr), classStart + off, dataOut, fixups);
                            }
                            else
                            {
                                fixups.addGlobal(classStart + off, elemPtr, memberOut.getClass(), 0);
                            }
                        }
                    }
                }
                break;

            case hkClassMember::TYPE_FUNCTIONPOINTER:
                break;

            case hkClassMember::TYPE_ARRAY:
            case hkClassMember::TYPE_INPLACEARRAY:
            case hkClassMember::TYPE_SIMPLEARRAY:
                {
                    DArray const * carray = static_cast<DArray const *>(ptr);
                    if (carray->size != 0)
                    {
#line 692
                        HK_ASSERT(0xC585890E, carray->size >= 0);
                        if (memberOut.getSubType() == hkClassMember::TYPE_VOID)
                        {
                        }
                        else if (memberOut.getSubType() == hkClassMember::TYPE_POINTER)
                        {
                            fixups.addLocal(classStart + memberOut.getOffset(), dataOut.getStreamWriter()->tell());
                            unsigned __int64 zero = 0;
                            int elemSize = memberIn.getArrayMemberSize();
                            DArray const * arr = static_cast<DArray const *>(ptr);
                            for (int i = 0; i < arr->size; ++i)
                            {
                                void * elemPtr = *reinterpret_cast<void * const *>(static_cast<char const *>(arr->data) + i * elemSize);
                                if (elemPtr != HK_NULL)
                                {
                                    fixups.addGlobal(dataOut.getStreamWriter()->tell(), elemPtr, memberIn.getClass(), 0);
                                }
                                dataOut.writeRaw(&zero, m_layoutOut.getRules().m_bytesInPointer);
                            }
                        }
                        else if (memberOut.getSubType() == hkClassMember::TYPE_CSTRING)
                        {
                            fixups.addLocal(classStart + memberOut.getOffset(), dataOut.getStreamWriter()->tell());
                            unsigned __int64 zero = 0;
                            DArray const * arr = static_cast<DArray const *>(ptr);
                            int startOffset = dataOut.getStreamWriter()->tell();
                            for (int i = 0; i < arr->size; ++i)
                            {
                                dataOut.writeRaw(&zero, m_layoutOut.getRules().m_bytesInPointer);
                            }
                            for (int i = 0; i < arr->size; ++i)
                            {
                                if (static_cast<char const * const *>(arr->data)[i] != HK_NULL)
                                {
                                    saveCstring(static_cast<char const * const *>(arr->data)[i], startOffset + i * m_layoutOut.getRules().m_bytesInPointer, dataOut, fixups);
                                }
                            }
                        }
                        else if (memberOut.getSubType() == hkClassMember::TYPE_STRINGPTR)
                        {
                            fixups.addLocal(classStart + memberOut.getOffset(), dataOut.getStreamWriter()->tell());
                            unsigned __int64 zero = 0;
                            DArray const * inArr = static_cast<DArray const *>(ptr);
                            int beginOff = dataOut.getStreamWriter()->tell();
                            for (int i = 0; i < inArr->size; ++i)
                            {
                                dataOut.writeRaw(&zero, m_layoutOut.getRules().m_bytesInPointer);
                            }
                            for (int i = 0; i < inArr->size; ++i)
                            {
                                if ((static_cast<hkStringPtr const *>(inArr->data) + i)->cString() != HK_NULL)
                                {
                                    saveCstring(static_cast<hkStringPtr const *>(inArr->data)[i], beginOff + i * m_layoutOut.getRules().m_bytesInPointer, dataOut, fixups);
                                }
                            }
                        }
                        else if (memberOut.getSubType() == hkClassMember::TYPE_STRUCT)
                        {
                            int structBase = dataOut.getStreamWriter()->tell();
                            fixups.addLocal(classStart + memberOut.getOffset(), structBase);
                            hkClass const * pClassIn = memberIn.getClass();
                            hkClass const * dstClass = memberOut.getClass();
                            if (pClassIn != HK_NULL && dstClass != HK_NULL)
                            {
                                char const * data = static_cast<char const *>(carray->data);
                                for (int i = 0; i < carray->size; ++i)
                                {
                                    saveBody(data + i * pClassIn->getObjectSize(), *pClassIn, dataOut, *dstClass);
                                }
                                for (int i = 0; i < carray->size; ++i)
                                {
                                    saveExtras(data + i * pClassIn->getObjectSize(), *pClassIn, dataOut, *dstClass, structBase + i * dstClass->getObjectSize(), fixups, level);
                                }
                            }
                        }
                        else if (memberOut.getSubType() == hkClassMember::TYPE_VARIANT)
                        {
                            int start = dataOut.getStreamWriter()->tell();
                            fixups.addLocal(classStart + memberOut.getOffset(), start);
                            DArray const * inArr = static_cast<DArray const *>(ptr);
                            for (int i = 0; i < inArr->size; ++i)
                            {
                                unsigned __int64 zeros[2] = { 0, 0 };
                                dataOut.writeArrayGeneric(zeros, m_layoutOut.getRules().m_bytesInPointer, 2);
                            }
                            for (int i = 0; i < inArr->size; ++i)
                            {
                                int off = i * 2 * m_layoutOut.getRules().m_bytesInPointer;
                                if (static_cast<hkVariant const *>(inArr->data)[i].m_object != HK_NULL)
                                {
                                    fixups.addGlobal(start + off, static_cast<hkVariant const *>(inArr->data)[i].m_object, static_cast<hkVariant const *>(inArr->data)[i].m_class, 0);
                                }
                                if (static_cast<hkVariant const *>(inArr->data)[i].m_class != HK_NULL)
                                {
                                    fixups.addGlobal(start + off + m_layoutOut.getRules().m_bytesInPointer, const_cast<hkClass *>(static_cast<hkVariant const *>(inArr->data)[i].m_class), &hkClassClass, 0);
                                }
                            }
                        }
                        else
                        {
                            fixups.addLocal(classStart + memberOut.getOffset(), dataOut.getStreamWriter()->tell());
                            if (memberOut.getSubType() == hkClassMember::TYPE_ULONG)
                            {
                                writeUlongArray(dataOut, m_layoutOut.getRules().m_bytesInPointer, carray->size, carray->data);
                            }
                            else
                            {
                                writePodArray(dataOut, memberOut.getSubType(), memberOut.getArrayMemberSize(), carray->size, carray->data);
                            }
                        }
                    }
                }
                break;

            case hkClassMember::TYPE_HOMOGENEOUSARRAY:
                {
                    HArray const * darray = static_cast<HArray const *>(ptr);
                    if (darray->klass != HK_NULL)
                    {
                        hkClass const * klassInElem = darray->klass;
                        fixups.addGlobal(classStart + memberOut.getOffset(), darray->klass, &hkClassClass, 1);
                        int start = dataOut.getStreamWriter()->tell();
                        fixups.addLocal(classStart + memberOut.getOffset() + m_layoutOut.getRules().m_bytesInPointer, start);
                        char const * elemBase = static_cast<char const *>(darray->data);
                        hkClass const * klassOutElem = klassInElem;
#line 856
                        HK_ASSERT(0xC585890E, darray->size >= 0);
                        for (int i = 0; i < darray->size; ++i)
                        {
                            saveBody(elemBase + i * klassInElem->getObjectSize(), *klassInElem, dataOut, *klassOutElem);
                        }
                        for (int i = 0; i < darray->size; ++i)
                        {
                            saveExtras(elemBase + i * klassInElem->getObjectSize(), *klassInElem, dataOut, *klassOutElem, start + i * klassOutElem->getObjectSize(), fixups, level);
                        }
                    }
                    else
                    {
#line 870
                        HK_WARN(0x34F95A55, "No hkClass for " << klassIn.getName() << "::" << memberIn.getName() << ".");
                    }
                }
                break;

            case hkClassMember::TYPE_STRUCT:
                {
                    hkClass const * pClassIn = memberIn.getClass();
                    hkClass const * dstClass = memberOut.getClass();
                    if (pClassIn != HK_NULL && dstClass != HK_NULL)
                    {
                        int outOffset = classStart + memberOut.getOffset();
                        int nIn = objectCopier_calcCArraySize(memberIn);
                        int nOut = objectCopier_calcCArraySize(memberOut);
                        int nelem = min2(nIn, nOut);
#line 884
                        HK_ASSERT(0xC585890E, nelem >= 0);
                        for (int i = 0; i < nelem; ++i)
                        {
                            void const * elemPtr = static_cast<char const *>(ptr) + i * pClassIn->getObjectSize();
                            saveExtras(elemPtr, *pClassIn, dataOut, *dstClass, outOffset + i * dstClass->getObjectSize(), fixups, level);
                        }
                    }
                }
                break;

            case hkClassMember::TYPE_VARIANT:
                {
                    int nIn = objectCopier_calcCArraySize(memberIn);
                    int nOut = objectCopier_calcCArraySize(memberOut);
                    int nelem = min2(nIn, nOut);
                    for (int i = 0; i < nelem; ++i)
                    {
                        void * objPtr = const_cast<char *>(static_cast<char const *>(ptr) + (i * 2) * m_layoutIn.getRules().m_bytesInPointer);
                        void * clsPtr = const_cast<char *>(static_cast<char const *>(ptr) + (i * 2 + 1) * m_layoutIn.getRules().m_bytesInPointer);
                        objPtr = *static_cast<void * const *>(objPtr);
                        clsPtr = *static_cast<void * const *>(clsPtr);
                        if (objPtr != HK_NULL)
                        {
                            fixups.addGlobal(classStart + memberOut.getOffset() + (i * 2) * m_layoutOut.getRules().m_bytesInPointer, objPtr, static_cast<hkClass const *>(clsPtr), 0);
                        }
                        if (clsPtr != HK_NULL)
                        {
                            fixups.addGlobal(classStart + memberOut.getOffset() + (i * 2 + 1) * m_layoutOut.getRules().m_bytesInPointer, clsPtr, &hkClassClass, 0);
                        }
                    }
                }
                break;

        case hkClassMember::TYPE_ZERO:
#line 928
            HK_ERROR(0x641E3E05, "TYPE_ZERO should not occur.");
            break;

        default:
#line 933
            HK_ERROR(0x641E3E05, "Unknown class member found during write of data.");
            break;
        }

        objectCopierPadUp(dataOut.getStreamWriter(), 16);
        }
    }
}

void objectCopierPadUp(hkStreamWriter * writer, int alignment)
{
    int pos = writer->tell();
    hkLocalArray<char> pad(alignment);
    char padChar = 0x7f;
    pad.setSize(alignment, 0x7f);
    if (pos & (alignment - 1))
    {
        writer->write(pad.begin(), alignment - (pos & (alignment - 1)));
    }
}

hkResult saveCstring(char const * str, int fromOffset, hkOArchive & dataOut, hkRelocationInfo & reloc)
{
    objectCopierPadUp(dataOut.getStreamWriter(), 2);
    reloc.addLocal(fromOffset, dataOut.getStreamWriter()->tell());
    dataOut.writeRaw(str, hkString::strLen(str) + 1);
    return HK_SUCCESS;
}

hkResult hkObjectCopier::copyObject(void const * dataIn, hkClass const & klassIn, hkStreamWriter * dataOut, hkClass const & klassOut, hkRelocationInfo & reloc)
{
    int objectStart = dataOut->tell();
    int localStart = reloc.m_local.getSize();
    int initGlob = reloc.m_global.getSize();
    int nFinishStart = reloc.m_finish.getSize();
    int importBegin = reloc.m_imports.getSize();

    hkOArchive oa(dataOut, m_byteSwap);
    int classStart = saveBody(dataIn, klassIn, oa, klassOut);
    objectCopierPadUp(dataOut, 16);
    saveExtras(dataIn, klassIn, oa, klassOut, classStart, reloc, 0);
    objectCopierPadUp(dataOut, 16);

    char const assertMsg[] = "Fixup out of range in platform write.";
    {
        int objectEnd = dataOut->tell();
        int i;

        for (i = localStart; i < reloc.m_local.getSize(); ++i)
        {
            hkRelocationInfo::Local & fix = reloc.m_local[i];
#line 971
            HK_ASSERT2(0x4EA064F8, inRange(fix.m_fromOffset, objectStart, objectEnd), assertMsg);
#line 972
            HK_ASSERT2(0x68CA252C, inRange(fix.m_toOffset, objectStart, objectEnd), assertMsg);
        }
        for (i = initGlob; i < reloc.m_global.getSize(); ++i)
        {
            hkRelocationInfo::Global & fix = reloc.m_global[i];
#line 977
            HK_ASSERT2(0x747A20CD, inRange(fix.m_fromOffset, objectStart, objectEnd), assertMsg);
        }
        for (i = nFinishStart; i < reloc.m_finish.getSize(); ++i)
        {
            hkRelocationInfo::Finish & fix = reloc.m_finish[i];
#line 982
            HK_ASSERT2(0x24C38635, inRange(fix.m_fromOffset, objectStart, objectEnd), assertMsg);
        }
        for (i = importBegin; i < reloc.m_imports.getSize(); ++i)
        {
            hkRelocationInfo::Import & fix = reloc.m_imports[i];
#line 987
            HK_ASSERT2(0x3FE40756, inRange(fix.m_fromOffset, objectStart, objectEnd), assertMsg);
        }
    }

    return oa.isOk() ? HK_SUCCESS : HK_FAILURE;
}
