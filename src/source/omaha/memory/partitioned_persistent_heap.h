#pragma once
#ifndef __PARTITIONED_PERSISTENT_HEAP_H__
#define __PARTITIONED_PERSISTENT_HEAP_H__

/* ---------- headers */

#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\memory\array.h"
#include "omaha\memory\lruv_cache.h"
#include "omaha\toolbox\chunk_persist_stream_helpers.h"


/* ---------- constants */

enum e_partiioned_persistent_heap_usage
{
    _partiioned_persistent_heap_usage_update,
    _partiioned_persistent_heap_usage_read_only
};

/* ---------- definitions */

struct s_partitioned_persistent_heap_header
{
    // The original swap definition contains two 32-bit words.
    long words[2];
};

struct s_partition_header
{
    long partition_index;
};

struct s_partitioned_heap_entry_list_header
{
    long entry_count;
    long next_available_heap_entry_index;
};

struct s_partitioned_heap_entry
{
    unsigned long freed : 1;
    unsigned long reserved : 1;
    long partition_index : 30;
    long block_index;
};

struct s_initialized_partitioned_heap_entry :
    public s_partitioned_heap_entry
{
    s_initialized_partitioned_heap_entry(void);
};

class c_partitioned_persistent_heap_config
{
public:
    virtual bool can_create_partition(long partition_index) = 0;
    virtual long get_partition_maximum_page_count(long partition_index) = 0;
    virtual long get_partition_page_bits(long partition_index) = 0;
};

class c_partitioned_persistent_heap
{
public:
    virtual bool restore(e_partiioned_persistent_heap_usage usage, c_persist_stream * stream) = 0;
    virtual bool persist(c_persist_stream * stream) = 0;
    virtual bool prepare_for_update(long block_count, long partition_count) = 0;
    virtual bool commit_update(void) = 0;
    virtual bool is_partition_active(long index) = 0;
    virtual unsigned long get_partition_size(long index) = 0;
    virtual unsigned long get_partition_used_size(long index) = 0;
    virtual long allocate_block(unsigned long size) = 0;
    virtual void invalidate_block(long index) = 0;
    virtual bool valid_block_index(long index) = 0;
    virtual long get_partition_index(long index) = 0;
    virtual unsigned long get_block_offset(long index) = 0;
    virtual unsigned long get_block_size(long index) = 0;
};

class c_partitioned_persistent_heap_backend :
    public c_partitioned_persistent_heap
{
public:
    c_partitioned_persistent_heap_backend(c_allocation_interface * allocator, c_partitioned_persistent_heap_config * config);
    ~c_partitioned_persistent_heap_backend(void);
    virtual bool restore(e_partiioned_persistent_heap_usage usage, c_persist_stream * stream);
    virtual bool persist(c_persist_stream * stream);
    virtual bool prepare_for_update(long block_count, long partition_count);
    virtual bool commit_update(void);
    virtual bool is_partition_active(long index);
    virtual unsigned long get_partition_size(long index);
    virtual unsigned long get_partition_used_size(long index);
    virtual long allocate_block(unsigned long size);
    virtual void invalidate_block(long index);
    virtual bool valid_block_index(long index);
    virtual long get_partition_index(long index);
    virtual unsigned long get_block_offset(long index);
    virtual unsigned long get_block_size(long index);
    static void dispose(c_partitioned_persistent_heap_backend * persistent_heap);

private:
    s_partitioned_heap_entry const * get_heap_entry_const(long index) const;
    s_partitioned_heap_entry * get_heap_entry_mutable(long index);
    s_partitioned_heap_entry * initialize_heap_entry(long index);
    long get_new_heap_entry(void);
    long get_partition_count(void) const;
    s_lruv_cache * get_partition(long index) const;
    void set_partition(long index, s_lruv_cache * partition);
    bool valid_partition_index(long index) const;
    bool valid_heap_entry(long index) const;
    long partition_try_to_allocate(long index, unsigned long size);
    void verify(void);
    bool load_partition(e_partiioned_persistent_heap_usage usage, long index, c_persist_stream * stream);
    bool create_partition(long index);
    bool recreate_partition_from_stream(long index, c_persist_stream * stream);
    bool save_or_restore(c_persist_stream * stream, e_chunk_archive_action action, e_partiioned_persistent_heap_usage usage);
    bool restore_partitions_current(e_partiioned_persistent_heap_usage usage, c_persist_stream * stream);
    bool persist_partitions(e_partiioned_persistent_heap_usage usage, c_persist_stream * stream);
    bool restore_heap_entries_no_free_flag(c_persist_stream * stream);
    bool restore_heap_entries_current(c_persist_stream * stream);
    bool persist_heap_entries(c_persist_stream * stream);

    long m_next_available_heap_entry_index;
    array_template<s_partitioned_heap_entry> m_heap_entries;
    array_template<s_partitioned_heap_entry> m_invalidated_entries;
    s_static_array<s_lruv_cache *, 32> m_partitions;
    c_allocation_interface * m_allocator;
    c_partitioned_persistent_heap_config * m_config;
};

/* ---------- prototypes */

extern c_partitioned_persistent_heap * create_partitioned_persistent_heap(c_allocation_interface * allocator, c_partitioned_persistent_heap_config * config);
extern void dispose_partitioned_persistent_heap(c_partitioned_persistent_heap * persistent_heap);


/* ---------- globals */

/* ---------- public code */

#endif // __PARTITIONED_PERSISTENT_HEAP_H__

