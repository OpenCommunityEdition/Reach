/* ---------- headers */

#include "omaha\cache\optional_cache_constants.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\optional_cache.h"

/* ---------- public code */

void optional_cache_calculate_priority_sizes(
    s_static_array<s_optional_cache_user_memory_configuration, k_optional_cache_user_count> const * configurations,
    s_optional_cache_priority_sizes * priority_sizes)
{
    s_static_array<unsigned long, k_number_of_optional_cache_user_priorities> maximum_sizes;
    s_static_array<unsigned long, k_number_of_optional_cache_user_priorities> total_sizes;

    maximum_sizes.set_all(0);
    total_sizes.set_all(0);

    for (long user_index = 0; user_index < k_optional_cache_user_count; user_index++)
    {
        s_optional_cache_user_memory_configuration const & configuration = (*configurations)[user_index];
        maximum_sizes[configuration.maximum_priority] = MAX(maximum_sizes[configuration.maximum_priority], configuration.maximum_size);
        total_sizes[configuration.maximum_priority] += configuration.maximum_size;
    }

    priority_sizes->maximum_required_size = MAX(
        maximum_sizes[_optional_cache_user_cant_fail_blocking],
        maximum_sizes[_optional_cache_user_cant_fail_nonblocking]);
    priority_sizes->total_required_size =
        total_sizes[_optional_cache_user_cant_fail_blocking] + total_sizes[_optional_cache_user_cant_fail_nonblocking];
    priority_sizes->maximum_optional_size = maximum_sizes[_optional_cache_user_can_fail];
    priority_sizes->total_optional_size = total_sizes[_optional_cache_user_can_fail];
}
