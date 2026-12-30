/* ---------- headers */

#include "omaha\main\main_security_functions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cache\security_functions.h"
#include "omaha\cseries\cseries.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\main_security_functions.cpp"

/* ---------- prototypes */

extern void main_loop_pregame(void);

/* ---------- public code */

bool security_calculate_hash_and_pump_main_loop_pregame(
    void const * buffer,
    unsigned long buffer_size,
    bool use_secret_hash_salt,
    s_network_http_request_hash * hash)
{
    unsigned char working_memory[88];
    bool result = false;

    if (security_incremental_hash_begin(working_memory, sizeof(working_memory), use_secret_hash_salt, NULL, 0))
    {
        long const update_size = 0x100000;
        long const update_count = (buffer_size + update_size - 1) / update_size;
        long remaining_bytes_to_hash = buffer_size;

        for (long chunk_index = 0; chunk_index < update_count; ++chunk_index)
        {
            long const bytes_to_hash = int_min(remaining_bytes_to_hash, update_size);
            main_loop_pregame();
            security_incremental_hash_update(
                working_memory,
                sizeof(working_memory),
                static_cast<unsigned char const *>(buffer) + chunk_index * update_size,
                bytes_to_hash);
            remaining_bytes_to_hash -= bytes_to_hash;
        }

        assert_tag_debug_untracked_jul_11_2011(68, remaining_bytes_to_hash==0);
        security_incremental_hash_finish(working_memory, sizeof(working_memory), hash);
        result = true;
    }

    return result;
}
