#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\files\\file_location_manager_xenon.cpp"

/* ---------- headers */

#include "foundation\baselib\files\file_location_manager_xenon.h"

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_globals.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool file_locations_find_working_directory(s_file_available_location * out_directory, bool * out_is_media_directory)
{
    bool success = false;
    bool is_media_directory = false;

    if (mount_devkit_drive(out_directory, &is_media_directory))
    {
        success = true;
        *out_is_media_directory = is_media_directory;
    }
    else if (mount_secondary_utility_drive_as_working_directory(out_directory))
    {
        success = true;
        *out_is_media_directory = false;
    }
    else if (mount_mu_as_working_directory(out_directory))
    {
        success = true;
        *out_is_media_directory = false;
    }

    return success;
}

bool file_locations_find_media_directory(s_file_available_location * out_directory)
{
    unsigned long license_mask;
    unsigned long result = XContentGetLicenseMask(&license_mask, NULL);

    assert_tag_debug_untracked_jul_11_2011(81, out_directory);
    out_directory->root_path.set("d:\\");

    if (result == ERROR_SUCCESS)
    {
        e_file_location_device device = _file_location_device_unknown;
        XCONTENTDEVICETYPE volume_type;
        XContentQueryVolumeDeviceType("GAME", &volume_type, NULL);

        switch (volume_type)
        {
        case XCONTENTDEVICETYPE_HDD:
            device = _file_location_device_hard_drive;
            break;
        case XCONTENTDEVICETYPE_MU:
            device = _file_location_device_memory_unit;
            break;
        case XCONTENTDEVICETYPE_ODD:
            device = _file_location_device_dvd;
            break;
        default:
            device = _file_location_device_unknown;
            break;
        }

        out_directory->device = device;
    }
    else
    {
        s_static_string<256> file_system_name;

        if (GetVolumeInformationA(
            out_directory->root_path.get_string(),
            NULL,
            0,
            NULL,
            NULL,
            NULL,
            file_system_name.get_buffer(),
            file_system_name.max_length()))
        {
            if (strcmp_debug(file_system_name, "GDFX") == 0 || strcmp_debug(file_system_name, "UDFX") == 0)
            {
                out_directory->device = _file_location_device_dvd;
            }
            else
            {
                out_directory->device = _file_location_device_hard_drive;
            }
        }
        else
        {
            {
                static volatile long category_index = -1;
                s_event_properties properties = { _event_error, 0, category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "files:location_manager:xenon: GetVolumeInformation failed for '%s', unknown device", out_directory->root_path.get_string());
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &category_index);
                    }
                }
            }
            out_directory->device = _file_location_device_unknown;
        }
    }

    return true;
}

unsigned long file_locations_find_utility_drives(long maximum_drive_count, s_file_available_location * out_drives)
{
    return 0;
}

/* ---------- private code */

bool mount_devkit_drive(s_file_available_location * out_directory, bool * out_is_media_directory)
{
    bool success = false;

    debug_checkpoint_memory("before DmMapDevkitDrive()", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 157);

    HRESULT result = DmMapDevkitDrive();
    if (result == S_OK)
    {
        DM_XBE xbe_info;
        result = DmGetXbeInfo("", &xbe_info);
        if (result == XBDM_NOERR)
        {
            char * last_separator = strrchr_debug(xbe_info.LaunchPath, '\\');
            if (last_separator)
            {
                out_directory->root_path.set_bounded(xbe_info.LaunchPath, strlen_debug(xbe_info.LaunchPath) - strlen_debug(last_separator) + 1);
                out_directory->root_path.to_lower();
                if (!out_directory->root_path.starts_with("e:\\"))
                {
                    out_directory->root_path.print(
                        "e:\\%s\\%d\\",
                        version_get_project_xsync_directory(),
                        version_is_tracked_build() ? version_get_build_number() : 0);
                    *out_is_media_directory = false;
                }
                else
                {
                    *out_is_media_directory = true;
                }
                out_directory->device = _file_location_device_hard_drive;
                success = true;
            }
            else
            {
                {
                    static volatile long category_index = -1;
                    s_event_properties properties = { _event_error, 0, category_index };
                    if (event_query(&properties))
                    {
                        long event_id = event_process(&properties, "files:location_manager:xenon: failed to get devkit directory path from '%s'", xbe_info.LaunchPath);
                        if (properties.category_index == -1)
                        {
                            event_store_category(event_id, &category_index);
                        }
                    }
                }
            }
        }
        else
        {
            {
                static volatile long category_index = -1;
                s_event_properties properties = { _event_error, 0, category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "files:location_manager:xenon: DmGetXbeInfo failed with error %d", result);
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &category_index);
                    }
                }
            }
        }
    }
    else
    {
        {
            static volatile long category_index = -1;
            s_event_properties properties = { _event_error, 0, category_index };
            if (event_query(&properties))
            {
                long event_id = event_process(&properties, "files:location_manager:xenon: failed to map devkit drive [error %d]", result);
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &category_index);
                }
            }
        }
    }

    return success;
}

bool mount_secondary_utility_drive_as_working_directory(s_file_available_location * out_directory)
{
    bool success = false;
    return success;
}

bool mount_mu_as_working_directory(s_file_available_location * out_directory)
{
    bool success = false;
    s_static_string<256> mu_link_path;
    s_static_string<256> device_name_string;
    s_xenon_object_string mu_link;
    s_xenon_object_string native_device_name;

    mu_link_path.set("\\??\\MU:");
    device_name_string.set("\\Device\\Mu0");

    mu_link.length = static_cast<unsigned short>(mu_link_path.length());
    mu_link.maximum_length = static_cast<unsigned short>(mu_link_path.max_length());
    mu_link.buffer = mu_link_path.get_buffer();

    native_device_name.length = static_cast<unsigned short>(device_name_string.length());
    native_device_name.maximum_length = static_cast<unsigned short>(device_name_string.max_length());
    native_device_name.buffer = device_name_string.get_buffer();

    ObCreateSymbolicLink(&mu_link, &native_device_name);

    {
        static volatile long category_index = -1;
        s_event_properties properties = { _event_error, 0, category_index };
        if (event_query(&properties))
        {
            long event_id = event_process(&properties, "files:location_manager:xenon: mapping MU as working directory");
            if (properties.category_index == -1)
            {
                event_store_category(event_id, &category_index);
            }
        }
    }

    out_directory->root_path.set("MU:\\");
    out_directory->device = _file_location_device_memory_unit;
    success = true;

    return success;
}
