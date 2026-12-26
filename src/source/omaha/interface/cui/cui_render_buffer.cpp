/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\user_interface_memory.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_render_buffer.cpp"

/* ---------- public code */

c_cui_render_buffer_page::c_cui_render_buffer_page(void) :
    m_prev(NULL),
    m_next(NULL),
    m_write_ptr(m_buffer),
    m_write_end_ptr(m_buffer)
{
}

bool c_cui_render_buffer_page::begin_command(e_cui_render_command_type type, unsigned short size)
{
    unsigned int command_size = sizeof(s_cui_render_command_header) + size;
    bool result = false;
    if (command_size <= remaining())
    {
        s_cui_render_command_header *header = NULL;
        unsigned int remaining_size = remaining();
        m_write_end_ptr = m_write_ptr + command_size;
        cui_buffer_get_write_ptr(&m_write_ptr, &remaining_size, &header);
        header->type = type;
        header->size = size;
        result = true;
    }
    return result;
}

unsigned int c_cui_render_buffer_page::remaining(void) const
{
    return m_buffer + sizeof(m_buffer) - m_write_ptr;
}

c_cui_render_buffer::~c_cui_render_buffer(void)
{
    while (get_size())
    {
        c_cui_render_buffer_page *page = get_head();
        remove(page);
        ui_track_delete(page);
    }
    while (m_free_pages.get_size())
    {
        c_cui_render_buffer_page *page = m_free_pages.get_head();
        m_free_pages.remove(page);
        ui_track_delete(page);
    }
    release_resources();
}

unsigned int c_cui_render_buffer::capacity(void) const
{
    unsigned int total = 0;
    for (c_cui_render_buffer_page *page = get_head(); page; page = page->get_next())
        total += page->capacity();
    for (c_cui_render_buffer_page *page = m_free_pages.get_head(); page; page = page->get_next())
        total += page->capacity();
    return total;
}

c_cui_render_buffer_page *c_cui_render_buffer_page::get_next(void)
{
    return m_next;
}

unsigned int c_cui_render_buffer_page::capacity(void) const
{
    return sizeof(m_buffer);
}

unsigned int c_cui_render_buffer::size(void) const
{
    unsigned int total = 0;
    for (c_cui_render_buffer_page *page = get_head(); page; page = page->get_next())
        total += page->size();
    return total;
}

unsigned int c_cui_render_buffer_page::size(void) const
{
    return m_write_ptr - m_buffer;
}

unsigned int c_cui_render_buffer::remaining(void) const
{
    c_cui_render_buffer_page *tail = get_tail();
    unsigned int total = tail ? tail->remaining() : 0;
    for (c_cui_render_buffer_page *page = m_free_pages.get_head(); page; page = page->get_next())
        total += page->remaining();
    return total;
}

unsigned int c_cui_render_buffer::wasted(void) const
{
    unsigned int total = 0;
    for (c_cui_render_buffer_page *page = get_head(); page != get_tail(); page = page->get_next())
        total += page->remaining();
    return total;
}

void c_cui_render_buffer::add_resource(void (*release_proc)(void *), void *resource)
{
    s_cui_render_resource &entry = m_resources.add_element();
    entry.release_proc = release_proc;
    entry.resource = resource;
}

bool c_cui_render_buffer::begin_command(e_cui_render_command_type type, unsigned short size)
{
    c_cui_render_buffer_page *page = get_tail();
    bool result = false;
    if (page)
        result = page->begin_command(type, size);
    if (!result)
    {
        page = add_page();
        if (page)
            result = page->begin_command(type, size);
    }
    return result;
}

void c_cui_render_buffer::clear(void)
{
    while (get_size())
    {
        c_cui_render_buffer_page *page = get_head();
        remove(page);
        page->clear();
        m_free_pages.append(page);
    }
    release_resources();
}

void c_cui_render_buffer_page::clear(void)
{
    unsigned char *start = m_buffer;
    m_write_ptr = start;
    m_write_end_ptr = start;
}

void c_cui_render_buffer::purge(void)
{
    long used_page_count = get_size();
    long free_page_count = m_free_pages.get_size();
    long total_page_count = used_page_count + free_page_count;
    if (total_page_count > m_peak_page_count && free_page_count)
    {
        c_cui_render_buffer_page *last_page = m_free_pages.get_head();
        for (c_cui_render_buffer_page *page = last_page; page; page = page->get_next())
        {
            if (page > last_page)
                last_page = page;
        }
        m_free_pages.remove(last_page);
        ui_track_delete(last_page);
    }

    if (m_peak_page_count > used_page_count)
        --m_peak_page_count;
    else
        m_peak_page_count = used_page_count;
}

/* ---------- private code */

c_cui_render_buffer_page *c_cui_render_buffer::add_page(void)
{
    c_cui_render_buffer_page *page = NULL;
    if (m_free_pages.get_size())
    {
        page = m_free_pages.get_head();
        for (c_cui_render_buffer_page *current = page; current; current = current->get_next())
        {
            if (current < page)
                page = current;
        }
        m_free_pages.remove(page);
        append(page);
    }
    else
    {
        page = new (__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 240, _ui_allocation_marker) c_cui_render_buffer_page;
        if (page)
            append(page);
    }
    return page;
}

void c_cui_render_buffer::release_resources(void)
{
    for (long index = 0; index < m_resources.count(); ++index)
        m_resources[index].release_proc(m_resources[index].resource);
    m_resources.clear();
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
