#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\networkinglib\\quick_preview.cpp"

/* ---------- headers */

#include "networkinglib\quick_preview.h"
#include "core\corelib\cseries\cseries_events.h"
#include "networkinglib\individual_field_preview_data.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\tag_files\tag_copy_paste.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\toolbox\simple_persist_streams.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

e_quick_preview_status c_quick_preview::m_status;
bool g_use_in_place_field_preview;
c_single_tag_instance_reloader c_quick_preview::m_tag_reloader;

/* ---------- public code */

c_quick_preview::c_quick_preview(void)
{
}

c_quick_preview::~c_quick_preview(void)
{
}

void c_quick_preview::initialize(void)
{
    m_tag_reloader.initialize("remote_tag", _tag_instance_loader_priority_remote, _tag_files_sync_source_remote);
}

void c_quick_preview::dispose(void)
{
    m_tag_reloader.dispose();
}

e_quick_preview_status c_quick_preview::get_status(void)
{
    return m_status;
}

void c_quick_preview::set_status(e_quick_preview_status status)
{
    m_status = status;
}

void c_quick_preview::quick_preview_tag(char const * name, unsigned long group_tag, bool needs_byteswapping, void const * data, long data_size)
{
    s_tag_group const * group = tag_group_get(group_tag);
    if (group)
    {
        if (tag_loaded(group_tag, name) != NONE)
        {
            c_read_only_memory_stream stream(c_basic_buffer<void const>(data, data_size));
            if (needs_byteswapping)
            {
                stream.set_needs_byteswapping(true);
            }
            tag_block_initialize(m_tag_reloader.get_block(), group->header_block_definition);
            if (tag_block_paste_from_stream(&stream, m_tag_reloader.get_block()))
            {
                m_tag_reloader.set_block_context(group_tag, name);
                m_status = _quick_preview_status_data_received;
            }
            else
            {
                m_status = _quick_preview_status_invalid_data;
            }
        }
        else
        {
            m_status = _quick_preview_status_tag_not_loaded;
        }
    }
    else
    {
        m_status = _quick_preview_status_invalid_group;
    }
}

void c_quick_preview::quick_preview_prepare_ifp_tag(char const * name, unsigned long group_tag, bool needs_byteswapping, void const * data, long data_size)
{
    s_tag_group const * group = tag_group_get(group_tag);
    if (group)
    {
        if (tag_loaded(group_tag, name) != NONE)
        {
            c_read_only_memory_stream stream(c_basic_buffer<void const>(data, data_size));
            if (needs_byteswapping)
            {
                stream.set_needs_byteswapping(true);
            }
            tag_block_initialize(m_tag_reloader.get_block_ifp(), group->header_block_definition);
            if (tag_block_paste_from_stream(&stream, m_tag_reloader.get_block_ifp()))
            {
                m_tag_reloader.set_block_context_ifp(group_tag, name);
                m_status = _quick_preview_status_data_received;
            }
            else
            {
                m_status = _quick_preview_status_invalid_data;
            }
        }
        else
        {
            m_status = _quick_preview_status_tag_not_loaded;
        }
    }
    else
    {
        m_status = _quick_preview_status_invalid_group;
    }
}

void c_quick_preview::quick_preview_individual_fields(char const * name, unsigned long group_tag, long field_count, bool needs_byteswapping, void const * data, long data_size)
{
    s_tag_block_from_offset_result block_result;
    long tag_index = tag_loaded(group_tag, name);
    if (tag_index != NONE)
    {
        if (m_tag_reloader.check_block_context_ifp(group_tag, name))
        {
            for (long field_index = 0, offset = 0; field_index < field_count; field_index++)
            {
                c_individual_field_preview_data preview_data;
                preview_data.deserialize_from_buffer((unsigned char *)data + offset, needs_byteswapping);
                offset += c_individual_field_preview_data::get_serialized_size(strlen(preview_data.m_name), preview_data.m_data_size);
                c_set_tag_field_visitor field_visitor(preview_data.m_field_id, const_cast<void *>(preview_data.m_data), preview_data.m_data_size);
                field_visitor.visit_tag_block(m_tag_reloader.get_block_ifp());
                if (preview_data.m_use_block_context)
                {
                    m_tag_reloader.set_block_context_ifp(group_tag, name);
                    m_status = _quick_preview_status_data_received;
                }
                else
                {
                    field_visitor.visit_tag_block(tag_get_root_block(tag_index));
                }
            }
        }
        else
        {
            m_status = _quick_preview_status_tag_not_prepared;
        }
    }
    else
    {
        m_status = _quick_preview_status_tag_not_loaded;
    }
}

c_set_tag_field_visitor::c_set_tag_field_visitor(__int64 field_locator, void * field_data, long field_data_size) :
    m_field_locator(field_locator),
    m_field_data(field_data),
    m_field_data_size(field_data_size)
{
}

void c_set_tag_field_visitor::initialize_tag_scanner(c_tag_field_scanner * scanner)
{
    scanner->add_all_scan_types();
}

bool c_set_tag_field_visitor::visit_field(s_tag_field const * field, c_basic_buffer<void> & data)
{
    if (m_field_locator == get_field_locator())
    {
        if (m_field_data_size == data.size())
        {
            if (m_field_data_size != 0)
            {
                long swap_code = *static_cast<long const *>(tag_field_type_byte_swap_codes(field->type));
                long swap_count;
                switch (swap_code)
                {
                case _8byte:
                    swap_count = m_field_data_size >> 3;
                    break;
                case _4byte:
                    swap_count = m_field_data_size >> 2;
                    break;
                case _2byte:
                    swap_count = m_field_data_size >> 1;
                    break;
                default:
                    swap_count = m_field_data_size;
                    break;
                }
                byte_swap_memory(m_field_data, swap_count, swap_code);
                memcpy(data.begin(), m_field_data, m_field_data_size);
                generate_event(_event_message, "quick_preview: %s updated", field->name);
            }
        }
    }
    bool result = visit_field_default(field, data);
    return result;
}

void c_quick_preview::quick_preview_tag_from_file(char const * name, unsigned long group_tag, bool needs_byteswapping, s_file_reference * out_file)
{
    s_tag_group const * group = tag_group_get(group_tag);
    if (group)
    {
        if (tag_loaded(group_tag, name) != NONE)
        {
            m_tag_reloader.set_block_delay_load_file(group_tag, name, needs_byteswapping, out_file);
            m_status = _quick_preview_status_data_received;
        }
        else
        {
            m_status = _quick_preview_status_tag_not_loaded;
        }
    }
    else
    {
        m_status = _quick_preview_status_invalid_group;
    }
}

void c_quick_preview::quick_preview_create_file_reference(char const * name, unsigned long group_tag, bool needs_byteswapping, s_file_reference * out_file)
{
    m_tag_reloader.create_file_reference(name, group_tag, needs_byteswapping, out_file);
}

/* ---------- private code */
