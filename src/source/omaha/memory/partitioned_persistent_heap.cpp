#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\partitioned_persistent_heap.cpp"

#include "omaha\memory\partitioned_persistent_heap.h"

static unsigned long const k_partition_chunk_tag = 'part';
static long const k_partition_chunk_version = 0;

#line 211
BYTE_SWAP_DEFINITION(s_partitioned_persistent_heap_header, 1, _4byte, _4byte);
#line 219
BYTE_SWAP_DEFINITION(s_partition_header, 1, _4byte);
#line 226
BYTE_SWAP_DEFINITION(s_partitioned_heap_entry_list_header, 1, _4byte, _4byte);
#line 234
BYTE_SWAP_DEFINITION(s_partitioned_heap_entry, 1, _4byte, _4byte);

c_partitioned_persistent_heap_backend::c_partitioned_persistent_heap_backend(
    c_allocation_interface * allocator, c_partitioned_persistent_heap_config * config) :
    m_next_available_heap_entry_index(0), m_allocator(allocator), m_config(config)
{
    assert_tag_debug_untracked_jul_11_2011(254, allocator);
    m_partitions.set_all(NULL);
}

long c_partitioned_persistent_heap_backend::get_partition_index(long index)
{
    return get_heap_entry_const(index)->partition_index;
}

s_partitioned_heap_entry const * c_partitioned_persistent_heap_backend::get_heap_entry_const(long index) const
{
    s_partitioned_heap_entry const * heap_entry = m_heap_entries.get_element(index);
    assert_tag_debug_untracked_jul_11_2011(155, !heap_entry->freed);
    return m_heap_entries.get_element(index);
}

c_partitioned_persistent_heap_backend::~c_partitioned_persistent_heap_backend(void)
{
    for (long i = 0, total_count = get_partition_count(); i < total_count; i++)
    {
        s_lruv_cache * partition = get_partition(i);
        if (partition)
        {
            lruv_delete(partition, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 269);
            set_partition(i, NULL);
        }
    }
}

long c_partitioned_persistent_heap_backend::get_partition_count(void) const
{
    return m_partitions.get_count();
}

s_lruv_cache * c_partitioned_persistent_heap_backend::get_partition(long index) const
{
    return m_partitions[index];
}

void c_partitioned_persistent_heap_backend::set_partition(long index, s_lruv_cache * partition)
{
    m_partitions[index] = partition;
}

bool c_partitioned_persistent_heap_backend::restore(e_partiioned_persistent_heap_usage usage, c_persist_stream * stream)
{
    return save_or_restore(stream, _chunk_archive_action_restore, usage);
}

bool c_partitioned_persistent_heap_backend::persist(c_persist_stream * stream)
{
    return save_or_restore(stream, _chunk_archive_action_save, _partiioned_persistent_heap_usage_update);
}

bool c_partitioned_persistent_heap_backend::save_or_restore(
    c_persist_stream * stream, e_chunk_archive_action action, e_partiioned_persistent_heap_usage usage)
{
    bool succeeded = false;
    typedef c_simple_chunk_section_archiver<c_partitioned_persistent_heap_backend> t_entries_archiver;
    s_persist_archiver_holder data[] =
    {
        s_persist_archiver_holder::make(t_entries_archiver("heap entries v0", 'hpls', 0,
            &c_partitioned_persistent_heap_backend::persist_heap_entries,
            &c_partitioned_persistent_heap_backend::restore_heap_entries_no_free_flag)),
        s_persist_archiver_holder::make(t_entries_archiver("heap entries v1", 'hpls', 1,
            &c_partitioned_persistent_heap_backend::persist_heap_entries,
            &c_partitioned_persistent_heap_backend::restore_heap_entries_current))
    };
    c_versioned_chunk_archiver entry("heap entries", data, 1);
    s_persist_archiver_holder list[] =
    {
        s_persist_archiver_holder::make(make_section_with_context_archiver("partition list", 'ptls', 0, usage,
            &c_partitioned_persistent_heap_backend::persist_partitions,
            &c_partitioned_persistent_heap_backend::restore_partitions_current)),
        s_persist_archiver_holder::make(entry)
    };
    c_chunk_with_sections_archiver chunk("persistent heap", 'disk', 0, list);
    c_typed_pointer_holder target(this);
    succeeded = save_or_restore_with_archiver(&chunk, target, stream, action);
    return succeeded;
}

bool c_partitioned_persistent_heap_backend::restore_partitions_current(
    e_partiioned_persistent_heap_usage usage, c_persist_stream * stream)
{
    bool success = true;
    {
        c_persist_chunk_iterator iterator(stream->get_ancestor_stream(), stream);
        while (iterator.next())
        {
            success = false;
            s_persist_chunk_header const * chunk_header = iterator.get_chunk_header();
            if (chunk_header->chunk_tag == k_partition_chunk_tag && chunk_header->chunk_version == k_partition_chunk_version)
            {
                c_persist_stream * chunk_stream = iterator.acquire_chunk_stream();
                s_partition_header header;
                if (chunk_stream->read_typed(&header, 1) &&
                    valid_partition_index(header.partition_index) &&
                    load_partition(usage, header.partition_index, chunk_stream))
                {
                    success = true;
                }
                iterator.release_chunk_stream();
            }
        }
    }
    return success;
}

bool c_partitioned_persistent_heap_backend::valid_partition_index(long index) const
{
    return m_partitions.valid(index);
}

bool c_partitioned_persistent_heap_backend::persist_partitions(
    e_partiioned_persistent_heap_usage usage, c_persist_stream * stream)
{
    assert_tag_debug_untracked_jul_11_2011(396, usage==_partiioned_persistent_heap_usage_update);
    bool result = true;
    c_persist_chunk_writer chunk(stream);
    for (long i = 0, total_count = get_partition_count(); result && i < total_count; i++)
    {
        s_lruv_cache * partition = get_partition(i);
        if (partition)
        {
            result = false;
            c_persist_stream * chunk_stream = chunk.add_variable_chunk();
            if (chunk_stream)
            {
                bool success = false;
                s_partition_header value = { i };
                chunk_stream->write_typed(&value, 1)
                    && lruv_persist(partition, chunk_stream)
                    && (success = chunk.commit_variable_chunk(k_partition_chunk_tag, k_partition_chunk_version, chunk_stream));
                if (success)
                {
                    result = true;
                }
                else
                {
                    chunk.abort_variable_chunk(chunk_stream);
                }
            }
        }
    }
    return result;
}

bool c_partitioned_persistent_heap_backend::restore_heap_entries_no_free_flag(c_persist_stream * stream)
{
    bool success = false;
    s_partitioned_heap_entry_list_header header;
    if (stream->read_typed(&header, 1))
    {
        m_heap_entries.resize(header.entry_count);
        if (stream->read_typed(m_heap_entries.get_elements(), m_heap_entries.size()))
        {
            m_next_available_heap_entry_index = header.next_available_heap_entry_index;
            for (long i = 0, count = m_heap_entries.size(); i < count; i++)
            {
                s_partitioned_heap_entry * heap_entry = m_heap_entries.get_element(i);
                if (heap_entry->block_index == NONE && heap_entry->partition_index == NONE)
                {
                    heap_entry->freed = true;
                    heap_entry->reserved = true;
                }
            }
            success = true;
        }
    }
    return success;
}

bool c_partitioned_persistent_heap_backend::restore_heap_entries_current(c_persist_stream * stream)
{
    bool success = false;
    s_partitioned_heap_entry_list_header header;
    if (stream->read_typed(&header, 1))
    {
        m_heap_entries.resize(header.entry_count);
        if (stream->read_typed(m_heap_entries.get_elements(), m_heap_entries.size()))
        {
            m_next_available_heap_entry_index = header.next_available_heap_entry_index;
            success = true;
        }
    }
    return success;
}

bool c_partitioned_persistent_heap_backend::persist_heap_entries(c_persist_stream * stream)
{
    bool success = false;
    s_partitioned_heap_entry_list_header header;
    header.entry_count = m_heap_entries.size();
    header.next_available_heap_entry_index = m_next_available_heap_entry_index;
    if (stream->write_typed(&header, 1) && stream->write_typed(m_heap_entries.get_elements(), header.entry_count))
    {
        success = true;
    }
    return success;
}

bool c_partitioned_persistent_heap_backend::prepare_for_update(long block_count, long partition_count)
{
    bool success = true;
    return success;
}

bool c_partitioned_persistent_heap_backend::commit_update(void)
{
    bool success = true;
    for (long i = 0; i < get_partition_count(); i++)
    {
        if (valid_partition_index(i) && get_partition(i))
        {
            lruv_verify_disable_lock(get_partition(i));
        }
    }
    for (long index = 0; index < m_invalidated_entries.size(); index++)
    {
        s_partitioned_heap_entry const * entry = m_invalidated_entries.get_element(index);
        lruv_block_delete(get_partition(entry->partition_index), entry->block_index);
    }
    for (long i = 0; i < get_partition_count(); i++)
    {
        if (valid_partition_index(i) && get_partition(i))
        {
            lruv_verify_disable_unlock(get_partition(i));
        }
    }
    m_invalidated_entries.clear();
    return success;
}

bool c_partitioned_persistent_heap_backend::is_partition_active(long index)
{
    s_lruv_cache * partition = get_partition(index);
    return partition != NULL;
}

unsigned long c_partitioned_persistent_heap_backend::get_partition_size(long index)
{
    s_lruv_cache * partition = get_partition(index);
    assert_tag_debug_untracked_jul_11_2011(660, partition);
    return lruv_get_page_count(partition) * lruv_get_page_size(partition);
}

unsigned long c_partitioned_persistent_heap_backend::get_partition_used_size(long index)
{
    s_lruv_cache * partition = get_partition(index);
    assert_tag_debug_untracked_jul_11_2011(669, partition);
    return lruv_get_used_size(partition);
}

long c_partitioned_persistent_heap_backend::allocate_block(unsigned long size)
{
    long new_block_index = get_new_heap_entry();
    if (new_block_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(681, !valid_heap_entry(new_block_index));
        bool success = false;
        s_initialized_partitioned_heap_entry allocation;
        for (long i = 0, total_count = get_partition_count(); i < total_count; i++)
        {
            long block_index = partition_try_to_allocate(i, size);
            if (block_index != NONE)
            {
                allocation.partition_index = i;
                allocation.block_index = block_index;
                success = true;
                break;
            }
        }
        if (!success)
        {
            long new_partition_index = NONE;
            for (long i = 0, total_count = get_partition_count(); i < total_count; i++)
            {
                if (!get_partition(i) && create_partition(i))
                {
                    new_partition_index = i;
                    break;
                }
            }
            if (new_partition_index != NONE)
            {
                long block_index = partition_try_to_allocate(new_partition_index, size);
                if (block_index != NONE)
                {
                    allocation.partition_index = new_partition_index;
                    allocation.block_index = block_index;
                    success = true;
                }
            }
        }
        if (success)
        {
            s_partitioned_heap_entry * heap_entry = initialize_heap_entry(new_block_index);
            *heap_entry = allocation;
        }
        else
        {
            invalidate_block(new_block_index);
            new_block_index = NONE;
        }
    }
    return new_block_index;
}

s_initialized_partitioned_heap_entry::s_initialized_partitioned_heap_entry(void)
{
    reserved = false;
    freed = false;
}

s_partitioned_heap_entry * c_partitioned_persistent_heap_backend::initialize_heap_entry(long index)
{
    s_partitioned_heap_entry * heap_entry = m_heap_entries.get_element(index);
    assert_tag_debug_untracked_jul_11_2011(142, heap_entry->freed);
    heap_entry->reserved = false;
    heap_entry->freed = false;
    heap_entry->partition_index = NONE;
    heap_entry->block_index = NONE;
    return heap_entry;
}

long c_partitioned_persistent_heap_backend::get_new_heap_entry(void)
{
    long new_index = NONE;
    long total = m_heap_entries.size();
    if (m_next_available_heap_entry_index >= total)
    {
        new_index = m_heap_entries.new_element_index();
        if (new_index != NONE)
        {
            m_next_available_heap_entry_index = new_index + 1;
        }
    }
    else if (m_next_available_heap_entry_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(763, !valid_heap_entry(m_next_available_heap_entry_index));
        new_index = m_next_available_heap_entry_index;
        m_next_available_heap_entry_index++;
        while (m_next_available_heap_entry_index < total)
        {
            if (!valid_heap_entry(m_next_available_heap_entry_index))
            {
                break;
            }
            m_next_available_heap_entry_index++;
        }
    }
    if (new_index != NONE)
    {
        s_partitioned_heap_entry * heap_entry = m_heap_entries.get_element(new_index);
        heap_entry->freed = true;
        heap_entry->reserved = true;
        heap_entry->block_index = NONE;
        heap_entry->partition_index = NONE;
    }
    return new_index;
}

void c_partitioned_persistent_heap_backend::invalidate_block(long index)
{
    s_partitioned_heap_entry * heap_entry = get_heap_entry_mutable(index);
    if (valid_heap_entry(index))
    {
        m_invalidated_entries.append(*heap_entry);
    }
    heap_entry->partition_index = NONE;
    heap_entry->block_index = NONE;
    if (index < m_next_available_heap_entry_index)
    {
        m_next_available_heap_entry_index = index;
    }
}

s_partitioned_heap_entry * c_partitioned_persistent_heap_backend::get_heap_entry_mutable(long index)
{
    s_partitioned_heap_entry * heap_entry = m_heap_entries.get_element(index);
    assert_tag_debug_untracked_jul_11_2011(133, !heap_entry->freed);
    return heap_entry;
}

bool c_partitioned_persistent_heap_backend::valid_block_index(long index)
{
    return m_heap_entries.is_valid_index(index) && !get_heap_entry_const(index)->freed;
}

unsigned long c_partitioned_persistent_heap_backend::get_block_offset(long index)
{
    s_partitioned_heap_entry const * element = get_heap_entry_const(index);
    s_lruv_cache * cache = get_partition(element->partition_index);
    return lruv_block_get_address(cache, element->block_index);
}

unsigned long c_partitioned_persistent_heap_backend::get_block_size(long index)
{
    s_partitioned_heap_entry const * element = get_heap_entry_const(index);
    s_lruv_cache * cache = get_partition(element->partition_index);
    return lruv_block_get_size(cache, element->block_index);
}

long c_partitioned_persistent_heap_backend::partition_try_to_allocate(long index, unsigned long size)
{
    long block_index = NONE;
    s_lruv_cache * partition = get_partition(index);
    if (partition)
    {
        block_index = lruv_block_new(partition, size, 0);
    }
    return block_index;
}

void c_partitioned_persistent_heap_backend::verify(void)
{
    for (long i = 0, total_count = m_heap_entries.size(); i < total_count; i++)
    {
        s_partitioned_heap_entry const * entry = m_heap_entries.get_element(i);
        if (valid_heap_entry(i))
        {
            s_lruv_cache * partition_allocations = get_partition(entry->partition_index);
            assert_tag_debug_untracked_jul_11_2011(869, partition_allocations);
            lruv_block_touch(partition_allocations, entry->block_index);
        }
    }
}

bool c_partitioned_persistent_heap_backend::load_partition(
    e_partiioned_persistent_heap_usage usage, long index, c_persist_stream * stream)
{
    bool success = false;
    switch (usage)
    {
    default:
        halt_tag_debug_untracked_jul_11_2011(894, "unreachable");
        break;
    case _partiioned_persistent_heap_usage_read_only:
        success = recreate_partition_from_stream(index, stream);
        break;
    case _partiioned_persistent_heap_usage_update:
        if (create_partition(index) && lruv_restore(get_partition(index), stream, false))
        {
            success = true;
        }
        break;
    }
    return success;
}

bool partition_allocation_block_locked_proc(void * user_data, long block_index)
{
    return true;
}

bool c_partitioned_persistent_heap_backend::create_partition(long index)
{
    bool success = false;
    if (!get_partition(index) && m_config->can_create_partition(index))
    {
        s_lruv_cache * new_partition_allocations = lruv_new(
            "partition allocations", m_config->get_partition_page_bits(index),
            m_config->get_partition_maximum_page_count(index), 24000, NULL, NULL,
            partition_allocation_block_locked_proc, NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 942,
            m_allocator, NONE);
        if (new_partition_allocations)
        {
            set_partition(index, new_partition_allocations);
            success = true;
        }
    }
    return success;
}

bool c_partitioned_persistent_heap_backend::recreate_partition_from_stream(long index, c_persist_stream * stream)
{
    bool success = false;
    if (!get_partition(index) && m_config->can_create_partition(index))
    {
        s_lruv_cache * new_partition_allocations;
        bool created = lruv_recreate_from_stream(&new_partition_allocations,
            "partition allocations", m_config->get_partition_page_bits(index),
            m_config->get_partition_maximum_page_count(index), 24000, NULL, NULL,
            partition_allocation_block_locked_proc, NULL, m_allocator, NONE, stream);
        if (created)
        {
            assert_tag_debug_untracked_jul_11_2011(981, new_partition_allocations!=NULL);
            set_partition(index, new_partition_allocations);
            success = true;
        }
    }
    return success;
}

bool c_partitioned_persistent_heap_backend::valid_heap_entry(long index) const
{
    bool valid = false;
    if (index != NONE)
    {
        s_partitioned_heap_entry const * entry = m_heap_entries.get_element(index);
        valid = !entry->freed && entry->partition_index != NONE && entry->block_index != NONE;
    }
    return valid;
}

void c_partitioned_persistent_heap_backend::dispose(c_partitioned_persistent_heap_backend * persistent_heap)
{
    assert_tag_debug_untracked_jul_11_2011(1007, persistent_heap);
    c_allocation_interface * allocator = persistent_heap->m_allocator;
    persistent_heap->~c_partitioned_persistent_heap_backend();
    allocator->deallocate(persistent_heap, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1011);
}

c_partitioned_persistent_heap * create_partitioned_persistent_heap(
    c_allocation_interface * allocator, c_partitioned_persistent_heap_config * config)
{
    c_partitioned_persistent_heap * heap = NULL;
    void * memory = allocator->allocate(sizeof(c_partitioned_persistent_heap_backend),
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1021, "partitioned persistent heap", NULL, NULL);
    heap = new (memory) c_partitioned_persistent_heap_backend(allocator, config);
    return heap;
}

void dispose_partitioned_persistent_heap(c_partitioned_persistent_heap * persistent_heap)
{
    c_partitioned_persistent_heap_backend * backend = static_cast<c_partitioned_persistent_heap_backend *>(persistent_heap);
    c_partitioned_persistent_heap_backend::dispose(backend);
}
