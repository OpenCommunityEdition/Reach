/* ---------- headers */

#include <xtl.h>
#include <stdio.h>
#include <string.h>

#include "omaha\cseries\minidump_secure_writer_helper.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\memory\data_compress.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\minidump_secure_writer_helper.cpp"

#define FLAG(bit) (1 << (bit))

#define BSWAP_DWORD(x) ( \
    ((x) >> 24) | \
    (((x) >> 8) & 0x0000FF00) | \
    (((x) << 8) & 0x00FF0000) | \
    ((x) << 24))

#define BSWAP_QWORD(x) ( \
    ((x) >> 56) | \
    (((x) >> 40) & 0x000000000000FF00ui64) | \
    (((x) >> 24) & 0x0000000000FF0000ui64) | \
    (((x) >> 8)  & 0x00000000FF000000ui64) | \
    (((x) << 8)  & 0x000000FF00000000ui64) | \
    (((x) << 24) & 0x0000FF0000000000ui64) | \
    (((x) << 40) & 0x00FF000000000000ui64) | \
    ((x) << 56))

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static XECRYPT_RSAPUB_2048 g_public_encryption_key =
{
    0x00000020, 0x00010001, 0x0000000000000000ui64,
    0xa1fe1803202fd3ffui64, 0x38982d54e8ad97f9ui64, 0xa1ef7c28366d2e11ui64, 0x965210506b4e76b2ui64,
    0x11b2a7708188ed3dui64, 0x0f7eafcc6d1b462cui64, 0xba14859bd9213894ui64, 0xf76beaf8bb721433ui64,
    0x0fc305ac95699be7ui64, 0xb8c09e5232d38629ui64, 0xab03a1fc38c2ae68ui64, 0x56a591584797da20ui64,
    0x2299f6bd59fda11fui64, 0xa45add0f39914e9dui64, 0x5610f404e325c70cui64, 0xd07c8ee44f45c8f8ui64,
    0xc14bab5be71e5031ui64, 0x17143250a10ddec6ui64, 0xc227ec0b4b7929f6ui64, 0xbe6da63fcc578fdaui64,
    0x0893a960a57be767ui64, 0x682d8f20302880cdui64, 0x5294bc5df515ecaaui64, 0xd1c9eb3f66af6225ui64,
    0x19d8532e61a382ecui64, 0x46db7615430215a5ui64, 0xe8088a3421228397ui64, 0x84d080e06b839581ui64,
    0x29b3f1894db88c50ui64, 0x2e0298f78ed74798ui64, 0x2948c1f6f6ec6c4eui64, 0x9bd9ecca5ccfb75bui64,
};

static char g_compression_scratch_memory[k_secure_minidump_scratch_buffer_size];
static char g_encryption_scratch_memory[k_secure_minidump_scratch_buffer_size];
static char g_encryption_output_memory[k_secure_minidump_scratch_buffer_size];
static char * g_minidump_compression_memory = NULL;

/* ---------- public code */

c_minidump_secure_writer_helper::c_minidump_secure_writer_helper(void)
{
    memset(m_session_key, 0, sizeof(m_session_key));
    m_aligned_file_writer = NULL;
}

c_minidump_secure_writer_helper::~c_minidump_secure_writer_helper(void)
{
    clear();
}

void c_minidump_secure_writer_helper::initialize(c_aligned_stored_buffered_file_writer<4096> * aligned_file_writer)
{
    XeCryptRandom(m_session_key, sizeof(m_session_key));
    m_aligned_file_writer = aligned_file_writer;
    assert_tag_debug_untracked_jul_11_2011(69, m_aligned_file_writer);
}

void c_minidump_secure_writer_helper::clear(void)
{
    SecureZeroMemory(g_compression_scratch_memory, sizeof(g_compression_scratch_memory));
    SecureZeroMemory(g_encryption_scratch_memory, sizeof(g_encryption_scratch_memory));
    SecureZeroMemory(g_encryption_output_memory, sizeof(g_encryption_output_memory));
    SecureZeroMemory(m_session_key, sizeof(m_session_key));
}

bool c_minidump_secure_writer_helper::begin_stream(void)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(92, m_aligned_file_writer);

    memset(&m_compression_stream, 0, sizeof(m_compression_stream));
    memset(&m_zlib_memory, 0, sizeof(m_zlib_memory));
    memset(m_iv, 0, sizeof(m_iv));
    memset(&m_aes_state, 0, sizeof(m_aes_state));
    m_encryption_scratch_bytes_used = 0;
    m_uncompressed_bytes = 0;
    m_compressed_bytes = 0;
    m_encrypted_bytes = 0;
    memset(g_compression_scratch_memory, 0, sizeof(g_compression_scratch_memory));
    memset(g_encryption_scratch_memory, 0, sizeof(g_encryption_scratch_memory));
    memset(g_encryption_output_memory, 0, sizeof(g_encryption_output_memory));

    success = runtime_data_compress_stream_start(
        &m_zlib_memory,
        g_minidump_compression_memory,
        k_data_compression_scratch_size,
        &m_compression_stream,
        _zlib_compression_level_good);

    XeCryptAesKey(&m_aes_state, m_session_key);

    return success;
}

bool c_minidump_secure_writer_helper::write_to_stream(void const * data, unsigned long size)
{
    return write_to_stream_internal(data, size, false);
}

bool c_minidump_secure_writer_helper::end_stream(
    unsigned long * compressed_bytes,
    unsigned long * encrypted_bytes,
    unsigned long * uncompressed_bytes)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(244, compressed_bytes);
    assert_tag_debug_untracked_jul_11_2011(245, encrypted_bytes);
    assert_tag_debug_untracked_jul_11_2011(246, uncompressed_bytes);
    assert_tag_debug_untracked_jul_11_2011(247, m_aligned_file_writer);

    success = write_to_stream_internal(NULL, 0, true);

    if (m_encryption_scratch_bytes_used > 0)
    {
        long aligned_bytes = m_encryption_scratch_bytes_used;
        if (m_encryption_scratch_bytes_used & 0xF)
        {
            aligned_bytes = (m_encryption_scratch_bytes_used | 0xF) + 1;
        }

        XeCryptAesCbc(
            &m_aes_state,
            (unsigned char const *)g_encryption_output_memory,
            aligned_bytes,
            (unsigned char *)g_encryption_output_memory,
            m_iv,
            TRUE);

        success = m_aligned_file_writer->write(g_encryption_output_memory, aligned_bytes);
        m_encrypted_bytes += aligned_bytes;
    }

    runtime_data_compress_stream_end(&m_compression_stream, &m_zlib_memory);

    *uncompressed_bytes = m_uncompressed_bytes;
    *compressed_bytes = m_compressed_bytes;
    *encrypted_bytes = m_encrypted_bytes;

    return success;
}

void c_minidump_secure_writer_helper::get_encrypted_session_key(char * const out_encrypted_session_key)
{
    int success = 0;
    unsigned __int64 encrypted_key[k_secure_minidump_encrypted_session_key_size / sizeof(unsigned __int64)];
    unsigned char hash[20];

    memset(hash, 0, sizeof(hash));
    XeCryptBnDwLePkcs1Format(hash, 0, (unsigned char *)encrypted_key, sizeof(encrypted_key));
    memcpy(encrypted_key, m_session_key, sizeof(m_session_key));
    XeCryptBnQw_SwapDwQwLeBe(encrypted_key, encrypted_key, sizeof(encrypted_key) / sizeof(unsigned __int64));
    success = XeCryptBnQwNeRsaPubCrypt(encrypted_key, encrypted_key, &g_public_encryption_key.Rsa);
    assert_tag_debug_untracked_jul_11_2011(311, success);
    XeCryptBnQw_SwapDwQwLeBe(encrypted_key, encrypted_key, sizeof(encrypted_key) / sizeof(unsigned __int64));

    if (success)
    {
        memcpy(out_encrypted_session_key, encrypted_key, sizeof(encrypted_key));
    }
}

bool minidump_compression_initialize(void)
{
    bool success = false;
    g_minidump_compression_memory = (char *)_physical_memory_malloc(
        _memory_stage_game_initialize,
        "minidump_compression",
        k_data_compression_scratch_size,
        0,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        329);
    success = (g_minidump_compression_memory != NULL);
    assert_tag_debug_untracked_jul_11_2011(333, success);
    return success;
}

void minidump_compression_dispose(void)
{
    if (g_minidump_compression_memory != NULL)
    {
        physical_memory_free(g_minidump_compression_memory);
        g_minidump_compression_memory = NULL;
    }
}

void generate_rsa_2048_key_pair(void)
{
    XECRYPT_RSAPUB_2048 public_key = { 0 };
    XECRYPT_RSAPRV_2048 private_key = { 0 };

    if (XeCryptBnQwNeRsaKeyGen(2048, 65537, &public_key, &private_key))
    {
        c_static_string<1024> line;
        long const qwords_per_line = 4;

        output_message("public key (%i):", sizeof(public_key));
        output_message("static XECRYPT_RSAPUB_2048 g_public_encryption_key=");
        output_message("{");
        output_message("\t0x%.8x, 0x%.8x, 0x%.16I64x,", public_key.Rsa.cqw, public_key.Rsa.e, public_key.Rsa.qwReserved);

        line.append_print("\t");
        unsigned long index;
        unsigned __int64 * public_qwords;
        unsigned __int64 qword_value;
        for (index = 0; index < 32; index++)
        {
            public_qwords = public_key.aqwM;
            qword_value = public_qwords[index];
            line.append_print("0x%.16I64x, ", qword_value);
            if (((long)(index + 1) % qwords_per_line) == 0)
            {
                output_message("%s", line.get_string());
                line.clear();
                line.append_print("\t");
            }
        }
        output_message("};");
        if (line.length() > 0)
        {
            output_message("%s", line.get_string());
            line.clear();
        }
        line.clear();

        c_debug_output_path output_path;
        FILE * key_file = NULL;
        {
            char const * file_name = "private_raw.bin";
            unsigned __int64 * qwords = private_key.aqwM;
            bool written = false;

            private_key.Rsa.cqw = BSWAP_DWORD(private_key.Rsa.cqw);
            private_key.Rsa.e = BSWAP_DWORD(private_key.Rsa.e);
            private_key.Rsa.qwReserved = BSWAP_QWORD(private_key.Rsa.qwReserved);
            for (unsigned long index = 0; index < 112; index++)
            {
                qwords[index] = BSWAP_QWORD(qwords[index]);
            }

            key_file = fopen(output_path.get_path(file_name), "wb");
            if (key_file != NULL)
            {
                if (fwrite(&private_key, sizeof(private_key), 1, key_file) == 1)
                {
                    written = true;
                }
                fclose(key_file);
            }

            if (written)
            {
                output_message("Key file %s written successfully.", output_path.get_path(file_name));
            }
            else
            {
                output_message("ERROR WRITING PRIVATE KEY");
            }
        }
    }
}

void create_secure_test_file(void)
{
    c_debug_output_path debug_path;
    unsigned long error_code = 0;
    s_file_reference file_reference;

    file_reference_create_from_path(&file_reference, debug_path.get_path("secure_stream.secure"), false);
    if (file_create(&file_reference) && file_open(&file_reference, _permission_read_bit | _permission_write_bit, &error_code))
    {
        s_secure_stream_header header = { 0 };
        s_secure_stream_directory directory = { 0 };
        char const * message = "This is a test message that should be compressed and encrypted";
        size_t message_size = strlen(message);
        c_aligned_stored_buffered_file_writer<4096> buffered_writer;
        c_minidump_secure_writer_helper writer;

        buffered_writer.initialize(&file_reference);

        header.signature = k_secure_minidump_signature;
        SET_FLAG(header.flags, k_secure_minidump_flag_compressed_bit, true);
        SET_FLAG(header.flags, k_secure_minidump_flag_encrypted_bit, true);
        header.directory_count = 1;
        writer.get_encrypted_session_key(header.encrypted_session_key);

        header.flags = BSWAP_DWORD(header.flags);
        header.signature = BSWAP_DWORD(header.signature);
        header.directory_count = BSWAP_DWORD(header.directory_count);
        buffered_writer.write((char const *)&header, sizeof(header));

        directory.offset = sizeof(header) + sizeof(directory);
        directory.type = 0;

        directory.offset = BSWAP_DWORD(directory.offset);
        directory.type = BSWAP_DWORD(directory.type);
        directory.encrypted_size = BSWAP_DWORD(directory.encrypted_size);
        directory.uncompressed_size = BSWAP_DWORD(directory.uncompressed_size);
        directory.compressed_size = BSWAP_DWORD(directory.compressed_size);
        buffered_writer.write((char const *)&directory, sizeof(directory));

        writer.initialize(&buffered_writer);
        writer.begin_stream();
        writer.write_to_stream(message, (unsigned long)message_size);
        writer.end_stream(&directory.compressed_size, &directory.encrypted_size, &directory.uncompressed_size);

        assert_tag_debug_untracked_jul_11_2011(502, directory.uncompressed_size == (unsigned long)message_size);

        buffered_writer.flush();
        file_close(&file_reference);
    }
}

/* ---------- private code */

bool c_minidump_secure_writer_helper::write_to_stream_internal(void const * data, unsigned long size, bool end_of_input)
{
    bool success = true;
    unsigned long bytes_processed = 0;
    bool compression_completed = false;

    assert_tag_debug_untracked_jul_11_2011(126, m_aligned_file_writer);
    assert_tag_debug_untracked_jul_11_2011(127, (data==NULL)==(size==0));

    while (success && ((size > bytes_processed) || (end_of_input && !compression_completed)))
    {
        long remaining_bytes = size - bytes_processed;
        long bytes_to_compress = (remaining_bytes < k_secure_minidump_scratch_buffer_size) ? remaining_bytes : k_secure_minidump_scratch_buffer_size;
        long bytes_read = 0;
        long compression_bytes_written = 0;
        void const * buffer = offset_pointer(data, bytes_processed);

        if (bytes_to_compress > 0)
        {
            if (!is_bad_read_ptr(buffer, bytes_to_compress))
            {
                if (((unsigned char const *)buffer + bytes_to_compress <= (unsigned char const *)g_compression_scratch_memory) ||
                    ((unsigned char const *)g_compression_scratch_memory + sizeof(g_compression_scratch_memory) <= (unsigned char const *)buffer))
                {
                    memcpy(g_compression_scratch_memory, buffer, bytes_to_compress);
                }
                else
                {
                    memmove(g_compression_scratch_memory, buffer, bytes_to_compress);
                }
            }
            else
            {
                memset(g_compression_scratch_memory, 0xFC, bytes_to_compress);
            }
        }

        success = runtime_data_compress_stream_write(
            &m_zlib_memory,
            &m_compression_stream,
            g_compression_scratch_memory,
            bytes_to_compress,
            &bytes_read,
            g_encryption_scratch_memory,
            sizeof(g_encryption_scratch_memory),
            &compression_bytes_written,
            end_of_input,
            &compression_completed);
        assert_tag_debug_untracked_jul_11_2011(176, success);
        assert_tag_debug_untracked_jul_11_2011(177, end_of_input || !compression_completed);

        if (success && compression_bytes_written > 0)
        {
            long bytes_available_in_encryption_buffer = k_secure_minidump_scratch_buffer_size - m_encryption_scratch_bytes_used;
            long bytes_to_copy_before_encryption = (compression_bytes_written > bytes_available_in_encryption_buffer) ? bytes_available_in_encryption_buffer : compression_bytes_written;
            long bytes_to_copy_after_encryption = compression_bytes_written - bytes_to_copy_before_encryption;

            m_compressed_bytes += compression_bytes_written;
            assert_tag_debug_untracked_jul_11_2011(190, compression_bytes_written<=sizeof(g_encryption_scratch_memory));

            if (bytes_to_copy_before_encryption > 0)
            {
                memcpy(g_encryption_output_memory + m_encryption_scratch_bytes_used, g_encryption_scratch_memory, bytes_to_copy_before_encryption);
                m_encryption_scratch_bytes_used += bytes_to_copy_before_encryption;
            }

            if (m_encryption_scratch_bytes_used == sizeof(g_encryption_output_memory))
            {
                XeCryptAesCbc(
                    &m_aes_state,
                    (unsigned char const *)g_encryption_output_memory,
                    sizeof(g_encryption_output_memory),
                    (unsigned char *)g_encryption_output_memory,
                    m_iv,
                    TRUE);
                success = m_aligned_file_writer->write(g_encryption_output_memory, sizeof(g_encryption_output_memory));
                m_encryption_scratch_bytes_used = 0;
                m_encrypted_bytes += sizeof(g_encryption_output_memory);
            }

            assert_tag_debug_untracked_jul_11_2011(215, bytes_to_copy_after_encryption<=sizeof(g_encryption_scratch_memory));

            if (bytes_to_copy_after_encryption > 0)
            {
                memcpy(g_encryption_output_memory, g_encryption_scratch_memory + bytes_to_copy_before_encryption, bytes_to_copy_after_encryption);
                m_encryption_scratch_bytes_used += bytes_to_copy_after_encryption;
            }
        }

        bytes_processed += bytes_read;
    }

    if (success)
    {
        assert_tag_debug_untracked_jul_11_2011(229, bytes_processed == size);
        m_uncompressed_bytes += size;
        assert_tag_debug_untracked_jul_11_2011(231, end_of_input == compression_completed);
    }

    return success;
}
