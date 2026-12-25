#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\data_compress.cpp"

/* ---------- headers */

#include "omaha\memory\data_compress.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\memory_pool.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\zlib\blam_zlib_compress.h"
#include "omaha\zlib\blam_zlib_memory.h"
#include "omaha\zlib\zip.h"
#include "omaha\zlib\zlib.h"
#include <string.h>

/* ---------- constants */

static t_memory_pool_relocation_function const k_memory_pool_no_callback = 0;

/* ---------- definitions */

/* ---------- prototypes */

static bool agnostic_stream_start(
    bool z_compress,
    s_blam_zlib_memory * zlib_memory_pool_storage,
    char * scratch_buffer,
    long scratch_size,
    z_stream_s * stream,
    e_zlib_compression_level compression_level);

static bool agnostic_stream_write(
    bool z_compress,
    s_blam_zlib_memory * zlib_memory_pool_storage,
    z_stream_s * stream,
    char * input_buffer,
    long input_buffer_size,
    long * input_bytes_read,
    char * output_buffer,
    long output_buffer_size,
    long * output_bytes_written,
    bool end_of_input,
    bool * completed);

static void agnostic_stream_end(
    bool z_compress,
    z_stream_s * stream,
    s_blam_zlib_memory * zlib_memory_pool_storage);

/* ---------- globals */

/* ---------- public code */

bool data_compress(
    void const * uncompressed_buffer,
    unsigned long uncompressed_size,
    void * compressed_buffer,
    unsigned long * compressed_size,
    unsigned long maximum_compressed_size)
{
    bool success = false;

    if (maximum_compressed_size >= sizeof(s_compressed_header))
    {
        s_compressed_header * header = static_cast<s_compressed_header *>(compressed_buffer);
        header->size = uncompressed_size;
        *compressed_size = maximum_compressed_size - sizeof(s_compressed_header);

        if (z_compress2(
                static_cast<Bytef *>(compressed_buffer) + sizeof(s_compressed_header),
                compressed_size,
                static_cast<Bytef const *>(uncompressed_buffer),
                uncompressed_size,
                Z_BEST_COMPRESSION) == Z_OK)
        {
            *compressed_size += sizeof(s_compressed_header);
            success = true;
        }
    }

    return success;
}

bool data_decompress(
    void const * compressed_buffer,
    unsigned long compressed_size,
    void * decompressed_buffer,
    unsigned long * decompressed_size,
    unsigned long maximum_decompressed_size)
{
    bool success = false;

    (void)maximum_decompressed_size;

    *decompressed_size = data_decompressed_size(compressed_buffer, compressed_size);

    if (z_uncompress(
            static_cast<Bytef *>(decompressed_buffer),
            decompressed_size,
            static_cast<Bytef const *>(compressed_buffer) + sizeof(s_compressed_header),
            compressed_size) == Z_OK)
    {
        success = true;
    }

    return success;
}

unsigned long data_decompressed_size(
    void const * compressed_buffer,
    unsigned long compressed_size)
{
    unsigned long size = 0;

    if (compressed_size >= sizeof(s_compressed_header))
    {
        s_compressed_header const * header = static_cast<s_compressed_header const *>(compressed_buffer);
        size = header->size;
    }

    return size;
}

bool runtime_data_compress(
    void const * uncompressed_buffer,
    unsigned long uncompressed_size,
    void * compressed_buffer,
    unsigned long * compressed_size,
    unsigned long maximum_compressed_size,
    e_zlib_compression_level compression_level,
    unsigned long scratch_size,
    void * scratch_buffer)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(107, scratch_size>=k_data_compression_scratch_size);
    assert_tag_debug_untracked_jul_11_2011(108, scratch_buffer);

    if (maximum_compressed_size >= sizeof(s_compressed_header))
    {
        s_memory_pool * zlib_pool = memory_pool_inplace_new("zlib pool", scratch_buffer, scratch_size, k_memory_pool_no_callback);

        if (zlib_pool != 0)
        {
            s_blam_zlib_memory zlib_memory;
            s_compressed_header * header;

            blam_zlib_initialize(zlib_pool, &zlib_memory);

            header = static_cast<s_compressed_header *>(compressed_buffer);
            header->size = uncompressed_size;
            *compressed_size = maximum_compressed_size - sizeof(s_compressed_header);

            if (compress3(
                    static_cast<Bytef *>(compressed_buffer) + sizeof(s_compressed_header),
                    compressed_size,
                    static_cast<Bytef const *>(uncompressed_buffer),
                    uncompressed_size,
                    compression_level,
                    blam_zlib_malloc,
                    blam_zlib_free,
                    &zlib_memory) == Z_OK)
            {
                *compressed_size += sizeof(s_compressed_header);
                success = true;
            }

            blam_zlib_dispose(&zlib_memory);
            memory_pool_inplace_dispose(zlib_pool);
        }
    }

    return success;
}

bool runtime_data_decompress(
    void const * compressed_buffer,
    unsigned long compressed_size,
    void * decompressed_buffer,
    unsigned long * decompressed_size,
    unsigned long maximum_decompressed_size,
    unsigned long scratch_size,
    void * scratch_buffer)
{
    bool success = false;
    s_memory_pool * zlib_pool;

    (void)maximum_decompressed_size;

    assert_tag_debug_untracked_jul_11_2011(152, scratch_size>=k_data_decompression_scratch_size);
    assert_tag_debug_untracked_jul_11_2011(153, scratch_buffer);

    zlib_pool = memory_pool_inplace_new("zlib pool", scratch_buffer, scratch_size, k_memory_pool_no_callback);

    if (zlib_pool != 0)
    {
        long uncompress_status;
        s_blam_zlib_memory zlib_memory;

        blam_zlib_initialize(zlib_pool, &zlib_memory);

        *decompressed_size = data_decompressed_size(compressed_buffer, compressed_size);

        uncompress_status = uncompress2(
            static_cast<Bytef *>(decompressed_buffer),
            decompressed_size,
            static_cast<Bytef const *>(compressed_buffer) + sizeof(s_compressed_header),
            compressed_size,
            blam_zlib_malloc,
            blam_zlib_free,
            &zlib_memory);

        if (uncompress_status == Z_OK)
        {
            success = true;
        }
        else
        {
            generate_event(_event_error, "runtime_data_decompress: zlib failed to uncompress2 (error message %d).", uncompress_status);
        }

        blam_zlib_dispose(&zlib_memory);
        memory_pool_inplace_dispose(zlib_pool);
    }
    else
    {
        generate_event(_event_error, "runtime_data_decompress: failed to allocate zlib pool of size %d.", scratch_size);
    }

    return success;
}

bool runtime_data_compress_file_to_file(
    s_file_reference * source_file,
    s_file_reference * destination_file,
    e_zlib_compression_level compression_level)
{
    bool success = false;
    long zip_error = 0;
    char destination_file_name[260];
    zipFile zip_file = 0;

    (void)compression_level;

    if (file_exists(destination_file))
    {
        file_delete(destination_file);
    }

    file_reference_get_fullpath(destination_file, destination_file_name);

    zip_file = zipOpen(destination_file_name, 0);
    if (zip_file != 0)
    {
        unsigned long file_open_error = 0;

        if (file_open(source_file, _permission_read_bit, &file_open_error))
        {
            zip_fileinfo zip_file_info = { 0 };
            long compression_setting = Z_BEST_SPEED;

            zip_error = zipOpenNewFileInZip(
                zip_file,
                "compressed.dat",
                &zip_file_info,
                0,
                0,
                0,
                0,
                0,
                Z_DEFLATED,
                compression_setting);
            if (zip_error == 0)
            {
                long const k_zip_write_buffer_size = 10240;
                unsigned long bytes_remaining_to_read = 0;
                unsigned char file_buffer[k_zip_write_buffer_size];

                file_get_size(source_file, &bytes_remaining_to_read);

                while (bytes_remaining_to_read > 0)
                {
                    unsigned long bytes_read = (bytes_remaining_to_read > k_zip_write_buffer_size)
                        ? k_zip_write_buffer_size
                        : bytes_remaining_to_read;

                    if (file_read(source_file, bytes_read, false, file_buffer))
                    {
                        zip_error = zipWriteInFileInZip(zip_file, file_buffer, bytes_read);
                        if (zip_error == 0)
                        {
                            bytes_remaining_to_read -= bytes_read;
                            if (bytes_remaining_to_read == 0)
                            {
                                zip_error = zipCloseFileInZip(zip_file);
                                if (zip_error == 0)
                                {
                                    success = true;
                                }
                                else
                                {
                                    generate_event(_event_warning, "failed to close zip file in archive");
                                }
                                break;
                            }
                        }
                        else
                        {
                            generate_event(_event_warning, "failed to write to zip file in archive with zip error %d", zip_error);
                            break;
                        }
                    }
                    else
                    {
                        generate_event(_event_warning, "failed to read from file with file.");
                        break;
                    }
                }
            }
            else
            {
                generate_event(_event_warning, "failed to open new zip file in archive for writing with zip error %d", zip_error);
            }

            if (!file_close(source_file))
            {
                generate_event(_event_warning, "failed to close source file after zip complete");
            }
        }
        else
        {
            generate_event(_event_warning, "failed to webstats file for reading with file error %d", file_open_error);
        }

        zip_error = zipClose(zip_file, 0);
        if (zip_error != 0)
        {
            generate_event(_event_warning, "failed to close zip archive file");
        }
    }
    else
    {
        generate_event(_event_warning, "failed to open zip archive for writing");
    }

    return success;
}

bool runtime_data_compress_stream_start(
    s_blam_zlib_memory * zlib_memory_pool_storage,
    char * scratch_buffer,
    long scratch_size,
    z_stream_s * stream,
    e_zlib_compression_level compression_level)
{
    return agnostic_stream_start(true, zlib_memory_pool_storage, scratch_buffer, scratch_size, stream, compression_level);
}

bool runtime_data_compress_stream_write(
    s_blam_zlib_memory * zlib_memory_pool_storage,
    z_stream_s * stream,
    char * input_buffer,
    long input_buffer_size,
    long * input_bytes_read,
    char * output_buffer,
    long output_buffer_size,
    long * output_bytes_written,
    bool end_of_input,
    bool * completed)
{
    return agnostic_stream_write(
        true,
        zlib_memory_pool_storage,
        stream,
        input_buffer,
        input_buffer_size,
        input_bytes_read,
        output_buffer,
        output_buffer_size,
        output_bytes_written,
        end_of_input,
        completed);
}

void runtime_data_compress_stream_end(
    z_stream_s * stream,
    s_blam_zlib_memory * zlib_memory_pool_storage)
{
    agnostic_stream_end(true, stream, zlib_memory_pool_storage);
}

bool runtime_data_decompress_stream_start(
    s_blam_zlib_memory * zlib_memory_pool_storage,
    char * scratch_buffer,
    long scratch_size,
    z_stream_s * stream)
{
    return agnostic_stream_start(false, zlib_memory_pool_storage, scratch_buffer, scratch_size, stream, static_cast<e_zlib_compression_level>(NONE));
}

bool runtime_data_decompress_stream_write(
    s_blam_zlib_memory * zlib_memory_pool_storage,
    z_stream_s * stream,
    char * input_buffer,
    long input_buffer_size,
    long * input_bytes_read,
    char * output_buffer,
    long output_buffer_size,
    long * output_bytes_written,
    bool end_of_input,
    bool * completed)
{
    return agnostic_stream_write(
        false,
        zlib_memory_pool_storage,
        stream,
        input_buffer,
        input_buffer_size,
        input_bytes_read,
        output_buffer,
        output_buffer_size,
        output_bytes_written,
        end_of_input,
        completed);
}

void runtime_data_decompress_stream_end(
    z_stream_s * stream,
    s_blam_zlib_memory * zlib_memory_pool_storage)
{
    agnostic_stream_end(false, stream, zlib_memory_pool_storage);
}

/* ---------- private code */

static bool agnostic_stream_start(
    bool z_compress,
    s_blam_zlib_memory * zlib_memory_pool_storage,
    char * scratch_buffer,
    long scratch_size,
    z_stream_s * stream,
    e_zlib_compression_level compression_level)
{
    bool result = false;
    s_memory_pool * zlib_pool = memory_pool_inplace_new("zlib pool", scratch_buffer, scratch_size, k_memory_pool_no_callback);

    assert_tag_debug_untracked_jul_11_2011(375, zlib_memory_pool_storage);
    assert_tag_debug_untracked_jul_11_2011(376, stream);

    memset(stream, 0, sizeof(z_stream_s));

    if (zlib_pool != 0)
    {
        long compression_result = Z_OK;

        blam_zlib_initialize(zlib_pool, zlib_memory_pool_storage);

        assert_tag_debug_untracked_jul_11_2011(386, zlib_memory_pool_storage->heap == zlib_pool);

        stream->zalloc = blam_zlib_malloc;
        stream->zfree = blam_zlib_free;
        stream->opaque = zlib_memory_pool_storage;

        compression_result = z_compress ? deflateInit(stream, compression_level) : inflateInit(stream);

        if (compression_result == Z_OK)
        {
            result = true;
        }
        else
        {
            s_memory_pool * pool = zlib_memory_pool_storage->heap;

            blam_zlib_dispose(zlib_memory_pool_storage);
            memory_pool_inplace_dispose(pool);
        }
    }

    return result;
}

static bool agnostic_stream_write(
    bool z_compress,
    s_blam_zlib_memory * zlib_memory_pool_storage,
    z_stream_s * stream,
    char * input_buffer,
    long input_buffer_size,
    long * input_bytes_read,
    char * output_buffer,
    long output_buffer_size,
    long * output_bytes_written,
    bool end_of_input,
    bool * completed)
{
    bool result = false;
    long compression_result = Z_OK;

    (void)zlib_memory_pool_storage;

    stream->next_in = reinterpret_cast<Bytef *>(input_buffer);
    stream->avail_in = static_cast<uInt>(input_buffer_size);
    stream->next_out = reinterpret_cast<Bytef *>(output_buffer);
    stream->avail_out = static_cast<uInt>(output_buffer_size);

    compression_result = z_compress
        ? deflate(stream, end_of_input ? Z_FINISH : Z_NO_FLUSH)
        : inflate(stream, Z_NO_FLUSH);

    if (compression_result == Z_OK || compression_result == Z_STREAM_END)
    {
        *input_bytes_read = input_buffer_size - static_cast<long>(stream->avail_in);
        *output_bytes_written = output_buffer_size - static_cast<long>(stream->avail_out);

        if (end_of_input && compression_result == Z_STREAM_END)
        {
            result = true;
            *completed = true;
        }
        else
        {
            result = true;
        }
    }

    return result;
}

static void agnostic_stream_end(
    bool z_compress,
    z_stream_s * stream,
    s_blam_zlib_memory * zlib_memory_pool_storage)
{
    s_memory_pool * zlib_pool = zlib_memory_pool_storage->heap;

    z_compress ? deflateEnd(stream) : inflateEnd(stream);

    blam_zlib_dispose(zlib_memory_pool_storage);
    memory_pool_inplace_dispose(zlib_pool);
}
