#pragma once
#ifndef __SINGLE_TAG_FILE_LAYOUT_H__
#define __SINGLE_TAG_FILE_LAYOUT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_allocation_interface;
class c_persist_stream;
class c_tag_group_fixupper;
struct s_persist_chunk_header;
struct s_tag_block_definition;

class c_single_tag_file_layout_reader
{
public:
    virtual bool read_layout_and_fixupper_from_stream(long build_number, s_persist_chunk_header const * header, c_persist_stream * stream, s_tag_block_definition const * definition, c_allocation_interface * allocator, c_tag_group_fixupper ** out_fixupper) = 0;
    virtual void dispose_fixupper(c_allocation_interface * allocator, c_tag_group_fixupper * fixupper) = 0;
};

class c_single_tag_file_layout_writer
{
public:
    bool write_layout_to_stream_as_chunk(c_persist_stream * stream, s_tag_block_definition const * definition);
    virtual bool write_layout_to_stream(c_persist_stream * stream, s_tag_block_definition const * definition) = 0;
    virtual unsigned long get_layout_tag(void) = 0;
    virtual long get_layout_version(void) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SINGLE_TAG_FILE_LAYOUT_H__

