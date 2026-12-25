#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\rockall_allocator.cpp"

/* ---------- headers */

#include "omaha\memory\rockall_allocator.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\rockall_heap.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_rockall_allocator::c_rockall_allocator(c_rockall_heap * rockall_heap) :
    m_rockall_heap(rockall_heap)
{
    assert_tag_debug_untracked_jul_11_2011(8, m_rockall_heap);
}

void * c_rockall_allocator::allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(19, m_rockall_heap);
    return m_rockall_heap->allocate(size);
}

void c_rockall_allocator::deallocate(void * ptr, char const * file, long line)
{
    m_rockall_heap->deallocate(ptr);
}

/* ---------- private code */
