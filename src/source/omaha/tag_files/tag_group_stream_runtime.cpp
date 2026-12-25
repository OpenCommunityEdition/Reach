#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_stream_runtime.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_group_stream_runtime.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_data_array * g_tag_stream_header_data;
c_typed_data_array<s_tag_stream_datum> g_tag_stream_data;

/* ---------- public code */

void tag_group_streams_initialize(void)
{
    g_tag_stream_header_data = data_new("tag stream headers", k_maximum_tag_stream_headers, sizeof(s_tag_stream_header_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 157, g_heap_allocation);
    assert_tag_debug_untracked_jul_11_2011(158, g_tag_stream_header_data);
    data_make_valid(g_tag_stream_header_data);
    g_tag_stream_data.initialize("tag streams", k_maximum_tag_streams, g_heap_allocation);
}

void tag_group_streams_dispose(void)
{
    g_tag_stream_data.dispose();
    data_dispose(g_tag_stream_header_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 172);
}

void tag_group_streams_reset(void)
{
    c_data_iterator<s_tag_stream_datum> iterator;
    iterator.begin(g_tag_stream_data.get_data());
    while (iterator.next())
    {
        s_tag_stream_datum * stream = iterator.get_datum();
        tag_block_delete_all_elements(&stream->stream_block);
        datum_delete(g_tag_stream_data.get_data(), iterator.get_index());
    }
    assert_tag_debug_untracked_jul_11_2011(190, g_tag_stream_data.get_data()->actual_count==0);
    for (long header_index = data_next_index(g_tag_stream_header_data, NONE); header_index != NONE; header_index = data_next_index(g_tag_stream_header_data, header_index))
    {
        datum_delete(g_tag_stream_header_data, header_index);
    }
    assert_tag_debug_untracked_jul_11_2011(198, g_tag_stream_header_data->actual_count==0);
}

long create_tag_stream_list(c_wrapped_array<s_tag_stream_definition const *> const & stream_definitions, c_wrapped_array<s_tag_group_stream> & out_streams)
{
    assert_tag_debug_untracked_jul_11_2011(207, stream_definitions.count()==out_streams.count());
    long stream_list_index = NONE;
    bool success = true;
    long stream_header_index = datum_new(g_tag_stream_header_data);
    if (stream_header_index != NONE)
    {
        s_tag_stream_header_datum * header = DATUM_GET(g_tag_stream_header_data, s_tag_stream_header_datum, stream_header_index);
        header->first_stream_index.clear();
        c_tag_stream_index * next_link = &header->first_stream_index;
        for (long stream_index = 0, stream_count = stream_definitions.count(); stream_index < stream_count; stream_index++)
        {
            *next_link = g_tag_stream_data.new_datum();
            if (next_link->valid())
            {
                s_tag_stream_datum * stream = g_tag_stream_data.get(*next_link);
                stream->stream_tag = stream_definitions[stream_index]->stream_tag;
                stream->next_stream_index.clear();
                tag_block_initialize(&stream->stream_block, stream_definitions[stream_index]->block_definition);
                out_streams[stream_index].stream_tag = stream->stream_tag;
                out_streams[stream_index].stream_block = &stream->stream_block;
                next_link = &stream->next_stream_index;
            }
            else
            {
                success = false;
                break;
            }
        }
    }
    if (success)
    {
        stream_list_index = stream_header_index;
    }
    else
    {
        dispose_tag_stream_list(stream_header_index);
    }
    return stream_list_index;
}

void extract_tag_stream_list(long stream_list_index, c_wrapped_array<s_tag_group_stream> & out_streams, long * out_stream_count)
{
    assert_tag_debug_untracked_jul_11_2011(264, out_stream_count);
    *out_stream_count = 0;
    s_tag_stream_header_datum * header = DATUM_GET(g_tag_stream_header_data, s_tag_stream_header_datum, stream_list_index);
    c_tag_stream_index stream_index = header->first_stream_index;
    while (*out_stream_count < out_streams.count() && stream_index.valid())
    {
        s_tag_stream_datum * stream = g_tag_stream_data.get(stream_index);
        out_streams[*out_stream_count].stream_tag = stream->stream_tag;
        out_streams[*out_stream_count].stream_block = &stream->stream_block;
        (*out_stream_count)++;
        stream_index = stream->next_stream_index;
    }
}

void dispose_tag_stream_list(long stream_list_index)
{
    s_tag_stream_header_datum * header = DATUM_GET(g_tag_stream_header_data, s_tag_stream_header_datum, stream_list_index);
    c_tag_stream_index stream_index = header->first_stream_index;
    while (stream_index.valid())
    {
        s_tag_stream_datum * stream = g_tag_stream_data.get(stream_index);
        tag_block_delete_all_elements(&stream->stream_block);
        c_tag_stream_index deleted_stream_index = stream_index;
        stream_index = stream->next_stream_index;
        g_tag_stream_data.delete_datum(deleted_stream_index);
    }
    datum_delete(g_tag_stream_header_data, stream_list_index);
}

long duplicate_tag_stream_list(long stream_list_index)
{
    long new_list_index = NONE;
    long new_header_index = datum_new(g_tag_stream_header_data);
    if (new_header_index != NONE)
    {
        s_tag_stream_header_datum * stream_header = DATUM_GET(g_tag_stream_header_data, s_tag_stream_header_datum, stream_list_index);
        bool success = true;
        s_tag_stream_header_datum * destination_header = DATUM_GET(g_tag_stream_header_data, s_tag_stream_header_datum, new_header_index);
        destination_header->first_stream_index.clear();
        c_tag_stream_index current_stream_index = stream_header->first_stream_index;
        c_tag_stream_index * next_link = &destination_header->first_stream_index;
        while (current_stream_index.valid())
        {
            s_tag_stream_datum * source_stream = g_tag_stream_data.get(current_stream_index);
            *next_link = g_tag_stream_data.new_datum();
            if (next_link->valid())
            {
                s_tag_stream_datum * new_stream = g_tag_stream_data.get(*next_link);
                new_stream->next_stream_index.clear();
                new_stream->stream_tag = source_stream->stream_tag;
                tag_block_initialize(&new_stream->stream_block, source_stream->stream_block.definition);
                if (duplicate_recursive_tag_block_elements(&source_stream->stream_block, &new_stream->stream_block))
                {
                    // elements copied, link the next stream below
                }
                else
                {
                    success = false;
                    break;
                }
                next_link = &new_stream->next_stream_index;
                current_stream_index = source_stream->next_stream_index;
            }
        }
        if (success)
        {
            new_list_index = new_header_index;
        }
        else
        {
            dispose_tag_stream_list(new_header_index);
        }
    }
    return new_list_index;
}

s_tag_block * find_tag_stream(long stream_list_index, unsigned long stream_tag)
{
    s_tag_block * result = NULL;
    s_tag_stream_header_datum * stream_header = DATUM_GET(g_tag_stream_header_data, s_tag_stream_header_datum, stream_list_index);
    c_tag_stream_index next_stream_index = stream_header->first_stream_index;
    while (next_stream_index.valid())
    {
        s_tag_stream_datum * stream = g_tag_stream_data.get(next_stream_index);
        if (stream->stream_tag == stream_tag)
        {
            result = &stream->stream_block;
            break;
        }
        next_stream_index = stream->next_stream_index;
    }
    return result;
}

s_tag_block * find_or_create_tag_stream(long stream_list_index, unsigned long stream_tag)
{
    s_tag_block * stream_block = find_tag_stream(stream_list_index, stream_tag);
    if (!stream_block)
    {
        s_tag_stream_header_datum * header = DATUM_GET(g_tag_stream_header_data, s_tag_stream_header_datum, stream_list_index);
        c_tag_stream_index stream_index = g_tag_stream_data.new_datum();
        if (stream_index.valid())
        {
            s_tag_stream_datum * stream = g_tag_stream_data.get(stream_index);
            stream->stream_tag = stream_tag;
            stream->next_stream_index = header->first_stream_index;
            header->first_stream_index = stream_index;
            stream_block = &stream->stream_block;
        }
    }
    return stream_block;
}

c_tag_group_stream_iterator::c_tag_group_stream_iterator(s_tag_group_stream * streams, long stream_count) :
    m_streams(streams, stream_count),
    m_stream_index(NONE)
{
}

bool c_tag_group_stream_iterator::next(void)
{
    m_stream_index++;
    bool valid = m_streams.valid_index(m_stream_index);
    return valid;
}

unsigned long c_tag_group_stream_iterator::get_stream_tag(void)
{
    unsigned long stream_tag = m_streams[m_stream_index].stream_tag;
    return stream_tag;
}

s_tag_block * c_tag_group_stream_iterator::get_stream_block(void)
{
    s_tag_block * stream_block = m_streams[m_stream_index].stream_block;
    return stream_block;
}

c_tag_group_stream_consumer::c_tag_group_stream_consumer(s_tag_group_stream * streams, long stream_count, unsigned long stream_mask, unsigned long stream_flags) :
    m_streams(streams, stream_count)
{
    assert_tag_debug_untracked_jul_11_2011(467, (stream_mask & stream_flags)==stream_flags);
    m_unconsumed_streams.set_range(0, stream_count - 1, true);
    for (long stream_index = 0, count = m_streams.count(); stream_index < count; stream_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(473, m_streams[stream_index].stream_block!=NULL);
        assert_tag_debug_untracked_jul_11_2011(474, m_streams[stream_index].stream_block->definition!=NULL);
        s_tag_stream_definition const * stream_definition = tag_stream_definition_get(m_streams[stream_index].stream_tag);
        if ((stream_definition->flags & stream_mask) != stream_flags)
        {
            m_unconsumed_streams.set(stream_index, false);
        }
    }
}

bool c_tag_group_stream_consumer::can_keep_consuming_streams(void)
{
    return m_unconsumed_streams.get_unsafe() != 0;
}

s_tag_block * c_tag_group_stream_consumer::get_stream_block_destination(unsigned long stream_tag, s_tag_block_definition const ** out_block_definition)
{
    assert_tag_debug_untracked_jul_11_2011(497, out_block_definition);
    s_tag_block * stream_block = NULL;
    for (long stream_index = 0, stream_count = m_streams.count(); stream_index < stream_count; stream_index++)
    {
        if (m_unconsumed_streams.test(stream_index) && m_streams[stream_index].stream_tag == stream_tag)
        {
            *out_block_definition = m_streams[stream_index].stream_block->definition;
            stream_block = m_streams[stream_index].stream_block;
            m_unconsumed_streams.set(stream_index, false);
            break;
        }
    }
    return stream_block;
}

/* ---------- private code */
