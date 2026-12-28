#pragma once
#ifndef __USER_INTERFACE_JPEG_H__
#define __USER_INTERFACE_JPEG_H__

/* ---------- headers */

/* ---------- constants */

#ifndef __JPEG_MEMORY_H__
class c_jpeg_allocator
{
public:
    virtual ~c_jpeg_allocator(void);
    virtual unsigned int initialize(void) = 0;
    virtual void shutdown(void) = 0;
    virtual void * allocate_small(unsigned int size) = 0;
    virtual void deallocate_small(void * buffer, unsigned int size) = 0;
    virtual void * allocate_large(unsigned int size) = 0;
    virtual void deallocate_large(void * buffer, unsigned int size) = 0;
    virtual unsigned int get_available_bytes(
        unsigned int minimum_bytes_needed,
        unsigned int maximum_bytes_needed,
        unsigned int bytes_already_allocated) = 0;
};
#endif

/* ---------- definitions */

class c_user_interface_jpeg_allocator : public c_jpeg_allocator
{
public:
    c_user_interface_jpeg_allocator(void) : m_available_memory(0x8000) {}
    virtual ~c_user_interface_jpeg_allocator(void);
    virtual unsigned int initialize(void);
    virtual void shutdown(void);
    virtual void * allocate_small(unsigned int size);
    virtual void deallocate_small(void * buffer, unsigned int size);
    virtual void * allocate_large(unsigned int size);
    virtual void deallocate_large(void * buffer, unsigned int size);
    virtual unsigned int get_available_bytes(
        unsigned int minimum_bytes_needed,
        unsigned int maximum_bytes_needed,
        unsigned int bytes_already_allocated);

private:
    unsigned int m_available_memory;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_JPEG_H__

