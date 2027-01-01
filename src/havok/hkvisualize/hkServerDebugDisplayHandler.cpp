/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkvisualize\hkServerDebugDisplayHandler.h"

#include "havok/hkvisualize/hkDisplaySerializeOStream.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkQsTransform.h"
#include "havok/hkbase/hkString.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkServerDebugDisplayHandler::hkServerDebugDisplayHandler(hkDisplaySerializeOStream * stream)
    : m_stream(stream)
{
    m_lock = new hkCriticalSection(1000);
}

hkServerDebugDisplayHandler::~hkServerDebugDisplayHandler()
{
    delete m_lock;
}

void hkServerDebugDisplayHandler::sendGeometryData(hkArrayBase<hkDisplayGeometry *> const & geometries)
{
    m_lock->enter();
    m_stream->write32(geometries.getSize());
    for (int i = 0; i < geometries.getSize(); ++i)
        m_stream->writeDisplayGeometry(geometries[i]);
    m_lock->leave();
}

unsigned int _getGeometryByteSize(hkArrayBase<hkDisplayGeometry *> const & geometries)
{
    unsigned int size = 4;
    for (int i = 0; i < geometries.getSize(); ++i)
        size += hkDisplaySerializeOStream::computeBytesRequired(geometries[i]);
    return size;
}

hkResult hkServerDebugDisplayHandler::addGeometry(hkArray<hkDisplayGeometry *> const & geometries, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeId)
{
    m_lock->enter();
    if (m_stream)
    {
        int numBytes = _getGeometryByteSize(geometries) + 41;
        unsigned __int64 id64 = id;
        m_stream->write32(numBytes);
        m_stream->write8u(1);
        sendGeometryData(geometries);
        m_stream->writeTransform(transform);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::addGeometryInstance(unsigned long originalId, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeId)
{
    m_lock->enter();
    if (m_stream)
    {
        // This protocol version has no instance packet.
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::setGeometryColor(int color, unsigned long id, int tag)
{
    m_lock->enter();
    if (m_stream)
    {
        int const numBytes = 17;
        unsigned __int64 id64 = id;
        m_stream->write32u(numBytes);
        m_stream->write8u(3);
        m_stream->write32u(color);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::updateGeometry(hkTransform const & transform, unsigned long id, int tag)
{
    m_lock->enter();
    if (m_stream)
    {
        int const numBytes = 41;
        unsigned __int64 id64 = id;
        m_stream->write32u(numBytes);
        m_stream->write8u(2);
        m_stream->writeTransform(transform);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::removeGeometry(unsigned long id, int tag, unsigned long shapeId)
{
    m_lock->enter();
    if (m_stream)
    {
        int const numBytes = 13;
        unsigned __int64 id64 = id;
        m_stream->write32u(numBytes);
        m_stream->write8u(4);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::updateCamera(hkVector4 const & from, hkVector4 const & to, hkVector4 const & up, float nearPlane, float farPlane, float fov, char const * name)
{
    m_lock->enter();
    if (m_stream)
    {
        int length = hkString::strLen(name);
        int numBytes = 51 + length;
        m_stream->write32u(numBytes);
        m_stream->write8u(13);
        m_stream->writeQuadVector4(from);
        m_stream->writeQuadVector4(to);
        m_stream->writeQuadVector4(up);
        m_stream->writeFloat32(nearPlane);
        m_stream->writeFloat32(farPlane);
        m_stream->writeFloat32(fov);
        m_stream->write16u(length);
        m_stream->writeRaw(name, length);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::updateBehavior(hkArray<int> & wordIndices, hkArray<int> & wordValues, hkArray<int> & quadIndices, hkArray<hkVector4> & quadValues, hkArray<char *> & names, hkArray<int> & activeNodes, hkArray<int> & activeTransitions, hkArray<hkQsTransform> & transforms)
{
    m_lock->enter();
    if (m_stream)
    {
        int numBytesToWrite = 1;
        int wordCount = wordValues.getSize();
        int numQuadVars = quadValues.getSize();
        numBytesToWrite += 8 + 8 * wordCount + 16 * numQuadVars + 4 + 28 * transforms.getSize()
                  + 4 + 4 * activeTransitions.getSize() + 4 + 4 * activeNodes.getSize();

        numBytesToWrite += 4;
        hkArray<int> lengths;
        for (int i = 0; i < names.getSize(); ++i)
        {
            if (names[i])
            {
                numBytesToWrite += 2;
                int length = hkString::strLen(names[i]);
                lengths.pushBack(length);
                numBytesToWrite += length;
            }
            else
            {
                lengths.pushBack(0);
            }
        }

        m_stream->write32u(numBytesToWrite);
        m_stream->write8u(18);
        m_stream->write32u(wordCount);
        for (int i = 0; i < wordValues.getSize(); ++i)
        {
            m_stream->write32u(wordIndices[i]);
            m_stream->write32u(wordValues[i]);
        }
        m_stream->write32u(numQuadVars);
        for (int i = 0; i < quadValues.getSize(); ++i)
        {
            m_stream->write32u(quadIndices[i]);
            m_stream->writeQuadVector4(quadValues[i]);
        }
        m_stream->write32u(static_cast<unsigned short>(names.getSize()));
        for (int i = 0; i < names.getSize(); ++i)
        {
            if (names[i])
            {
                int length = lengths[i];
                m_stream->write16u(length);
                m_stream->writeRaw(names[i], length);
            }
        }
        m_stream->write32u(transforms.getSize());
        for (int i = 0; i < transforms.getSize(); ++i)
        {
            hkTransform transform;
            transforms[i].copyToTransform(transform);
            m_stream->writeTransform(transform);
        }
        m_stream->write32u(activeNodes.getSize());
        for (int i = 0; i < activeNodes.getSize(); ++i)
            m_stream->write32u(activeNodes[i]);
        m_stream->write32u(activeTransitions.getSize());
        for (int i = 0; i < activeTransitions.getSize(); ++i)
            m_stream->write32u(activeTransitions[i]);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::displayPoint(hkVector4 const & position, int color, int id, int tag)
{
    m_lock->enter();
    if (m_stream)
    {
        int const numBytes = 29;
        unsigned __int64 id64 = id;
        m_stream->write32u(numBytes);
        m_stream->write8u(7);
        m_stream->writeQuadVector4(position);
        m_stream->write32u(color);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::displayLine(hkVector4 const & start, hkVector4 const & end, int color, int id, int tag)
{
    m_lock->enter();
    if (m_stream)
    {
        int const numBytes = 41;
        unsigned __int64 id64 = id;
        m_stream->write32u(numBytes);
        m_stream->write8u(8);
        m_stream->writeQuadVector4(start);
        m_stream->writeQuadVector4(end);
        m_stream->write32u(color);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::displayTriangle(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, int color, int id, int tag)
{
    m_lock->enter();
    if (m_stream)
    {
        hkVector4 vertices[4];
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = a;

        for (int i = 0; i < 3; ++i)
        {
            int const numBytes = 41;
            unsigned __int64 id64 = id;
            m_stream->write32u(numBytes);
            m_stream->write8u(8);
            m_stream->writeQuadVector4(vertices[i]);
            m_stream->writeQuadVector4(vertices[i + 1]);
            m_stream->write32u(color);
            m_stream->write64u(id64);
            m_stream->write32(tag);
        }
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::displayText(char const * text, int color, int id, int tag)
{
    m_lock->enter();
    int textLen;
    if (m_stream)
    {
        textLen = hkMath::min2(hkString::strLen(text), 0xffff);
        int numBytes = 19 + textLen;
        unsigned __int64 id64 = id;
        m_stream->write32u(numBytes);
        m_stream->write8u(9);
        m_stream->write16u(textLen);
        m_stream->writeRaw(text, textLen);
        m_stream->write32(color);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::display3dText(char const * text, hkVector4 const & position, int color, int id, int tag)
{
    m_lock->enter();
    int textLen;
    if (m_stream)
    {
        textLen = hkMath::min2(hkString::strLen(text), 0xffff);
        int numBytes = 31 + textLen;
        unsigned __int64 id64 = id;
        m_stream->write32u(numBytes);
        m_stream->write8u(17);
        m_stream->write16u(textLen);
        m_stream->writeRaw(text, textLen);
        m_stream->write32(color);
        m_stream->write64u(id64);
        m_stream->write32(tag);
        m_stream->writeFloat32(position(0));
        m_stream->writeFloat32(position(1));
        m_stream->writeFloat32(position(2));
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::displayAnnotation(char const * text, int id, int tag)
{
    m_lock->enter();
    int textLen;
    if (m_stream)
    {
        textLen = hkMath::min2(hkString::strLen(text), 0xffff);
        int numBytes = 15 + textLen;
        unsigned __int64 id64 = id;
        m_stream->write32u(numBytes);
        m_stream->write8u(20);
        m_stream->write16u(textLen);
        m_stream->writeRaw(text, textLen);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, hkTransform const & transform, int color, int id, int tag)
{
    m_lock->enter();
    if (m_stream)
    {
        int numBytes = _getGeometryByteSize(geometries) + 45;
        unsigned __int64 id64 = id;
        m_stream->write32(numBytes);
        m_stream->write8u(5);
        sendGeometryData(geometries);
        m_stream->writeTransform(transform);
        m_stream->write32u(color);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, int color, int id, int tag)
{
    m_lock->enter();
    if (m_stream)
    {
        int numBytes = _getGeometryByteSize(geometries) + 17;
        unsigned __int64 id64 = id;
        m_stream->write32(numBytes);
        m_stream->write8u(6);
        sendGeometryData(geometries);
        m_stream->write32u(color);
        m_stream->write64u(id64);
        m_stream->write32(tag);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::sendMemStatsDump(char const * data, int size)
{
    m_lock->enter();
    if (m_stream)
    {
        int numBytes = size + 5;
        m_stream->write32u(numBytes);
        m_stream->write8u(15);
        m_stream->write32(size);
        m_stream->writeRaw(data, size);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

hkResult hkServerDebugDisplayHandler::holdImmediate()
{
    m_lock->enter();
    if (m_stream)
    {
        int const numBytes = 1;
        m_stream->write32u(numBytes);
        m_stream->write8u(11);
    }
    bool ok = m_stream && m_stream->isOk();
    m_lock->leave();
    return ok ? HK_SUCCESS : HK_FAILURE;
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkServerDebugDisplayHandler::`vftable'{for `hkDebugDisplayHandler'}; // "??_7hkServerDebugDisplayHandler@@6BhkDebugDisplayHandler@@@"
// const hkServerDebugDisplayHandler::`vftable'{for `hkReferencedObject'}; // "??_7hkServerDebugDisplayHandler@@6BhkReferencedObject@@@"
// const hkServerDebugDisplayHandler::`RTTI Complete Object Locator'{for `hkReferencedObject'}; // "??_R4hkServerDebugDisplayHandler@@6BhkReferencedObject@@@"
// hkServerDebugDisplayHandler::`RTTI Class Hierarchy Descriptor'; // "??_R3hkServerDebugDisplayHandler@@8"
// hkServerDebugDisplayHandler::`RTTI Base Class Array'; // "??_R2hkServerDebugDisplayHandler@@8"
// hkServerDebugDisplayHandler::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkServerDebugDisplayHandler@@8"
// hkDebugDisplayHandler::`RTTI Base Class Descriptor at (8, -1, 0, 64)'; // "??_R17?0A@EA@hkDebugDisplayHandler@@8"
// const hkServerDebugDisplayHandler::`RTTI Complete Object Locator'{for `hkDebugDisplayHandler'}; // "??_R4hkServerDebugDisplayHandler@@6BhkDebugDisplayHandler@@@"
// class hkServerDebugDisplayHandler::`RTTI Type Descriptor'; // "??_R0?AVhkServerDebugDisplayHandler@@@8"

// public: hkServerDebugDisplayHandler::hkServerDebugDisplayHandler(class hkDisplaySerializeOStream *);
// public: virtual hkServerDebugDisplayHandler::~hkServerDebugDisplayHandler(void);
// protected: void hkServerDebugDisplayHandler::sendGeometryData(class hkArrayBase<class hkDisplayGeometry *> const &);
// public: virtual enum hkResult hkServerDebugDisplayHandler::addGeometry(class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> const &, class hkTransform const &, unsigned long, int, unsigned long);
// unsigned int _getGeometryByteSize(class hkArrayBase<class hkDisplayGeometry *> const &);
// public: virtual enum hkResult hkServerDebugDisplayHandler::addGeometryInstance(unsigned long, class hkTransform const &, unsigned long, int, unsigned long);
// public: virtual enum hkResult hkServerDebugDisplayHandler::displayGeometry(class hkArrayBase<class hkDisplayGeometry *> const &, class hkTransform const &, int, int, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::displayGeometry(class hkArrayBase<class hkDisplayGeometry *> const &, int, int, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::setGeometryColor(int, unsigned long, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::updateGeometry(class hkTransform const &, unsigned long, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::removeGeometry(unsigned long, int, unsigned long);
// public: virtual enum hkResult hkServerDebugDisplayHandler::updateCamera(class hkVector4const &, class hkVector4const &, class hkVector4const &, float, float, float, char const *);
// public: virtual enum hkResult hkServerDebugDisplayHandler::updateBehavior(class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &, class hkArray<char *, struct hkContainerHeapAllocator> &, class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<class hkQsTransform, struct hkContainerHeapAllocator> &);
// public: virtual enum hkResult hkServerDebugDisplayHandler::displayPoint(class hkVector4const &, int, int, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::displayLine(class hkVector4const &, class hkVector4const &, int, int, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::displayTriangle(class hkVector4const &, class hkVector4const &, class hkVector4const &, int, int, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::displayText(char const *, int, int, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::display3dText(char const *, class hkVector4const &, int, int, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::displayAnnotation(char const *, int, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::sendMemStatsDump(char const *, int);
// public: virtual enum hkResult hkServerDebugDisplayHandler::holdImmediate(void);
// merged_84826360;
// public: static void hkServerDebugDisplayHandler::operator delete(void *);
// public: class hkDisplayGeometry *const & hkArrayBase<class hkDisplayGeometry *>::operator[](int) const;
// public: class hkQsTransform & hkArrayBase<class hkQsTransform>::operator[](int);
// public: int hkArrayBase<class hkQsTransform>::getSize(void) const;
// [thunk]: public: virtual void * hkServerDebugDisplayHandler::`vector deleting destructor'(unsigned int);

//public: hkServerDebugDisplayHandler::hkServerDebugDisplayHandler(class hkDisplaySerializeOStream *)
//{
//    mangled_ppc("??0hkServerDebugDisplayHandler@@QAA@PAVhkDisplaySerializeOStream@@@Z");
//};

//public: virtual hkServerDebugDisplayHandler::~hkServerDebugDisplayHandler(void)
//{
//    mangled_ppc("??1hkServerDebugDisplayHandler@@UAA@XZ");
//};

//protected: void hkServerDebugDisplayHandler::sendGeometryData(class hkArrayBase<class hkDisplayGeometry *> const &)
//{
//    mangled_ppc("?sendGeometryData@hkServerDebugDisplayHandler@@IAAXABV?$hkArrayBase@PAVhkDisplayGeometry@@@@@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::addGeometry(class hkArray<class hkDisplayGeometry *, struct hkContainerHeapAllocator> const &, class hkTransform const &, unsigned long, int, unsigned long)
//{
//    mangled_ppc("?addGeometry@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@ABV?$hkArray@PAVhkDisplayGeometry@@UhkContainerHeapAllocator@@@@ABVhkTransform@@KHK@Z");
//};

//unsigned int _getGeometryByteSize(class hkArrayBase<class hkDisplayGeometry *> const &)
//{
//    mangled_ppc("?_getGeometryByteSize@@YAIABV?$hkArrayBase@PAVhkDisplayGeometry@@@@@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::addGeometryInstance(unsigned long, class hkTransform const &, unsigned long, int, unsigned long)
//{
//    mangled_ppc("?addGeometryInstance@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@KABVhkTransform@@KHK@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::displayGeometry(class hkArrayBase<class hkDisplayGeometry *> const &, class hkTransform const &, int, int, int)
//{
//    mangled_ppc("?displayGeometry@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@ABV?$hkArrayBase@PAVhkDisplayGeometry@@@@ABVhkTransform@@HHH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::displayGeometry(class hkArrayBase<class hkDisplayGeometry *> const &, int, int, int)
//{
//    mangled_ppc("?displayGeometry@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@ABV?$hkArrayBase@PAVhkDisplayGeometry@@@@HHH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::setGeometryColor(int, unsigned long, int)
//{
//    mangled_ppc("?setGeometryColor@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@HKH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::updateGeometry(class hkTransform const &, unsigned long, int)
//{
//    mangled_ppc("?updateGeometry@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@ABVhkTransform@@KH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::removeGeometry(unsigned long, int, unsigned long)
//{
//    mangled_ppc("?removeGeometry@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@KHK@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::updateCamera(class hkVector4const &, class hkVector4const &, class hkVector4const &, float, float, float, char const *)
//{
//    mangled_ppc("?updateCamera@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@ABVhkVector4@@00MMMPBD@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::updateBehavior(class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<class hkVector4, struct hkContainerHeapAllocator> &, class hkArray<char *, struct hkContainerHeapAllocator> &, class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<int, struct hkContainerHeapAllocator> &, class hkArray<class hkQsTransform, struct hkContainerHeapAllocator> &)
//{
//    mangled_ppc("?updateBehavior@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@AAV?$hkArray@HUhkContainerHeapAllocator@@@@00AAV?$hkArray@VhkVector4@@UhkContainerHeapAllocator@@@@AAV?$hkArray@PADUhkContainerHeapAllocator@@@@00AAV?$hkArray@VhkQsTransform@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::displayPoint(class hkVector4const &, int, int, int)
//{
//    mangled_ppc("?displayPoint@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@ABVhkVector4@@HHH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::displayLine(class hkVector4const &, class hkVector4const &, int, int, int)
//{
//    mangled_ppc("?displayLine@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@ABVhkVector4@@0HHH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::displayTriangle(class hkVector4const &, class hkVector4const &, class hkVector4const &, int, int, int)
//{
//    mangled_ppc("?displayTriangle@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@ABVhkVector4@@00HHH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::displayText(char const *, int, int, int)
//{
//    mangled_ppc("?displayText@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@PBDHHH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::display3dText(char const *, class hkVector4const &, int, int, int)
//{
//    mangled_ppc("?display3dText@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@PBDABVhkVector4@@HHH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::displayAnnotation(char const *, int, int)
//{
//    mangled_ppc("?displayAnnotation@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@PBDHH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::sendMemStatsDump(char const *, int)
//{
//    mangled_ppc("?sendMemStatsDump@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@PBDH@Z");
//};

//public: virtual enum hkResult hkServerDebugDisplayHandler::holdImmediate(void)
//{
//    mangled_ppc("?holdImmediate@hkServerDebugDisplayHandler@@UAA?AW4hkResult@@XZ");
//};

//merged_84826360
//{
//    mangled_ppc("merged_84826360");
//};

//public: static void hkServerDebugDisplayHandler::operator delete(void *)
//{
//    mangled_ppc("??3hkServerDebugDisplayHandler@@SAXPAX@Z");
//};

//public: class hkDisplayGeometry *const & hkArrayBase<class hkDisplayGeometry *>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkDisplayGeometry@@@@QBAABQAVhkDisplayGeometry@@H@Z");
//};

//public: class hkQsTransform & hkArrayBase<class hkQsTransform>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@VhkQsTransform@@@@QAAAAVhkQsTransform@@H@Z");
//};

//public: int hkArrayBase<class hkQsTransform>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@VhkQsTransform@@@@QBAHXZ");
//};

//[thunk]: public: virtual void * hkServerDebugDisplayHandler::`vector deleting destructor'(unsigned int)
//{
//    mangled_ppc("??_EhkServerDebugDisplayHandler@@W7AAPAXI@Z");
//};

