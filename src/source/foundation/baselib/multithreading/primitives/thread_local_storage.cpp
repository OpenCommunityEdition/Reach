#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\primitives\\thread_local_storage.cpp"

/* ---------- headers */

#include "foundation\baselib\multithreading\primitives\thread_local_storage.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\memory\base\base_memory_windows.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void thread_local_storage_initialize(void)
{
}

void thread_local_storage_dispose(void)
{
}

void * thread_local_storage_allocate(unsigned int size)
{
    void * storage = base_malloc(size);
    vassert_tag_debug_untracked_jul_11_2011(42, storage != 0, "out of memory allocating thread-local storage data");
    return storage;
}

void thread_local_storage_free(void * storage)
{
    base_free(storage);
}

/* ---------- private code */
