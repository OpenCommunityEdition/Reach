#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\jpeg_memory.cpp"
/* ---------- headers */

#include "interfacelib\jpeg_memory.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

inline c_jpeg_allocator * get_allocator(j_common_ptr cinfo);

/* ---------- globals */

/* ---------- public code */

void * jpeg_get_small(j_common_ptr cinfo, size_t sizeofobject)
{
    c_jpeg_allocator * allocator = get_allocator(cinfo);
    return allocator->allocate_small(sizeofobject);
}

void jpeg_free_small(j_common_ptr cinfo, void * object, size_t sizeofobject)
{
    c_jpeg_allocator * allocator = get_allocator(cinfo);
    allocator->free_small(object, sizeofobject);
}

void * jpeg_get_large(j_common_ptr cinfo, size_t sizeofobject)
{
    c_jpeg_allocator * allocator = get_allocator(cinfo);
    return allocator->allocate_large(sizeofobject);
}

void jpeg_free_large(j_common_ptr cinfo, void * object, size_t sizeofobject)
{
    c_jpeg_allocator * allocator = get_allocator(cinfo);
    allocator->free_large(object, sizeofobject);
}

long jpeg_mem_available(j_common_ptr cinfo, long min_bytes_needed, long max_bytes_needed, long already_allocated)
{
    c_jpeg_allocator * allocator = get_allocator(cinfo);
    return allocator->get_available_memory(min_bytes_needed, max_bytes_needed, already_allocated);
}

void jpeg_open_backing_store(j_common_ptr cinfo, backing_store_ptr info, long total_bytes_needed)
{
    ERREXIT(cinfo, JERR_NO_BACKING_STORE);
}

long jpeg_mem_init(j_common_ptr cinfo)
{
    c_jpeg_allocator * allocator = get_allocator(cinfo);
    return allocator->initialize();
}

void jpeg_mem_term(j_common_ptr cinfo)
{
    c_jpeg_allocator * allocator = get_allocator(cinfo);
    allocator->dispose();
}

/* ---------- private code */

inline c_jpeg_allocator * get_allocator(j_common_ptr cinfo)
{
    c_jpeg_operator * jpeg_operator = static_cast<c_jpeg_operator *>(cinfo->client_data);
    return jpeg_operator->get_allocator();
}
