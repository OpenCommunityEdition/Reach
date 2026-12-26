#pragma once
#ifndef __HAVOK_MEMORY_H__
#define __HAVOK_MEMORY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkMemoryRouter;
class hkMemorySystem;

class c_havok_memory_enable_system_allocator
{
public:
	c_havok_memory_enable_system_allocator(void);
	~c_havok_memory_enable_system_allocator(void);

private:
	hkMemoryRouter * m_previous_memory_router; // 0x0
	hkMemorySystem * m_previous_memory_system; // 0x4
	bool m_initialized_base_system; // 0x8
};

class c_havok_overflow_memory_borrower
{
public:
    c_havok_overflow_memory_borrower(void);
    void initialize(char const * name, long size);
    void dispose(void);
    void * get_buffer(void);
    unsigned long get_buffer_size(void) const;

private:
    void * m_buffer;
    unsigned long m_buffer_size;
    char const * m_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_MEMORY_H__

