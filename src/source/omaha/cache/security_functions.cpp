/* ---------- headers */

#include "omaha\cache\security_functions.h"

#include <string.h>
#include <xtl.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\security_functions.cpp"

/* ---------- constants */

static s_secure_memory_region const k_secure_memory_regions[k_secure_memory_region_count] =
{
    { 0, 43008 },
    { 43008, 6144 }
};

/* ---------- definitions */

/* ---------- prototypes */

static long hash_compare_function(void const * in_a, void const * in_b, void const * compare_data);
static long rsa_signature_compare_function(void const * in_a, void const * in_b, void const * compare_data);

/* ---------- globals */

char const * const k_secret_module_name = "00";
char const * const k_working_memory_module_name = "01";
char const * const k_string_obfuscation_keys[] =
{
    "BungieHaloReach!",
    "ILikeSafeStrings",
    "LetsAllPlayNice!",
    "SneakerNetReigns"
};
bool g_require_secure_variants = false;

/* ---------- private code */

/* ---------- public code */

void security_obfuscate_strings(void const * buffer, long size, long key_index)
{
    vassert_tag_debug_untracked_jul_11_2011(187, (size & 15) == 0, "String obfuscation works on 16 byte chunks");

    long index;
    char key[16];
    XECRYPT_AES_STATE aes_state;

    memcpy(key, k_string_obfuscation_keys[key_index], 16);
    for (index = 0; index < 16; index++)
    {
        key[index] ^= 0xA5;
    }

    XeCryptAesKey(&aes_state, reinterpret_cast<unsigned char const *>(key));

    for (index = 0; index < 16; index++)
    {
        key[index] ^= 0x3C;
    }

    XeCryptAesCbc(
        &aes_state,
        static_cast<unsigned char const *>(buffer),
        size,
        static_cast<unsigned char *>(const_cast<void *>(buffer)),
        reinterpret_cast<unsigned char *>(key),
        1);
}

void security_clarify_strings(void const * buffer, long size, long key_index)
{
    vassert_tag_debug_untracked_jul_11_2011(215, (size & 15) == 0, "String obfuscation works on 16 byte chunks");

    long index;
    char key[16];
    XECRYPT_AES_STATE aes_state;

    memcpy(key, k_string_obfuscation_keys[key_index], 16);
    for (index = 0; index < 16; index++)
    {
        key[index] ^= 0xA5;
    }

    XeCryptAesKey(&aes_state, reinterpret_cast<unsigned char const *>(key));

    for (index = 0; index < 16; index++)
    {
        key[index] ^= 0x3C;
    }

    XeCryptAesCbc(
        &aes_state,
        static_cast<unsigned char const *>(buffer),
        size,
        static_cast<unsigned char *>(const_cast<void *>(buffer)),
        reinterpret_cast<unsigned char *>(key),
        0);
}

void security_initialize(void)
{
}

void security_dispose(void)
{
}

void security_get_working_memory(e_secure_memory_region region, void ** out_working_memory, long * out_working_memory_size)
{
    void * working_memory = NULL;
    long working_memory_size = 0;

    assert_tag_debug_untracked_jul_11_2011(274, VALID_INDEX(region, k_secure_memory_region_count));
    assert_tag_debug_untracked_jul_11_2011(275, out_working_memory);
    assert_tag_debug_untracked_jul_11_2011(276, out_working_memory_size);

    assert_tag_debug_untracked_jul_11_2011(278, k_secure_memory_regions[region].size>0);
    assert_tag_debug_untracked_jul_11_2011(279, k_secure_memory_regions[region].offset>=0 && k_secure_memory_regions[region].offset+k_secure_memory_regions[region].size<=k_secure_memory_size);

    HMODULE module = GetModuleHandleA(NULL);
    if (module != NULL)
    {
        XGetModuleSection(module, k_working_memory_module_name, &working_memory, reinterpret_cast<DWORD *>(&working_memory_size));
    }

    if (working_memory != NULL && working_memory_size >= k_secure_memory_size)
    {
        *out_working_memory = offset_pointer(working_memory, k_secure_memory_regions[region].offset);
        *out_working_memory_size = k_secure_memory_regions[region].size;
    }
    else
    {
        generate_event(_event_critical, "security: failed to get working memory");
        *out_working_memory = NULL;
        *out_working_memory_size = 0;
    }
}

bool security_calculate_hash(void const * buffer, unsigned long buffer_size, bool use_secret_hash_salt, s_network_http_request_hash * hash)
{
    bool success = false;
    XHASH_STATE hash_state;

    if (security_incremental_hash_begin(&hash_state, sizeof(hash_state), use_secret_hash_salt, NULL, 0))
    {
        security_incremental_hash_update(&hash_state, sizeof(hash_state), buffer, buffer_size);
        security_incremental_hash_finish(&hash_state, sizeof(hash_state), hash);
        success = true;
    }

    return success;
}

bool security_incremental_hash_begin(void * working_memory, long working_memory_size, bool use_secret_hash_salt, void * salt_memory, long salt_memory_size)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(345, working_memory);

    s_security_secrets const * secrets = NULL;
    {
        HMODULE module;
        unsigned long data_size;
        void * data;

        data = NULL;
        data_size = 0;
        module = GetModuleHandleA(NULL);
        if (module != NULL
            && XGetModuleSection(module, k_secret_module_name, &data, &data_size)
            && data != NULL
            && data_size == sizeof(s_security_secrets))
        {
            secrets = static_cast<s_security_secrets const *>(data);
        }
        else
        {
            generate_event(_event_critical, "security: failed to get secret module section, returned %d bytes @ 0x%08X", data_size, data);
        }
    }

    if (use_secret_hash_salt)
    {
        assert_tag_debug_untracked_jul_11_2011(352, salt_memory == NULL);
        assert_tag_debug_untracked_jul_11_2011(353, salt_memory_size == 0);
    }

    if (secrets != NULL)
    {
        XHASH_STATE * hash_state = static_cast<XHASH_STATE *>(working_memory);
        assert_tag_debug_untracked_jul_11_2011(361, working_memory_size>=sizeof(*hash_state));

        XHashMemoryBegin(hash_state);
        if (use_secret_hash_salt)
        {
            XHashMemoryUpdate(hash_state, secrets->hash_salt, sizeof(secrets->hash_salt));
        }
        else if (salt_memory != NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(370, salt_memory_size > 0);
            XHashMemoryUpdate(hash_state, salt_memory, salt_memory_size);
        }

        success = true;
    }
    else
    {
        generate_event(_event_error, "security: failed to acquire secret handle to hash data");
    }

    secrets = NULL;
    return success;
}

void security_incremental_hash_update(void * working_memory, long working_memory_size, void const * buffer, unsigned long buffer_size)
{
    XHashMemoryUpdate(static_cast<XHASH_STATE *>(working_memory), buffer, buffer_size);
}

void security_incremental_hash_finish(void * working_memory, long working_memory_size, s_network_http_request_hash * hash)
{
    assert_tag_debug_untracked_jul_11_2011(422, hash);

    XHashMemoryEnd(static_cast<XHASH_STATE *>(working_memory), hash->hash);
}

bool security_validate_hash(void const * buffer, unsigned long buffer_size, bool use_secret_hash_salt, s_network_http_request_hash const * hash, s_network_http_request_hash * out_actual_hash)
{
    bool success = false;

    assert_tag_debug_untracked_jul_11_2011(444, buffer);
    assert_tag_debug_untracked_jul_11_2011(445, hash);

    s_network_http_request_hash calculated_hash;
    memset(&calculated_hash, 0, sizeof(calculated_hash));

    if (security_calculate_hash(buffer, buffer_size, use_secret_hash_salt, &calculated_hash)
        && memcmp(&calculated_hash, hash, sizeof(s_network_http_request_hash)) == 0)
    {
        success = true;
    }

    if (out_actual_hash != NULL)
    {
        memcpy(out_actual_hash, &calculated_hash, sizeof(s_network_http_request_hash));
    }

    return success;
}

char * security_print_hash(s_network_http_request_hash const * hash, char * buffer, long buffer_length)
{
    csstrnzcpy(buffer, "", buffer_length);

    for (long byte_index = 0; byte_index < static_cast<long>(NUMBEROF(hash->hash)); byte_index++)
    {
        csnzappendf(buffer, buffer_length, "%02X", hash->hash[byte_index]);
    }

    return buffer;
}

bool security_hash_compare(s_network_http_request_hash const * a, s_network_http_request_hash const * b)
{
    bool equal = false;

    equal = (memcmp(a, b, sizeof(s_network_http_request_hash)) == 0);

    return equal;
}

bool security_hash_manifest_find_hash(s_network_http_request_hash const * hash, void const * manifest, unsigned long manifest_size)
{
    bool found = false;

    assert_tag_debug_untracked_jul_11_2011(573, hash);

    if (manifest_size > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(577, manifest);

        if (manifest_size % sizeof(s_network_http_request_hash) == 0)
        {
            long manifest_count = manifest_size / sizeof(s_network_http_request_hash);
            long manifest_index = binary_search_elements(hash, manifest, manifest_count, sizeof(s_network_http_request_hash), hash_compare_function, NULL);
            found = manifest_index != NONE;
        }
        else
        {
            generate_event(_event_error, "security: hash manifest size %d is not a multiple of hash size %d", manifest_size, sizeof(s_network_http_request_hash));
        }
    }

    return found;
}

bool security_rsa_compute_and_verify_signature(s_network_http_request_hash const * hash, s_rsa_signature * rsa_signature)
{
    bool valid = false;

    assert_tag_debug_untracked_jul_11_2011(812, rsa_signature);

    s_security_secrets const * secrets = NULL;
    {
        HMODULE module;
        unsigned long data_size;
        void * data;

        data = NULL;
        data_size = 0;
        module = GetModuleHandleA(NULL);
        if (module != NULL
            && XGetModuleSection(module, k_secret_module_name, &data, &data_size)
            && data != NULL
            && data_size == sizeof(s_security_secrets))
        {
            secrets = static_cast<s_security_secrets const *>(data);
        }
        else
        {
            generate_event(_event_critical, "security: failed to get secret module section, returned %d bytes @ 0x%08X", data_size, data);
        }
    }

    if (secrets != NULL)
    {
        XeCryptBnQw_SwapDwQwLeBe(reinterpret_cast<unsigned __int64 const *>(rsa_signature->signature), reinterpret_cast<unsigned __int64 *>(rsa_signature->signature), 32);
        if (XeCryptBnQwNeRsaPubCrypt(reinterpret_cast<unsigned __int64 const *>(rsa_signature->signature), reinterpret_cast<unsigned __int64 *>(rsa_signature->signature), &secrets->rsa_public_key.Rsa))
        {
            XeCryptBnQw_SwapDwQwLeBe(reinterpret_cast<unsigned __int64 const *>(rsa_signature->signature), reinterpret_cast<unsigned __int64 *>(rsa_signature->signature), 32);
            if (XeCryptBnDwLePkcs1Verify(hash->hash, rsa_signature->signature, sizeof(s_rsa_signature)))
            {
                valid = true;
            }
            else
            {
                generate_event(_event_error, "security: XeCryptBnDwLePkcs1Verify failed, rsa signature is invalid");
            }
        }
        else
        {
            generate_event(_event_error, "security: XeCryptBnQwNeRsaPubCrypt failed to decrypt rsa signature");
        }
    }
    else
    {
        generate_event(_event_error, "security: failed to acquire secret handle to decrypt rsa signature");
    }

    secrets = NULL;
    return valid;
}

bool security_rsa_manifest_find_signature(s_rsa_signature const * rsa_signature, void const * manifest, unsigned long manifest_size)
{
    bool found = false;

    assert_tag_debug_untracked_jul_11_2011(863, rsa_signature);

    if (manifest_size > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(867, manifest);

        if (manifest_size % sizeof(s_rsa_signature) == 0)
        {
            long manifest_count = manifest_size / sizeof(s_rsa_signature);
            long manifest_index = binary_search_elements(rsa_signature, manifest, manifest_count, sizeof(s_rsa_signature), rsa_signature_compare_function, NULL);
            found = manifest_index != NONE;
        }
        else
        {
            generate_event(_event_error, "security: rsa signature manifest size %d is not a multiple of signature size %d", manifest_size, sizeof(s_rsa_signature));
        }
    }

    return found;
}

char * security_print_rsa_signature(s_rsa_signature const * rsa_signature, char * buffer, long buffer_length)
{
    csstrnzcpy(buffer, "", buffer_length);

    for (long byte_index = 0; byte_index < static_cast<long>(NUMBEROF(rsa_signature->signature)); byte_index++)
    {
        csnzappendf(buffer, buffer_length, "%02X", rsa_signature->signature[byte_index]);
    }

    return buffer;
}

/* ---------- private code */

static long hash_compare_function(void const * in_a, void const * in_b, void const * compare_data)
{
    return memcmp(in_a, in_b, sizeof(s_network_http_request_hash));
}

static long rsa_signature_compare_function(void const * in_a, void const * in_b, void const * compare_data)
{
    return memcmp(in_a, in_b, sizeof(s_rsa_signature));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
