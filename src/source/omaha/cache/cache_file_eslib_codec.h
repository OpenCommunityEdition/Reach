#pragma once
#ifndef __CACHE_FILE_ESLIB_CODEC_H__
#define __CACHE_FILE_ESLIB_CODEC_H__

/* ---------- headers */

#include "omaha\cache\cache_file_codec_helpers.h"
#include "omaha\eslib\deflate.h"
#include "omaha\eslib\inflate.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- constants */

/* ---------- definitions */

class c_eslib_cache_file_decompressor :
    public c_cache_file_decompressor
{
public:
    c_eslib_cache_file_decompressor(void);
    virtual bool begin(c_basic_buffer<void> output_buffer);
    virtual bool decompress_buffer(c_basic_buffer<void const> input_buffer, c_basic_buffer<void const> * out_decompressed_buffer);
    virtual bool finish(c_basic_buffer<void const> * out_decompressed_buffer);

private:
    c_basic_buffer<void> m_output_buffer;
    c_basic_buffer<void> m_buffer_left;
    ens::BInflate m_inflate;
    int compression_result;
};

class c_eslib_cache_file_compressor :
    public c_cache_file_compressor
{
public:
    c_eslib_cache_file_compressor(c_persist_stream * output_stream);
    virtual bool compress_buffer(c_basic_buffer<void const> input_buffer);
    virtual bool finish(void);

private:
    c_bufferred_output_stream m_output_stream;
    ens::BDeflate m_deflate;
    int compression_result;
};

class c_eslib_cache_file_decompressor_service :
    public c_single_instance_cache_file_decompressor_service<c_eslib_cache_file_decompressor>
{
protected:
    virtual void initialize_decompressor(t_decompressor_instance * instance);
};

class c_eslib_cache_file_compressor_service :
    public c_single_instance_cache_file_compressor_service<c_eslib_cache_file_compressor>
{
protected:
    virtual void initialize_compressor(t_compressor_instance * instance, c_persist_stream * output_stream);
};

class c_eslib_cache_file_builder_codec :
    public c_cache_file_builder_codec
{
public:
    c_eslib_cache_file_builder_codec(s_tag_persistent_identifier const & identifier);
    virtual char const * get_name(void);
    virtual s_tag_persistent_identifier get_identifier(void);
    virtual c_cache_file_decompressor_service * get_decompressor_service(void);
    virtual c_cache_file_compressor_service * get_compressor_service(void);

private:
    s_tag_persistent_identifier m_identifier;
    c_eslib_cache_file_decompressor_service m_decompressor_service;
    c_eslib_cache_file_compressor_service m_compressor_service;
};

/* ---------- prototypes */

extern c_cache_file_builder_codec * get_eslib_cache_file_builder_codec(void);
extern c_cache_file_decompressor_service * get_eslib_cache_file_runtime_decompressor_service(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_ESLIB_CODEC_H__

