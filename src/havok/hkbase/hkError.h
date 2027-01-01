#pragma once
#ifndef __HKERROR_H__
#define __HKERROR_H__

/* ---------- headers */

#include "havok\hkbase\hkOStream.h"
#include "havok\hkbase\hkSingleton.h"

/* ---------- constants */

#define HK_ASSERT(id, cond) \
    do { \
        if (!(cond) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, #cond, __FILE_HAVOK__, __LINE__)) \
        { \
            __debugbreak(); \
        } \
    } while (0)

#define HK_ASSERT2(id, cond, msg) \
    do { \
        if (!(cond)) \
        { \
            char buf[512]; \
            hkErrStream ostr(buf, sizeof(buf)); \
            ostr << #cond << "\n"; \
            ostr << msg; \
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, id, buf, __FILE_HAVOK__, __LINE__)) \
            { \
                __debugbreak(); \
            } \
        } \
    } while (0)

/* ---------- definitions */

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void * mem, int memSize);
    virtual ~hkErrStream();
};

class hkError : public hkReferencedObject
{
public:
    enum Message
    {
        MESSAGE_REPORT,
        MESSAGE_WARNING,
        MESSAGE_ASSERT,
        MESSAGE_ERROR
    };

    virtual ~hkError();
    virtual int message(Message m, int id, char const * description, char const * file, int line) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKERROR_H__

