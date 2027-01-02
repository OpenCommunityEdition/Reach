#pragma once
#ifndef __HKERROR_H__
#define __HKERROR_H__

/* ---------- headers */

#include "havok\hkbase\hkOStream.h"
#include "havok\hkbase\hkSingleton.h"

/* ---------- constants */

#define HK_WARN(id, msg) \
    do { \
        char buf[512]; \
        hkErrStream ostr(buf, sizeof(buf)); \
        ostr << msg; \
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, id, buf, __FILE_HAVOK__, __LINE__); \
    } while (0)


#define HK_ERROR(id, msg) \
    do { \
        char buf[512]; \
        hkErrStream ostr(buf, sizeof(buf)); \
        ostr << msg; \
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ERROR, id, buf, __FILE_HAVOK__, __LINE__)) \
        { \
            __debugbreak(); \
        } \
    } while (0)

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

#define HK_WARN(id, msg) \
    do { \
        char buf[512]; \
        hkErrStream ostr(buf, sizeof(buf)); \
        ostr << msg; \
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, id, buf, __FILE_HAVOK__, __LINE__); \
    } while (0)

#define HK_REPORT(msg) \
    do { \
        char buf[512]; \
        hkErrStream ostr(buf, sizeof(buf)); \
        ostr << msg; \
        hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_REPORT, -1, buf, __FILE_HAVOK__, __LINE__); \
    } while (0)

#define HK_WARN_ONCE(id, msg) \
    do { \
        if (hkSingleton<hkError>::getInstance().isEnabled(id)) \
        { \
            char buf[512]; \
            hkErrStream ostr(buf, sizeof(buf)); \
            ostr << msg; \
            hkSingleton<hkError>::getInstance().message(hkSingleton<hkError>::getInstance().MESSAGE_WARNING, id, buf, __FILE_HAVOK__, __LINE__); \
            hkSingleton<hkError>::getInstance().setEnabled(id, false); \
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

    hkError();
    virtual ~hkError();
    virtual int message(Message m, int id, char const * description, char const * file, int line) = 0;
    virtual void setEnabled(int id, hkBool enabled) = 0;
    virtual hkBool isEnabled(int id) = 0;
    virtual void enableAll() = 0;
    virtual void sectionBegin(int id, char const * name) = 0;
    virtual void sectionEnd() = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKERROR_H__

