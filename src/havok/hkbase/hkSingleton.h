#pragma once
#ifndef __HKSINGLETON_H__
#define __HKSINGLETON_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkReferencedObject;

struct hkSingletonInitNode
{
    typedef hkReferencedObject * (*CreateFunction)();

    hkSingletonInitNode(char const * name, CreateFunction create, void ** instance);

    char const * m_name;
    CreateFunction m_create;
    hkSingletonInitNode * m_next;
    void ** m_instance;
};

template<typename T>
class hkSingleton
{
public:
    static T & getInstance();
    static T * s_instance;

protected:
    hkSingleton();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSINGLETON_H__

