#pragma once
#ifndef __HKWIN32CRITICALSECTION_H__
#define __HKWIN32CRITICALSECTION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount = 0);
    ~hkCriticalSection();
    void enter();
    void leave();
    static unsigned int atomicExchangeAdd(unsigned int * value, int increment);
    static void * operator new(unsigned int nbytes);
    static void operator delete(void * p);

private:
    unsigned long m_section[7];
};

class hkCriticalSectionLock
{
public:
    hkCriticalSectionLock(hkCriticalSection * section);
    ~hkCriticalSectionLock();

private:
    hkCriticalSection * m_section;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKWIN32CRITICALSECTION_H__

