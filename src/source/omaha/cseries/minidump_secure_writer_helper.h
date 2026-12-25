#pragma once
#ifndef __MINIDUMP_SECURE_WRITER_HELPER_H__
#define __MINIDUMP_SECURE_WRITER_HELPER_H__

/* ---------- headers */

#include "omaha\tag_files\files_windows.h"
#include "omaha\zlib\zlib.h"
#include "omaha\zlib\blam_zlib_memory.h"

/* ---------- constants */

enum
{
    k_secure_minidump_signature = 'mdsc',
    k_secure_minidump_flag_compressed_bit = 0,
    k_secure_minidump_flag_encrypted_bit = 1,
    k_secure_minidump_session_key_size = 16,
    k_secure_minidump_encrypted_session_key_size = 256,
    k_secure_minidump_scratch_buffer_size = 4096,
};

/* ---------- definitions */

typedef struct _XECRYPT_AES_STATE
{
    unsigned char keytabEnc[11][4][4];
    unsigned char keytabDec[11][4][4];
} XECRYPT_AES_STATE;

typedef struct _XECRYPT_RSA
{
    unsigned long cqw;
    unsigned long e;
    unsigned __int64 qwReserved;
} XECRYPT_RSA;

typedef struct _XECRYPT_RSAPUB_2048
{
    XECRYPT_RSA Rsa;
    unsigned __int64 aqwM[32];
} XECRYPT_RSAPUB_2048;

typedef struct _XECRYPT_RSAPRV_2048
{
    XECRYPT_RSA Rsa;
    unsigned __int64 aqwM[32];
    unsigned __int64 aqwP[16];
    unsigned __int64 aqwQ[16];
    unsigned __int64 aqwDP[16];
    unsigned __int64 aqwDQ[16];
    unsigned __int64 aqwCR[16];
} XECRYPT_RSAPRV_2048;

struct s_secure_stream_header
{
    unsigned long signature;
    unsigned long flags;
    char encrypted_session_key[k_secure_minidump_encrypted_session_key_size];
    unsigned long directory_count;
};

struct s_secure_stream_directory
{
    unsigned long type;
    struct
    {
        unsigned long offset;
        unsigned long reserved;
        unsigned long uncompressed_size;
        unsigned long compressed_size;
        unsigned long encrypted_size;
    };
};

class c_minidump_secure_writer_helper
{
public:
    c_minidump_secure_writer_helper(void);
    ~c_minidump_secure_writer_helper(void);

    void initialize(c_aligned_stored_buffered_file_writer<4096> * aligned_file_writer);
    void clear(void);
    bool begin_stream(void);
    bool write_to_stream(void const * data, unsigned long size);
    bool end_stream(unsigned long * compressed_bytes, unsigned long * encrypted_bytes, unsigned long * uncompressed_bytes);
    void get_encrypted_session_key(char * const out_encrypted_session_key);

private:
    bool write_to_stream_internal(void const * data, unsigned long size, bool end_of_input);

    unsigned char m_session_key[k_secure_minidump_session_key_size];
    c_aligned_stored_buffered_file_writer<4096> * m_aligned_file_writer;
    z_stream_s m_compression_stream;
    s_blam_zlib_memory m_zlib_memory;
    unsigned char m_iv[k_secure_minidump_session_key_size];
    XECRYPT_AES_STATE m_aes_state;
    long m_encryption_scratch_bytes_used;
    unsigned long m_uncompressed_bytes;
    unsigned long m_compressed_bytes;
    unsigned long m_encrypted_bytes;
};

/* ---------- prototypes */

extern "C"
{
    void XeCryptRandom(unsigned char * buffer, unsigned long size);
    void XeCryptAesKey(XECRYPT_AES_STATE * aes_state, unsigned char const * key);
    void XeCryptAesCbc(XECRYPT_AES_STATE const * aes_state, unsigned char const * input, unsigned long size, unsigned char * output, unsigned char * feed, int encrypt);
    void XeCryptBnDwLePkcs1Format(unsigned char const * hash, unsigned long type, unsigned char * buffer, unsigned long size);
    void XeCryptBnQw_SwapDwQwLeBe(unsigned __int64 const * source, unsigned __int64 * dest, unsigned long count);
    int XeCryptBnQwNeRsaPubCrypt(unsigned __int64 const * source, unsigned __int64 * dest, XECRYPT_RSA const * rsa);
    int XeCryptBnQwNeRsaKeyGen(unsigned long bits, unsigned long public_exponent, XECRYPT_RSAPUB_2048 * public_key, XECRYPT_RSAPRV_2048 * private_key);
}

extern bool is_bad_read_ptr(void const * pointer, unsigned long size);

extern bool minidump_compression_initialize(void);
extern void minidump_compression_dispose(void);
extern void generate_rsa_2048_key_pair(void);
extern void create_secure_test_file(void);

/* ---------- globals */

/* ---------- public code */

#endif // __MINIDUMP_SECURE_WRITER_HELPER_H__
