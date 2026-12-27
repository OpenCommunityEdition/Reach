#pragma once
#ifndef __CACHE_FILE_BUILDER_OUTPUT_PERSIST_STREAMS_H__
#define __CACHE_FILE_BUILDER_OUTPUT_PERSIST_STREAMS_H__

/* ---------- headers */

#include "omaha\cache\cache_file_codec_helpers.h"
#include "omaha\cache\cache_file_tag_resource_checksum.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\toolbox\simple_persist_streams.h"

/* ---------- constants */

/* ---------- definitions */

class c_simple_persist_write_only_stream_base :
    public c_simple_persist_stream_base
{
public:
    virtual bool read(void * buffer, unsigned long size);
    virtual bool write_extend_to_position(void);
    virtual bool seek_relative(long offset);
    virtual bool seek_absolute(unsigned long position);
    virtual bool seek_to_align_absolute_position(long alignment_bits, unsigned long * position);
};

class c_write_only_relative_persist_stream :
    public c_simple_persist_write_only_stream_base
{
public:
    c_write_only_relative_persist_stream(c_persist_stream * parent_stream, unsigned long base_position);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_total_size);

private:
    c_unbounded_relative_persist_stream m_relative_stream;
};

class c_checksum_and_used_size_write_stream :
    public c_simple_persist_write_only_stream_base
{
public:
    c_checksum_and_used_size_write_stream(void);
    virtual bool write(void const * buffer, unsigned long size);
    void finish_writing(void);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_total_size);
    unsigned long get_used_size(void) const;
    void get_checksum(s_cache_file_resource_checksum * out_checksum) const;

private:
    unsigned long m_used_size;
    bool m_checksum_finished;
    c_cache_file_resource_checksum_incremental m_checksum_generator;
    s_cache_file_resource_checksum m_checksum;
};

class c_cache_file_compress_stream :
    public c_simple_persist_write_only_stream_base
{
public:
    c_cache_file_compress_stream(c_cache_file_compressor_service * compressor_service, c_persist_stream * output_stream);
    virtual ~c_cache_file_compress_stream(void);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_total_size);
    bool finish(void);

private:
    unsigned long m_used_size;
    c_cache_file_compressor_service * m_compressor_service;
    c_cache_file_compressor * m_compressor;
};

class c_write_only_stream_collection :
    public c_simple_persist_write_only_stream_base
{
public:
    c_write_only_stream_collection(c_wrapped_array<c_simple_persist_write_only_stream_base *> streams);
    virtual bool write(void const * buffer, unsigned long size);
    virtual bool get_absolute_position(unsigned long * out_position);
    virtual bool get_total_size(unsigned long * out_total_size);

private:
    void verify_invariants(void) const;

    unsigned long m_expected_position;
    c_wrapped_array<c_simple_persist_write_only_stream_base *> m_streams;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_BUILDER_OUTPUT_PERSIST_STREAMS_H__

