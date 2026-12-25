#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\single_tag_instance_reloader.cpp"

/* ---------- headers */

#include "omaha\tag_files\single_tag_instance_reloader.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "networkinglib\quick_preview.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\tag_copy_paste.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\toolbox\simple_persist_streams.h"
#include <stdio.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_single_tag_instance_reloader::c_single_tag_instance_reloader(void)
{
}

c_single_tag_instance_reloader::~c_single_tag_instance_reloader(void)
{
}

void c_single_tag_instance_reloader::initialize(char const * name, e_tag_instance_loader_priority loader_priority, e_tag_files_sync_source sync_source)
{
    m_instance_loader_name.print("%s_loader", name);
    m_instance_loader_priority = loader_priority;
    m_instance_loader_redirector.construct(this);
    m_quick_preview_tag_head = 0;
    m_quick_preview_tag_tail = 0;
    m_block_ifp_group_tag = static_cast<unsigned long>(NONE);
    m_block_ifp_name[0] = '\0';
    tag_groups_register_instance_loader(m_instance_loader_priority, m_instance_loader_redirector.get());
    m_sync_source_name.print("%s_sync", name);
    m_sync_source_type = sync_source;
    m_sync_source.construct(this);
    tag_files_sync_register_source(m_sync_source_type, m_sync_source.get());
}

void c_single_tag_instance_reloader::reset_quick_preview_tag_list(void)
{
    m_quick_preview_tag_head = 0;
    m_quick_preview_tag_tail = 0;
}

void c_single_tag_instance_reloader::dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(333, m_instance_loader_redirector.alive());
    tag_groups_unregister_instance_loader(m_instance_loader_priority, m_instance_loader_redirector.get());
    m_instance_loader_redirector.destruct();
    assert_tag_debug_untracked_jul_11_2011(337, m_sync_source.alive());
    tag_files_sync_unregister_source(m_sync_source_type, m_sync_source.get());
    m_sync_source.destruct();
}

s_tag_block * c_single_tag_instance_reloader::get_block(void)
{
    return &m_block;
}

s_tag_block * c_single_tag_instance_reloader::get_block_ifp(void)
{
    return &m_block_ifp;
}

void c_single_tag_instance_reloader::set_block_context(unsigned long group_tag, char const * name)
{
    if (m_block_context == _block_context_none)
    {
        m_block_context = _block_context_block;
        csstrnzcpy(m_block_name, name, sizeof(m_block_name));
        m_block_group_tag = group_tag;
    }
}

void c_single_tag_instance_reloader::set_block_context_ifp(unsigned long group_tag, char const * name)
{
    if (m_block_context == _block_context_none)
    {
        m_block_context = _block_context_block_ifp;
        csstrnzcpy(m_block_ifp_name, name, sizeof(m_block_ifp_name));
        m_block_ifp_group_tag = group_tag;
    }
}

bool c_single_tag_instance_reloader::check_block_context_ifp(unsigned long group_tag, char const * name)
{
    return m_block_ifp_group_tag == group_tag && ascii_stricmp(m_block_ifp_name, name) == 0;
}

bool c_single_tag_instance_reloader::set_block_delay_load_file(unsigned long group_tag, char const * name, bool needs_byteswapping, s_file_reference * out_file)
{
    bool success = false;
    if (m_block_context == _block_context_none)
    {
        m_block_context = _block_context_delay_load_file;
        csstrnzcpy(m_block_name, name, sizeof(m_block_name));
        m_block_group_tag = group_tag;
        create_file_reference(name, group_tag, needs_byteswapping, out_file);
    }
    return success;
}

void c_single_tag_instance_reloader::create_file_reference(char const * name, unsigned long group_tag, bool needs_byteswapping, s_file_reference * out_file)
{
    long file_index = get_file_reference(name, group_tag, out_file);
    if (file_index == NONE)
    {
        file_index = m_quick_preview_tag_tail;
        m_quick_preview_tag_tail = m_quick_preview_tag_tail + 1;
        if (m_quick_preview_tag_tail == k_maximum_quick_preview_tags)
        {
            m_quick_preview_tag_tail = 0;
        }
        if (m_quick_preview_tag_head == m_quick_preview_tag_tail)
        {
            m_quick_preview_tag_head = m_quick_preview_tag_head + 1;
            if (m_quick_preview_tag_head == k_maximum_quick_preview_tags)
            {
                m_quick_preview_tag_head = 0;
            }
        }
        csstrnzcpy(m_quick_preview_tags[file_index].name, name, sizeof(m_quick_preview_tags[file_index].name));
        m_quick_preview_tags[file_index].group_tag = group_tag;
        m_quick_preview_tags[file_index].needs_byteswapping = needs_byteswapping;
    }
    generate_quick_preview_file_name(file_index, out_file);
}

void generate_quick_preview_file_name(long file_index, s_file_reference * out_file)
{
    c_debug_output_path debug_path;
    char file_name[48];
    _snprintf(file_name, sizeof(file_name), "quick_preview_stream_%02d.tag", file_index);
    file_reference_create_from_path(out_file, debug_path.get_path(file_name), false);
}

long c_single_tag_instance_reloader::get_file_reference(char const * name, unsigned long group_tag, s_file_reference * out_file)
{
    long index = m_quick_preview_tag_head;
    long result = NONE;
    while (index != m_quick_preview_tag_tail)
    {
        if (m_quick_preview_tags[index].group_tag == group_tag &&
            ascii_strnicmp(name, m_quick_preview_tags[index].name, sizeof(m_quick_preview_tags[index].name)) == 0)
        {
            result = index;
            if (out_file)
            {
                generate_quick_preview_file_name(index, out_file);
            }
            break;
        }
        else
        {
            index++;
            if (index == k_maximum_quick_preview_tags)
            {
                index = 0;
            }
        }
    }
    return result;
}

void c_single_tag_instance_reloader::clear_block(void)
{
    if (m_block_context == _block_context_block)
    {
        tag_block_delete_all_elements(&m_block);
        m_block_context = _block_context_none;
    }
}

/* ---------- private code */

c_single_tag_instance_reloader::c_instance_loader_redirector_thunk::c_instance_loader_redirector_thunk(c_single_tag_instance_reloader * self) :
    m_self(self)
{
}

c_tag_instance_loader * c_single_tag_instance_reloader::c_instance_loader_redirector_thunk::lookup_instance_loader(s_tag_group const * group, char const * name, c_load_tag_flag flags)
{
    assert_tag_debug_untracked_jul_11_2011(105, !m_self->m_instance_loader.alive());
    c_tag_instance_loader * instance_loader = NULL;
    if ((m_self->m_block_context == _block_context_block &&
            m_self->m_block_group_tag == group->group_tag &&
            ascii_stricmp(m_self->m_block_name, name) == 0) ||
        (m_self->m_block_context == _block_context_block_ifp &&
            m_self->m_block_ifp_group_tag == group->group_tag &&
            ascii_stricmp(m_self->m_block_ifp_name, name) == 0))
    {
        instance_loader = m_self->m_instance_loader.construct(m_self);
    }
    else if (m_self->get_file_reference(name, group->group_tag, NULL) != NONE)
    {
        instance_loader = m_self->m_instance_loader.construct(m_self);
    }
    return instance_loader;
}

char const * c_single_tag_instance_reloader::c_instance_loader_redirector_thunk::get_name(void)
{
    return m_self->m_instance_loader_name;
}

void c_single_tag_instance_reloader::c_instance_loader_redirector_thunk::release_instance_loader(c_tag_instance_loader * instance_loader)
{
    assert_tag_debug_untracked_jul_11_2011(136, m_self->m_instance_loader.alive());
    assert_tag_debug_untracked_jul_11_2011(137, m_self->m_instance_loader.get()==instance_loader);
    m_self->m_instance_loader.destruct();
}

void c_single_tag_instance_reloader::c_instance_loader_redirector_thunk::reset_instance_loader(void)
{
    m_self->reset_quick_preview_tag_list();
}

c_single_tag_instance_reloader::c_instance_loader_thunk::c_instance_loader_thunk(c_single_tag_instance_reloader * self) :
    m_self(self)
{
}

bool c_single_tag_instance_reloader::c_instance_loader_thunk::load_into_block(s_tag_block * block, s_tag_group const * group, char const * name, c_load_tag_flag flags, e_tag_file_open_result * out_open_result, bool * out_byteswapped, unsigned long * out_checksum, c_tag_alternate_stream_consumer * stream_consumer)
{
    bool success = true;
    long file_index;
    if (m_self->m_block_context == _block_context_block &&
        m_self->m_block_group_tag == group->group_tag &&
        ascii_stricmp(m_self->m_block_name, name) == 0)
    {
        tag_block_swap_all_elements(block, &m_self->m_block);
        m_self->m_block_context = _block_context_none;
    }
    else if (m_self->m_block_context == _block_context_block_ifp &&
        m_self->m_block_ifp_group_tag == group->group_tag &&
        ascii_stricmp(m_self->m_block_ifp_name, name) == 0)
    {
        duplicate_recursive_tag_block_elements(&m_self->m_block_ifp, block);
        m_self->m_block_context = _block_context_none;
    }
    else
    {
        s_file_reference quick_preview_file;
        if ((file_index = m_self->get_file_reference(name, group->group_tag, &quick_preview_file)) != NONE)
        {
            c_simple_file_persist_stream tag_persist_stream(&quick_preview_file, 1);
            if (m_self->m_quick_preview_tags[file_index].needs_byteswapping)
            {
                tag_persist_stream.set_needs_byteswapping(true);
            }
            s_tag_block preview_tag_block;
            tag_block_initialize(&preview_tag_block, group->header_block_definition);
            if (tag_block_paste_from_stream(&tag_persist_stream, &preview_tag_block))
            {
                tag_block_swap_all_elements(block, &preview_tag_block);
            }
            else
            {
                success = false;
            }
            m_self->m_block_context = _block_context_none;
        }
        else
        {
            halt_tag_debug_untracked_jul_11_2011(78, "Could not find Quick Preview tag file even though we told the tag system we had it");
        }
    }
    *out_byteswapped = true;
    *out_checksum = 0;
    *out_open_result = static_cast<e_tag_file_open_result>(0);
    return success;
}

c_single_tag_instance_reloader::c_sync_source_thunk::c_sync_source_thunk(c_single_tag_instance_reloader * self) :
    m_self(self)
{
}

void c_single_tag_instance_reloader::c_sync_source_thunk::idle(void)
{
}

bool c_single_tag_instance_reloader::c_sync_source_thunk::any_changes(void)
{
    return m_self->m_block_context != _block_context_none;
}

void c_single_tag_instance_reloader::c_sync_source_thunk::begin(void)
{
    c_quick_preview::begin();
}

c_tag_file_difference_iterator * c_single_tag_instance_reloader::c_sync_source_thunk::get_difference_iterator(void)
{
    return m_self->m_sync_difference_iterator.construct(m_self);
}

void c_single_tag_instance_reloader::c_sync_source_thunk::dispose_difference_iterator(c_tag_file_difference_iterator * difference_iterator)
{
    assert_tag_debug_untracked_jul_11_2011(236, m_self->m_sync_difference_iterator.alive());
    assert_tag_debug_untracked_jul_11_2011(237, m_self->m_sync_difference_iterator.get()==difference_iterator);
    m_self->m_sync_difference_iterator.destruct();
}

void c_single_tag_instance_reloader::c_sync_source_thunk::end(void)
{
    c_quick_preview::end();
}

char const * c_single_tag_instance_reloader::c_sync_source_thunk::get_name(void)
{
    return m_self->m_sync_source_name;
}

c_single_tag_instance_reloader::c_sync_difference_iterator_thunk::c_sync_difference_iterator_thunk(c_single_tag_instance_reloader * self) :
    m_self(self)
{
}

void c_single_tag_instance_reloader::c_sync_difference_iterator_thunk::reset(void)
{
    m_self->m_difference_visited = false;
}

bool c_single_tag_instance_reloader::c_sync_difference_iterator_thunk::next(void)
{
    bool visited = m_self->m_difference_visited;
    m_self->m_difference_visited = true;
    return !visited;
}

bool c_single_tag_instance_reloader::c_sync_difference_iterator_thunk::get_changed_tag_file(s_tag_files_sync_file * out_file)
{
    bool success = false;
    switch (m_self->m_block_context)
    {
    case _block_context_block:
    case _block_context_delay_load_file:
        csstrnzcpy(out_file->name, m_self->m_block_name, sizeof(out_file->name));
        out_file->group_tag = m_self->m_block_group_tag;
        success = true;
        break;
    case _block_context_block_ifp:
        csstrnzcpy(out_file->name, m_self->m_block_ifp_name, sizeof(out_file->name));
        out_file->group_tag = m_self->m_block_ifp_group_tag;
        success = true;
        break;
    }
    return success;
}
