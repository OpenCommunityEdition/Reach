#pragma once
#ifndef __SECURITY_FUNCTIONS_H__
#define __SECURITY_FUNCTIONS_H__

/* ---------- headers */

#include <xtl.h>

#include "omaha\cseries\minidump_secure_writer_helper.h"

/* ---------- constants */

enum e_secure_memory_region
{
    _secure_memory_region_none = 0,
    _secure_memory_region_0 = 0,
    _secure_memory_region_signature_manifest = 1,
    _secure_memory_region_1 = 1,
    k_secure_memory_region_count = 2
};

enum
{
    k_secure_memory_size = 49152
};

/* ---------- definitions */

struct s_network_http_request_hash
{
    unsigned char hash[20];
};

struct s_rsa_signature
{
    unsigned char signature[256];
};

struct s_secure_memory_region
{
    long offset;
    long size;
};

struct s_security_secrets
{
    unsigned char hash_salt[34];
    XECRYPT_RSAPUB_2048 rsa_public_key;
};

/* ---------- prototypes */

extern "C"
{
    int XeCryptBnDwLePkcs1Verify(unsigned char const * hash, unsigned char const * signature, unsigned long size);
}

extern void security_obfuscate_strings(void const * buffer, long size, long key_index);
extern void security_clarify_strings(void const * buffer, long size, long key_index);
extern void security_initialize(void);
extern void security_dispose(void);
extern void security_get_working_memory(e_secure_memory_region region, void ** out_working_memory, long * out_working_memory_size);
extern bool security_calculate_hash(void const * buffer, unsigned long buffer_size, bool use_secret_hash_salt, s_network_http_request_hash * hash);
extern bool security_incremental_hash_begin(void * working_memory, long working_memory_size, bool use_secret_hash_salt, void * salt_memory, long salt_memory_size);
extern void security_incremental_hash_update(void * working_memory, long working_memory_size, void const * buffer, unsigned long buffer_size);
extern void security_incremental_hash_finish(void * working_memory, long working_memory_size, s_network_http_request_hash * hash);
extern bool security_validate_hash(void const * buffer, unsigned long buffer_size, bool use_secret_hash_salt, s_network_http_request_hash const * hash, s_network_http_request_hash * out_actual_hash);
extern char * security_print_hash(s_network_http_request_hash const * hash, char * buffer, long buffer_length);
extern bool security_hash_compare(s_network_http_request_hash const * a, s_network_http_request_hash const * b);
extern bool security_hash_manifest_find_hash(s_network_http_request_hash const * hash, void const * manifest, unsigned long manifest_size);
extern bool security_rsa_compute_and_verify_signature(s_network_http_request_hash const * hash, s_rsa_signature * rsa_signature);
extern bool security_rsa_manifest_find_signature(s_rsa_signature const * rsa_signature, void const * manifest, unsigned long manifest_size);
extern char * security_print_rsa_signature(s_rsa_signature const * rsa_signature, char * buffer, long buffer_length);

/* ---------- globals */

/* ---------- public code */

#endif // __SECURITY_FUNCTIONS_H__
