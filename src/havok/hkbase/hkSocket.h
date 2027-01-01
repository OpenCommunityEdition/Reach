#pragma once
#ifndef __HKSOCKET_H__
#define __HKSOCKET_H__

/* ---------- headers */

#include "havok/hkbase/hkStreamReader.h"

/* ---------- constants */

/* ---------- definitions */

class hkSocket : public hkReferencedObject
{
public:
    enum SOCKET_EVENTS;


    hkStreamReader & getReader() { return m_reader; }
    hkStreamWriter & getWriter() { return m_writer; }

    class ReaderAdapter : public hkStreamReader
    {
    public:
        ReaderAdapter() : m_socket(HK_NULL) {}
        virtual int read(void * buffer, int bytes);
        virtual hkBool isOk() const;
        hkSocket * m_socket;
    };

    class WriterAdapter : public hkStreamWriter
    {
    public:
        WriterAdapter() : m_socket(HK_NULL) {}
        virtual int write(void const * buffer, int bytes);
        virtual hkBool isOk() const;
        hkSocket * m_socket;
    };

    static hkSocket * (*create)();
    static void (*s_platformNetInit)();
    static void (*s_platformNetQuit)();
    static hkBool s_platformNetInitialized;

    virtual hkBool isOk() const = 0;
    virtual void close() = 0;
    virtual int read(void * buffer, int bytes) = 0;
    virtual int write(void const * buffer, int bytes) = 0;
    virtual hkResult connect(char const * server, int port) = 0;
    virtual hkResult listen(int port) = 0;
    virtual hkResult asyncSelect(void * window, unsigned int message, SOCKET_EVENTS events);
    virtual hkSocket * pollForNewClient() = 0;

protected:
    hkSocket();
private:
    ReaderAdapter m_reader;
    WriterAdapter m_writer;
};

/* ---------- prototypes */

hkSocket * hkSocketCreate();


/* ---------- globals */


/* ---------- public code */

#endif // __HKSOCKET_H__

