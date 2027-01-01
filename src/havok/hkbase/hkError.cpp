#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkBufferedStreamWriter.h"
#include "havok/hkbase/hkMemoryRouter.h"

#define __FILE_HAVOK__ ".\\System\\Error\\hkError.cpp"

template<> hkError * hkSingleton<hkError>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkError(
    "hkError", HK_NULL, reinterpret_cast<void **>(&hkSingleton<hkError>::s_instance));

hkSingletonInitNode::hkSingletonInitNode(char const * name, CreateFunction create, void ** instance)
    : m_name(name), m_create(create), m_instance(instance)
{
    m_next = hkSingletonInitList;
    hkSingletonInitList = this;
}

hkErrStream::hkErrStream(void * mem, int memSize)
    : hkOstream(static_cast<hkStreamWriter *>(HK_NULL))
{
    int size = (sizeof(hkBufferedStreamWriter) + 15) & ~15;
    char * writer = static_cast<char *>(mem) + memSize - size;
    m_writer = new (writer) hkBufferedStreamWriter(mem, memSize - size, true);
    m_writer->addReferenceLockUnchecked();
}

void hkOstream::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

void hkReferenceCountError(hkReferencedObject const * object, char const * operation)
{
    char buf[512];
    hkErrStream ostr(buf, sizeof(buf));
    ostr << "Reference count error on object " << object << " with ref count of "
         << object->getReferenceCount() << " in " << operation << ".\n"
         << " * Are you calling delete instead of removeReference?\n"
         << " * Have you called removeReference too many times?\n"
         << " * In a multithreaded environment, what is the hkReferencedObject lock mode you use (see setLockMode())?\n"
         << " * Is this a valid object?\n"
         << " * Do you have more than 32768 references? (unlikely)\n";
#line 33
    if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x2c66f2d8, buf, __FILE_HAVOK__, __LINE__))
        __debugbreak();
}

extern "C" void hkErrorMessage(char const * message)
{
    char buf[512];
    hkErrStream ostr(buf, sizeof(buf));
    ostr << message;
#line 40
    if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, 0x2636fe25, buf, __FILE_HAVOK__, __LINE__))
        __debugbreak();
}
