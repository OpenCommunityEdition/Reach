#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\network_storage_constants.cpp"

/* ---------- headers */

#include <ctype.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\memory\crc.h"
#include "omaha\networking\logic\storage\network_storage_cache.h"
#include "omaha\networking\logic\storage\network_storage_constants.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void s_network_storage_cache_key::set(char const * source, long source_size)
{
    long length = csstrnlen(source, sizeof(value));
    for (long i = 0; i < length; i++)
    {
        value[i] = (char)tolower(source[i]);
    }
    value[length] = '\0';

    checksum = fast_checksum_buffer(0, value, length);
}

void s_network_storage_cache_key::copy_from(s_network_storage_cache_key const * other)
{
    *this = *other;
}

bool s_network_storage_cache_key::equals(s_network_storage_cache_key const * other) const
{
    bool equal = checksum == other->checksum;
    long strnicmp_result = csstrnicmp(value, other->value, sizeof(value));

    if (equal)
    {
        assert_tag_debug_untracked_jul_11_2011(55, strnicmp_result==0);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(59, strnicmp_result!=0);
    }

    return equal;
}

/* ---------- private code */
