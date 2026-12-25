#pragma once
#ifndef __PLATFORM_MEMORY_WINDOWS_H__
#define __PLATFORM_MEMORY_WINDOWS_H__

/* ---------- headers */

/* ---------- constants */

enum e_memory_protection
{
    _memory_protection_no_access = 0,
    _memory_protection_read_only,
    _memory_protection_read_write,
    k_memory_protection_count,
};

enum
{
    k_physical_memory_page_size = 0x10000,
    k_physical_memory_page_mask = k_physical_memory_page_size - 1,
};

/* ---------- definitions */

/* ---------- prototypes */

bool memory_is_bad_read_pointer(void const * pointer, unsigned int size);
void memory_set_protection(void * address, unsigned int size, enum e_memory_protection protection);

/* ---------- globals */

/* ---------- public code */

#endif // __PLATFORM_MEMORY_WINDOWS_H__

