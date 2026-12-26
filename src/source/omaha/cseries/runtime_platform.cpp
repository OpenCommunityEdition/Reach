#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\runtime_platform.cpp"

#include "omaha\cseries\runtime_platform.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

e_runtime_platform_type active_type;
bool g_building_cache_file;
bool g_building_cache_file_cache;
bool g_building_cache_file_for_ship;
bool g_building_cache_file_language_specific_cache;

e_runtime_platform_type get_runtime_platform_type(void)
{
    return active_type;
}

e_runtime_platform_type set_runtime_platform_type(e_runtime_platform_type runtime_platform)
{
    e_runtime_platform_type previous_type = active_type;
    active_type = runtime_platform;
    return previous_type;
}

bool runtime_platform_needs_byteswapping(void)
{
    return runtime_platform_needs_byteswapping(active_type);
}

bool runtime_platform_needs_byteswapping(e_runtime_platform_type runtime_platform)
{
    bool result = false;
    result = runtime_platform == _runtime_platform_pc;
    return result;
}

bool runtime_platform_building_for_cache_file(void)
{
    return g_building_cache_file;
}

void set_runtime_platform_building_for_cache_file(bool building)
{
    g_building_cache_file = building;
}

bool runtime_platform_building_for_cache_file_cache(void)
{
    return g_building_cache_file_cache;
}

void set_runtime_platform_building_for_cache_file_cache(bool building)
{
    g_building_cache_file_cache = building;
}

bool runtime_platform_building_cache_file_for_ship(void)
{
    return g_building_cache_file_for_ship;
}

void set_runtime_platform_building_cache_file_for_ship(bool building)
{
    g_building_cache_file_for_ship = building;
}

bool runtime_platform_building_for_cache_file_language_specific_cache(void)
{
    return g_building_cache_file_language_specific_cache;
}

void set_runtime_platform_building_for_cache_file_language_specific_cache(bool building)
{
    g_building_cache_file_language_specific_cache = building;
}

char const * describe_runtime_platform_type(e_runtime_platform_type runtime_platform)
{
    char const * const k_platform_descriptions[] = { "xenon", "pc" };
    assert_tag_debug_untracked_jul_11_2011(234, VALID_INDEX(runtime_platform, NUMBEROF(k_platform_descriptions)));
    return k_platform_descriptions[runtime_platform];
}

bool runtime_platform_on_target_platform(void)
{
    return active_type != _runtime_platform_pc;
}
