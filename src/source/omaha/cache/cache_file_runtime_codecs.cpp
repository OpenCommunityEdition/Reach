/* ---------- headers */

#include "omaha\cache\cache_file_runtime_codecs.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\tag_group_series.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_runtime_codecs.cpp"

/* ---------- prototypes */

extern c_cache_file_decompressor_service * get_xor_cache_file_runtime_decompressor_service(void);
extern c_cache_file_decompressor_service * get_eslib_cache_file_runtime_decompressor_service(void);

/* ---------- globals */

extern s_tag_persistent_identifier const k_xor_codec_identifier;
extern s_tag_persistent_identifier const k_eslib_codec_identifier;

static s_runtime_decompressor_entry const k_runtime_decompressor_table[] =
{
    { &k_xor_codec_identifier, get_xor_cache_file_runtime_decompressor_service },
    { &k_eslib_codec_identifier, get_eslib_cache_file_runtime_decompressor_service },
};

/* ---------- public code */

c_cache_file_decompressor_service * c_cache_file_runtime_decompressor_registry::find_decompressor_service(s_tag_persistent_identifier const & identifier)
{
    c_cache_file_decompressor_service * result = NULL;
    for (long index = 0; index < NUMBEROF(k_runtime_decompressor_table); ++index)
    {
        if (tag_persistent_identifiers_equal(identifier, *k_runtime_decompressor_table[index].identifier))
        {
            result = k_runtime_decompressor_table[index].get_service();
        }
    }
    return result;
}

long c_cache_file_runtime_decompressor_registry::get_decompressor_service_count(void)
{
    return NUMBEROF(k_runtime_decompressor_table);
}

s_tag_persistent_identifier c_cache_file_runtime_decompressor_registry::get_decompressor_service_identifier(long decompressor_service_index)
{
    assert_tag_debug_untracked_jul_11_2011(48, VALID_INDEX(decompressor_service_index, NUMBEROF(k_runtime_decompressor_table)));
    return *k_runtime_decompressor_table[decompressor_service_index].identifier;
}
