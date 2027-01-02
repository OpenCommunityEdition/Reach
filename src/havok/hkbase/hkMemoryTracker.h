#pragma once
#ifndef __HKMEMORYTRACKER_H__
#define __HKMEMORYTRACKER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class type_info;
struct hkSubString;

class hkMemoryTracker
{
public:
    hkMemoryTracker();
    static void operator delete(void * p);
    struct ClassDefinition;

    virtual void onNewReferencedObject(unsigned int size, void * object) = 0;
    virtual void onDeleteReferencedObject(void * object) = 0;
    virtual void onNewObject(type_info const & type, unsigned int size, void * object) = 0;
    virtual void onDeleteObject(void * object) = 0;
    virtual void addClassDefinition(ClassDefinition const & definition) = 0;
    virtual ClassDefinition const * getClassDefinition(type_info const & type) = 0;
    virtual ClassDefinition const * findClassDefinition(hkSubString const & name) = 0;
    virtual ~hkMemoryTracker();

    static void setInstance(hkMemoryTracker * instance);
    static hkMemoryTracker & getInstance();
    ClassDefinition const * findClassDefinition(char const * name);

protected:
    static hkMemoryTracker * s_singleton;
};

struct hkMemoryTracker::ClassDefinition
{
    type_info const * m_type;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void hkMemoryTracker::setInstance(hkMemoryTracker * instance)
{
    s_singleton = instance;
}

inline hkMemoryTracker & hkMemoryTracker::getInstance()
{
    return *s_singleton;
}

#endif // __HKMEMORYTRACKER_H__

