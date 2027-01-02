#pragma once
#ifndef __HKMULTITHREADCHECK_H__
#define __HKMULTITHREADCHECK_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkClass;
struct hkInternalClassMember;
class hkCriticalSection;

class hkMultiThreadCheck
{
public:
    typedef unsigned int hkUint32;

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    enum ReadMode { NON_RECURSIVE, RECURSIVE };
    enum AccessType { HK_ACCESS_IGNORE, HK_ACCESS_RO, HK_ACCESS_RW };

    hkMultiThreadCheck();
    bool isMarkedForReadRecursive() { return static_cast<hkUint32>(MARKED_RO) == m_threadId; }
    void markForRead(ReadMode mode = RECURSIVE);
    void markForWrite();
    void unmarkForRead();
    void unmarkForWrite();

    static hkCriticalSection * m_criticalSection;
    static void staticInit();
    static void staticQuit();
    void accessCheck(AccessType type) const;
    static void accessCheckWithParent(hkMultiThreadCheck const * parent, AccessType parentType, hkMultiThreadCheck const & child, AccessType type);
    void disableChecks();
    void enableChecks();
    bool isCheckingEnabled() const;
    bool isMarkedForWrite() { return isMarkedForWriteImpl(); }

    friend class hkpWorldOperationQueue;

protected:
    enum Mark { UNMARKED = -15, MARKED_RO = -31, DISABLED = -47, MARKED_RO_SELF_ONLY = -63 };
    void markForReadImpl(ReadMode mode);
    void markForWriteImpl();
    bool isMarkedForWriteImpl();
    void unmarkForReadImpl();
    void unmarkForWriteImpl();

    hkUint32 m_threadId;
    short m_markCount;
    unsigned short m_markBitStack;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMULTITHREADCHECK_H__

