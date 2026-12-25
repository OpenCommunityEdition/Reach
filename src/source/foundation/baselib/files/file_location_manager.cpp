#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\files\\file_location_manager.cpp"

/* ---------- headers */

#include "foundation\baselib\files\file_location_manager.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\files\file_location_manager_xenon.h"
#include "foundation\baselib\multithreading\datatypes\initialization_container.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

t_initialization_container<s_file_location_globals> g_file_location_globals;

/* ---------- public code */

void file_locations_initialize(void)
{
    s_file_location_globals const * globals = file_location_globals_get();
}

s_file_location_globals const * file_location_globals_get(void)
{
    return g_file_location_globals.get(file_locations_configure);
}

bool file_location_available(e_file_location location, e_file_location_usage_mode usage_mode)
{
    s_file_location_globals const * globals = file_location_globals_get();
    s_file_location const * file_location = &globals->locations[location];
    bool result = file_location->usage_flags.test(usage_mode);
    return result;
}

e_file_location_device file_location_get_device_type(e_file_location location)
{
    s_file_location_globals const * globals = file_location_globals_get();
    e_file_location_device result = globals->locations[location].device;
    return result;
}

char const * file_location_get_root_absolute_path(e_file_location location)
{
    s_file_location_globals const * globals = file_location_globals_get();
    s_file_location const * file_location = &globals->locations[location];
    assert_tag_debug_untracked_jul_11_2011(66, file_location->usage_flags.test(_file_location_read));
    char const * result = file_location->root_path.get_string();
    return result;
}

/* ---------- private code */

void file_locations_configure(s_file_location_globals * globals)
{
    s_file_available_location utility_drive_locations[2];
    unsigned long utility_drive_flags = file_locations_find_utility_drives(NUMBEROF(utility_drive_locations), utility_drive_locations);

    s_file_available_location working_directory;
    bool contains_media;
    bool found_working_directory = file_locations_find_working_directory(&working_directory, &contains_media);

    s_file_available_location media_directory;
    bool has_media_directory = file_locations_find_media_directory(&media_directory);

    for (long location_index = 0; location_index < k_file_location_count; location_index++)
    {
        s_file_location * file_location = &globals->locations[location_index];
        file_location->usage_flags.clear();

        switch (location_index)
        {
        case _file_location_development_relative:
            if (found_working_directory)
            {
                file_location_set_read_write(file_location, &working_directory);
            }
            break;
        case _file_location_media:
        case _file_location_media_content:
            if (found_working_directory && contains_media)
            {
                file_location_set_read_write(file_location, &working_directory);
            }
            else if (has_media_directory)
            {
                file_location_set_read_only(file_location, &media_directory);
            }
            break;
        case _file_location_utility_drive0:
            if (TEST_BIT(utility_drive_flags, 0))
            {
                file_location_set_read_write(file_location, &utility_drive_locations[0]);
            }
            break;
        case _file_location_utility_drive1:
            if (TEST_BIT(utility_drive_flags, 1))
            {
                file_location_set_read_write(file_location, &utility_drive_locations[1]);
            }
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(137, "unreachable");
            break;
        }
    }
}

void file_location_set_read_only(s_file_location * file_location, s_file_available_location const * available_location)
{
    file_location->usage_flags.clear();
    file_location->usage_flags.set(_file_location_read, true);
    file_location->device = available_location->device;
    file_location->root_path.set(available_location->root_path.get_string());
}

void file_location_set_read_write(s_file_location * file_location, s_file_available_location const * available_location)
{
    file_location->usage_flags.clear();
    file_location->usage_flags.set(_file_location_read, true);
    file_location->usage_flags.set(_file_location_write, true);
    file_location->device = available_location->device;
    file_location->root_path.set(available_location->root_path.get_string());
}
