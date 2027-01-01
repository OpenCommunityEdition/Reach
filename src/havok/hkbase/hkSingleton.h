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

    static void populate(hkSingletonInitNode * list, hkSingletonInitNode const * source);
    static void depopulate(hkSingletonInitNode * list, hkSingletonInitNode const * source);
    hkSingletonInitNode * findByName(char const * name);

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
    static void replaceInstance(T * instance);
    static T * s_instance;

protected:
    hkSingleton();
    hkSingleton & operator=(hkSingleton const & other);

};

/* ---------- prototypes */

/* ---------- globals */

extern hkSingletonInitNode * hkSingletonInitList;

/* ---------- public code */

#endif // __HKSINGLETON_H__

