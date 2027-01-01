#pragma once
#ifndef __HKBSDSOCKET_H__
#define __HKBSDSOCKET_H__

/* ---------- headers */

#include "havok/hkbase/hkSocket.h"

/* ---------- constants */

/* ---------- definitions */

class hkBsdSocket : public hkSocket
{
public:
    explicit hkBsdSocket(unsigned int socket = ~0u);
    virtual ~hkBsdSocket();
    static void * operator new(unsigned int size);

    virtual hkBool isOk() const;
    virtual void close();
    virtual int read(void * buffer, int bytes);
    virtual int write(void const * buffer, int bytes);
    virtual hkResult connect(char const * server, int port);
    virtual hkResult asyncSelect(void * window, unsigned int message, SOCKET_EVENTS events);
    virtual hkResult listen(int port);
    virtual hkSocket * pollForNewClient();
    hkResult setBlocking(hkBool blocking);

protected:
    hkResult createSocket();
    unsigned int m_socket;
};

/* ---------- prototypes */

void hkBsdNetworkInit();
void hkBsdNetworkQuit();

/* ---------- globals */

/* ---------- public code */

#endif // __HKBSDSOCKET_H__

