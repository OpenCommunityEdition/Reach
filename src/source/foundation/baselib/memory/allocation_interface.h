#pragma once
#ifndef __ALLOCATION_INTERFACE_H__
#define __ALLOCATION_INTERFACE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_allocation_interface
{
public:
    c_allocation_interface(void);
    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name) = 0;
    virtual void deallocate(void * ptr, char const * file, long line) = 0;
};

class c_null_allocation : public c_allocation_interface
{
public:
    c_null_allocation(void);
    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name);
    virtual void deallocate(void * ptr, char const * file, long line);
};

class c_heap_allocation : public c_allocation_interface
{
public:
    c_heap_allocation(void);
    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name);
    virtual void deallocate(void * ptr, char const * file, long line);
};

class c_base_allocation : public c_allocation_interface
{
public:
    c_base_allocation(void);
    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name);
    virtual void deallocate(void * ptr, char const * file, long line);
};

/* ---------- prototypes */

/* ---------- globals */

extern class c_base_allocation * g_base_allocation;
extern class c_null_allocation * g_null_allocation;
extern class c_heap_allocation * g_heap_allocation;

/* ---------- public code */

#endif // __ALLOCATION_INTERFACE_H__
