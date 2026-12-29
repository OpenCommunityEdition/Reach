/* ---------- headers */

#include "omaha\interface\user_interface_jpeg.h"

#include "omaha\interface\jpeg\jpeg.h"
#include "omaha\interface\user_interface_memory.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_jpeg.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

unsigned int c_user_interface_jpeg_allocator::initialize(void)
{
    return m_available_memory;
}

void c_user_interface_jpeg_allocator::shutdown(void)
{
}

void * c_user_interface_jpeg_allocator::allocate_small(unsigned int size)
{
    return user_interface_malloc_tracked(size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 29);
}

void c_user_interface_jpeg_allocator::deallocate_small(void * buffer, unsigned int size)
{
    user_interface_free(buffer);
}

void * c_user_interface_jpeg_allocator::allocate_large(unsigned int size)
{
    return user_interface_malloc_tracked(size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 42);
}

void c_user_interface_jpeg_allocator::deallocate_large(void * buffer, unsigned int size)
{
    user_interface_free(buffer);
}

unsigned int c_user_interface_jpeg_allocator::get_available_bytes(
    unsigned int minimum_bytes_needed,
    unsigned int maximum_bytes_needed,
    unsigned int bytes_already_allocated)
{
    return minimum_bytes_needed;
}

bool user_interface_jpeg_compress_to_file(
    s_jpeg_const_argb_image const * image,
    char const * comment,
    unsigned int comment_length,
    char const * filename)
{
    c_user_interface_jpeg_allocator allocator;
    return jpeg_compress_to_file(&allocator, image, comment, comment_length, filename);
}

bool user_interface_jpeg_compress_to_buffer(
    s_jpeg_const_argb_image const * image,
    char const * comment,
    unsigned int comment_length,
    unsigned char * out_buffer,
    unsigned int * in_out_size)
{
    c_user_interface_jpeg_allocator allocator;
    return jpeg_compress_to_buffer(&allocator, image, comment, comment_length, out_buffer, in_out_size);
}

bool user_interface_jpeg_read_image_details_from_buffer(
    unsigned char const * buffer,
    unsigned int buffer_size,
    s_jpeg_image_details * out_image_details)
{
    c_user_interface_jpeg_allocator allocator;
    return jpeg_read_image_details_from_buffer(&allocator, buffer, buffer_size, out_image_details);
}

/* ---------- private code */
