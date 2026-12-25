#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\memory\\allocation_interface.cpp"

/* ---------- headers */

#include "foundation\baselib\memory\allocation_interface.h"
#include "foundation\baselib\memory\base\base_memory_windows.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_base_allocation g_base_allocation_instance;
static c_heap_allocation g_heap_allocation_instance;
static c_null_allocation g_null_allocation_instance;

c_base_allocation * g_base_allocation = &g_base_allocation_instance;
c_heap_allocation * g_heap_allocation = &g_heap_allocation_instance;
c_null_allocation * g_null_allocation = &g_null_allocation_instance;

/* ---------- public code */

void * c_base_allocation::allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
{
    return base_malloc(size);
}

void c_base_allocation::deallocate(void * ptr, char const * file, long line)
{
    base_free(ptr);
}

void * c_heap_allocation::allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
{
    return debug_malloc(size, _debug_memory_none, file, line, -1, group, type, name);
}

void c_heap_allocation::deallocate(void * ptr, char const * file, long line)
{
    debug_free(ptr, file, line);
}

void * c_null_allocation::allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
{
    halt_tag_debug_untracked_jul_11_2011(91, "g_null_allocation::allocate");
    return 0;
}

void c_null_allocation::deallocate(void * ptr, char const * file, long line)
{
}

c_base_allocation::c_base_allocation(void)
{
}

c_heap_allocation::c_heap_allocation(void)
{
}

c_null_allocation::c_null_allocation(void)
{
}

/* ---------- private code */
