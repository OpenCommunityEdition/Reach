#pragma once
#ifndef __SINGLE_TAG_FILE_NEW_H__
#define __SINGLE_TAG_FILE_NEW_H__

/* ---------- headers */

#include "omaha/tag_files/tag_file_layout_persist.h"
#include "omaha/toolbox/chunk_persist_streams.h"
#include "omaha/toolbox/simple_persist_streams.h"

/* ---------- constants */

enum
{
    k_single_tag_file_header_signature = 'BLAM',
    k_single_tag_file_header_signature_byteswapped = 'MALB',
    k_single_tag_file_current_version = 1,
    k_tag_file_root_data_stream_tag = 'tag!',
    k_single_tag_file_block_data_chunk_tag = 'bdat',
    k_single_tag_file_block_data_chunk_version = 1,
};

/* ---------- definitions */

class c_single_tag_file_layout_reader;
class c_single_tag_file_layout_writer;
struct s_tag_group;
struct s_tag_block_definition;

struct s_single_tag_file_header
{
    unsigned char header_reserved[36];
    unsigned long file_version;
    long build_number_sequence_identifier;
    long build_number;
    unsigned long group_tag;
    unsigned long group_version;
    unsigned long checksum;
    unsigned long header_signature;
};

class c_single_tag_file_block_stream :
    public c_tag_file_read_interface
{
public:
    c_single_tag_file_block_stream(
        long build_number,
        c_allocation_interface * allocator,
        c_persist_stream * root_stream,
        c_persist_stream * block_chunk_list_stream,
        c_single_tag_file_layout_reader * layout_reader,
        s_tag_block_definition const * block_definition);
    c_single_tag_file_block_stream(
        long build_number,
        c_allocation_interface * allocator,
        c_persist_chunk_iterator * parent_chunk_iterator,
        c_single_tag_file_layout_reader * layout_reader,
        s_tag_block_definition const * block_definition);
    virtual ~c_single_tag_file_block_stream(void);
    virtual c_tag_group_fixupper * get_group_fixupper(void);
    virtual c_persist_stream * get_root_data_stream(void);
    virtual void signal_complete(void);

private:
    void load_from_stream(
        long build_number,
        c_persist_stream * root_stream,
        c_persist_stream * block_chunk_list_stream,
        s_tag_block_definition const * block_definition);
    bool load_tag_layout_and_fixupper_from_current_chunk(
        long build_number,
        c_persist_chunk_iterator * chunk_iterator,
        s_tag_block_definition const * block_definition);
    bool load_tag_root_data_stream(
        c_persist_stream * root_stream,
        c_persist_chunk_iterator * chunk_iterator);

    c_typed_opaque_data<c_bounded_relative_persist_stream, 24, 4> m_root_data_stream;
    c_tag_group_fixupper * m_group_fixupper;
    c_single_tag_file_layout_reader * m_layout_reader;
    c_allocation_interface * m_allocator;
};

class c_single_tag_file_reader :
    public c_tag_file_read_interface,
    public c_tag_file_alternate_stream_read_iterator
{
public:
    c_single_tag_file_reader(
        c_allocation_interface * allocator,
        s_tag_group const * group,
        c_single_tag_file_layout_reader * layout_reader,
        c_persist_stream * tag_persist_stream);
    virtual ~c_single_tag_file_reader(void);
    unsigned long get_checksum(void);
    virtual c_tag_group_fixupper * get_group_fixupper(void);
    virtual c_persist_stream * get_root_data_stream(void);
    virtual void signal_complete(void);
    bool open(void) const;
    virtual bool next(void);
    virtual unsigned long get_alternate_stream_tag(void);
    virtual c_tag_file_read_interface * get_alternate_stream(s_tag_block_definition const * block_definition);

private:
    c_typed_opaque_data<c_single_tag_file_block_stream, 44, 4> m_root_stream;
    c_typed_opaque_data<c_persist_chunk_iterator, 92, 4> m_alternate_stream_iterator;
    c_single_tag_file_layout_reader * m_layout_reader;
    s_single_tag_file_header m_header;
    c_allocation_interface * m_allocator;
};

class c_checksumed_unbounded_relative_persist_stream :
    public c_unbounded_relative_persist_stream
{
public:
    c_checksumed_unbounded_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position, bool need_checksum);
    virtual bool write(void const * buffer, unsigned long size);
    unsigned long get_checksum(void) const;

private:
    unsigned long m_checksum;
    bool m_need_checksum;
};

class c_single_tag_file_block_stream_writer
{
public:
    c_single_tag_file_block_stream_writer(
        c_persist_stream * parent_stream,
        c_single_tag_file_layout_writer * layout_writer,
        unsigned long stream_tag,
        s_tag_block_definition const * block_definition,
        bool need_checksum);
    c_persist_stream * get_data_stream(void);
    c_persist_stream * get_parent_stream(void);
    unsigned long get_checksum(void) const;
    unsigned long get_stream_tag(void) const;
    void cancel(void);
    bool close(void);

private:
    unsigned long m_stream_tag;
    c_persist_chunk_writer m_chunk_writer;
    c_typed_opaque_data<c_checksumed_unbounded_relative_persist_stream, 32, 4> m_data_chunk_stream;
    c_persist_stream * m_parent_stream;
};

class c_single_tag_file_writer :
    public c_tag_file_write_interface
{
public:
    c_single_tag_file_writer(
        s_tag_group const * tag_group,
        c_persist_stream * output_stream,
        c_single_tag_file_layout_writer * layout_writer);
    void cancel(void);
    bool commit(void);
    s_tag_group const * get_tag_group(void) const;
    unsigned long get_checksum(void) const;
    virtual c_persist_stream * create_root_stream(void);
    virtual c_persist_stream * create_alternate_data_stream(unsigned long alternate_data_tag, s_tag_block_definition const * block_definition);
    virtual bool commit_stream(c_persist_stream * stream);

private:
    c_persist_stream * create_data_stream(unsigned long stream_tag, s_tag_block_definition const * block_definition, bool need_checksum);

    s_single_tag_file_header m_header;
    c_persist_stream * m_output_stream;
    c_single_tag_file_layout_writer * m_layout_writer;
    c_typed_opaque_data<c_persist_chunk_writer, 44, 4> m_chunk_writer;
    c_typed_opaque_data<c_single_tag_file_block_stream_writer, 88, 4> m_tag_stream_writer;
    unsigned long m_header_position;
    bool m_committed_root_data_stream;
    s_tag_group const * m_tag_group;
};

class c_single_use_tag_file_create_backend :
    public c_tag_file_create_backend
{
public:
    c_single_use_tag_file_create_backend(c_persist_stream * output_stream, c_single_tag_file_layout_writer * layout_writer);
    virtual c_tag_file_write_interface * create_tag_file(s_tag_group const * group, bool alternate_streams);
    virtual bool save_tag_file(c_tag_file_write_interface * write_interface, char const * name, unsigned long * out_checksum);
    virtual void cancel_save_tag_file(c_tag_file_write_interface * write_interface);

private:
    c_persist_stream * m_output_stream;
    c_single_tag_file_layout_writer * m_layout_writer;
    c_typed_opaque_data<c_single_tag_file_writer, 228, 4> m_single_tag_file_writer;
};

/* ---------- prototypes */

extern bool read_tag_header_checksum(c_persist_stream * tag_persist_stream, s_tag_group const * group, unsigned long * out_checksum);
extern bool read_and_validate_tag_header(c_persist_stream * tag_persist_stream, s_tag_group const * group, s_single_tag_file_header * out_header, bool * out_toggle_byteswapping);
extern bool single_tag_file_write_layout_stream(c_single_tag_file_layout_writer * layout_writer, c_persist_chunk_writer * chunk_writer, s_tag_block_definition const * block_definition);

/* ---------- globals */

/* ---------- public code */

#endif // __SINGLE_TAG_FILE_NEW_H__
