/* ---------- headers */

#define HK_LIBRARY_BUILD
#include "havok\hkvisualize\hkInspectProcess.h"

#include "havok/hkbase/hkArrayStreamWriter.h"
#include "havok/hkbase/hkClassMemberClass.h"
#include "havok/hkvisualize/hkDisplaySerializeIStream.h"
#include "havok/hkvisualize/hkDisplaySerializeOStream.h"
#include "havok/hkvisualize/hkObjectSerialize.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkputilities/hkpPhysicsContext.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Process\\hkInspectProcess.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

int hkInspectProcess::m_tag;

/* ---------- public code */

hkProcess * hkInspectProcess::create(hkArray<hkProcessContext *> const & contexts)
{
    return new hkInspectProcess(contexts);
}

void hkInspectProcess::registerProcess()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

void myTrackedObjectCallback(void * ptr, hkClass const * klass, hkBool added, void * userHandle)
{
    hkInspectProcess * process = static_cast<hkInspectProcess *>(userHandle);
    if (added)
    {
#line 29
        HK_ASSERT(0x210f3135, klass && ptr);
        process->addTopLevelObject(ptr, *klass);
    }
    else
    {
#line 34
        HK_ASSERT(0x77833b63, ptr);
        process->removeTopLevelObject(ptr);
    }
}

hkInspectProcess::hkInspectProcess(hkArray<hkProcessContext *> const & contexts)
    : hkProcess(true)
{
    m_owner = contexts.getSize() > 0 ? contexts[0]->m_owner : HK_NULL;
    if (m_owner)
    {
        m_owner->addReference();
        m_owner->addTrackedObjectCallback(myTrackedObjectCallback, this);
    }
}

hkInspectProcess::~hkInspectProcess()
{
    if (m_owner)
    {
        hkArray<hkVisualDebuggerTrackedObject> const & objects = m_owner->getTrackedObjects();
        for (int i = 0; i < objects.getSize(); ++i)
        {
            hkVisualDebuggerTrackedObject const & object = objects[i];
            removeTopLevelObject(object.m_object);
        }
        m_owner->removeTrackedObjectCallback(myTrackedObjectCallback);
        m_owner->removeReference();
    }
}

void hkInspectProcess::init()
{
    if (m_owner)
    {
        int length = 13;
        m_outStream->write32u(length);
        m_outStream->write8u(32);
        m_outStream->write64u(reinterpret_cast<hkUlong>(&hkClassClass));
        m_outStream->write8u(hkStructureLayout::HostLayoutRules.m_bytesInPointer);
        m_outStream->write8u(hkStructureLayout::HostLayoutRules.m_littleEndian);
        m_outStream->write8u(hkStructureLayout::HostLayoutRules.m_reusePaddingOptimization);
        m_outStream->write8u(hkStructureLayout::HostLayoutRules.m_emptyBaseClassOptimization);
        hkArray<hkVisualDebuggerTrackedObject> const & trackedObjects = m_owner->getTrackedObjects();
        for (int i = 0; i < trackedObjects.getSize(); ++i)
        {
            hkVisualDebuggerTrackedObject const & object = trackedObjects[i];
            addTopLevelObject(object.m_object, *object.m_class);
        }
    }
}

void hkInspectProcess::step(float frameTime)
{
    hkArray<ObjectPair> written;
    for (int i = 0; i < m_autoUpdate.getSize(); ++i)
    {
        written.setSize(0);
        writeObject(m_autoUpdate[i].m_object, *m_autoUpdate[i].m_class, false, written);
    }
}

void hkInspectProcess::getConsumableCommands(unsigned char *& commands, int & count)
{
    static unsigned char commandList[] = { 33, 34, 35, 36, 37 };
    commands = commandList;
    count = sizeof(commandList);
}

void * _FindMemberItem(void * ptr, hkArray<unsigned short> const & memberPath, int curMemberIndex,
    hkClassMember::Type type, hkClassMember::Type subType, hkClassMember const * member)
{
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
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
#line 150
        HK_ASSERT(0x0aa0ba0b, memberPath.getSize() == (curMemberIndex + 1));
        return ptr;
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
    {
        int index = memberPath[curMemberIndex + 1];
        float * vector = static_cast<float *>(ptr) + index * 4;
        return _FindMemberItem(vector, memberPath, curMemberIndex + 1, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, member);
    }
    case hkClassMember::TYPE_POINTER:
        return HK_NULL;
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
    {
        int index = memberPath[curMemberIndex + 1];
        char ** array = static_cast<char **>(ptr);
        char * element = *array + member->getArrayMemberSize() * index;
        return _FindMemberItem(element, memberPath, curMemberIndex + 1, member->getSubType(), hkClassMember::TYPE_VOID, member);
    }
    case hkClassMember::TYPE_STRUCT:
    {
        hkClass const * klass = member && member->hasClass() ? &member->getStructClass() : HK_NULL;
        if (klass)
        {
            int index = memberPath[curMemberIndex + 1];
            hkClassMember const & childMember = klass->getMember(index);
            return _FindMemberItem(static_cast<char *>(ptr) + childMember.getOffset(), memberPath, curMemberIndex + 1, childMember.getType(), childMember.getSubType(), &childMember);
        }
    }
    }
    return HK_NULL;
}

void hkInspectProcess::consumeCommand(unsigned char command)
{
    switch (command)
    {
    case 33:
    case 34:
    case 36:
        break;
    case 37:
    {
        unsigned __int64 objectId = m_inStream->read64u();
        unsigned __int64 classID = m_inStream->read64u();
        unsigned short pathLength = m_inStream->read16u();
        hkArray<unsigned short> memberPath(pathLength);
        memberPath.setSize(pathLength);
        for (int i = 0; i < pathLength; ++i)
            memberPath[i] = m_inStream->read16u();

        unsigned int length = m_inStream->read32u();
        hkArray<unsigned char> bytes(length);
        bytes.setSize(length);
        m_inStream->readRaw(bytes.begin(), length);
        if (objectId > 0 && classID > 0 && memberPath.getSize() > 0 && length > 0)
        {
            char * objectData = reinterpret_cast<char *>(objectId);
            hkClass * klass = reinterpret_cast<hkClass *>(classID);
            hkClassMember const & member = klass->getMember(memberPath[0]);
            void * address = _FindMemberItem(objectData + member.getOffset(), memberPath, 0, member.getType(), member.getSubType(), &member);
            if (address)
                hkString::memCpy(address, bytes.begin(), length);
        }
        break;
    }
    default:
        break;
    case 35:
    {
        unsigned __int64 objectId = m_inStream->read64u();
        unsigned __int64 classID = m_inStream->read64u();
        unsigned char updateFlags = m_inStream->read8u();
        if (objectId > 0 && classID > 0)
        {
            void * object = reinterpret_cast<void *>(objectId);
            hkClass * klass = reinterpret_cast<hkClass *>(classID);
            hkArray<ObjectPair> seenObjects;
            bool recurse = klass == &hkClassClass || (updateFlags & 2);
            writeObject(object, *klass, recurse, seenObjects);
            int const index = m_autoUpdate.getSize();
            int num;
            for (num = 0; num < index; ++num)
            {
                if (m_autoUpdate[num].m_object == object)
                    break;
            }
            bool found = num != index;
            if (updateFlags & 1)
            {
                if (!found)
                {
                    ObjectPair & pair = m_autoUpdate.expandOne();
                    pair.m_class = klass;
                    pair.m_object = object;
                }
            }
            else if (found)
                m_autoUpdate.removeAt(num);
        }
    }
    }
}

int hkInspectProcess::addTopLevelObject(void * ptr, hkClass const & klass)
{
    int size = 17;
    m_outStream->write32u(size);
    hkClass const * actualClass = &klass;
    if (m_owner->getClassReg() && klass.hasVtable())
    {
        actualClass = m_owner->getClassReg()->getClassFromVirtualInstance(ptr);
        if (!actualClass)
            actualClass = &klass;
    }
    m_outStream->write8u(33);
    m_outStream->write64u(reinterpret_cast<hkUlong>(ptr));
    m_outStream->write64u(reinterpret_cast<hkUlong>(actualClass));
    return size;
}

int hkInspectProcess::removeTopLevelObject(void * ptr)
{
    int size = 9;
    m_outStream->write32u(size);
    m_outStream->write8u(34);
    m_outStream->write64u(reinterpret_cast<hkUlong>(ptr));
    int count = m_autoUpdate.getSize();
    for (int i = 0; i < count; ++i)
    {
        if (m_autoUpdate[i].m_object == ptr)
        {
            m_autoUpdate.removeAt(i);
            break;
        }
    }
    return size;
}

int hkInspectProcess::writeObject(void const * ptr, hkClass const & klass, hkBool recurse, hkArray<ObjectPair> & written)
{
    hkStructureLayout layout(hkStructureLayout::MsvcWin32LayoutRules);
    hkArray<hkObjectSerialize::GlobalFixup> globalRefs;
    hkClass const * actualClass = &klass;
    if (m_owner->getClassReg() && klass.hasVtable())
    {
        actualClass = m_owner->getClassReg()->getClassFromVirtualInstance(ptr);
        if (!actualClass)
            actualClass = &klass;
    }
    if (recurse)
    {
        int i = 0;
        while (i < written.getSize() && written[i].m_object != ptr)
            ++i;
        if (i < written.getSize())
            return 0;
        ObjectPair & pair = written.expandOne();
        pair.m_object = ptr;
        pair.m_class = actualClass;
    }
    hkArray<char> data;
    hkArrayStreamWriter stream(&data, hkArrayStreamWriter::ARRAY_INPLACE);
    int bytes = hkObjectSerialize::writeObject(&stream, layout, reinterpret_cast<hkUlong>(ptr), ptr, *actualClass, globalRefs);
    if (bytes != data.getSize() || bytes < 1)
        return -1;
    int packetSize = bytes + 1;
    m_outStream->write32u(packetSize);
    m_outStream->write8u(36);
    m_outStream->writeRaw(data.begin(), data.getSize());
    if (recurse)
    {
        for (int i = 0; i < globalRefs.getSize(); ++i)
        {
            hkObjectSerialize::GlobalFixup const & global = globalRefs[i];
            void const * ptrOut = reinterpret_cast<void const *>(global.m_toID);
            hkClass * klass = reinterpret_cast<hkClass *>(global.m_toClassID);
            packetSize += writeObject(ptrOut, *klass, true, written);
        }
    }
    return packetSize;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkInspectProcess::`vftable'{for `hkProcess'}; // "??_7hkInspectProcess@@6BhkProcess@@@"
// const hkInspectProcess::`vftable'{for `hkReferencedObject'}; // "??_7hkInspectProcess@@6BhkReferencedObject@@@"
// const hkInspectProcess::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkInspectProcess@@6BhkReferencedObject@@@"
// hkInspectProcess::`RTTI Class Hierarchy Descriptor'; // "??_R3hkInspectProcess@@8"
// hkInspectProcess::`RTTI Base Class Array'; // "??_R2hkInspectProcess@@8"
// hkInspectProcess::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkInspectProcess@@8"
// const hkInspectProcess::`RTTI Complete Object Locator'{for `hkProcess'}; // "??_R4hkInspectProcess@@6BhkProcess@@@"
// class hkInspectProcess::`RTTI Type Descriptor'; // "??_R0?AVhkInspectProcess@@@8"
// protected: static int hkInspectProcess::m_tag; // "?m_tag@hkInspectProcess@@1HA"

// public: static class hkProcess * hkInspectProcess::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// public: static void hkInspectProcess::registerProcess(void);
// public: hkInspectProcess::hkInspectProcess(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &);
// void myTrackedObjectCallback(void *, class hkClass const *, class hkBool, void *);
// public: virtual hkInspectProcess::~hkInspectProcess(void);
// public: virtual void hkInspectProcess::init(void);
// public: virtual void hkInspectProcess::step(float);
// public: virtual void hkInspectProcess::getConsumableCommands(unsigned char *&, int &);
// public: virtual void hkInspectProcess::consumeCommand(unsigned char);
// void * _FindMemberItem(void *, class hkArray<unsigned short, struct hkContainerHeapAllocator> const &, int, enum hkClassMember::Type, enum hkClassMember::Type, class hkClassMember const *);
// public: int hkInspectProcess::addTopLevelObject(void *, class hkClass const &);
// public: int hkInspectProcess::removeTopLevelObject(void *);
// public: int hkInspectProcess::writeObject(void const *, class hkClass const &, class hkBool, class hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator> &);
// public: static void * hkInspectProcess::operator new(unsigned int);
// public: static char const * hkInspectProcess::getName(void);
// public: virtual int hkInspectProcess::getProcessTag(void);
// merged_84821D70;
// public: static void hkInspectProcess::operator delete(void *);
// public: class hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator> const & hkVisualDebugger::getTrackedObjects(void) const;
// public: unsigned short hkIArchive::read16u(void);
// public: unsigned int hkIArchive::read32u(void);
// public: class hkVtableClassRegistry const * hkVisualDebugger::getClassReg(void) const;
// public: hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::setSize(int);
// public: struct hkInspectProcess::ObjectPair & hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::expandOne(void);
// public: hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>::hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>(void);
// public: struct hkVisualDebuggerTrackedObject const & hkArrayBase<struct hkVisualDebuggerTrackedObject>::operator[](int) const;
// public: hkArrayBase<struct hkInspectProcess::ObjectPair>::hkArrayBase<struct hkInspectProcess::ObjectPair>(void);
// public: struct hkInspectProcess::ObjectPair & hkArrayBase<struct hkInspectProcess::ObjectPair>::operator[](int);
// public: int hkArrayBase<struct hkInspectProcess::ObjectPair>::getSize(void) const;
// public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::removeAt(int);
// public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::_setSize(class hkMemoryAllocator &, int);
// public: struct hkInspectProcess::ObjectPair & hkArrayBase<struct hkInspectProcess::ObjectPair>::_expandOne(class hkMemoryAllocator &);
// public: hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::~hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkInspectProcess::ObjectPair>::~hkArrayBase<struct hkInspectProcess::ObjectPair>(void);
// public: hkArray<unsigned short, struct hkContainerHeapAllocator>::hkArray<unsigned short, struct hkContainerHeapAllocator>(int);
// public: hkArray<unsigned char, struct hkContainerHeapAllocator>::hkArray<unsigned char, struct hkContainerHeapAllocator>(int);
// public: hkArrayBase<struct hkObjectSerialize::GlobalFixup>::hkArrayBase<struct hkObjectSerialize::GlobalFixup>(void);
// public: struct hkObjectSerialize::GlobalFixup & hkArrayBase<struct hkObjectSerialize::GlobalFixup>::operator[](int);
// public: int hkArrayBase<struct hkObjectSerialize::GlobalFixup>::getSize(void) const;
// public: hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>::~hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkObjectSerialize::GlobalFixup>::~hkArrayBase<struct hkObjectSerialize::GlobalFixup>(void);
// public: void hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<struct hkInspectProcess::ObjectPair>::getCapacity(void) const;
// public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::destruct<struct hkInspectProcess::ObjectPair>(struct hkInspectProcess::ObjectPair *, int, struct hkTraitBool<0>);
// public: static void hkArrayUtil::construct<struct hkInspectProcess::ObjectPair>(struct hkInspectProcess::ObjectPair *, int, struct hkTraitBool<0>);
// public: void hkArrayBase<unsigned short>::setOwnedData(unsigned short *, int, int);
// public: void hkArrayBase<struct hkObjectSerialize::GlobalFixup>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::clear(void);
// public: int hkArrayBase<struct hkObjectSerialize::GlobalFixup>::getCapacity(void) const;
// public: void hkArrayBase<struct hkObjectSerialize::GlobalFixup>::clear(void);
// public: static void hkArrayUtil::destruct<struct hkObjectSerialize::GlobalFixup>(struct hkObjectSerialize::GlobalFixup *, int, struct hkTraitBool<0>);
// [thunk]: public: virtual void * hkInspectProcess::`vector deleting destructor'(unsigned int);

//public: static class hkProcess * hkInspectProcess::create(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("?create@hkInspectProcess@@SAPAVhkProcess@@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void hkInspectProcess::registerProcess(void)
//{
//    mangled_ppc("?registerProcess@hkInspectProcess@@SAXXZ");
//};

//public: hkInspectProcess::hkInspectProcess(class hkArray<class hkProcessContext *, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??0hkInspectProcess@@QAA@ABV?$hkArray@PAVhkProcessContext@@UhkContainerHeapAllocator@@@@@Z");
//};

//void myTrackedObjectCallback(void *, class hkClass const *, class hkBool, void *)
//{
//    mangled_ppc("?myTrackedObjectCallback@@YAXPAXPBVhkClass@@VhkBool@@0@Z");
//};

//public: virtual hkInspectProcess::~hkInspectProcess(void)
//{
//    mangled_ppc("??1hkInspectProcess@@UAA@XZ");
//};

//public: virtual void hkInspectProcess::init(void)
//{
//    mangled_ppc("?init@hkInspectProcess@@UAAXXZ");
//};

//public: virtual void hkInspectProcess::step(float)
//{
//    mangled_ppc("?step@hkInspectProcess@@UAAXM@Z");
//};

//public: virtual void hkInspectProcess::getConsumableCommands(unsigned char *&, int &)
//{
//    mangled_ppc("?getConsumableCommands@hkInspectProcess@@UAAXAAPAEAAH@Z");
//};

//public: virtual void hkInspectProcess::consumeCommand(unsigned char)
//{
//    mangled_ppc("?consumeCommand@hkInspectProcess@@UAAXE@Z");
//};

//void * _FindMemberItem(void *, class hkArray<unsigned short, struct hkContainerHeapAllocator> const &, int, enum hkClassMember::Type, enum hkClassMember::Type, class hkClassMember const *)
//{
//    mangled_ppc("?_FindMemberItem@@YAPAXPAXABV?$hkArray@GUhkContainerHeapAllocator@@@@HW4Type@hkClassMember@@2PBV3@@Z");
//};

//public: int hkInspectProcess::addTopLevelObject(void *, class hkClass const &)
//{
//    mangled_ppc("?addTopLevelObject@hkInspectProcess@@QAAHPAXABVhkClass@@@Z");
//};

//public: int hkInspectProcess::removeTopLevelObject(void *)
//{
//    mangled_ppc("?removeTopLevelObject@hkInspectProcess@@QAAHPAX@Z");
//};

//public: int hkInspectProcess::writeObject(void const *, class hkClass const &, class hkBool, class hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?writeObject@hkInspectProcess@@QAAHPBXABVhkClass@@VhkBool@@AAV?$hkArray@UObjectPair@hkInspectProcess@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: static void * hkInspectProcess::operator new(unsigned int)
//{
//    mangled_ppc("??2hkInspectProcess@@SAPAXI@Z");
//};

//public: static char const * hkInspectProcess::getName(void)
//{
//    mangled_ppc("?getName@hkInspectProcess@@SAPBDXZ");
//};

//public: virtual int hkInspectProcess::getProcessTag(void)
//{
//    mangled_ppc("?getProcessTag@hkInspectProcess@@UAAHXZ");
//};

//merged_84821D70
//{
//    mangled_ppc("merged_84821D70");
//};

//public: static void hkInspectProcess::operator delete(void *)
//{
//    mangled_ppc("??3hkInspectProcess@@SAXPAX@Z");
//};

//public: class hkArray<struct hkVisualDebuggerTrackedObject, struct hkContainerHeapAllocator> const & hkVisualDebugger::getTrackedObjects(void) const
//{
//    mangled_ppc("?getTrackedObjects@hkVisualDebugger@@QBAABV?$hkArray@UhkVisualDebuggerTrackedObject@@UhkContainerHeapAllocator@@@@XZ");
//};

//public: unsigned short hkIArchive::read16u(void)
//{
//    mangled_ppc("?read16u@hkIArchive@@QAAGXZ");
//};

//public: unsigned int hkIArchive::read32u(void)
//{
//    mangled_ppc("?read32u@hkIArchive@@QAAIXZ");
//};

//public: class hkVtableClassRegistry const * hkVisualDebugger::getClassReg(void) const
//{
//    mangled_ppc("?getClassReg@hkVisualDebugger@@QBAPBVhkVtableClassRegistry@@XZ");
//};

//public: hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UObjectPair@hkInspectProcess@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@UObjectPair@hkInspectProcess@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: struct hkInspectProcess::ObjectPair & hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@UObjectPair@hkInspectProcess@@UhkContainerHeapAllocator@@@@QAAAAUObjectPair@hkInspectProcess@@XZ");
//};

//public: hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>::hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@UGlobalFixup@hkObjectSerialize@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: struct hkVisualDebuggerTrackedObject const & hkArrayBase<struct hkVisualDebuggerTrackedObject>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UhkVisualDebuggerTrackedObject@@@@QBAABUhkVisualDebuggerTrackedObject@@H@Z");
//};

//public: hkArrayBase<struct hkInspectProcess::ObjectPair>::hkArrayBase<struct hkInspectProcess::ObjectPair>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAA@XZ");
//};

//public: struct hkInspectProcess::ObjectPair & hkArrayBase<struct hkInspectProcess::ObjectPair>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAAAAUObjectPair@hkInspectProcess@@H@Z");
//};

//public: int hkArrayBase<struct hkInspectProcess::ObjectPair>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: struct hkInspectProcess::ObjectPair & hkArrayBase<struct hkInspectProcess::ObjectPair>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAAAAUObjectPair@hkInspectProcess@@AAVhkMemoryAllocator@@@Z");
//};

//public: hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::~hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UObjectPair@hkInspectProcess@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkInspectProcess::ObjectPair>::~hkArrayBase<struct hkInspectProcess::ObjectPair>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAA@XZ");
//};

//public: hkArray<unsigned short, struct hkContainerHeapAllocator>::hkArray<unsigned short, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkArray@GUhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: hkArray<unsigned char, struct hkContainerHeapAllocator>::hkArray<unsigned char, struct hkContainerHeapAllocator>(int)
//{
//    mangled_ppc("??0?$hkArray@EUhkContainerHeapAllocator@@@@QAA@H@Z");
//};

//public: hkArrayBase<struct hkObjectSerialize::GlobalFixup>::hkArrayBase<struct hkObjectSerialize::GlobalFixup>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@UGlobalFixup@hkObjectSerialize@@@@QAA@XZ");
//};

//public: struct hkObjectSerialize::GlobalFixup & hkArrayBase<struct hkObjectSerialize::GlobalFixup>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UGlobalFixup@hkObjectSerialize@@@@QAAAAUGlobalFixup@hkObjectSerialize@@H@Z");
//};

//public: int hkArrayBase<struct hkObjectSerialize::GlobalFixup>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UGlobalFixup@hkObjectSerialize@@@@QBAHXZ");
//};

//public: hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>::~hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@UGlobalFixup@hkObjectSerialize@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkObjectSerialize::GlobalFixup>::~hkArrayBase<struct hkObjectSerialize::GlobalFixup>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@UGlobalFixup@hkObjectSerialize@@@@QAA@XZ");
//};

//public: void hkArray<struct hkInspectProcess::ObjectPair, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UObjectPair@hkInspectProcess@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArray<struct hkObjectSerialize::GlobalFixup, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@UGlobalFixup@hkObjectSerialize@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkInspectProcess::ObjectPair>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkInspectProcess::ObjectPair>(struct hkInspectProcess::ObjectPair *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UObjectPair@hkInspectProcess@@@hkArrayUtil@@SAXPAUObjectPair@hkInspectProcess@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: static void hkArrayUtil::construct<struct hkInspectProcess::ObjectPair>(struct hkInspectProcess::ObjectPair *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UObjectPair@hkInspectProcess@@@hkArrayUtil@@SAXPAUObjectPair@hkInspectProcess@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: void hkArrayBase<unsigned short>::setOwnedData(unsigned short *, int, int)
//{
//    mangled_ppc("?setOwnedData@?$hkArrayBase@G@@QAAXPAGHH@Z");
//};

//public: void hkArrayBase<struct hkObjectSerialize::GlobalFixup>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@UGlobalFixup@hkObjectSerialize@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: void hkArrayBase<struct hkInspectProcess::ObjectPair>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UObjectPair@hkInspectProcess@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkObjectSerialize::GlobalFixup>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@UGlobalFixup@hkObjectSerialize@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkObjectSerialize::GlobalFixup>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@UGlobalFixup@hkObjectSerialize@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<struct hkObjectSerialize::GlobalFixup>(struct hkObjectSerialize::GlobalFixup *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$destruct@UGlobalFixup@hkObjectSerialize@@@hkArrayUtil@@SAXPAUGlobalFixup@hkObjectSerialize@@HU?$hkTraitBool@$0A@@@@Z");
//};

//[thunk]: public: virtual void * hkInspectProcess::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkInspectProcess@@W7AAPAXI@Z");
//};

